#ifndef MOD_COA_RAID_DIFFICULTY_ZUL_GURUB_FLEX_LOOT_H
#define MOD_COA_RAID_DIFFICULTY_ZUL_GURUB_FLEX_LOOT_H

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <map>
#include <vector>

namespace coa_zg_flex
{
    // The extra pieces of the highest band whose MinPlayers the raid reaches.
    inline std::uint32_t ExtraDraws(std::map<std::uint32_t, std::uint32_t> const& extraByMinPlayers,
        std::uint32_t players)
    {
        auto it = extraByMinPlayers.upper_bound(players);
        if (it == extraByMinPlayers.begin())
            return 0;
        return std::prev(it)->second;
    }

    // Draws up to `draws` distinct pieces from `pool`, skipping those already in the loot and stopping when the
    // loot has no free slot left. `pick(size)` returns an index below size.
    template <typename PickIndex>
    std::vector<std::uint32_t> DrawPieces(std::vector<std::uint32_t> const& pool,
        std::vector<std::uint32_t> const& alreadyInLoot, std::uint32_t draws, std::size_t freeSlots,
        PickIndex pick)
    {
        std::vector<std::uint32_t> candidates;
        for (std::uint32_t itemId : pool)
            if (std::find(alreadyInLoot.begin(), alreadyInLoot.end(), itemId) == alreadyInLoot.end())
                candidates.push_back(itemId);

        std::vector<std::uint32_t> drawn;
        while (drawn.size() < draws && drawn.size() < freeSlots && !candidates.empty())
        {
            std::uint32_t const index = pick(std::uint32_t(candidates.size()));
            drawn.push_back(candidates[index]);
            candidates[index] = candidates.back();
            candidates.pop_back();
        }
        return drawn;
    }
}

#endif
