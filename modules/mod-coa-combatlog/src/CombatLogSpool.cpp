#include "CombatLogSpool.h"

#include "CompilerDefs.h"
#include "Log.h"
#include "ObjectGuid.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <charconv>
#include <chrono>
#include <condition_variable>
#include <cstdio>
#include <cstring>
#include <functional>
#include <functional>
#include <optional>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>
#include <zlib.h>

#if AC_PLATFORM == AC_PLATFORM_WINDOWS
#include <io.h>
#else
#include <fcntl.h>
#include <unistd.h>
#endif

namespace fs = std::filesystem;

namespace CoaCombatLog
{
namespace
{
    // A writer pass is requested once this many events wait in one queue (about 64 KiB of NDJSON); otherwise the
    // writer wakes up every FlushIntervalMs.
    constexpr std::size_t WAKE_PENDING_EVENTS = 512;
    constexpr std::size_t INITIAL_QUEUE_RESERVE = 1024;
    constexpr std::size_t IO_CHUNK = 64 * 1024;
    // Longer lines of a crashed stream are kept but not inspected for significant events.
    constexpr std::size_t MAX_RECOVERED_LINE = 1024 * 1024;
    constexpr char const* TMP_PREFIX = ".tmp-";
    constexpr char const* ACTIVE_SUFFIX = ".jsonl";
    constexpr char const* READY_SUFFIX = ".jsonl.gz";

    int64 NowMs()
    {
        using namespace std::chrono;
        return duration_cast<milliseconds>(system_clock::now().time_since_epoch()).count();
    }

    bool StartsWith(std::string_view text, std::string_view prefix)
    {
        return text.size() >= prefix.size() && text.compare(0, prefix.size(), prefix) == 0;
    }

    bool EndsWith(std::string_view text, std::string_view suffix)
    {
        return text.size() >= suffix.size() && text.compare(text.size() - suffix.size(), suffix.size(), suffix) == 0;
    }

    bool SyncFile(std::FILE* file)
    {
        if (std::fflush(file) != 0)
            return false;
#if AC_PLATFORM == AC_PLATFORM_WINDOWS
        return _commit(_fileno(file)) == 0;
#else
        return ::fsync(fileno(file)) == 0;
#endif
    }

    // Makes a rename inside the directory durable; there is no directory handle to sync on Windows.
    void SyncDirectory(fs::path const& directory)
    {
#if AC_PLATFORM != AC_PLATFORM_WINDOWS
        int const fd = ::open(directory.c_str(), O_RDONLY);
        if (fd < 0)
            return;
        ::fsync(fd);
        ::close(fd);
#else
        (void)directory;
#endif
    }

    std::string EndLine(int64 timeMs, EndReason reason, uint64 events, uint64 dropped)
    {
        std::string line = FormatJsonLine(CombatLogEvent{ timeMs, EndEvent{ reason, events, dropped } });
        line += '\n';
        return line;
    }

    // Streams src into dst as a single gzip member (deflate with a gzip header), then syncs dst to disk.
    bool GzipFile(fs::path const& src, fs::path const& dst)
    {
        std::FILE* in = std::fopen(src.string().c_str(), "rb");
        if (!in)
            return false;
        std::FILE* out = std::fopen(dst.string().c_str(), "wb");
        if (!out)
        {
            std::fclose(in);
            return false;
        }

        z_stream stream = { };
        bool ok = deflateInit2(&stream, Z_DEFAULT_COMPRESSION, Z_DEFLATED, MAX_WBITS + 16, 8, Z_DEFAULT_STRATEGY)
            == Z_OK;
        std::vector<unsigned char> input(IO_CHUNK);
        std::vector<unsigned char> output(IO_CHUNK);
        int flush = Z_NO_FLUSH;
        int status = Z_OK;
        while (ok && flush != Z_FINISH)
        {
            std::size_t const read = std::fread(input.data(), 1, input.size(), in);
            if (std::ferror(in))
            {
                ok = false;
                break;
            }
            flush = std::feof(in) ? Z_FINISH : Z_NO_FLUSH;
            stream.next_in = input.data();
            stream.avail_in = uInt(read);
            do
            {
                stream.next_out = output.data();
                stream.avail_out = uInt(output.size());
                status = deflate(&stream, flush);
                if (status == Z_STREAM_ERROR)
                {
                    ok = false;
                    break;
                }
                std::size_t const produced = output.size() - stream.avail_out;
                if (produced && std::fwrite(output.data(), 1, produced, out) != produced)
                {
                    ok = false;
                    break;
                }
            } while (stream.avail_out == 0);
        }
        ok = ok && status == Z_STREAM_END;
        deflateEnd(&stream);
        std::fclose(in);
        ok = SyncFile(out) && ok;
        ok = std::fclose(out) == 0 && ok;
        return ok;
    }

