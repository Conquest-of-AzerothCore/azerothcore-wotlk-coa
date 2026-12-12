/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionAsyncCharacterSave.h"
#include "AscensionAsyncSaveBridge.h"
#include "DatabaseEnv.h"
#include "Log.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "Transaction.h"

#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <deque>
#include <exception>
#include <mutex>
#include <optional>
#include <thread>
#include <unordered_map>
#include <utility>
#include <vector>

namespace CoAAsyncSave
{
namespace
{
struct PendingEntry
{
    ObjectGuid guid;
    Tag tag = Tag::AetherialReliquary;
    CharacterDatabaseTransaction trans;
    std::function<void(bool)> onComplete;
};

struct GuidQueue
{
    uint8 reservedMask = 0;
    bool active = false;
    bool dispatching = false;
    Tag activeTag = Tag::AetherialReliquary;
    std::thread::id dispatchingThread;
    uint32 completingCount = 0;
    std::thread::id completingThread;
    std::deque<PendingEntry> pending;
};

struct ActiveCallback
{
    ObjectGuid guid;
    TransactionCallback callback;
    std::shared_ptr<std::function<void(bool)>> onComplete;
    std::shared_ptr<bool> completed;
};

std::mutex g_mutex;
std::condition_variable g_drainCv;
std::atomic<uint32> g_activeQueueCount{ 0 };
std::unordered_map<ObjectGuid::LowType, GuidQueue> g_queues;
std::unordered_map<ObjectGuid::LowType, ActiveCallback> g_activeCallbacks;

constexpr uint8 TagBit(Tag tag)
{
    return uint8(1u << uint8(tag));
}

void UpdateActiveCountUnlocked()
{
    g_activeQueueCount.store(uint32(g_queues.size()), std::memory_order_release);
}

bool HasAnyUnlocked(GuidQueue const& queue)
{
    return queue.reservedMask != 0 || queue.active || !queue.pending.empty();
}

bool HasPendingUnlocked(GuidQueue const& queue, Tag tag)
{
    if (queue.reservedMask & TagBit(tag))
        return true;
    if (queue.active && queue.activeTag == tag)
        return true;
    return std::any_of(queue.pending.begin(), queue.pending.end(),
        [tag](PendingEntry const& entry)
        {
            return entry.tag == tag;
        });
}

void PruneIfIdleUnlocked(ObjectGuid::LowType guid, GuidQueue const& queue)
{
    if (!HasAnyUnlocked(queue) && !queue.dispatching && queue.completingCount == 0 &&
        g_activeCallbacks.find(guid) == g_activeCallbacks.end())
    {
        g_queues.erase(guid);
        UpdateActiveCountUnlocked();
    }
}

void InvokeComplete(ObjectGuid guid, std::function<void(bool)>& onComplete, bool saved)
{
    if (!onComplete)
        return;

    try
    {
        onComplete(saved);
    }
    catch (std::exception const& ex)
    {
        LOG_ERROR("coa", "Async character save callback for {} threw an exception: {}.", guid.ToString(), ex.what());
    }
    catch (...)
    {
        LOG_ERROR("coa", "Async character save callback for {} threw an unknown exception.", guid.ToString());
    }
}

struct CompletingGuard
{
    explicit CompletingGuard(ObjectGuid::LowType lowGuid) : _lowGuid(lowGuid) { }

    ~CompletingGuard()
    {
        {
            std::lock_guard<std::mutex> guard(g_mutex);
            auto const itr = g_queues.find(_lowGuid);
            if (itr != g_queues.end())
            {
                if (itr->second.completingCount > 0)
                    --itr->second.completingCount;
                if (itr->second.completingCount == 0)
                    itr->second.completingThread = std::thread::id{};
                PruneIfIdleUnlocked(itr->first, itr->second);
            }
        }
        g_drainCv.notify_all();
    }

