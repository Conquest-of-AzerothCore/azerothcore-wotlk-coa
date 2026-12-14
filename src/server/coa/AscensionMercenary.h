/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#ifndef ASCENSION_MERCENARY_H
#define ASCENSION_MERCENARY_H

class Player;

namespace AscensionMercenary
{
bool Active(Player const* player);
bool StruckFirst(Player const* attacker, Player const* mercenary);
void RefreshFreeForAll(Player* player);
}

#endif
