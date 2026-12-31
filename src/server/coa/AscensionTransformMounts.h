/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#ifndef ASCENSION_TRANSFORM_MOUNTS_H
#define ASCENSION_TRANSFORM_MOUNTS_H

class Player;

namespace AscensionTransformMounts
{
bool IsWorn(Player const* player);
void UpdateRider(Player* player);
}

#endif
