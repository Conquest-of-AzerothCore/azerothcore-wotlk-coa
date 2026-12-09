#ifndef MOD_COA_COMBATLOG_SPOOL_H
#define MOD_COA_COMBATLOG_SPOOL_H

#include "CombatLogEligibility.h"
#include "CombatLogEvents.h"

#include <cstddef>
#include <filesystem>
#include <functional>
#include <memory>
#include <mutex>
#include <string>
#include <string_view>
#include <thread>

// Local spool of the server-side combat logs:
//   <SpoolDir>/active/<boot>_<uid>.jsonl   streams being written (append-only NDJSON, flushed by the writer)
//   <SpoolDir>/ready/<uid>.jsonl.gz        finished logs, gzip, promoted by an atomic rename from ready/.tmp-*
//   <SpoolDir>/failed/                     files that could not be compressed or promoted
// Map threads only enqueue events in memory; one writer thread does every disk operation.
namespace CoaCombatLog
{
    struct SpoolSettings
    {
        std::filesystem::path directory = "combatlogs";
        std::string bootId;
        uint64 maxBytes = 5368709120ULL;
        uint32 flushIntervalMs = 2000;
        uint32 minSignificantEvents = 1;
        // Time of the end lines in UTC Unix milliseconds; empty means the system clock (tests pin it).
        std::function<int64()> clock;

        static SpoolSettings FromConfig(Config const& cfg, std::string bootId);
    };

    class SpoolManager
    {
    public:
        explicit SpoolManager(SpoolSettings settings);
        ~SpoolManager();

        SpoolManager(SpoolManager const&) = delete;
        SpoolManager& operator=(SpoolManager const&) = delete;

        // Starts the writer thread, which creates active/, ready/ and failed/.
        void Start();

        bool IsRunning() const;

        // Applies SpoolMaxBytes, FlushIntervalMs and MinSignificantEvents after a configuration reload. The spool
        // directory is fixed for the lifetime of the manager.
        void UpdateLimits(Config const& cfg);

        // Registers a new instance stream and returns its sink. No disk I/O and no blocking: the writer thread opens
        // active/<boot>_<uid>.jsonl on its next pass. Returns nullptr after FlushAndShutdown or for an invalid uid.
        // The queue holds at most cfg.queueCapacity events; meta must be the first event pushed.
        std::unique_ptr<ICombatLogSink> OpenInstance(MetaEvent const& meta, Config const& cfg);

        // Stops accepting instances, lets the writer drain and finalize every stream (a stream that was never closed
        // ends with reason "shutdown") and joins it. Idempotent.
        void FlushAndShutdown();

        // Promotes the active/ files left by a previous boot to ready/ (or deletes them, see the definition) and
        // returns how many reached ready/. Files of currentBootId are left alone.
        std::size_t RecoverCrashedActiveFiles(std::string_view currentBootId);

        // Evicts the oldest ready/ archives while active/ + ready/ + failed/ (".tmp-*" excluded) exceed maxBytes.
        void EnforceQuota();

        std::filesystem::path ActiveDir() const;
        std::filesystem::path ReadyDir() const;
        std::filesystem::path FailedDir() const;

        struct Core;

    private:
        std::shared_ptr<Core> _core;
        std::thread _writer;
        mutable std::mutex _lifecycleLock;
    };
}

#endif
