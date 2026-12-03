#ifndef MOD_COA_CHALLENGES_FAST_FLAGS_H
#define MOD_COA_CHALLENGES_FAST_FLAGS_H

#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <mutex>

namespace CoAFastFlags
{
    inline constexpr uint8_t FLAG_CHAR_MASK = 0x03u;
    inline constexpr uint8_t FLAG_CHAR_UNKNOWN = 0x00u;
    inline constexpr uint8_t FLAG_CHAR_NONE = 0x01u;
    inline constexpr uint8_t FLAG_CHAR_ACTIVE = 0x02u;

    inline constexpr uint8_t FLAG_MODE_MASK = 0x0Cu;
    inline constexpr uint8_t FLAG_MODE_UNKNOWN = 0x00u;
    inline constexpr uint8_t FLAG_MODE_ZERO = 0x04u;
    inline constexpr uint8_t FLAG_MODE_NO_RULES = 0x08u;
    inline constexpr uint8_t FLAG_MODE_WITH_RULES = 0x0Cu;

    inline constexpr uint8_t FLAG_PERMA_MASK = 0x30u;
    inline constexpr uint8_t FLAG_PERMA_UNKNOWN = 0x00u;
    inline constexpr uint8_t FLAG_PERMA_NONE = 0x10u;
    inline constexpr uint8_t FLAG_PERMA_FAILED = 0x20u;

    inline constexpr uint8_t FLAG_CHAR_ADVENTURE = 0x40u;
    inline constexpr uint8_t FLAG_CURSES_TRACKED = 0x80u;

    // Wait-free 2-level page table mapping character GUIDs to disjoint per-domain flag bits.
    class GuidFlagTable
    {
    public:
        static constexpr std::size_t PAGE_SHIFT = 12;
        static constexpr std::size_t PAGE_SIZE = std::size_t{1} << PAGE_SHIFT;
        static constexpr std::size_t PAGE_MASK = PAGE_SIZE - 1;
        static constexpr std::size_t DIR_SIZE = 4096;
        static constexpr uint32_t MAX_GUID = uint32_t(DIR_SIZE * PAGE_SIZE);

        GuidFlagTable() = default;
        GuidFlagTable(GuidFlagTable const&) = delete;
        GuidFlagTable& operator=(GuidFlagTable const&) = delete;

        ~GuidFlagTable()
        {
            for (std::atomic<Page*>& entry : _pages)
                delete entry.load(std::memory_order_relaxed);
        }

        uint8_t Load(uint32_t guid) const noexcept
        {
            if (guid >= MAX_GUID)
                return 0;
            Page const* page = _pages[guid >> PAGE_SHIFT].load(std::memory_order_acquire);
            if (!page)
                return 0;
            return page->slots[guid & PAGE_MASK].load(std::memory_order_acquire);
        }

        // Callers must hold the mutex owning every bit set in `mask`.
        void UpdateBits(uint32_t guid, uint8_t mask, uint8_t value) noexcept
        {
            if (guid >= MAX_GUID)
                return;
            uint8_t const maskedVal = uint8_t(value & mask);
            std::size_t const dir = guid >> PAGE_SHIFT;
            Page* page = _pages[dir].load(std::memory_order_acquire);
            if (!page)
            {
                if (maskedVal == 0)
                    return;
                std::lock_guard<std::mutex> lock(_allocMutex);
                page = _pages[dir].load(std::memory_order_relaxed);
                if (!page)
                {
                    Page* fresh = new Page();
                    for (std::atomic<uint8_t>& slot : fresh->slots)
                        slot.store(0, std::memory_order_relaxed);
                    _pages[dir].store(fresh, std::memory_order_release);
                    page = fresh;
                }
            }
            std::atomic<uint8_t>& slot = page->slots[guid & PAGE_MASK];
            uint8_t cur = slot.load(std::memory_order_relaxed);
            for (;;)
            {
                uint8_t const next = uint8_t((cur & ~mask) | maskedVal);
                if (next == cur)
                    return;
                if (slot.compare_exchange_weak(cur, next, std::memory_order_release,
                        std::memory_order_relaxed))
                    return;
            }
        }

        void ResetGuid(uint32_t guid) noexcept
        {
            UpdateBits(guid, 0xFFu, 0u);
        }

    private:
        struct alignas(64) Page
        {
            std::array<std::atomic<uint8_t>, PAGE_SIZE> slots{};
        };

        std::array<std::atomic<Page*>, DIR_SIZE> _pages{};
        std::mutex _allocMutex;
    };

    inline bool HasNoChallenge(uint8_t bits) noexcept
    {
        return (bits & FLAG_CHAR_MASK) == FLAG_CHAR_NONE;
    }

    inline bool HasActiveChallengeKnown(uint8_t bits) noexcept
    {
        return (bits & FLAG_CHAR_MASK) == FLAG_CHAR_ACTIVE;
    }

    inline bool HasZeroGameMode(uint8_t bits) noexcept
    {
        return (bits & FLAG_MODE_MASK) == FLAG_MODE_ZERO;
    }

    inline bool HasNoRuleGameMode(uint8_t bits) noexcept
    {
        uint8_t const m = uint8_t(bits & FLAG_MODE_MASK);
        return m == FLAG_MODE_ZERO || m == FLAG_MODE_NO_RULES;
    }

    inline bool HasRuleGameModeKnown(uint8_t bits) noexcept
    {
        return (bits & FLAG_MODE_MASK) == FLAG_MODE_WITH_RULES;
    }

    inline bool HasNoChallengeOrMode(uint8_t bits) noexcept
    {
        return HasNoChallenge(bits) && HasZeroGameMode(bits);
    }

    inline bool HasNoChallengeOrRuleMode(uint8_t bits) noexcept
    {
        return HasNoChallenge(bits) && HasNoRuleGameMode(bits);
    }

    inline bool HasNoAdventureMode(uint8_t bits) noexcept
    {
        return (bits & FLAG_CHAR_MASK) != FLAG_CHAR_UNKNOWN && (bits & FLAG_CHAR_ADVENTURE) == 0;
    }

    inline bool HasNoPermaDeath(uint8_t bits) noexcept
    {
        return (bits & FLAG_PERMA_MASK) == FLAG_PERMA_NONE;
    }

    inline bool HasPermaDeath(uint8_t bits) noexcept
    {
        return (bits & FLAG_PERMA_MASK) == FLAG_PERMA_FAILED;
    }

    inline bool HasCursesTracked(uint8_t bits) noexcept
    {
        return (bits & FLAG_CURSES_TRACKED) != 0;
    }
}

#endif
