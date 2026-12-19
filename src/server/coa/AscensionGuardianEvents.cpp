/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionBattlegroundCombat.h"
#include "AscensionGuardianCompletion.h"
#include "AscensionGuardianResources.h"
#include "AscensionPvEInstance.h"
#include "EventProcessor.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <limits>

namespace
{
bool Direct(ProcEventInfo const& event)
{
    return event.GetDamageInfo() && event.GetDamageInfo()->GetDamage() &&
        !(event.GetTypeMask() & (PROC_FLAG_DONE_PERIODIC | PROC_FLAG_TAKEN_PERIODIC));
}

bool TakenSpellHit(ProcEventInfo const& event)
{
    DamageInfo const* damage = event.GetDamageInfo();
    uint32 type = event.GetTypeMask();
    return (type & (PROC_FLAG_TAKEN_SPELL_MAGIC_DMG_CLASS_NEG | PROC_FLAG_TAKEN_SPELL_NONE_DMG_CLASS_NEG)) &&
        !(type & PROC_FLAG_TAKEN_PERIODIC) && damage && (damage->GetDamage() || damage->GetAbsorb());
}

bool CastByPlayer(ProcEventInfo const& event)
{
    return event.GetProcSpell() && !event.GetProcSpell()->IsTriggered();
}

void CarryBleed(Unit* caster, Unit* target, uint32 id, uint32 damage, uint32 percent)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(id);
    if (!info || !info->Effects[EFFECT_0].Amplitude || info->GetDuration() <= 0)
        return;
    uint32 ticks = info->GetDuration() / info->Effects[EFFECT_0].Amplitude;
    if (!ticks)
        return;
    uint64 total = uint64(damage) * percent * ticks / 100;
    if (AuraEffect const* old = target->GetAuraEffect(id, EFFECT_0, caster->GetGUID()))
        total += uint64(std::max(0, old->GetAmount())) *
            std::max(0, old->GetTotalTicks() - int32(old->GetTickNumber()));
    int32 amount = int32(std::min<uint64>(total / ticks, std::numeric_limits<int32>::max()));
    caster->CastCustomSpell(id, SPELLVALUE_BASE_POINT0, amount, target,
        TriggerCastFlags(TRIGGERED_FULL_MASK & ~TRIGGERED_NO_PERIODIC_RESET));
}

class aura_ascension_guardian_event : public AuraScript
{
    PrepareAuraScript(aura_ascension_guardian_event);

    bool Check(ProcEventInfo& event)
    {
        Unit* owner = GetTarget();
        uint32 id = GetId();
        uint32 spell = event.GetSpellInfo() ? event.GetSpellInfo()->Id : 0;
        bool outgoing = event.GetActor() == owner;
        bool block = !outgoing && (event.GetHitMask() & (PROC_HIT_BLOCK | PROC_HIT_FULL_BLOCK));
        switch (id)
        {
            case 706807:
                return outgoing && Direct(event) && CastByPlayer(event) &&
                    (AscensionGuardian::Centurion(spell) || sSpellMgr->GetFirstSpellInChain(spell) == 805150);
            case 705379:
                return outgoing && Direct(event) && CastByPlayer(event) && (AscensionGuardian::HeavyBlow(spell) || spell == 802629);
            case 524694:
                return outgoing && Direct(event) && CastByPlayer(event) && AscensionGuardian::Ram(spell);
            case 804891:
                return !outgoing && event.GetDamageInfo() && event.GetDamageInfo()->GetDamage();
            case 801121:
                return !outgoing && (block || (event.GetDamageInfo() && event.GetDamageInfo()->GetDamage() &&
                    (event.GetDamageInfo()->GetSchoolMask() & SPELL_SCHOOL_MASK_NORMAL)));
            case 505202:
                return outgoing && Direct(event) && spell == 572612;
            case 582901:
            case 653386:
            case 653281:
            case 803432:
            case 706514:
                return block;
            case 653410:
                return block && owner->HealthBelowPct(75);
            case 707137:
                return block && owner->HasAura(500168);
            case 804383:
                return block || (outgoing && Direct(event)) ||
                    (!outgoing && TakenSpellHit(event) && owner->HasAura(804384));
            case 300927:
                return !outgoing && ((event.GetHitMask() & PROC_HIT_REFLECT) || (spell && Direct(event)));
            case 707170:
                return !outgoing && !(event.GetHitMask() &
                    (PROC_HIT_MISS | PROC_HIT_DODGE | PROC_HIT_EVADE | PROC_HIT_IMMUNE));
            case 802188:
            case 504910:
                return !outgoing && !(event.GetHitMask() & (PROC_HIT_EVADE | PROC_HIT_IMMUNE));
            case 560093:
                return !outgoing;
            case 503634:
                return outgoing && Direct(event) && spell != 573275 && GetCaster() &&
                    event.GetActionTarget() && event.GetActionTarget() != owner && event.GetActionTarget()->IsAlive() &&
                    (!event.GetProcSpell() || !event.GetProcSpell()->IsTriggered());
            case 803524:
                return outgoing && owner != GetCaster() && event.GetDamageInfo() &&
                    event.GetDamageInfo()->GetDamage() && event.GetActionTarget() &&
                    event.GetActionTarget() != owner && !owner->IsFriendlyTo(event.GetActionTarget()) &&
                    spell != 572612 && spell != 575831;
            case 570759:
                return outgoing && event.GetDamageInfo() && event.GetDamageInfo()->GetDamage() &&
                    event.GetActionTarget() && event.GetActionTarget() != owner &&
                    !owner->IsFriendlyTo(event.GetActionTarget()) &&
                    spell != 572612 && spell != 575831;
            case 801774:
            case 520651:
                return outgoing && Direct(event);
            case 524932:
                return outgoing && Direct(event) && owner->GetLastExtraAttackSpell() != 572714;
            case 653303:
                return outgoing && Direct(event) && (!spell || CastByPlayer(event));
            default:
                return false;
        }
    }