    CompletingGuard(CompletingGuard const&) = delete;
    CompletingGuard& operator=(CompletingGuard const&) = delete;

private:
    ObjectGuid::LowType _lowGuid;
};

void Dispatch(PendingEntry entry);

void PumpNextPending(ObjectGuid::LowType lowGuid)
{
    std::optional<PendingEntry> next;
    {
        std::lock_guard<std::mutex> guard(g_mutex);
        auto const itr = g_queues.find(lowGuid);
        if (itr != g_queues.end())
        {
            if (!itr->second.active && !itr->second.dispatching &&
                itr->second.completingCount == 0 && !itr->second.pending.empty())
            {
                next.emplace(std::move(itr->second.pending.front()));
                itr->second.pending.pop_front();
                itr->second.active = true;
                itr->second.activeTag = next->tag;
                itr->second.dispatching = true;
                itr->second.dispatchingThread = std::this_thread::get_id();
            }
            else
                PruneIfIdleUnlocked(itr->first, itr->second);
        }
    }
    g_drainCv.notify_all();
    if (next)
        Dispatch(std::move(*next));
}

void Dispatch(PendingEntry entry)
{
    while (true)
    {
        ObjectGuid const guid = entry.guid;
        ObjectGuid::LowType const lowGuid = guid.GetCounter();
        std::function<void(bool)> fallback = std::move(entry.onComplete);
        std::shared_ptr<std::function<void(bool)>> callback;
        try
        {
            callback = std::make_shared<std::function<void(bool)>>();
            auto completed = std::make_shared<bool>(false);
            TransactionCallback cb = CharacterDatabase.AsyncCommitTransaction(entry.trans);
            *callback = std::move(fallback);
            cb.AfterComplete([guid, callback, completed](bool saved)
            {
                *completed = true;
                {
                    std::lock_guard<std::mutex> guard(g_mutex);
                    auto const itr = g_queues.find(guid.GetCounter());
                    if (itr != g_queues.end())
                        itr->second.active = false;
                }
                g_drainCv.notify_all();
                InvokeComplete(guid, *callback, saved);
            });

            {
                std::lock_guard<std::mutex> guard(g_mutex);
                g_activeCallbacks.insert_or_assign(lowGuid,
                    ActiveCallback{ guid, std::move(cb), std::move(callback), std::move(completed) });
                auto const itr = g_queues.find(lowGuid);
                if (itr != g_queues.end())
                {
                    itr->second.dispatching = false;
                    itr->second.dispatchingThread = std::thread::id{};
                }
            }
            g_drainCv.notify_all();
            return;
        }
        catch (std::exception const& ex)
        {
            LOG_ERROR("coa", "Failed to dispatch async character save for {}: {}.", guid.ToString(), ex.what());
        }
        catch (...)
        {
            LOG_ERROR("coa", "Failed to dispatch async character save for {}.", guid.ToString());
        }

        {
            std::lock_guard<std::mutex> guard(g_mutex);
            auto const itr = g_queues.find(lowGuid);
            if (itr != g_queues.end())
            {
                itr->second.active = false;
                itr->second.dispatching = false;
                itr->second.dispatchingThread = std::thread::id{};
                ++itr->second.completingCount;
                itr->second.completingThread = std::this_thread::get_id();
            }
        }
        g_drainCv.notify_all();

        {
            CompletingGuard guard(lowGuid);
            if (callback && *callback)
                InvokeComplete(guid, *callback, false);
            else
                InvokeComplete(guid, fallback, false);
        }

        std::optional<PendingEntry> next;
        {
            std::lock_guard<std::mutex> guard(g_mutex);
            auto const itr = g_queues.find(lowGuid);
            if (itr != g_queues.end())
            {
                if (!itr->second.active && !itr->second.dispatching &&
                    itr->second.completingCount == 0 && !itr->second.pending.empty())
                {
                    next.emplace(std::move(itr->second.pending.front()));
                    itr->second.pending.pop_front();
                    itr->second.active = true;
                    itr->second.activeTag = next->tag;
                    itr->second.dispatching = true;
                    itr->second.dispatchingThread = std::this_thread::get_id();
                }
                else
                    PruneIfIdleUnlocked(itr->first, itr->second);
            }
        }
        g_drainCv.notify_all();
        if (!next)
            return;

        entry = std::move(*next);
    }
}

void RunCallback(ObjectGuid::LowType lowGuid, ActiveCallback activeCb, bool waitFuture)
{
    {
        CompletingGuard guard(lowGuid);
        try
        {
            if (waitFuture && activeCb.callback.m_future.valid())
                activeCb.callback.m_future.wait();
            activeCb.callback.InvokeIfReady();
        }
        catch (std::exception const& ex)
        {
            LOG_ERROR("coa", "Async character save callback wrapper for guid {} threw: {}.", lowGuid, ex.what());
        }
        catch (...)
        {
            LOG_ERROR("coa", "Async character save callback wrapper for guid {} threw an unknown exception.", lowGuid);
        }

        if (!activeCb.completed || !*activeCb.completed)
        {
            {
                std::lock_guard<std::mutex> guardLock(g_mutex);
                auto const itr = g_queues.find(lowGuid);
                if (itr != g_queues.end())
                    itr->second.active = false;
            }
            g_drainCv.notify_all();
            if (activeCb.onComplete)
                InvokeComplete(activeCb.guid, *activeCb.onComplete, false);
        }
    }

    PumpNextPending(lowGuid);
}

void DrainExternalSave(Player* player)
{
    if (!player || g_activeQueueCount.load(std::memory_order_acquire) == 0)
        return;

    ObjectGuid::LowType const lowGuid = player->GetGUID().GetCounter();
    {
        std::lock_guard<std::mutex> guard(g_mutex);
        auto const itr = g_queues.find(lowGuid);
        if (itr == g_queues.end() || itr->second.reservedMask != 0)
            return;
        if (!itr->second.active && !itr->second.dispatching && itr->second.pending.empty() &&
            itr->second.completingCount == 0)
            return;
    }

    Drain(player->GetGUID());
}

class AscensionAsyncCharacterSaveWorld final : public WorldScript
{
public:
    AscensionAsyncCharacterSaveWorld() : WorldScript("AscensionAsyncCharacterSaveWorld",
        { WORLDHOOK_ON_UPDATE, WORLDHOOK_ON_SHUTDOWN }) { }

