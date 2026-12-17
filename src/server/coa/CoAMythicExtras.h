/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license: https://github.com/azerothcore/azerothcore-wotlk/blob/master/LICENSE-AGPL3
 */

#ifndef COA_MYTHIC_EXTRAS_H
#define COA_MYTHIC_EXTRAS_H

#include <mutex>

class Map;

bool CoAMythicExtrasEnabled();
std::recursive_mutex& CoAMythicExtrasLock();
void CoAMythicExtrasSetHealthFactorSource(float (*source)(Map*));

#endif