    // Top-level fields of one compact JSON object line, values kept raw (strings with their quotes).
    using JsonFields = std::vector<std::pair<std::string_view, std::string_view>>;

    bool SkipString(std::string_view text, std::size_t& i)
    {
        for (++i; i < text.size(); ++i)
        {
            if (text[i] == '\\')
                ++i;
            else if (text[i] == '"')
            {
                ++i;
                return true;
            }
        }
        return false;
    }

    bool SkipValue(std::string_view text, std::size_t& i)
    {
        if (i >= text.size())
            return false;
        if (text[i] == '"')
            return SkipString(text, i);
        if (text[i] == '[' || text[i] == '{')
        {
            int depth = 0;
            while (i < text.size())
            {
                char const c = text[i];
                if (c == '"')
                {
                    if (!SkipString(text, i))
                        return false;
                    continue;
                }
                if (c == '[' || c == '{')
                    ++depth;
                else if (c == ']' || c == '}')
                    --depth;
                ++i;
                if (!depth)
                    return true;
            }
            return false;
        }
        std::size_t const start = i;
        while (i < text.size() && text[i] != ',' && text[i] != '}' && text[i] != ']')
            ++i;
        return i > start;
    }

    std::optional<JsonFields> ParseFields(std::string_view line)
    {
        if (!line.empty() && line.back() == '\r')
            line.remove_suffix(1);
        if (line.size() < 2 || line.front() != '{' || line.back() != '}')
            return std::nullopt;
        JsonFields fields;
        std::size_t i = 1;
        if (line[i] == '}')
            return fields;
        while (i < line.size())
        {
            if (line[i] != '"')
                return std::nullopt;
            std::size_t const keyStart = i + 1;
            if (!SkipString(line, i) || i >= line.size() || line[i] != ':')
                return std::nullopt;
            std::string_view const key = line.substr(keyStart, i - 1 - keyStart);
            std::size_t const valueStart = ++i;
            if (!SkipValue(line, i) || i >= line.size())
                return std::nullopt;
            fields.emplace_back(key, line.substr(valueStart, i - valueStart));
            if (line[i] == '}')
                return i + 1 == line.size() ? std::optional<JsonFields>(std::move(fields)) : std::nullopt;
            if (line[i] != ',')
                return std::nullopt;
            ++i;
        }
        return std::nullopt;
    }

    std::string_view Field(JsonFields const& fields, std::string_view key)
    {
        for (auto const& [name, value] : fields)
            if (name == key)
                return value;
        return { };
    }

    std::string_view Unquote(std::string_view value)
    {
        if (value.size() >= 2 && value.front() == '"' && value.back() == '"')
            return value.substr(1, value.size() - 2);
        return { };
    }

    // "0x..." GUID string; null, a missing field or anything else is 0.
    uint64 ParseGuid(std::string_view value)
    {
        std::string_view const text = Unquote(value);
        if (text.size() < 3 || text[0] != '0' || (text[1] != 'x' && text[1] != 'X'))
            return 0;
        uint64 guid = 0;
        auto const [last, error] = std::from_chars(text.data() + 2, text.data() + text.size(), guid, 16);
        return error == std::errc() && last == text.data() + text.size() ? guid : 0;
    }

