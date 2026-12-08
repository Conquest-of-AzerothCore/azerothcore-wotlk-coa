/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "ObjectAccessor.h"
#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"

#include <algorithm>
#include <limits>

namespace
{
enum StormbringerLightningSpells : uint32
{
    SPELL_FLUX_ARC = 705643,
    SPELL_FLUX_ARC_MARK = 804832,
    SPELL_FLUX_ARC_SPLASH = 705644,
    SPELL_SPARKS = 301298,
    SPELL_SPARKS_CRIT_DEBUFF = 706729,
    SPELL_THUNDER_WAVE = 705692,
    SPELL_THUNDER_WAVE_STRIKE = 707220,
    SPELL_FORKED_LIGHTNING_FIRST_RANK = 801851,
    SPELL_ARM_OF_THORIM_FIRST_RANK = 801847,
    SPELL_CALL_LIGHTNING = 500040,
    SPELL_ELECTROCUTE_FIRST_RANK = 801844,
    SPELL_VOLT_FIRST_RANK = 500928,
    SPELL_VOLT_HIGH_VOLTAGE = 500936,
    SPELL_VOLT_DAMAGE_FROM_CASTER = 504900,
    SPELL_BODY_OF_LIGHTNING = 500041,
    SPELL_BODY_OF_LIGHTNING_DAMAGE = 800406,
    SPELL_STATIC = 803102
};

constexpr int32 ARM_OF_THORIM_CAST_MS_PER_STATIC = 20;
constexpr float ARM_OF_THORIM_DAMAGE_PCT_PER_STATIC = 0.12f;
constexpr char const* ARM_OF_THORIM_CAST_TIME = "stormbringer_arm_of_thorim_cast_time";

struct ArmOfThorimStaticCastTime final : DataMap::Base
{
    Spell const* Cast = nullptr;
    SpellModifier* Modifier = nullptr;
    uint32 Generation = 0;
};

bool IsStormbringerArmOfThorimCast(Spell const* spell)
{
    Unit const* caster = spell->GetCaster();
    return caster && caster->IsPlayer() && caster->getClass() == CLASS_STORMBRINGER && !spell->IsTriggered() &&
        sSpellMgr->GetFirstSpellInChain(spell->GetSpellInfo()->Id) == SPELL_ARM_OF_THORIM_FIRST_RANK;
}

void RemoveArmOfThorimStaticCastTime(Player* player)
{
    ArmOfThorimStaticCastTime* pending = player->CustomData.Get<ArmOfThorimStaticCastTime>(ARM_OF_THORIM_CAST_TIME);
    if (!pending || !pending->Modifier)
        return;
    player->AddSpellMod(pending->Modifier, false);
    delete pending->Modifier;
    pending->Modifier = nullptr;
    pending->Cast = nullptr;
}

void RemoveArmOfThorimStaticCastTimeOf(Spell const* spell)
{
    Player* player = spell->GetCaster() ? spell->GetCaster()->ToPlayer() : nullptr;
    ArmOfThorimStaticCastTime const* pending =
        player ? player->CustomData.Get<ArmOfThorimStaticCastTime>(ARM_OF_THORIM_CAST_TIME) : nullptr;
    if (pending && pending->Cast == spell)
        RemoveArmOfThorimStaticCastTime(player);
}

class stormbringer_arm_of_thorim_static : public AllSpellScript
{
public:
    stormbringer_arm_of_thorim_static() : AllSpellScript("stormbringer_arm_of_thorim_static",
        {ALLSPELLHOOK_CAN_PREPARE, ALLSPELLHOOK_ON_SPELL_CHECK_CAST, ALLSPELLHOOK_ON_PREPARE,
         ALLSPELLHOOK_ON_CALCULATED_TARGET}) { }

