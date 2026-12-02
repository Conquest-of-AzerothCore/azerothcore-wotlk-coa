/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#ifndef ASCENSION_TERRITORY_H
#define ASCENSION_TERRITORY_H

class Player;

namespace AscensionTerritory
{
bool InEnemyTerritory(Player const* player);
bool InOwnTerritory(Player const* player);
}

#endif
