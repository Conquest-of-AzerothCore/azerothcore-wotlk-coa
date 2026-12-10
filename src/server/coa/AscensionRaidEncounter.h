/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#ifndef ASCENSION_RAID_ENCOUNTER_H
#define ASCENSION_RAID_ENCOUNTER_H

class Map;

bool CoAIsRaidRulesMap(Map const* map);
bool CoARaidEncounterInProgress(Map const* map);

#endif