    void OnUpdate(uint32) override
    {
        if (g_activeQueueCount.load(std::memory_order_acquire) == 0)
            return;

        std::vector<ObjectGuid::LowType> recoverGuids;
        std::vector<ObjectGuid::LowType> readyGuids;
        std::thread::id const thisThread = std::this_thread::get_id();
        {
            std::lock_guard<std::mutex> guard(g_mutex);
            for (auto const& [lowGuid, queue] : g_queues)
            {
                if (!queue.active && !queue.dispatching && queue.completingCount == 0 && !queue.pending.empty())
                    recoverGuids.push_back(lowGuid);
            }

            for (auto const& [lowGuid, activeCb] : g_activeCallbacks)
            {
                auto const qItr = g_queues.find(lowGuid);
                if (qItr != g_queues.end() &&
                    (qItr->second.completingCount > 0 || qItr->second.dispatching))
                    continue;

                if (activeCb.callback.m_future.valid() &&
                    activeCb.callback.m_future.wait_for(std::chrono::seconds(0)) == std::future_status::ready)
                    readyGuids.push_back(lowGuid);
            }
        }

        for (ObjectGuid::LowType const lowGuid : recoverGuids)
            PumpNextPending(lowGuid);

        for (ObjectGuid::LowType const lowGuid : readyGuids)
        {
            std::optional<ActiveCallback> activeCb;
            {
                std::lock_guard<std::mutex> guard(g_mutex);
                auto const cbItr = g_activeCallbacks.find(lowGuid);
                if (cbItr == g_activeCallbacks.end())
                    continue;

                auto const qItr = g_queues.find(lowGuid);
                if (qItr != g_queues.end() &&
                    (qItr->second.completingCount > 0 || qItr->second.dispatching))
                    continue;

                if (!cbItr->second.callback.m_future.valid() ||
                    cbItr->second.callback.m_future.wait_for(std::chrono::seconds(0)) != std::future_status::ready)
                    continue;

                if (qItr != g_queues.end())
                {
                    ++qItr->second.completingCount;
                    qItr->second.completingThread = thisThread;
                }
                activeCb.emplace(std::move(cbItr->second));
                g_activeCallbacks.erase(cbItr);
            }
            if (activeCb)
                RunCallback(lowGuid, std::move(*activeCb), false);
        }
    }