    uint64 ParseUnsigned(std::string_view value)
    {
        uint64 number = 0;
        auto const [last, error] = std::from_chars(value.data(), value.data() + value.size(), number);
        return error == std::errc() && last == value.data() + value.size() ? number : 0;
    }

    // Line-by-line scan of an active/ file left by a crash, as seen by RecoverCrashedActiveFiles.
    struct ActiveFileScan
    {
        uint64 validLength = 0;
        uint64 lines = 0;
        uint64 significantEvents = 0;
        bool endsWithEnd = false;
        std::string metaUid;
    };

    class SignificanceCounter
    {
    public:
        // Same rule as the collector, from the file alone: enc_start, and dmg with amt > 0 from a player or a
        // unit it owns to a target that is neither. Critters and totems cannot be told apart from other creatures
        // in the stream, so damage to them counts here.
        void Add(JsonFields const& fields, ActiveFileScan& scan)
        {
            std::string_view const type = Unquote(Field(fields, "e"));
            scan.endsWithEnd = type == "end";
            if (type == "meta" && scan.metaUid.empty())
                scan.metaUid = std::string(Unquote(Field(fields, "uid")));
            else if (type == "unit")
            {
                uint64 const guid = ParseGuid(Field(fields, "g"));
                if (guid)
                {
                    uint64 const owner = ParseGuid(Field(fields, "own"));
                    if (ObjectGuid(owner).IsPlayer())
                        _playerUnits.insert(guid);
                    else
                        _playerUnits.erase(guid);
                }
            }
            else if (type == "enc_start")
                ++scan.significantEvents;
            else if (type == "dmg" && ParseUnsigned(Field(fields, "amt")) > 0)
            {
                uint64 const source = ParseGuid(Field(fields, "s"));
                uint64 const target = ParseGuid(Field(fields, "d"));
                if (IsPlayerSide(source) && target && !IsPlayerSide(target))
                    ++scan.significantEvents;
            }
        }

    private:
        bool IsPlayerSide(uint64 guid) const
        {
            return ObjectGuid(guid).IsPlayer() || _playerUnits.contains(guid);
        }

        std::unordered_set<uint64> _playerUnits;
    };

    std::optional<ActiveFileScan> ScanActiveFile(fs::path const& path)
    {
        std::FILE* file = std::fopen(path.string().c_str(), "rb");
        if (!file)
            return std::nullopt;
        ActiveFileScan scan;
        SignificanceCounter counter;
        std::vector<char> buffer(IO_CHUNK);
        std::string line;
        bool oversized = false;
        uint64 offset = 0;
        while (std::size_t const read = std::fread(buffer.data(), 1, buffer.size(), file))
        {
            std::size_t start = 0;
            while (start < read)
            {
                char const* const newline = static_cast<char const*>(std::memchr(buffer.data() + start, '\n',
                    read - start));
                std::size_t const stop = newline ? std::size_t(newline - buffer.data()) : read;
                if (!oversized && line.size() + (stop - start) <= MAX_RECOVERED_LINE)
                    line.append(buffer.data() + start, stop - start);
                else
                    oversized = true;
                if (!newline)
                    break;

                scan.validLength = offset + stop + 1;
                ++scan.lines;
                std::optional<JsonFields> const fields = oversized ? std::nullopt : ParseFields(line);
                if (fields)
                    counter.Add(*fields, scan);
                else
                    scan.endsWithEnd = false;
                line.clear();
                oversized = false;
                start = stop + 1;
            }
            offset += read;
        }
        bool const failed = std::ferror(file) != 0;
        std::fclose(file);
        if (failed)
            return std::nullopt;
        return scan;
    }
}

struct SpoolManager::Core
{
    struct Channel
    {
        Channel(std::string uidValue, std::string fileNameValue, uint32 capacityValue)
            : uid(std::move(uidValue)), fileName(std::move(fileNameValue)), capacity(std::max<uint32>(capacityValue, 1))
        {
            pending.reserve(std::min<std::size_t>(capacity, INITIAL_QUEUE_RESERVE));
        }

