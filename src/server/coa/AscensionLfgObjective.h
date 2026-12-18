/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#ifndef ASCENSION_LFG_OBJECTIVE_H
#define ASCENSION_LFG_OBJECTIVE_H

#include "Define.h"
#include <list>

class Player;
struct DungeonEncounter;
enum EncounterCreditType : uint8;

void SendAscensionLfgObjectiveDungeon(Player* player);
void RefreshAscensionLfgObjectiveDungeon(Player* player);
bool FinishesAscensionLfgDungeon(std::list<DungeonEncounter const*> const* encounters, uint32 queued, uint32 completed,
    EncounterCreditType type, uint32 creditEntry);

#endif