    void OnShutdown() override
    {
        DrainAll();
    }
};

class AscensionAsyncCharacterSavePlayer final : public PlayerScript
{
public:
    AscensionAsyncCharacterSavePlayer() : PlayerScript("AscensionAsyncCharacterSavePlayer",
        {
            PLAYERHOOK_ON_BEFORE_LOGOUT,
            PLAYERHOOK_ON_SAVE,
            PLAYERHOOK_ON_SAVE_INVENTORY,
            PLAYERHOOK_ON_BEFORE_BUY_ITEM_FROM_VENDOR,
            PLAYERHOOK_CAN_INIT_TRADE,
            PLAYERHOOK_CAN_SET_TRADE_ITEM,
            PLAYERHOOK_CAN_SEND_MAIL,
            PLAYERHOOK_CAN_TAKE_MAIL_ITEM,
            PLAYERHOOK_CAN_TAKE_MAIL_MONEY,
            PLAYERHOOK_CAN_SELL_ITEM
        }) { }

    void OnPlayerBeforeLogout(Player* player) override
    {
        if (player)
            Drain(player->GetGUID());
    }

    void OnPlayerSave(Player* player) override
    {
        DrainExternalSave(player);
    }

    void OnPlayerSaveInventory(Player* player, CharacterDatabaseTransaction) override
    {
        DrainExternalSave(player);
    }

    void OnPlayerBeforeBuyItemFromVendor(Player* player, ObjectGuid, uint32, uint32& item, uint8, uint8,
        uint8) override
    {
        if (player && HasAnyPending(player->GetGUID().GetCounter()))
            item = 0;
    }

    bool OnPlayerCanInitTrade(Player* player, Player* target) override
    {
        return (!player || !HasAnyPending(player->GetGUID().GetCounter())) &&
               (!target || !HasAnyPending(target->GetGUID().GetCounter()));
    }

    bool OnPlayerCanSetTradeItem(Player* player, Item*, uint8) override
    {
        return !player || !HasAnyPending(player->GetGUID().GetCounter());
    }

    bool OnPlayerCanSendMail(Player* player, ObjectGuid, ObjectGuid, std::string&, std::string&,
        uint32, uint32, Item*) override
    {
        return !player || !HasAnyPending(player->GetGUID().GetCounter());
    }

    bool OnPlayerCanTakeMailItem(Player* player, Item*) override
    {
        return !player || !HasAnyPending(player->GetGUID().GetCounter());
    }

    bool OnPlayerCanTakeMailMoney(Player* player, uint32) override
    {
        return !player || !HasAnyPending(player->GetGUID().GetCounter());
    }

