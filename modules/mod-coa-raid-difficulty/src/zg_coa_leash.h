#ifndef COA_ZG_LEASH_H
#define COA_ZG_LEASH_H

#include "AreaBoundary.h"
#include "CreatureAI.h"
#include "../../../src/server/scripts/EasternKingdoms/ZulGurub/zulgurub.h"

#include <array>
#include <utility>
#include <vector>

namespace coa_zg
{
    struct LeashLine
    {
        float anchorX;
        float anchorY;
        float markX;
        float markY;
    };

    constexpr bool InsideLeash(LeashLine const& line, float x, float y)
    {
        return (x - line.markX) * (line.markX - line.anchorX) + (y - line.markY) * (line.markY - line.anchorY) <= 0.0f;
    }

    class LeashLineBoundary : public AreaBoundary
    {
    public:
        explicit LeashLineBoundary(LeashLine const& line) : AreaBoundary(false), _line(line) { }

    protected:
        bool IsWithinBoundaryArea(Position const* pos) const override
        {
            return InsideLeash(_line, pos->GetPositionX(), pos->GetPositionY());
        }

    private:
        LeashLine const _line;
    };

    struct LeashCircle
    {
        float centerX;
        float centerY;
        float radius;
    };

    constexpr bool InsideCircle(LeashCircle const& circle, float x, float y)
    {
        return (x - circle.centerX) * (x - circle.centerX) + (y - circle.centerY) * (y - circle.centerY)
            <= circle.radius * circle.radius;
    }

    struct BossLeash
    {
        uint32 bossId;
        LeashLine line;
        LeashCircle circle = { 0.0f, 0.0f, 0.0f };
    };

    constexpr LeashLine LEASH_JEKLIK = { -12291.9f, -1380.08f, -12239.658f, -1680.64f };
    constexpr LeashCircle ARENA_MANDOKIR = { -12219.7f, -1945.0f, 85.0f };

    constexpr std::array<BossLeash, 8> BOSS_LEASHES = { {
        { DATA_JEKLIK, LEASH_JEKLIK },
        { DATA_VENOXIS, { -12029.8f, -1707.9f, -11992.385f, -1657.1074f } },
        { DATA_MARLI, { -12326.5f, -1577.1f, -12314.134f, -1649.9927f } },
        { DATA_THEKAL, { -11700.8f, -1998.9f, -11716.116f, -1903.292f } },
        { DATA_ARLOKK, { -11561.9f, -1627.868f, -11535.33f, -1622.0432f } },
        { DATA_MANDOKIR, { -12167.8f, -1927.2f, -12291.713f, -1898.7659f }, ARENA_MANDOKIR },
        { DATA_JINDO, { -11515.8f, -1275.5f, -11603.544f, -1324.3032f } },
        { DATA_EDGE_OF_MADNESS, { -11901.229f, -1906.366f, -11938.061f, -1841.0674f } },
    } };

    static_assert(InsideLeash(LEASH_JEKLIK, -12273.9f, -1407.8f));
    static_assert(InsideCircle(ARENA_MANDOKIR, -12167.8f, -1927.2f));
    static_assert(InsideCircle(ARENA_MANDOKIR, -12274.7f, -1913.96f));
    static_assert(!InsideCircle(ARENA_MANDOKIR, -12187.2f, -1819.7f));

    inline CreatureBoundary const* LeashFor(uint32 bossId)
    {
        static std::vector<std::pair<uint32, CreatureBoundary>> const boundaries = []
        {
            std::vector<std::pair<uint32, CreatureBoundary>> result;
            for (BossLeash const& leash : BOSS_LEASHES)
            {
                CreatureBoundary boundary{ new LeashLineBoundary(leash.line) };
                if (leash.circle.radius > 0.0f)
                    boundary.push_back(new CircleBoundary(Position(leash.circle.centerX, leash.circle.centerY),
                        leash.circle.radius));
                result.emplace_back(leash.bossId, std::move(boundary));
            }
            return result;
        }();

        for (auto const& [id, boundary] : boundaries)
            if (id == bossId)
                return &boundary;

        return nullptr;
    }
}

#endif
