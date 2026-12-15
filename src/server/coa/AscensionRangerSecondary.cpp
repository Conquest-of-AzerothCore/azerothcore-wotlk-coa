/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "CellImpl.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "Item.h"
#include "Player.h"
#include "SpellAuraEffects.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include <algorithm>
#include <map>
#include <mutex>

namespace
{
constexpr uint32 AdvantageCompanions[] = {520614, 704337, 801429, 801700, 802612};
constexpr uint32 NeurotoxinSilence = 500616;
constexpr uint32 AdvantageSilenceDuration = 704337;
constexpr uint32 Skydiver = 800684;
constexpr uint32 Backstep = 800685;
constexpr uint32 WoodlandStalker = 705034;
constexpr uint32 Elude = 801345;
constexpr uint32 EludeCriticalStrike = 524969;
constexpr uint32 SkullpiercerChain = 802036;
constexpr uint32 DustToss = 807820;
constexpr int32 GuaranteedMeleeMiss = 10001;
constexpr uint32 WeaponCraftDamage[] = {570244, 570245};
constexpr uint32 WeaponCraftFamilyFlag2 = 262144;

std::mutex neurotoxinSilenceLock;
std::map<std::pair<ObjectGuid, ObjectGuid>, int32> neurotoxinSilenceBonus;

int32 AdvantageSilenceBonus(Unit const* caster)
{
    AuraEffect const* effect = caster->GetAuraEffect(AdvantageSilenceDuration, EFFECT_0, caster->GetGUID());
    SpellInfo const* silence = sSpellMgr->GetSpellInfo(NeurotoxinSilence);
    if (!effect || !silence || effect->GetMiscValue() != SPELLMOD_DURATION || !effect->IsAffectedOnSpell(silence))
        return 0;
    return std::max(0, effect->GetAmount());
}

void CaptureNeurotoxinSilence(Unit const* caster, Unit const* target)
{
    std::lock_guard<std::mutex> lock(neurotoxinSilenceLock);
    if (neurotoxinSilenceBonus.size() > 4096)
        neurotoxinSilenceBonus.clear();
    neurotoxinSilenceBonus[{caster->GetGUID(), target->GetGUID()}] = AdvantageSilenceBonus(caster);
}

int32 TakeNeurotoxinSilence(ObjectGuid caster, ObjectGuid target)
{
    std::lock_guard<std::mutex> lock(neurotoxinSilenceLock);
    auto itr = neurotoxinSilenceBonus.find({caster, target});
    if (itr == neurotoxinSilenceBonus.end())
        return 0;
    int32 bonus = itr->second;
    neurotoxinSilenceBonus.erase(itr);
    return bonus;
}

class aura_ascension_ranger_advantage : public AuraScript
{
    PrepareAuraScript(aura_ascension_ranger_advantage);

    bool Validate(SpellInfo const*) override { return ValidateSpellInfo({520614, 704337, 801429, 801700, 802612}); }

    bool Load() override
    {
        return GetCaster() && GetCaster() == GetUnitOwner() && GetCaster()->IsPlayer() &&
            GetCaster()->getClass() == CLASS_RANGER;
    }

    void Sync(AuraEffect const*, AuraEffectHandleModes)
    {
        Unit* player = GetTarget();
        for (uint32 id : AdvantageCompanions)
        {
            Aura* companion = player->GetAura(id, player->GetGUID());
            if (!companion)
                companion = player->AddAura(sSpellMgr->GetSpellInfo(id),
                    id == 520614 ? (1 << EFFECT_1) : MAX_EFFECT_MASK, player);
            if (companion && companion->GetStackAmount() != GetStackAmount())
                companion->SetStackAmount(GetStackAmount());
        }
    }

    void Clear(AuraEffect const*, AuraEffectHandleModes)
    {
        for (uint32 id : AdvantageCompanions)
            GetTarget()->RemoveAurasDueToSpell(id, GetTarget()->GetGUID());
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(aura_ascension_ranger_advantage::Sync,
            EFFECT_0, SPELL_AURA_ADD_PCT_MODIFIER, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
        AfterEffectRemove += AuraEffectRemoveFn(aura_ascension_ranger_advantage::Clear,
            EFFECT_0, SPELL_AURA_ADD_PCT_MODIFIER, AURA_EFFECT_HANDLE_REAL);
    }
};

class ranger_secondary_hits : public AllSpellScript
{
public:
    ranger_secondary_hits() : AllSpellScript("ranger_secondary_hits",
        {ALLSPELLHOOK_ON_BEFORE_EFFECTS, ALLSPELLHOOK_ON_HIT_RESULT, ALLSPELLHOOK_ON_CALC_MAX_DURATION}) { }

