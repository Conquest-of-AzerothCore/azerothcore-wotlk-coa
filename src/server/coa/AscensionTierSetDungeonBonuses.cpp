/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "Creature.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include <algorithm>
#include <array>

namespace
{

constexpr uint32 IMPOSING_PRESENCE_MARK = 823706;
constexpr std::array<uint32, 5> FIXATING_PRESENCE_BONUSES = {823725, 823735, 823737, 823743, 823779};
constexpr std::array<uint32, 3> FIXATING_PRESENCE_EFFECTS = {823757, 823758, 823759};
constexpr uint32 NURTURING_TOUCH = 823753;
constexpr std::array<uint32, 4> MYTHICAL_PROTECTOR_BONUSES = {823712, 823720, 823728, 823744};
constexpr uint32 MYTHICAL_PROTECTOR = 823707;
constexpr uint32 DEPLETED_SOUL = 823756;
constexpr uint32 MAGICAL_SURGE = 954172;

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
            std::none_of(FIXATING_PRESENCE_BONUSES.begin(), FIXATING_PRESENCE_BONUSES.end(),
                [player](uint32 spellId) { return player->HasAura(spellId); }))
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

        if (std::none_of(MYTHICAL_PROTECTOR_BONUSES.begin(), MYTHICAL_PROTECTOR_BONUSES.end(),
                [player](uint32 spellId) { return player->HasAura(spellId); }) ||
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

bool HasDirectDamageEffect(SpellInfo const* spellInfo)
{
    return spellInfo->HasEffect(SPELL_EFFECT_SCHOOL_DAMAGE) || spellInfo->HasEffect(SPELL_EFFECT_HEALTH_LEECH);
}

bool IsDirectDamageSpell(SpellInfo const* spellInfo)
{
    if (spellInfo->IsAutoRepeatRangedSpell())
        return false;
    if (HasDirectDamageEffect(spellInfo))
        return true;

    for (SpellEffectInfo const& effect : spellInfo->GetEffects())
    {
        if (effect.Effect != SPELL_EFFECT_TRIGGER_MISSILE && effect.Effect != SPELL_EFFECT_TRIGGER_SPELL &&
            effect.Effect != SPELL_EFFECT_TRIGGER_MISSILE_SPELL_WITH_VALUE &&
            effect.Effect != SPELL_EFFECT_TRIGGER_SPELL_WITH_VALUE)
            continue;

        SpellInfo const* triggered = sSpellMgr->GetSpellInfo(effect.TriggerSpell);
        if (triggered && HasDirectDamageEffect(triggered))
            return true;
    }
    return false;
}

class aura_ascension_magical_surge_set : public AuraScript
{
    PrepareAuraScript(aura_ascension_magical_surge_set);

    bool Validate(SpellInfo const*) override
    {
        return ValidateSpellInfo({MAGICAL_SURGE});
    }

    void SkipWhileRecovering(AuraEffect const*)
    {
        Player const* player = GetTarget()->ToPlayer();
        if (!player || player->HasSpellCooldown(MAGICAL_SURGE))
            PreventDefaultAction();
    }

    void EndSurge(AuraEffect const*, AuraEffectHandleModes)
    {
        GetTarget()->RemoveAurasDueToSpell(MAGICAL_SURGE);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(aura_ascension_magical_surge_set::SkipWhileRecovering,
            EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        AfterEffectRemove += AuraEffectRemoveFn(aura_ascension_magical_surge_set::EndSurge,
            EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

class ascension_magical_surge_contracts : public GlobalScript
{
public:
    ascension_magical_surge_contracts() : GlobalScript("ascension_magical_surge_contracts",
        {GLOBALHOOK_ON_LOAD_SPELL_CUSTOM_ATTR, GLOBALHOOK_ON_IS_AFFECTED_BY_SPELL_MOD_CHECK}) { }

    void OnLoadSpellCustomAttr(SpellInfo* info) override
    {
        if (info && info->Id == MAGICAL_SURGE)
            info->ProcCharges = 1;
    }

    bool OnIsAffectedBySpellModCheck(SpellInfo const* affectSpell, SpellInfo const* checkSpell,
        SpellModifier const* mod) override
    {
        bool const hastened = affectSpell->Id == MAGICAL_SURGE && mod->op == SPELLMOD_CASTING_TIME &&
            IsDirectDamageSpell(checkSpell);
        return !hastened;
    }
};
}

void AddSC_AscensionTierSetDungeonBonuses()
{
    RegisterSpellScript(aura_ascension_magical_surge_set);
    new ascension_magical_surge_contracts();
    RegisterSpellScript(aura_ascension_tier_set_imposing_presence);
    RegisterSpellScript(aura_ascension_tier_set_nurturing_touch);
    RegisterSpellScript(aura_ascension_tier_set_nurturing_intent);
    new unit_ascension_tier_set_dungeon_bonuses();
}
