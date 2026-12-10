#include "AreaDefines.h"
#include "Position.h"
#include "../../../src/server/scripts/EasternKingdoms/ZulGurub/zulgurub.h"

void CoAAddDungeonReleaseCheckpoint(uint32 mapId, uint32 bossId, Position const& position);

namespace
{
    struct BossCheckpoint
    {
        uint32 bossId;
        Position position;
    };

    BossCheckpoint const BOSS_CHECKPOINTS[] =
    {
        { DATA_MARLI, { -12314.134f, -1649.9927f, 130.26102f, 1.0714598f } },
        { DATA_MANDOKIR, { -12291.713f, -1898.7659f, 130.28117f, 5.3442239f } },
        { DATA_ARLOKK, { -11535.33f, -1622.0432f, 71.32377f, 6.2315106f } },
        { DATA_EDGE_OF_MADNESS, { -11938.061f, -1841.0674f, 56.711193f, 5.9157417f } },
        { DATA_JEKLIK, { -12092.36f, -1477.7301f, 123.008354f, 3.0606945f } },
        { DATA_VENOXIS, { -11989.372f, -1643.4437f, 34.173439f, 4.4133735f } },
        { DATA_JINDO, { -11589.544f, -1324.3002f, 78.167824f, 1.1056631f } },
        { DATA_THEKAL, { -11716.114f, -1903.292f, 54.995417f, 4.3646051f } },
        { DATA_HAKKAR, { -11791.329f, -1555.1622f, 19.605633f, 4.760431f } },
    };
}

void AddCoaZulGurubCheckpoints()
{
    for (BossCheckpoint const& checkpoint : BOSS_CHECKPOINTS)
        CoAAddDungeonReleaseCheckpoint(MAP_ZUL_GURUB, checkpoint.bossId, checkpoint.position);
}