    bool CanPrepare(Spell* spell, SpellCastTargets const*, AuraEffect const*) override
    {
        if (!IsStormbringerArmOfThorimCast(spell))
            return true;

        Player* player = spell->GetCaster()->ToPlayer();
        RemoveArmOfThorimStaticCastTime(player);
        Aura* staticAura = player->GetAura(SPELL_STATIC);
        uint32 const statics = staticAura ? staticAura->GetStackAmount() : 0;
        spell->SetScriptValue(SPELL_STATIC, statics);
        if (!statics)
            return true;

        SpellInfo const* info = spell->GetSpellInfo();
        SpellModifier* castTime = new SpellModifier(staticAura);
        castTime->op = SPELLMOD_CASTING_TIME;
        castTime->type = SPELLMOD_FLAT;
        castTime->value = int32(statics) * ARM_OF_THORIM_CAST_MS_PER_STATIC;
        castTime->mask = info->SpellFamilyFlags;
        castTime->spellId = info->Id;
        castTime->targetSpellId = info->Id;
        player->AddSpellMod(castTime, true);
        ArmOfThorimStaticCastTime* pending =
            player->CustomData.GetDefault<ArmOfThorimStaticCastTime>(ARM_OF_THORIM_CAST_TIME);
        pending->Cast = spell;
        pending->Modifier = castTime;
        player->m_Events.AddEventAtOffset([guid = player->GetGUID(), generation = ++pending->Generation]()
        {
            Player* owner = ObjectAccessor::FindPlayer(guid);
            ArmOfThorimStaticCastTime const* current =
                owner ? owner->CustomData.Get<ArmOfThorimStaticCastTime>(ARM_OF_THORIM_CAST_TIME) : nullptr;
            if (current && current->Generation == generation)
                RemoveArmOfThorimStaticCastTime(owner);
        }, Milliseconds(1));
        return true;
    }

    void OnSpellCheckCast(Spell* spell, bool, SpellCastResult& result) override
    {
        if (result != SPELL_CAST_OK)
            RemoveArmOfThorimStaticCastTimeOf(spell);
    }

    void OnSpellPrepare(Spell* spell, Unit*, SpellInfo const*) override
    {
        RemoveArmOfThorimStaticCastTimeOf(spell);
    }

    void OnSpellCalculatedTarget(Spell* spell, Unit*, TargetInfo& result) override
    {
        if (!IsStormbringerArmOfThorimCast(spell))
            return;

        uint64 const statics = spell->GetScriptValue(SPELL_STATIC);
        if (!statics)
            return;

        float const multiplier = 1.0f + float(statics) * ARM_OF_THORIM_DAMAGE_PCT_PER_STATIC / 100.0f;
        result.damage = uint32(result.damage * multiplier);
        result.damageBeforeTakenMods = uint32(result.damageBeforeTakenMods * multiplier);
    }
};

class stormbringer_arm_of_thorim_static_owner : public UnitScript
{
public:
    stormbringer_arm_of_thorim_static_owner() : UnitScript("stormbringer_arm_of_thorim_static_owner", true,
        {UNITHOOK_ON_AURA_REMOVE}) { }

    void OnAuraRemove(Unit* unit, AuraApplication* application, AuraRemoveMode) override
    {
        Player* player = unit->ToPlayer();
        Aura const* aura = application ? application->GetBase() : nullptr;
        if (!player || !aura || aura->GetId() != SPELL_STATIC)
            return;

        ArmOfThorimStaticCastTime const* pending =
            player->CustomData.Get<ArmOfThorimStaticCastTime>(ARM_OF_THORIM_CAST_TIME);
        if (pending && pending->Modifier && pending->Modifier->ownerAura == aura)
            RemoveArmOfThorimStaticCastTime(player);
    }
};

class stormbringer_lightning_procs : public AllSpellScript
{
public:
    stormbringer_lightning_procs() : AllSpellScript("stormbringer_lightning_procs",
        {ALLSPELLHOOK_ON_HIT_RESULT}) { }

