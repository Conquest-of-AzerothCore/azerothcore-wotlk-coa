/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionDreamwayExit.h"
#include "DBCStores.h"
#include "ScriptMgr.h"
#include "SpellInfo.h"

namespace
{
constexpr int32 MonsterFactionTemplate = 14;
constexpr uint32 TwentySecondsDuration = 18;
constexpr uint32 PrimalistSpellFamily = 37;

class primalist_dreamway_exit_metadata : public GlobalScript
{
public:
    primalist_dreamway_exit_metadata() : GlobalScript("primalist_dreamway_exit_metadata",
        {GLOBALHOOK_ON_LOAD_SPELL_CUSTOM_ATTR}) { }

    void OnLoadSpellCustomAttr(SpellInfo* info) override
    {
        if (!AscensionDreamwayExit::IsTeleport(info->Id) || info->SpellFamilyName != PrimalistSpellFamily ||
            !info->Effects[EFFECT_2].IsAura(SPELL_AURA_MOD_FACTION) ||
            info->Effects[EFFECT_2].MiscValue != MonsterFactionTemplate)
            return;
        info->Effects[EFFECT_2].ApplyAuraName = SPELL_AURA_DUMMY;
        info->DurationEntry = sSpellDurationStore.LookupEntry(TwentySecondsDuration);
        info->AuraInterruptFlags &= ~AURA_INTERRUPT_FLAG_CHANGE_MAP;
        info->AttributesCu |= SPELL_ATTR0_CU_AURA_CANNOT_BE_SAVED;
    }
};
}

void AddSC_AscensionPrimalistDreamway()
{
    new primalist_dreamway_exit_metadata();
}