    void OnCalcMaxDuration(Aura const* aura, int32& duration) override
    {
        if (aura->GetId() == Skydiver)
        {
            GiveSkydiverBackstepLifetime(aura, duration);
            return;
        }
        if (aura->GetId() != NeurotoxinSilence || duration <= 0 || aura->GetType() != UNIT_AURA_TYPE)
            return;
        int32 const captured = TakeNeurotoxinSilence(aura->GetCasterGUID(), aura->GetOwner()->GetGUID());
        Unit const* caster = aura->GetCaster();
        int32 const remaining = caster ? AdvantageSilenceBonus(caster) : 0;
        if (captured > remaining)
            duration += captured - remaining;
    }

    static void GiveSkydiverBackstepLifetime(Aura const* aura, int32& duration)
    {
        if (duration != 0)
            return;
        Unit const* caster = aura->GetCaster();
        SpellInfo const* backstep = sSpellMgr->GetSpellInfo(Backstep);
        if (caster && backstep && caster->HasAura(WoodlandStalker))
            duration = backstep->GetMaxDuration();
    }

    void OnSpellBeforeEffects(Spell* spell, Unit* caster, SpellInfo const* info) override
    {
        if (info->Id == NeurotoxinSilence && caster->IsPlayer() && caster->getClass() == CLASS_RANGER)
            if (Unit* target = spell->m_targets.GetUnitTarget())
                CaptureNeurotoxinSilence(caster, target);
        if (caster->IsPlayer() && caster->getClass() == CLASS_RANGER && info->SpellFamilyName == 27 &&
            !spell->IsTriggered() && sSpellMgr->GetFirstSpellInChain(info->Id) == 804712)
            if (Aura const* advantage = caster->GetAura(804329, caster->GetGUID()))
                spell->SetScriptValue(801935, 2000 * advantage->GetStackAmount());
        if (caster->IsPlayer() && caster->getClass() == CLASS_RANGER && info->SpellFamilyName == 27 &&
            !spell->IsTriggered() && sSpellMgr->GetFirstSpellInChain(info->Id) == SkullpiercerChain)
            if (Aura const* skydiver = caster->GetAura(Skydiver, caster->GetGUID()))
                spell->SetScriptValue(Skydiver, skydiver->GetStackAmount());
    }

    void OnSpellHitResult(Spell* spell, Unit* target, uint8 miss, uint32, uint32, bool) override
    {
        Player* player = spell->GetCaster()->ToPlayer();
        if (player && target && spell->GetSpellInfo()->Id == NeurotoxinSilence)
            TakeNeurotoxinSilence(player->GetGUID(), target->GetGUID());
        if (!player || player->getClass() != CLASS_RANGER || spell->GetSpellInfo()->SpellFamilyName != 27 ||
            miss != SPELL_MISS_NONE || !target || target == player || player->IsFriendlyTo(target))
            return;
        if (!spell->IsTriggered() && sSpellMgr->GetFirstSpellInChain(spell->GetSpellInfo()->Id) == 804712 &&
            !spell->GetScriptValue(804712))
        {
            spell->SetScriptValue(804712, 1);
            if (uint64 duration = spell->GetScriptValue(801935))
                if (SpellInfo const* flare = sSpellMgr->GetSpellInfo(801935))
                {
                    SpellCastTargets targets;
                    targets.SetUnitTarget(target);
                    targets.SetDst(target->GetPosition());
                    CustomSpellValues values;
                    values.AddSpellMod(SPELLVALUE_AURA_DURATION, int32(duration));
                    player->CastSpell(targets, flare, &values, TRIGGERED_FULL_MASK);
                }
        }
        if (spell->GetSpellInfo()->Id != 803105 || !target->IsAlive() ||
            !target->HasAuraState(AURA_STATE_BLEEDING) || spell->GetScriptValue(803106))
            return;
        spell->SetScriptValue(803106, 1);
        player->CastSpell(target, 803106, true);
    }
};

class ranger_secondary_contracts : public GlobalScript
{
public:
    ranger_secondary_contracts() : GlobalScript("ranger_secondary_contracts",
        {GLOBALHOOK_ON_LOAD_SPELL_CUSTOM_ATTR}) { }

