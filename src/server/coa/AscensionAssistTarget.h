/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#ifndef ASCENSION_ASSIST_TARGET_H
#define ASCENSION_ASSIST_TARGET_H

#include "SharedDefines.h"

class Spell;
class Unit;

namespace AscensionAssistTarget
{
Unit* Of(Spell const* spell);
void Refuse(Spell const* spell, SpellCastResult& result, char const* message);
}

#endif