    bool OnPlayerCanSellItem(Player* player, Item*, Creature*) override
    {
        return !player || !HasAnyPending(player->GetGUID().GetCounter());
    }
};
}

Reservation::Reservation(ObjectGuid guid, Tag tag) : _guid(guid), _tag(tag), _active(true) { }

Reservation::Reservation(Reservation&& other) noexcept
    : _guid(other._guid), _tag(other._tag), _active(other._active)
{
    other._active = false;
}

Reservation& Reservation::operator=(Reservation&& other) noexcept
{
    if (this != &other)
    {
        Release();
        _guid = other._guid;
        _tag = other._tag;
        _active = other._active;
        other._active = false;
    }
    return *this;
}

Reservation::~Reservation()
{
    Release();
}

void Reservation::Release()
{
    if (!_active)
        return;

    _active = false;
    {
        std::lock_guard<std::mutex> guard(g_mutex);
        auto const itr = g_queues.find(_guid.GetCounter());
        if (itr != g_queues.end())
        {
            itr->second.reservedMask &= ~TagBit(_tag);
            PruneIfIdleUnlocked(itr->first, itr->second);
        }
    }
    g_drainCv.notify_all();
}

void Reservation::Commit(CharacterDatabaseTransaction trans, std::function<void(bool)> onComplete)
{
    if (!_active)
    {
        InvokeComplete(_guid, onComplete, false);
        return;
    }

    _active = false;
    ObjectGuid const guid = _guid;
    Tag const tag = _tag;
    if (!trans)
    {
        {
            std::lock_guard<std::mutex> guard(g_mutex);
            auto const itr = g_queues.find(guid.GetCounter());
            if (itr != g_queues.end())
            {
                itr->second.reservedMask &= ~TagBit(tag);
                PruneIfIdleUnlocked(itr->first, itr->second);
            }
        }
        g_drainCv.notify_all();
        InvokeComplete(guid, onComplete, false);
        return;
    }

    PendingEntry entry{ guid, tag, std::move(trans), std::move(onComplete) };
    std::optional<PendingEntry> toDispatch;
    {
        std::lock_guard<std::mutex> guard(g_mutex);
        GuidQueue& queue = g_queues[guid.GetCounter()];
        UpdateActiveCountUnlocked();
        queue.reservedMask &= ~TagBit(tag);
        queue.pending.push_back(std::move(entry));
        if (!queue.active && !queue.dispatching && queue.completingCount == 0)
        {
            toDispatch.emplace(std::move(queue.pending.front()));
            queue.pending.pop_front();
            queue.active = true;
            queue.activeTag = toDispatch->tag;
            queue.dispatching = true;
            queue.dispatchingThread = std::this_thread::get_id();
        }
    }

    if (toDispatch)
        Dispatch(std::move(*toDispatch));
    else
        g_drainCv.notify_all();
}

bool HasPending(ObjectGuid::LowType guid, Tag tag)
{
    if (g_activeQueueCount.load(std::memory_order_acquire) == 0)
        return false;

    std::lock_guard<std::mutex> guard(g_mutex);
    auto const itr = g_queues.find(guid);
    return itr != g_queues.end() && HasPendingUnlocked(itr->second, tag);
}

bool HasAnyPending(ObjectGuid::LowType guid)
{
    if (g_activeQueueCount.load(std::memory_order_acquire) == 0)
        return false;

    std::lock_guard<std::mutex> guard(g_mutex);
    auto const itr = g_queues.find(guid);
    return itr != g_queues.end() && HasAnyUnlocked(itr->second);
}

Reservation TryReserve(ObjectGuid guid, Tag tag, bool allowQueueSameTag)
{
    std::lock_guard<std::mutex> guard(g_mutex);
    ObjectGuid::LowType const lowGuid = guid.GetCounter();
    auto const itr = g_queues.find(lowGuid);
    if (itr != g_queues.end())
    {
        bool const blocked = allowQueueSameTag
            ? (itr->second.reservedMask & TagBit(tag)) != 0
            : HasPendingUnlocked(itr->second, tag);
        if (blocked)
            return {};
    }

    GuidQueue& queue = g_queues[lowGuid];
    UpdateActiveCountUnlocked();
    queue.reservedMask |= TagBit(tag);
    return Reservation(guid, tag);
}

Reservation TryReserveExclusive(ObjectGuid guid, Tag tag)
{
    std::lock_guard<std::mutex> guard(g_mutex);
    ObjectGuid::LowType const lowGuid = guid.GetCounter();
    auto const itr = g_queues.find(lowGuid);
    if (itr != g_queues.end() && HasAnyUnlocked(itr->second))
        return {};

    GuidQueue& queue = g_queues[lowGuid];
    UpdateActiveCountUnlocked();
    queue.reservedMask |= TagBit(tag);
    return Reservation(guid, tag);
}

void Drain(ObjectGuid guid)
{
    if (g_activeQueueCount.load(std::memory_order_acquire) == 0)
        return;

    ObjectGuid::LowType const lowGuid = guid.GetCounter();
    std::thread::id const thisThread = std::this_thread::get_id();
    std::unique_lock<std::mutex> lock(g_mutex);
    while (true)
    {
        auto qItr = g_queues.find(lowGuid);
        if (qItr != g_queues.end() &&
            ((qItr->second.dispatching && qItr->second.dispatchingThread != thisThread) ||
             (qItr->second.completingCount > 0 && qItr->second.completingThread != thisThread)))
        {
            g_drainCv.wait(lock);
            continue;
        }

        auto cbItr = g_activeCallbacks.find(lowGuid);
        if (cbItr != g_activeCallbacks.end())
        {
            ActiveCallback activeCb = std::move(cbItr->second);
            g_activeCallbacks.erase(cbItr);
            if (qItr != g_queues.end())
            {
                ++qItr->second.completingCount;
                qItr->second.completingThread = thisThread;
            }
            lock.unlock();
            RunCallback(lowGuid, std::move(activeCb), true);
            lock.lock();
            continue;
        }

        if (qItr == g_queues.end())
            break;

        if (!qItr->second.active && !qItr->second.dispatching && !qItr->second.pending.empty())
        {
            PendingEntry next = std::move(qItr->second.pending.front());
            qItr->second.pending.pop_front();
            qItr->second.active = true;
            qItr->second.activeTag = next.tag;
            qItr->second.dispatching = true;
            qItr->second.dispatchingThread = thisThread;
            lock.unlock();
            Dispatch(std::move(next));
            lock.lock();
            continue;
        }

        break;
    }
}

void DrainAll()
{
    if (g_activeQueueCount.load(std::memory_order_acquire) == 0)
        return;

    std::thread::id const thisThread = std::this_thread::get_id();
    std::unique_lock<std::mutex> lock(g_mutex);
    while (true)
    {
        std::optional<std::pair<ObjectGuid::LowType, ActiveCallback>> nextCallback;
        for (auto itr = g_activeCallbacks.begin(); itr != g_activeCallbacks.end(); ++itr)
        {
            ObjectGuid::LowType const lowGuid = itr->first;
            auto const qItr = g_queues.find(lowGuid);
            if (qItr != g_queues.end() &&
                (qItr->second.dispatching ||
                 (qItr->second.completingCount > 0 && qItr->second.completingThread != thisThread)))
                continue;

            if (qItr != g_queues.end())
            {
                ++qItr->second.completingCount;
                qItr->second.completingThread = thisThread;
            }
            nextCallback.emplace(lowGuid, std::move(itr->second));
            g_activeCallbacks.erase(itr);
            break;
        }

        if (nextCallback)
        {
            ObjectGuid::LowType const lowGuid = nextCallback->first;
            ActiveCallback activeCb = std::move(nextCallback->second);
            lock.unlock();
            RunCallback(lowGuid, std::move(activeCb), true);
            lock.lock();
            continue;
        }

        std::optional<PendingEntry> nextPending;
        bool hasRemoteWork = false;
        for (auto& [lowGuid, queue] : g_queues)
        {
            if (!queue.active && !queue.dispatching && !queue.pending.empty() &&
                (queue.completingCount == 0 || queue.completingThread == thisThread))
            {
                nextPending.emplace(std::move(queue.pending.front()));
                queue.pending.pop_front();
                queue.active = true;
                queue.activeTag = nextPending->tag;
                queue.dispatching = true;
                queue.dispatchingThread = thisThread;
                break;
            }
            if ((queue.dispatching && queue.dispatchingThread != thisThread) ||
                (queue.completingCount > 0 && queue.completingThread != thisThread))
                hasRemoteWork = true;
        }

        if (nextPending)
        {
            lock.unlock();
            Dispatch(std::move(*nextPending));
            lock.lock();
            continue;
        }

        if (hasRemoteWork)
        {
            g_drainCv.wait(lock);
            continue;
        }

        break;
    }
}
}

void AddSC_AscensionAsyncCharacterSave()
{
    AscensionAsyncSaveBridge::HasAnyPending = &CoAAsyncSave::HasAnyPending;
    new CoAAsyncSave::AscensionAsyncCharacterSaveWorld();
    new CoAAsyncSave::AscensionAsyncCharacterSavePlayer();
}