        std::string const uid;
        std::string const fileName;
        std::size_t const capacity;

        // Shared with the map thread that owns the sink, under lock.
        std::mutex lock;
        std::vector<CombatLogEvent> pending;
        bool closed = false;
        bool broken = false;
        bool finished = false;
        EndReason reason = EndReason::Destroy;
        bool discard = false;
        uint64 dropped = 0;

        // Writer thread only.
        std::vector<CombatLogEvent> spare;
        std::FILE* file = nullptr;
        uint64 written = 0;
        uint64 bytesWritten = 0;
        uint64 lost = 0;
    };

    using ChannelPtr = std::shared_ptr<Channel>;

    explicit Core(SpoolSettings const& settings) : root(settings.directory), active(root / "active"),
        ready(root / "ready"), failed(root / "failed"), bootId(settings.bootId),
        clock(settings.clock ? settings.clock : std::function<int64()>(NowMs)), maxBytes(settings.maxBytes),
        flushIntervalMs(std::max<uint32>(1, settings.flushIntervalMs)),
        minSignificantEvents(settings.minSignificantEvents) { }

    fs::path const root;
    fs::path const active;
    fs::path const ready;
    fs::path const failed;
    std::string const bootId;
    std::function<int64()> const clock;
    std::atomic<uint64> maxBytes;
    std::atomic<bool> quotaCheckRequested{ true };
    std::atomic<uint32> flushIntervalMs;
    std::atomic<uint32> minSignificantEvents;

    std::mutex mutex;
    std::condition_variable wakeup;
    bool wake = false;
    bool stopping = false;
    bool accepting = true;
    std::vector<ChannelPtr> incoming;

    // Serializes promotion to ready/, crash recovery and quota enforcement.
    std::mutex diskLock;
    std::unordered_map<std::string, uint64> openActiveBytes;

    std::vector<ChannelPtr> channels;

    void Wake()
    {
        {
            std::lock_guard guard(mutex);
            wake = true;
        }
        wakeup.notify_one();
    }

    bool EnsureDirectories()
    {
        std::error_code error;
        for (fs::path const* directory : { &active, &ready, &failed })
        {
            fs::create_directories(*directory, error);
            if (error)
            {
                LOG_ERROR("module", "CoaCombatLog: cannot create spool directory {}: {}", directory->string(),
                    error.message());
                return false;
            }
        }
        return true;
    }

    void Run()
    {
        EnsureDirectories();
        for (;;)
        {
            bool stop = false;
            {
                std::unique_lock guard(mutex);
                wakeup.wait_for(guard, std::chrono::milliseconds(flushIntervalMs.load(std::memory_order_relaxed)),
                    [this] { return wake || stopping; });
                wake = false;
                stop = stopping;
                for (ChannelPtr& channel : incoming)
                    channels.push_back(std::move(channel));
                incoming.clear();
            }

            bool checkQuota = quotaCheckRequested.exchange(false);
            for (ChannelPtr const& channel : channels)
                if (Service(*channel, stop))
                    checkQuota = true;
            if (checkQuota)
            {
                std::lock_guard guard(diskLock);
                EnforceQuotaLocked();
            }
            channels.erase(std::remove_if(channels.begin(), channels.end(),
                [](ChannelPtr const& channel) { return channel->finished; }), channels.end());

            if (stop)
            {
                std::lock_guard guard(mutex);
                if (incoming.empty() && channels.empty())
                    return;
            }
        }
    }

