/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#ifndef ASCENSION_VENOMANCER_VENOM_PAYLOADS_H
#define ASCENSION_VENOMANCER_VENOM_PAYLOADS_H

class SpellInfo;
class Unit;

namespace AscensionVenomancer
{
void ScaleRejuvenatingVenomBaseValue(Unit const* caster, SpellInfo const* info, float& value);
}

void AddAscensionVenomancerVenomPayloadScripts();

#endif