    void OnLoadSpellCustomAttr(SpellInfo* info) override
    {
        if (!info || info->SpellFamilyName != 27)
            return;
        if (info->Id == 807001 || info->Id == 520640)
            for (auto& effect : info->Effects)
                if (effect.Effect == SPELL_EFFECT_ASCENSION_MODIFY_COOLDOWN)
                    effect.BasePoints = -2001;
        if (info->Id == 806342)
        {
            info->Effects[EFFECT_0].ChainTarget = info->MaxAffectedTargets;
            info->Effects[EFFECT_1].ChainTarget = info->MaxAffectedTargets;
        }
        if (info->Id == 520621)
            info->ProcFlags |= PROC_FLAG_DONE_MELEE_AUTO_ATTACK | PROC_FLAG_DONE_SPELL_MELEE_DMG_CLASS;
        if (info->Id == 560805)
            info->ExcludeTargetAuraSpell = 570167;
        if (info->Id == 801935 || info->Id == 586212 || info->Id == 500104 || info->Id == 801472)
            info->UseRangedAttackPowerForDamage = true;
        for (uint32 id : WeaponCraftDamage)
            if (info->Id == id && info->SpellFamilyFlags == flag96())
                info->SpellFamilyFlags = flag96(0, 0, WeaponCraftFamilyFlag2);
        if (info->Id == 705039 && info->Effects[EFFECT_0].ApplyAuraName == SPELL_AURA_MOD_INCREASE_ENERGY_PERCENT &&
            info->Effects[EFFECT_0].MiscValue == POWER_FOCUS)
            info->Effects[EFFECT_0].ApplyAuraName = SPELL_AURA_MOD_INCREASE_ENERGY;
        for (uint32 id : AdvantageCompanions)
            if (info->Id == id)
            {
                info->AttributesCu &= ~SPELL_ATTR0_CU_FORCE_AURA_SAVING;
                info->AttributesCu |= SPELL_ATTR0_CU_AURA_CANNOT_BE_SAVED;
            }
    }
};

class spell_ascension_ranger_whipvine_targets : public SpellScript
{
    PrepareSpellScript(spell_ascension_ranger_whipvine_targets);

    bool Load() override
    {
        return GetCaster()->IsPlayer() && GetCaster()->getClass() == CLASS_RANGER;
    }

    void Select(std::list<WorldObject*>& targets)
    {
        Unit* primary = GetExplTargetUnit();
        Aura const* advantage = GetCaster()->GetAura(804329, GetCaster()->GetGUID());
        uint32 const count = advantage ? std::min<uint32>(advantage->GetStackAmount(), 5) : 0;
        if (!primary || !count)
        {
            targets.clear();
            return;
        }
        float const radius = GetSpellInfo()->Effects[EFFECT_0].CalcRadius(GetCaster());
        targets.remove_if([primary, radius](WorldObject* object)
        {
            Unit* unit = object ? object->ToUnit() : nullptr;
            return !unit || !primary->IsWithinDistInMap(unit, radius) || !primary->IsWithinLOSInMap(unit);
        });
        targets.sort([primary](WorldObject const* left, WorldObject const* right)
        {
            return primary->GetExactDistSq(left) < primary->GetExactDistSq(right);
        });
        if (targets.size() > count)
            targets.resize(count);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_ascension_ranger_whipvine_targets::Select,
            EFFECT_0, TARGET_UNIT_TARGET_ENEMY);
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_ascension_ranger_whipvine_targets::Select,
            EFFECT_1, TARGET_UNIT_TARGET_ENEMY);
    }
};

class spell_ascension_ranger_area_extra_targets : public SpellScript
{
    PrepareSpellScript(spell_ascension_ranger_area_extra_targets);

    void ExcludePrimary(std::list<WorldObject*>& targets)
    {
        if (Unit* primary = GetExplTargetUnit())
            targets.remove(primary);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(
            spell_ascension_ranger_area_extra_targets::ExcludePrimary, EFFECT_0, TARGET_UNIT_DEST_AREA_ENEMY);
    }
};

class aura_ascension_ranger_freedom_recipients : public AuraScript
{
    PrepareAuraScript(aura_ascension_ranger_freedom_recipients);

    bool IsAmongNearest(Unit* target)
    {
        Unit* owner = GetUnitOwner();
        uint32 const cap = GetSpellInfo()->MaxAffectedTargets;
        if (target == owner || !cap)
            return true;

        float const radius = GetSpellInfo()->Effects[EFFECT_0].CalcRadius(GetCaster());
        std::list<Unit*> allies;
        Acore::AnyGroupedUnitInObjectRangeCheck check(owner, owner, radius, true);
        Acore::UnitListSearcher<Acore::AnyGroupedUnitInObjectRangeCheck> searcher(owner, allies, check);
        Cell::VisitObjects(owner, searcher, radius);
        allies.remove(owner);
        allies.remove_if([this, owner](Unit* ally)
        {
            return !sScriptMgr->CanUnitAssist(owner, ally, GetSpellInfo());
        });
        if (allies.size() < cap)
            return true;

        allies.sort([owner](Unit const* left, Unit const* right)
        {
            float const leftDistance = owner->GetExactDistSq(left);
            float const rightDistance = owner->GetExactDistSq(right);
            return leftDistance != rightDistance ? leftDistance < rightDistance : left->GetGUID() < right->GetGUID();
        });
        allies.resize(cap - 1);
        return std::find(allies.begin(), allies.end(), target) != allies.end();
    }

