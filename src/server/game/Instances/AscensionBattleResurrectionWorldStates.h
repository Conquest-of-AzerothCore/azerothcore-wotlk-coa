/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#ifndef COA_ASCENSION_BATTLE_RESURRECTION_WORLD_STATES_H
#define COA_ASCENSION_BATTLE_RESURRECTION_WORLD_STATES_H

class Player;

namespace WorldPackets::WorldState
{
class InitWorldStates;
}

namespace AscensionBattleResurrectionWorldStates
{
void Fill(Player* player, WorldPackets::WorldState::InitWorldStates& packet);
}

#endif