    void Proc(ProcEventInfo& event)
    {
        if (GetId() == 802188 || GetId() == 520651)
            return;
        PreventDefaultAction();
        Unit* owner = GetTarget();
        Unit* other = event.GetActor() == owner ? event.GetActionTarget() : event.GetActor();
        AuraEffect const* effect = GetEffect(EFFECT_0);
        uint32 damage = event.GetDamageInfo() ? event.GetDamageInfo()->GetDamage() : 0;
        auto cast = [&](uint32 id, bool self = true)
        {
            Unit* target = self ? owner : other;
            if (target && target->IsAlive())
                owner->CastSpell(target, id, true, nullptr, effect, owner->GetGUID());
        };
        switch (GetId())
        {
            case 706807:
            case 705379:
                if (other && other->IsAlive())
                    CarryBleed(owner, other, effect->GetSpellInfo()->Effects[EFFECT_0].TriggerSpell, damage,
                        uint32(std::max(0, effect->GetAmount())));
                break;
            case 524694:
                if (other && other->IsAlive())
                {
                    int32 amount = int32(std::min<uint64>(uint64(damage) * std::max(0, effect->GetAmount()) / 100,
                        std::numeric_limits<int32>::max()));
                    owner->CastCustomSpell(effect->GetSpellInfo()->Effects[EFFECT_0].TriggerSpell, SPELLVALUE_BASE_POINT0,
                        amount, other, TRIGGERED_FULL_MASK, nullptr, effect);
                }
                break;
            case 804891:
            {
                int64 gain = damage / 20;
                if (gain && AscensionBattlegroundCombat::SharedTopLevel(owner, event.GetActor()) != 0)
                    gain = std::max<int64>(1, std::llround(
                        double(gain) * double(AscensionBattlegroundCombat::UnitUnscaledFactor(owner))));
                int64 amount = gain;
                if (AuraEffect const* old = owner->GetAuraEffect(572158, EFFECT_0))
                    amount += old->GetAmount();
                uint64 cap = owner->GetMaxHealth() / 5;
                if (cap && AscensionBattlegroundCombat::SharedTopLevel(owner, owner) != 0)
                    cap = std::max<uint64>(1, uint64(std::llround(
                        double(cap) * double(AscensionBattlegroundCombat::UnitUnscaledFactor(owner)))));
                amount = std::clamp<int64>(amount, 0, std::min<uint64>(cap,
                    std::numeric_limits<int32>::max()));
                owner->CastCustomSpell(572158, SPELLVALUE_BASE_POINT0, int32(amount), owner,
                    TRIGGERED_FULL_MASK, nullptr, effect);
                break;
            }
            case 801121: cast(803135); break;
            case 505202: cast(803721, false); break;
            case 582901: cast(573212, false); break;
            case 653386: cast(803131, false); break;
            case 653410: cast(653305); break;
            case 653281: cast(653303); break;
            case 707137: cast(707140); break;
            case 804383:
                if (event.GetActor() != owner && TakenSpellHit(event))
                {
                    if (Aura* vanguard = owner->GetAura(804384))
                        vanguard->ModStackAmount(-1);
                }
                else
                    cast(804384);
                break;
            case 706514:
                AscensionGuardian::AddParagon(owner->ToPlayer(), 1);
                break;
            case 803432: cast(712295); break;
            case 300927:
                if (event.GetHitMask() & PROC_HIT_REFLECT)
                    Remove();
                else
                    cast(500493);
                break;
            case 707170:
                if (event.GetHitMask() & PROC_HIT_PARRY)
                    cast(707722, false);
                break;
            case 504910:
            case 653303:
                break;
            case 560093:
                if (Player* player = owner->ToPlayer())
                    player->ModifySpellCooldown(300983, -int32(player->GetSpellCooldownDelay(300983) / 10));
                break;
            case 503634:
                if (Unit* source = GetCaster())
                {
                    int32 amount = int32(source->GetTotalAttackPowerValue(BASE_ATTACK) * 0.28f);
                    if (other && other->IsAlive())
                        owner->CastCustomSpell(573275, SPELLVALUE_BASE_POINT0, amount, other,
                            TRIGGERED_FULL_MASK, nullptr, effect, owner->GetGUID());
                }
                break;
            case 524932: cast(572714, false); break;
            case 801774:
            case 803524:
            case 570759:
                cast(572612);
                break;
            default:
                break;
        }
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_ascension_guardian_event::Check);
        OnProc += AuraProcFn(aura_ascension_guardian_event::Proc);
    }
};