    void Register() override
    {
        DoCheckAreaTarget += AuraCheckAreaTargetFn(aura_ascension_ranger_freedom_recipients::IsAmongNearest);
    }
};

class ranger_dust_toss_miss : public UnitScript
{
public:
    ranger_dust_toss_miss() : UnitScript("ranger_dust_toss_miss", true,
        {UNITHOOK_ON_BEFORE_ROLL_MELEE_OUTCOME_AGAINST}) { }

    void OnBeforeRollMeleeOutcomeAgainst(Unit const* attacker, Unit const*, WeaponAttackType, int32&, int32&, int32&,
        int32&, int32&, int32& miss, int32&, int32&, int32&) override
    {
        if (attacker && attacker->HasAura(DustToss))
            miss = GuaranteedMeleeMiss;
    }
};

class ranger_woodland_stalker_strikes : public AllSpellScript
{
public:
    ranger_woodland_stalker_strikes() : AllSpellScript("ranger_woodland_stalker_strikes",
        {ALLSPELLHOOK_CAN_PREPARE, ALLSPELLHOOK_ON_CRIT_CHANCE}) { }

    bool CanPrepare(Spell* spell, SpellCastTargets const*, AuraEffect const*) override
    {
        Player* player = spell->GetCaster() ? spell->GetCaster()->ToPlayer() : nullptr;
        if (!player || player->getClass() != CLASS_RANGER || spell->IsTriggered())
            return true;
        uint32 const spellId = spell->GetSpellInfo()->Id;
        bool const breaksStealth = spell->GetSpellInfo()->IsBreakingStealth() ||
            spellId == 500075 || (spellId >= 572108 && spellId <= 572113);
        if (!breaksStealth || !player->HasAura(WoodlandStalker) || !player->HasAura(Elude))
            return true;
        if (AuraEffect const* eludeCritical = player->GetAuraEffect(EludeCriticalStrike, EFFECT_1))
            if (eludeCritical->GetAmount() > 0)
                spell->SetScriptValue(WoodlandStalker, uint64(eludeCritical->GetAmount()));
        return true;
    }

    void OnSpellCritChance(Spell* spell, Unit*, float& chance) override
    {
        uint64 const fromElude = spell->GetScriptValue(WoodlandStalker);
        if (fromElude && spell->GetCaster() && !spell->GetCaster()->HasAura(EludeCriticalStrike))
            chance += float(fromElude);
    }
};

class aura_ascension_ranger_tactical_advantage : public AuraScript
{
    PrepareAuraScript(aura_ascension_ranger_tactical_advantage);

    bool StrikesAnotherUnit(ProcEventInfo& eventInfo)
    {
        Unit* struck = eventInfo.GetActionTarget();
        return struck && struck != GetTarget();
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_ascension_ranger_tactical_advantage::StrikesAnotherUnit);
    }
};

class spell_ascension_ranger_polearm_gate : public SpellScript
{
    PrepareSpellScript(spell_ascension_ranger_polearm_gate);

    SpellCastResult CheckPolearm()
    {
        Player* player = GetCaster()->ToPlayer();
        Item* weapon = player ? player->GetWeaponForAttack(BASE_ATTACK, true) : nullptr;
        return weapon && weapon->IsFitToSpellRequirements(GetSpellInfo())
            ? SPELL_CAST_OK : SPELL_FAILED_EQUIPPED_ITEM_CLASS_MAINHAND;
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_ascension_ranger_polearm_gate::CheckPolearm);
    }
};
}

void AddSC_AscensionRangerSecondary()
{
    RegisterSpellScript(aura_ascension_ranger_advantage);
    new ranger_secondary_hits();
    new ranger_secondary_contracts();
    new ranger_dust_toss_miss();
    new ranger_woodland_stalker_strikes();
    RegisterSpellScript(spell_ascension_ranger_area_extra_targets);
    RegisterSpellScript(aura_ascension_ranger_freedom_recipients);
    RegisterSpellScript(aura_ascension_ranger_tactical_advantage);
    RegisterSpellScript(spell_ascension_ranger_polearm_gate);
    RegisterSpellScript(spell_ascension_ranger_whipvine_targets);
}
