/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "Creature.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include <algorithm>
#include <array>

namespace
{

constexpr uint32 IMPOSING_PRESENCE_MARK = 823706;
constexpr uint32 CADAVEROUS_FIXATING_PRESENCE = 823725;
constexpr uint32 DEATHBONE_FIXATING_PRESENCE = 823743;
constexpr std::array<uint32, 3> FIXATING_PRESENCE_EFFECTS = {823757, 823758, 823759};
constexpr uint32 NURTURING_TOUCH = 823753;
constexpr uint32 DEVOUT_MYTHICAL_PROTECTOR = 823712;
constexpr uint32 WILDHEART_MYTHICAL_PROTECTOR = 823720;
constexpr uint32 MYTHICAL_PROTECTOR = 823707;
constexpr uint32 DEPLETED_SOUL = 823756;

constexpr std::array<AuraType, 7> CASTING_PREVENTING_AURAS = {SPELL_AURA_MOD_STUN, SPELL_AURA_MOD_FEAR,
    SPELL_AURA_MOD_CONFUSE, SPELL_AURA_MOD_SILENCE, SPELL_AURA_MOD_PACIFY_SILENCE, SPELL_AURA_MOD_CHARM,
    SPELL_AURA_MOD_POSSESS};

bool PreventsCasting(Aura const* aura)
{
    SpellInfo const* spellInfo = aura->GetSpellInfo();
    return std::any_of(CASTING_PREVENTING_AURAS.begin(), CASTING_PREVENTING_AURAS.end(),
        [spellInfo](AuraType type) { return spellInfo->HasAura(type); });
}

class aura_ascension_tier_set_imposing_presence : public AuraScript
{
    PrepareAuraScript(aura_ascension_tier_set_imposing_presence);

    bool IsFirstHitOnTarget(ProcEventInfo& eventInfo)
    {
        Unit* target = eventInfo.GetActionTarget();
        return target && target != GetTarget() && !target->HasAura(IMPOSING_PRESENCE_MARK, GetTarget()->GetGUID());
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_ascension_tier_set_imposing_presence::IsFirstHitOnTarget);
    }
};

class aura_ascension_tier_set_nurturing_touch : public AuraScript
{
    PrepareAuraScript(aura_ascension_tier_set_nurturing_touch);

    bool HealedTargetWasBelowHalfHealth(ProcEventInfo& eventInfo)
    {
        HealInfo* healInfo = eventInfo.GetHealInfo();
        if (!healInfo || !healInfo->GetTarget())
            return false;

        Unit* target = healInfo->GetTarget();
        if (target->IsFullHealth())
            return false;

        uint64 const health = target->GetHealth();
        uint64 const healthBeforeHeal = health - std::min<uint64>(health, healInfo->GetEffectiveHeal());
        return healthBeforeHeal * 2 < target->GetMaxHealth();
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_ascension_tier_set_nurturing_touch::HealedTargetWasBelowHalfHealth);
    }
};

class aura_ascension_tier_set_nurturing_intent : public AuraScript
{
    PrepareAuraScript(aura_ascension_tier_set_nurturing_intent);

    void SkipWhileDepleted(AuraEffect const*)
    {
        if (GetTarget()->HasAura(DEPLETED_SOUL))
            PreventDefaultAction();
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(aura_ascension_tier_set_nurturing_intent::SkipWhileDepleted,
            EFFECT_1, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

class unit_ascension_tier_set_dungeon_bonuses : public UnitScript
{
public:
    unit_ascension_tier_set_dungeon_bonuses() : UnitScript("unit_ascension_tier_set_dungeon_bonuses", true,
        {UNITHOOK_ON_UNIT_ENTER_COMBAT, UNITHOOK_ON_AURA_APPLY, UNITHOOK_MODIFY_HEAL_RECEIVED,
            UNITHOOK_ON_HEALTH_CHANGED}) { }

    void OnUnitEnterCombat(Unit* unit, Unit* victim) override
    {
        Creature* creature = unit->ToCreature();
        Player* player = victim ? victim->ToPlayer() : nullptr;
        if (!creature || !player || creature->IsControlledByPlayer() ||
            !player->HasAnyAuras(CADAVEROUS_FIXATING_PRESENCE, DEATHBONE_FIXATING_PRESENCE))
            return;

        if (player->GetVictim() != creature && player->GetTarget() != creature->GetGUID())
            return;

        for (uint32 spellId : FIXATING_PRESENCE_EFFECTS)
            player->CastSpell(creature, spellId, true);
    }

    void OnAuraApply(Unit* unit, Aura* aura) override
    {
        Player* player = unit->ToPlayer();
        if (!player || aura->GetSpellInfo()->IsPositive() || !PreventsCasting(aura))
            return;

        if (!player->HasAnyAuras(DEVOUT_MYTHICAL_PROTECTOR, WILDHEART_MYTHICAL_PROTECTOR) ||
            player->HasAura(DEPLETED_SOUL))
            return;

        player->CastSpell(player, MYTHICAL_PROTECTOR, true);
        player->CastSpell(player, DEPLETED_SOUL, true);
    }

    void ModifyHealReceivedFor(Unit* recipient, Unit* first, Unit* second, uint32& heal, SpellInfo const*) override
    {
        Unit* healer = recipient == first ? second : first;
        if (!healer || !recipient)
            return;

        if (AuraEffect const* touch = recipient->GetAuraEffect(NURTURING_TOUCH, EFFECT_0, healer->GetGUID()))
            AddPct(heal, touch->GetAmount());
    }

    void OnHealthChanged(Unit* unit) override
    {
        if (unit->IsFullHealth() && unit->HasAura(NURTURING_TOUCH))
            unit->RemoveAurasDueToSpell(NURTURING_TOUCH);
    }
};
}

void AddSC_AscensionTierSetDungeonBonuses()
{
    RegisterSpellScript(aura_ascension_tier_set_imposing_presence);
    RegisterSpellScript(aura_ascension_tier_set_nurturing_touch);
    RegisterSpellScript(aura_ascension_tier_set_nurturing_intent);
    new unit_ascension_tier_set_dungeon_bonuses();
}