    // Writes the queued events of one stream; once the stream is closed (or at shutdown) also finalizes it.
    bool Service(Channel& channel, bool shutdown)
    {
        std::vector<CombatLogEvent> batch = std::move(channel.spare);
        batch.clear();
        bool closing = false;
        {
            std::lock_guard guard(channel.lock);
            std::swap(batch, channel.pending);
            if (shutdown && !channel.closed)
            {
                channel.closed = true;
                channel.reason = EndReason::Shutdown;
                channel.discard = false;
            }
            closing = channel.closed;
            if (closing)
                channel.finished = true;
        }

        bool const hasEvents = !batch.empty();
        if (hasEvents)
            Write(channel, batch);
        batch.clear();
        channel.spare = std::move(batch);

        if (closing)
            Finalize(channel);
        return hasEvents || closing;
    }

    fs::path ActivePath(Channel const& channel) const
    {
        return active / channel.fileName;
    }

    bool Open(Channel& channel)
    {
        if (channel.file)
            return true;
        if (channel.broken)
            return false;
        std::error_code error;
        fs::create_directories(active, error);
        fs::path const path = ActivePath(channel);
        std::error_code sizeError;
        uint64 const existing = fs::file_size(path, sizeError);
        channel.file = std::fopen(path.string().c_str(), "ab");
        if (!channel.file)
        {
            {
                std::lock_guard guard(channel.lock);
                channel.broken = true;
            }
            LOG_ERROR("module", "CoaCombatLog: cannot open {}, the events of this instance are dropped",
                path.string());
            return false;
        }
        channel.bytesWritten = sizeError ? 0 : existing;
        {
            std::lock_guard guard(diskLock);
            openActiveBytes[channel.fileName] = channel.bytesWritten;
        }
        return true;
    }

    void Write(Channel& channel, std::vector<CombatLogEvent> const& batch)
    {
        if (!Open(channel))
        {
            channel.lost += batch.size();
            return;
        }
        for (CombatLogEvent const& ev : batch)
        {
            std::string line = FormatJsonLine(ev);
            line += '\n';
            if (std::fwrite(line.data(), 1, line.size(), channel.file) != line.size())
            {
                Quarantine(channel);
                return;
            }
            ++channel.written;
            channel.bytesWritten += line.size();
        }
        if (std::fflush(channel.file) != 0)
        {
            Quarantine(channel);
            return;
        }
        {
            std::lock_guard guard(diskLock);
            openActiveBytes[channel.fileName] = channel.bytesWritten;
        }
    }

    void Quarantine(Channel& channel)
    {
        {
            std::lock_guard guard(channel.lock);
            channel.broken = true;
            channel.pending.clear();
        }
        std::fclose(channel.file);
        channel.file = nullptr;

        fs::path const path = ActivePath(channel);
        LOG_ERROR("module", "CoaCombatLog: cannot append to {}, moving it to failed/", path.string());
        std::lock_guard guard(diskLock);
        openActiveBytes.erase(channel.fileName);
        MoveToFailed(path);
    }

    void Finalize(Channel& channel)
    {
        if (channel.broken)
            return;
        uint64 dropped = 0;
        bool discard = false;
        EndReason reason = EndReason::Destroy;
        {
            std::lock_guard guard(channel.lock);
            dropped = channel.dropped;
            discard = channel.discard;
            reason = channel.reason;
        }

        fs::path const path = ActivePath(channel);
        if (discard)
        {
            if (channel.file)
                std::fclose(channel.file);
            channel.file = nullptr;
            std::error_code error;
            std::lock_guard guard(diskLock);
            openActiveBytes.erase(channel.fileName);
            fs::remove(path, error);
            return;
        }
        if (!Open(channel))
            return;

        std::string const end = EndLine(clock(), reason, channel.written, dropped + channel.lost);
        bool const ended = std::fwrite(end.data(), 1, end.size(), channel.file) == end.size();
        bool const closed = std::fclose(channel.file) == 0;
        channel.file = nullptr;

        std::lock_guard guard(diskLock);
        openActiveBytes.erase(channel.fileName);
        if (!ended || !closed)
        {
            LOG_ERROR("module", "CoaCombatLog: cannot finish {}, moving it to failed/", path.string());
            MoveToFailed(path);
            return;
        }
        PromoteToReady(path, channel.uid);
    }

