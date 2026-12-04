/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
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
    SPELL_BODY_OF_LIGHTNING = 500041,
    SPELL_BODY_OF_LIGHTNING_DAMAGE = 800406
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

    void Register() override
    {
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_ascension_eye_of_the_storm_pulse::FilterUnitTarget,
            EFFECT_ALL, TARGET_UNIT_TARGET_ENEMY);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(
            spell_ascension_eye_of_the_storm_pulse::FilterAreaTargets, EFFECT_ALL, TARGET_UNIT_DEST_AREA_ENEMY);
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
    RegisterSpellScript(spell_ascension_eye_of_the_storm_pulse);
    RegisterSpellScript(aura_ascension_body_of_lightning);
}