    void OnSpellHitResult(Spell* spell, Unit* target, uint8 miss, uint32 damage, uint32, bool) override
    {
        Player* owner = spell->GetCaster()->ToPlayer();
        SpellInfo const* info = spell->GetSpellInfo();
        if (!owner || owner->getClass() != CLASS_STORMBRINGER || info->SpellFamilyName != 22 ||
            !target || !target->IsAlive() || !owner->IsValidAttackTarget(target) ||
            miss != SPELL_MISS_NONE)
            return;

        uint32 source = sSpellMgr->GetFirstSpellInChain(info->Id);
        ApplyHighVoltage(owner, target, source);
        if (!damage)
            return;

        MarkFluxArc(owner, target, source);
        SplashFluxArc(owner, target, source, damage);
        ApplySparks(owner, target, source);
        StrikeThunderWave(spell, owner, target, source);
    }

private:
    void ApplyHighVoltage(Player* owner, Unit* target, uint32 source) const
    {
        if (source != SPELL_VOLT_FIRST_RANK)
            return;
        owner->CastSpell(target, SPELL_VOLT_HIGH_VOLTAGE, true);
    }

    void MarkFluxArc(Player* owner, Unit* target, uint32 source) const
    {
        if ((source != SPELL_FORKED_LIGHTNING_FIRST_RANK && source != SPELL_ARM_OF_THORIM_FIRST_RANK) ||
            !owner->HasAura(SPELL_FLUX_ARC))
            return;
        owner->CastSpell(target, SPELL_FLUX_ARC_MARK, true);
    }

    void SplashFluxArc(Player* owner, Unit* target, uint32 source, uint32 damage) const
    {
        AuraEffect const* share = owner->GetAuraEffect(SPELL_FLUX_ARC, EFFECT_0);
        if (source != SPELL_CALL_LIGHTNING || !share ||
            !target->HasAura(SPELL_FLUX_ARC_MARK, owner->GetGUID()))
            return;

        uint64 amount = uint64(damage) * uint64(std::max(0, share->GetAmount())) / 100;
        if (amount)
            owner->CastCustomSpell(SPELL_FLUX_ARC_SPLASH, SPELLVALUE_BASE_POINT0,
                int32(std::min<uint64>(amount, std::numeric_limits<int32>::max())), target, true);
    }

    void ApplySparks(Player* owner, Unit* target, uint32 source) const
    {
        if ((source != SPELL_ELECTROCUTE_FIRST_RANK && source != SPELL_ARM_OF_THORIM_FIRST_RANK) ||
            !owner->HasAura(SPELL_SPARKS))
            return;
        owner->CastSpell(target, SPELL_SPARKS_CRIT_DEBUFF, true);
    }

    void StrikeThunderWave(Spell* spell, Player* owner, Unit* target, uint32 source) const
    {
        SpellInfo const* talent = sSpellMgr->GetSpellInfo(SPELL_THUNDER_WAVE);
        if (source != SPELL_FORKED_LIGHTNING_FIRST_RANK || spell->IsTriggered() || !talent ||
            !owner->HasAura(SPELL_THUNDER_WAVE) || spell->GetScriptValue(SPELL_THUNDER_WAVE) ||
            !roll_chance_i(int32(talent->ProcChance)))
            return;

        spell->SetScriptValue(SPELL_THUNDER_WAVE, 1);
        owner->CastSpell(target, SPELL_THUNDER_WAVE_STRIKE, true);
    }
};

class stormbringer_volt_damage_from_caster : public UnitScript
{
public:
    stormbringer_volt_damage_from_caster() : UnitScript("stormbringer_volt_damage_from_caster", true,
        {UNITHOOK_MODIFY_SPELL_DAMAGE_TAKEN}) { }

    void ModifySpellDamageTaken(Unit* target, Unit* attacker, int32& amount, SpellInfo const* info) override
    {
        if (!info || info->SpellFamilyName != 22 || amount <= 0 || !target || !attacker)
            return;
        SpellInfo const* bonus = sSpellMgr->GetSpellInfo(SPELL_VOLT_DAMAGE_FROM_CASTER);
        if (!bonus || !info->IsAffected(bonus->SpellFamilyName, bonus->Effects[EFFECT_0].SpellClassMask) ||
            !target->GetAuraOfRankedSpell(SPELL_VOLT_FIRST_RANK, attacker->GetGUID()))
            return;
        int32 const pct = bonus->Effects[EFFECT_0].CalcValue(attacker);
        if (pct <= 0)
            return;
        uint64 const result = uint64(amount) * (100 + uint64(pct)) / 100;
        amount = int32(std::min<uint64>(result, std::numeric_limits<int32>::max()));
    }
};

class spell_ascension_eye_of_the_storm_pulse : public SpellScript
{
    PrepareSpellScript(spell_ascension_eye_of_the_storm_pulse);