    void MoveToFailed(fs::path const& path)
    {
        std::error_code error;
        fs::create_directories(failed, error);
        fs::rename(path, failed / path.filename(), error);
        if (error)
            fs::remove(path, error);
    }

    // active/<file> -> ready/.tmp-<uid>.jsonl.gz (gzip + fsync) -> rename to ready/<uid>.jsonl.gz -> remove active/.
    bool PromoteToReady(fs::path const& path, std::string const& uid)
    {
        std::error_code error;
        fs::create_directories(ready, error);
        fs::path const temporary = ready / (TMP_PREFIX + uid + READY_SUFFIX);
        fs::path const target = ready / (uid + READY_SUFFIX);
        if (!GzipFile(path, temporary))
        {
            LOG_ERROR("module", "CoaCombatLog: cannot compress {}, moving it to failed/", path.string());
            fs::remove(temporary, error);
            MoveToFailed(path);
            return false;
        }
        fs::rename(temporary, target, error);
        if (error)
        {
            LOG_ERROR("module", "CoaCombatLog: cannot publish {}: {}", target.string(), error.message());
            fs::remove(temporary, error);
            MoveToFailed(path);
            return false;
        }
        SyncDirectory(ready);
        fs::remove(path, error);
        return true;
    }

    void EnforceQuotaLocked()
    {
        struct Archive
        {
            fs::path path;
            fs::file_time_type time;
            uint64 size = 0;
        };

        uint64 total = 0;
        std::vector<Archive> archives;
        std::unordered_set<std::string> seenActive;
        std::error_code error;
        // On Windows/NTFS, directory_entry metadata from FindNextFileW caches stale sizes and timestamps for
        // open files even after fflush, so query paths directly and count open active/ streams from bytesWritten.
        for (fs::path const* directory : { &active, &ready, &failed })
        {
            for (fs::directory_iterator itr(*directory, error), end; !error && itr != end; itr.increment(error))
            {
                fs::path const path = itr->path();
                std::string const name = path.filename().string();
                if (StartsWith(name, TMP_PREFIX))
                    continue;
                std::error_code entryError;
                if (!fs::is_regular_file(path, entryError) || entryError)
                    continue;
                uint64 size = 0;
                bool hasTrackedSize = false;
                if (directory == &active)
                {
                    if (auto const open = openActiveBytes.find(name); open != openActiveBytes.end())
                    {
                        seenActive.insert(name);
                        size = open->second;
                        hasTrackedSize = true;
                    }
                }
                uint64 const diskSize = fs::file_size(path, entryError);
                if (!entryError)
                    size = std::max(size, diskSize);
                else if (!hasTrackedSize)
                    continue;
                total += size;
                if (directory == &ready && EndsWith(name, READY_SUFFIX))
                {
                    fs::file_time_type const mtime = fs::last_write_time(path, entryError);
                    if (!entryError)
                        archives.push_back({ path, mtime, size });
                }
            }
            error.clear();
        }
        for (auto const& [name, bytes] : openActiveBytes)
            if (!seenActive.contains(name))
                total += bytes;

        uint64 const limit = maxBytes.load(std::memory_order_relaxed);
        if (total <= limit)
            return;
        std::sort(archives.begin(), archives.end(),
            [](Archive const& left, Archive const& right) { return left.time < right.time; });
        for (Archive const& archive : archives)
        {
            if (total <= limit)
                break;
            if (!fs::remove(archive.path, error) || error)
                continue;
            total -= std::min(total, archive.size);
            LOG_WARN("module", "CoaCombatLog: spool above {} bytes, evicted {}", limit, archive.path.string());
        }
    }