class spell_ascension_guardian_converted_damage : public SpellScript
{
    PrepareSpellScript(spell_ascension_guardian_converted_damage);

    void Damage(SpellEffIndex index)
    {
        PreventHitDefaultEffect(index);
        int64 value = int64(GetSpellValue()->EffectBasePoints[index]) +
            (GetSpellInfo()->Effects[index].DieSides ? 1 : 0);
        SetHitDamage(int32(std::clamp<int64>(value, 0, std::numeric_limits<int32>::max())));
    }

    void Register() override
    {
        OnEffectLaunchTarget += SpellEffectFn(spell_ascension_guardian_converted_damage::Damage,
            EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

class aura_ascension_guardian_converted_bleed : public AuraScript
{
    PrepareAuraScript(aura_ascension_guardian_converted_bleed);

    void Amount(AuraEffect const*, int32&, bool& recalculate)
    {
        recalculate = false;
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(aura_ascension_guardian_converted_bleed::Amount,
            EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
    }
};

void CaptureGuardianEcho(Spell* spell)
{
    if (!spell || spell->IsTriggered())
        return;
    Unit* caster = spell->GetCaster();
    AuraEffect const* echo = caster->GetAuraEffect(801778, EFFECT_0);
    if (!echo)
        return;
    SpellInfo const* info = spell->GetSpellInfo();
    if (!info->HasEffect(SPELL_EFFECT_SCHOOL_DAMAGE) && !info->HasEffect(SPELL_EFFECT_WEAPON_DAMAGE) &&
        !info->HasEffect(SPELL_EFFECT_WEAPON_DAMAGE_NOSCHOOL) && !info->HasEffect(SPELL_EFFECT_WEAPON_PERCENT_DAMAGE) &&
        !info->HasEffect(SPELL_EFFECT_NORMALIZED_WEAPON_DMG) && !info->HasEffect(SPELL_EFFECT_HEALTH_LEECH))
        return;
    spell->SetScriptDamageEchoPercent(std::clamp(echo->GetAmount(), 0, 1000));
    caster->RemoveAurasDueToSpell(801778);
}

void ApplyGuardianEcho(Spell* spell, Unit* target, uint32 damage)
{
    if (!spell || !target || !target->IsAlive() || !damage || !spell->GetScriptDamageEchoPercent())
        return;
    Unit* caster = spell->GetCaster();
    if (!caster->IsValidAttackTarget(target))
        return;
    int32 amount = int32(std::min<uint64>(uint64(damage) * spell->GetScriptDamageEchoPercent() / 100,
        std::numeric_limits<int32>::max()));
    caster->CastCustomSpell(575831, SPELLVALUE_BASE_POINT0, amount, target, TRIGGERED_FULL_MASK);
}

constexpr std::array<uint32, 5> ShieldOfDenialRanks = {704159, 707701, 707702, 707703, 707704};
constexpr uint32 ShieldOfDenialPvECapMs = 20000;

class guardian_echo : public AllSpellScript
{
public:
    guardian_echo() : AllSpellScript("guardian_echo",
        { ALLSPELLHOOK_ON_BEFORE_EFFECTS, ALLSPELLHOOK_ON_HIT_RESULT, ALLSPELLHOOK_ON_SUCCESSFUL_INTERRUPT,
            ALLSPELLHOOK_ON_CAST }) { }

    void OnSpellBeforeEffects(Spell* spell, Unit*, SpellInfo const*) override
    {
        CaptureGuardianEcho(spell);
    }

    void OnSpellSuccessfulInterrupt(Spell* spell, Unit* target) override
    {
        Player* player = spell->GetCaster()->ToPlayer();
        if (player && player->getClass() == CLASS_GUARDIAN && !spell->IsTriggered() &&
            sSpellMgr->GetFirstSpellInChain(spell->GetSpellInfo()->Id) == ShieldOfDenialRanks[0] &&
            AscensionPvE::IsPvEInstanceNpcTarget(player, target))
            spell->SetScriptValue(ShieldOfDenialRanks[0], 1);
    }

    void OnSpellCast(Spell* spell, Unit* caster, SpellInfo const* info, bool) override
    {
        Player* player = caster->ToPlayer();
        if (player && player->getClass() == CLASS_GUARDIAN && !spell->IsTriggered() &&
            sSpellMgr->GetFirstSpellInChain(info->Id) == ShieldOfDenialRanks[0] &&
            spell->GetScriptValue(ShieldOfDenialRanks[0]))
            for (uint32 rank : ShieldOfDenialRanks)
                AscensionPvE::CapSpellCooldown(player, rank, ShieldOfDenialPvECapMs);
    }

    void OnSpellHitResult(Spell* spell, Unit* target, uint8, uint32 damage, uint32, bool) override
    {
        ApplyGuardianEcho(spell, target, damage);
    }
};

class spell_ascension_guardian_war_drums_echo : public SpellScript
{
    PrepareSpellScript(spell_ascension_guardian_war_drums_echo);

    bool _scheduled = false;

    void Delay(SpellEffIndex index)
    {
        PreventHitDefaultEffect(index);
        if (_scheduled)
            return;
        _scheduled = true;

        Unit* caster = GetCaster();
        SpellEffectInfo const& effect = GetSpellInfo()->Effects[index];
        uint32 triggeredSpellId = effect.TriggerSpell;
        if (!caster || !triggeredSpellId)
            return;

        Milliseconds delay(std::max<int32>(1, effect.CalcValue(caster)));
        Unit* target = GetHitUnit() ? GetHitUnit() : (GetExplTargetUnit() ? GetExplTargetUnit() : caster);
        ObjectGuid targetGuid = target->GetGUID();
        caster->m_Events.AddEventAtOffset(
            [caster, targetGuid, triggeredSpellId]()
            {
                if (!caster->IsAlive() || !caster->IsInWorld())
                    return;
                if (Unit* delayedTarget = ObjectAccessor::GetUnit(*caster, targetGuid))
                {
                    ScopedAscensionGuardianWarDrumsEcho guard;
                    caster->CastSpell(delayedTarget, triggeredSpellId, true);
                }
            },
            delay);
    }

    void Register() override
    {
        OnEffectLaunch += SpellEffectFn(spell_ascension_guardian_war_drums_echo::Delay,
            EFFECT_0, SPELL_EFFECT_ASCENSION_TRIGGER_SPELL_DELAYED);
        OnEffectLaunchTarget += SpellEffectFn(spell_ascension_guardian_war_drums_echo::Delay,
            EFFECT_0, SPELL_EFFECT_ASCENSION_TRIGGER_SPELL_DELAYED);
    }
};
}

void AddAscensionGuardianEventScripts()
{
    RegisterSpellScript(aura_ascension_guardian_event);
    RegisterSpellScript(spell_ascension_guardian_converted_damage);
    RegisterSpellScript(aura_ascension_guardian_converted_bleed);
    RegisterSpellScript(spell_ascension_guardian_war_drums_echo);
    new guardian_echo();
}