    void FilterUnitTarget(WorldObject*& target)
    {
        if (!target || !target->ToUnit() || !target->ToUnit()->IsAlive())
            target = nullptr;
    }

    void FilterAreaTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject const* target)
        {
            return !target || !target->ToUnit() || !target->ToUnit()->IsAlive();
        });
    }

    void ClearDeadAnchor()
    {
        Unit const* target = GetSpell()->m_targets.GetUnitTarget();
        if (target && !target->IsAlive())
            GetSpell()->m_targets.RemoveObjectTarget();
    }

    void PassTriggeredAmountToDamageEffect()
    {
        SpellInfo const* info = GetSpellInfo();
        if (info->Effects[EFFECT_0].IsEffect(SPELL_EFFECT_SCHOOL_DAMAGE) ||
            !info->Effects[EFFECT_1].IsEffect(SPELL_EFFECT_SCHOOL_DAMAGE))
            return;

        int32 const passedBasePoints = GetSpell()->GetSpellValue()->EffectBasePoints[EFFECT_0];
        if (passedBasePoints == info->Effects[EFFECT_0].BasePoints)
            return;

        int32 const amount = info->Effects[EFFECT_0].DieSides ? passedBasePoints + 1 : passedBasePoints;
        GetSpell()->SetSpellValue(SPELLVALUE_BASE_POINT1, amount);
    }

    void Register() override
    {
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_ascension_eye_of_the_storm_pulse::FilterUnitTarget,
            EFFECT_ALL, TARGET_UNIT_TARGET_ENEMY);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(
            spell_ascension_eye_of_the_storm_pulse::FilterAreaTargets, EFFECT_ALL, TARGET_UNIT_DEST_AREA_ENEMY);
        BeforeCast += SpellCastFn(spell_ascension_eye_of_the_storm_pulse::PassTriggeredAmountToDamageEffect);
        OnCast += SpellCastFn(spell_ascension_eye_of_the_storm_pulse::ClearDeadAnchor);
    }
};

class aura_ascension_body_of_lightning : public AuraScript
{
    PrepareAuraScript(aura_ascension_body_of_lightning);

    bool Validate(SpellInfo const*) override
    {
        return ValidateSpellInfo({SPELL_BODY_OF_LIGHTNING_DAMAGE});
    }

    bool CheckProc(ProcEventInfo& eventInfo)
    {
        Unit* ally = GetTarget();
        Unit* victim = ally == eventInfo.GetActor() ? eventInfo.GetActionTarget() : eventInfo.GetActor();
        return ally && victim && victim != ally && victim->IsAlive();
    }

    void HandleProc(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
    {
        PreventDefaultAction();
        Unit* ally = GetTarget();
        Unit* victim = ally == eventInfo.GetActor() ? eventInfo.GetActionTarget() : eventInfo.GetActor();
        if (ally && victim && victim != ally && victim->IsAlive())
            ally->CastSpell(victim, SPELL_BODY_OF_LIGHTNING_DAMAGE, true, nullptr, aurEff, ally->GetGUID());
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_ascension_body_of_lightning::CheckProc);
        OnEffectProc += AuraEffectProcFn(aura_ascension_body_of_lightning::HandleProc, EFFECT_0,
            SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};
}

void AddSC_AscensionStormbringerLightning()
{
    new stormbringer_lightning_procs();
    new stormbringer_volt_damage_from_caster();
    new stormbringer_arm_of_thorim_static();
    new stormbringer_arm_of_thorim_static_owner();
    RegisterSpellScript(spell_ascension_eye_of_the_storm_pulse);
    RegisterSpellScript(aura_ascension_body_of_lightning);
}