    bool RecoverFile(fs::path const& path, std::string_view fileUid)
    {
        std::optional<ActiveFileScan> const scan = ScanActiveFile(path);
        std::error_code error;
        if (!scan)
        {
            LOG_ERROR("module", "CoaCombatLog: cannot read {}, moving it to failed/", path.string());
            MoveToFailed(path);
            return false;
        }
        if (!scan->validLength)
        {
            fs::remove(path, error);
            return false;
        }
        uint64 const size = fs::file_size(path, error);
        if (!error && size > scan->validLength)
            fs::resize_file(path, scan->validLength, error);
        if (error)
        {
            LOG_ERROR("module", "CoaCombatLog: cannot truncate {}: {}", path.string(), error.message());
            MoveToFailed(path);
            return false;
        }
        if (scan->significantEvents < minSignificantEvents.load(std::memory_order_relaxed))
        {
            fs::remove(path, error);
            return false;
        }

        std::string uid(fileUid);
        if (!IsValidInstanceUid(uid))
            uid = scan->metaUid;
        if (!IsValidInstanceUid(uid))
        {
            LOG_ERROR("module", "CoaCombatLog: no valid instance uid for {}, moving it to failed/", path.string());
            MoveToFailed(path);
            return false;
        }

        // A stream that already holds its end line crashed during promotion: keep that line as it is.
        if (!scan->endsWithEnd)
        {
            std::FILE* file = std::fopen(path.string().c_str(), "ab");
            std::string const end = EndLine(clock(), EndReason::CrashRecovery, scan->lines, 0);
            bool ok = file && std::fwrite(end.data(), 1, end.size(), file) == end.size();
            ok = file && SyncFile(file) && ok;
            ok = file && std::fclose(file) == 0 && ok;
            if (!ok)
            {
                LOG_ERROR("module", "CoaCombatLog: cannot complete {}, moving it to failed/", path.string());
                MoveToFailed(path);
                return false;
            }
        }
        return PromoteToReady(path, uid);
    }
};

namespace
{
    class InstanceSink final : public ICombatLogSink
    {
    public:
        InstanceSink(std::shared_ptr<SpoolManager::Core> core, std::shared_ptr<SpoolManager::Core::Channel> channel)
            : _core(std::move(core)), _channel(std::move(channel)) { }

        // A sink destroyed without Close keeps its events: the stream is finished as a normal destroy.
        ~InstanceSink() override
        {
            Close(EndReason::Destroy, false);
        }

        bool Push(CombatLogEvent&& ev) override
        {
            bool wake = false;
            {
                std::lock_guard guard(_channel->lock);
                if (_channel->closed || _channel->finished || _channel->broken)
                    return false;
                if (_channel->pending.size() >= _channel->capacity)
                {
                    ++_channel->dropped;
                    return false;
                }
                _channel->pending.push_back(std::move(ev));
                wake = _channel->pending.size() == WAKE_PENDING_EVENTS;
            }
            if (wake)
                _core->Wake();
            return true;
        }

        void Close(EndReason reason, bool discard) override
        {
            {
                std::lock_guard guard(_channel->lock);
                if (_channel->closed || _channel->finished)
                    return;
                _channel->closed = true;
                _channel->reason = reason;
                _channel->discard = discard;
            }
            _core->Wake();
        }

    private:
        std::shared_ptr<SpoolManager::Core> _core;
        std::shared_ptr<SpoolManager::Core::Channel> _channel;
    };
}

SpoolSettings SpoolSettings::FromConfig(Config const& cfg, std::string bootId)
{
    SpoolSettings settings;
    settings.directory = cfg.spoolDir;
    settings.bootId = std::move(bootId);
    settings.maxBytes = cfg.spoolMaxBytes;
    settings.flushIntervalMs = cfg.flushIntervalMs;
    settings.minSignificantEvents = cfg.minSignificantEvents;
    return settings;
}

SpoolManager::SpoolManager(SpoolSettings settings) : _core(std::make_shared<Core>(settings)) { }

SpoolManager::~SpoolManager()
{
    FlushAndShutdown();
}

void SpoolManager::Start()
{
    std::lock_guard guard(_lifecycleLock);
    if (_writer.joinable())
        return;
    {
        std::lock_guard coreGuard(_core->mutex);
        if (_core->stopping)
            return;
    }
    std::shared_ptr<Core> core = _core;
    _writer = std::thread([core] { core->Run(); });
}

bool SpoolManager::IsRunning() const
{
    std::lock_guard guard(_lifecycleLock);
    return _writer.joinable();
}

void SpoolManager::UpdateLimits(Config const& cfg)
{
    _core->maxBytes.store(cfg.spoolMaxBytes, std::memory_order_relaxed);
    _core->flushIntervalMs.store(std::max<uint32>(1, cfg.flushIntervalMs), std::memory_order_relaxed);
    _core->minSignificantEvents.store(cfg.minSignificantEvents, std::memory_order_relaxed);
    _core->quotaCheckRequested.store(true);
    _core->Wake();
}

std::unique_ptr<ICombatLogSink> SpoolManager::OpenInstance(MetaEvent const& meta, Config const& cfg)
{
    if (!IsValidInstanceUid(meta.uid))
    {
        LOG_ERROR("module", "CoaCombatLog: invalid instance uid \"{}\", instance not logged", meta.uid);
        return nullptr;
    }
    auto channel = std::make_shared<Core::Channel>(meta.uid, _core->bootId + "_" + meta.uid + ACTIVE_SUFFIX,
        cfg.queueCapacity);
    {
        std::lock_guard guard(_core->mutex);
        if (!_core->accepting)
            return nullptr;
        _core->incoming.push_back(channel);
    }
    return std::make_unique<InstanceSink>(_core, std::move(channel));
}

void SpoolManager::FlushAndShutdown()
{
    std::lock_guard guard(_lifecycleLock);
    bool pending = false;
    {
        std::lock_guard coreGuard(_core->mutex);
        _core->accepting = false;
        pending = !_core->incoming.empty();
    }
    // Streams opened before Start still deserve their files.
    if (!_writer.joinable() && pending)
    {
        std::shared_ptr<Core> core = _core;
        _writer = std::thread([core] { core->Run(); });
    }
    if (!_writer.joinable())
        return;
    {
        std::lock_guard coreGuard(_core->mutex);
        _core->stopping = true;
    }
    _core->wakeup.notify_one();
    _writer.join();
}

std::size_t SpoolManager::RecoverCrashedActiveFiles(std::string_view currentBootId)
{
    std::lock_guard guard(_core->diskLock);
    std::string const currentPrefix = std::string(currentBootId) + "_";
    std::vector<fs::path> files;
    std::error_code error;
    for (fs::directory_iterator itr(_core->active, error), end; !error && itr != end; itr.increment(error))
    {
        std::string const name = itr->path().filename().string();
        std::error_code entryError;
        if (!itr->is_regular_file(entryError) || !EndsWith(name, ACTIVE_SUFFIX) || StartsWith(name, TMP_PREFIX) ||
            StartsWith(name, currentPrefix))
            continue;
        files.push_back(itr->path());
    }
    std::sort(files.begin(), files.end());

    std::size_t recovered = 0;
    for (fs::path const& path : files)
    {
        // <old_boot>_<uid>.jsonl: the boot id never holds '_', the uid may.
        std::string const name = path.filename().string();
        std::size_t const separator = name.find('_');
        std::string_view uid;
        if (separator != std::string::npos)
            uid = std::string_view(name).substr(separator + 1, name.size() - separator - 1 -
                std::char_traits<char>::length(ACTIVE_SUFFIX));
        if (_core->RecoverFile(path, uid))
        {
            ++recovered;
            LOG_INFO("module", "CoaCombatLog: recovered {} from a previous boot", name);
        }
    }
    if (recovered)
        _core->EnforceQuotaLocked();
    return recovered;
}

void SpoolManager::EnforceQuota()
{
    std::lock_guard guard(_core->diskLock);
    _core->EnforceQuotaLocked();
}

fs::path SpoolManager::ActiveDir() const
{
    return _core->active;
}

fs::path SpoolManager::ReadyDir() const
{
    return _core->ready;
}

fs::path SpoolManager::FailedDir() const
{
    return _core->failed;
}
}
