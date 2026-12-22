/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "AscensionPooledVitality.h"
#include "AscensionPvEInstance.h"
#include "AscensionSmartHeal.h"
#include "AscensionSpecialization.h"
#include "Containers.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "ThreatManager.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdlib>
#include <limits>
#include <list>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace
{
enum BloodmageSecondarySpells : uint32
{
    SPELL_SACRIFICIAL_RITE = 800785,
    SPELL_SACRIFICIAL_RITE_HEALING = 800786,
    SPELL_CURSED_BLOOD = 573250,
    SPELL_CURSED_BLOOD_DAMAGE = 806163,
    SPELL_VEINBURST = 504260,
    SPELL_REAVE = 800490,
    SPELL_REAVE_BLEED = 805612,
    SPELL_REAVE_EXECUTE = 802884,
    SPELL_REAVE_BACK = 802883,
    SPELL_HEMOBURST = 572855,
    SPELL_HEMOTURGY = 572856,
    SPELL_CURSED_FORM = 562720,
    SPELL_ACCURSED_FORM = 562572,
    SPELL_VAMPYRS_KISS = 504275,
    SPELL_VAMPYRS_KISS_COPY = 504785,
    SPELL_CURSED_GROUND_BLEED = 561303,
    SPELL_BLACK_HEART = 680731,
    SPELL_BLACK_HEART_ENERGIZE = 681031,
    SPELL_NIGHT_HUNTER = 704659,
    SPELL_BLOOD_FEAST_RESTORE = 706608,
    SPELL_ROTCLAW = 804197,
    SPELL_ROTCLAW_ENERGIZE = 522124,
    SPELL_LUNGE = 500126,
    SPELL_LUNGE_ENERGIZE = 804864,
    SPELL_BLOOD_THIRST = 706613,
    SPELL_TORTURE = 504071,
    SPELL_TORTURE_DURATION = 561152,
    SPELL_INSATIABLE = 706621,
    SPELL_INSATIABLE_STACK = 706663,
    SPELL_VAMPIRIC_FANG = 804726,
    SPELL_VAMPIRIC_FANG_SCALAR = 680753,
    SPELL_ANEURYSM = 806099,
    SPELL_ANEURYSM_HEAL = 520860,
    SPELL_KILLER_INSTINCT = 704690,
    SPELL_THIRST_FOR_BLOOD = 570023,
    SPELL_SATED = 570024,
    SPELL_RAVENOUS = 570025,
    SPELL_DARK_ESSENCE = 680732,
    SPELL_DARK_ESSENCE_HEAL = 681036,
    SPELL_BLOOD_RITUALS = 706623,
    SPELL_BLOOD_RITUALS_HEAL = 704119,
    SPELL_CURSED_FORM_REQUIREMENT = 525031,
    SPELL_CURSED_FORM_REQUIREMENT_2 = 524861,
    SPELL_VAMPIRIC_FANG_SHARE = 572373,
    SPELL_VAMPIRIC_FANG_HEAL = 572374,
    SPELL_RUNNING_WILD = 800175,
    SPELL_RUNNING_WILD_JOURNEYMAN = 520575,
    SPELL_BITE_WOUND = 706654,
    SPELL_BITE_WOUND_PERCENT = 532612,
    SPELL_CALL_OF_THE_DARKWING = 801958,
    SPELL_MONSTROUS_HOWL = 804811,
    SPELL_BLOODSORES_DEBUFF = 805592,
    SPELL_BLOOD_LORD_R1 = 704636,
    SPELL_BLOOD_LORD_R2 = 707866,
    SPELL_SANGUINE_RUPTURE_DAMAGE = 800775,
    SPELL_WRETCHED = 504284,
    SPELL_FESTERING_MAW = 706683,
    SPELL_FESTERING_MAW_CDR = 706718,
    SPELL_SHADOW_STRENGTH = 801960,
    SPELL_SHADOW_STRENGTH_DAMAGE = 536277,
    SPELL_BLOOD_CRAVING = 800780
};

constexpr uint32 TORTURE_MINIMUM_THIRST_STACKS = 9;
constexpr uint32 VampiricFangRanks[] = {804726, 504093, 504094, 504095, 504096, 504097, 553271, 553272};
constexpr std::array<uint32, 10> BLOODMOON_BLAST_RANKS = {
    500125, 501607, 501608, 501609, 501610, 501611, 501612, 501613, 501614, 572332 };

class spell_ascension_bloodmage_bloodfang_bite : public SpellScript
{
    PrepareSpellScript(spell_ascension_bloodmage_bloodfang_bite);

    bool Validate(SpellInfo const* info) override
    {
        return info->SpellFamilyName == 26 && info->Effects[EFFECT_0].Effect == SPELL_EFFECT_SCHOOL_DAMAGE &&
            ValidateSpellInfo({SPELL_BITE_WOUND});
    }

    bool Load() override
    {
        return GetCaster()->IsPlayer() && GetCaster()->getClass() == CLASS_SON_OF_ARUGAL;
    }

    void ApplyWound()
    {
        Unit* target = GetHitUnit();
        if (target && target->IsAlive() && GetCaster()->IsValidAttackTarget(target))
            GetCaster()->CastSpell(target, SPELL_BITE_WOUND, TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_ascension_bloodmage_bloodfang_bite::ApplyWound);
    }
};

class aura_ascension_bloodmage_bite_wound : public AuraScript
{
    PrepareAuraScript(aura_ascension_bloodmage_bite_wound);

    bool Validate(SpellInfo const* info) override
    {
        return info->Id == SPELL_BITE_WOUND && info->Effects[EFFECT_0].IsAura(SPELL_AURA_DUMMY) &&
            ValidateSpellInfo({SPELL_BITE_WOUND_PERCENT, SPELL_FESTERING_MAW, SPELL_FESTERING_MAW_CDR});
    }

    bool Check(ProcEventInfo& event)
    {
        Unit* caster = GetCaster();
        DamageInfo const* damage = event.GetDamageInfo();
        return caster && caster->IsPlayer() && caster->getClass() == CLASS_SON_OF_ARUGAL &&
            caster->IsAlive() && caster->IsInWorld() && event.GetActor() == caster && damage &&
            damage->GetVictim() == GetTarget() && damage->GetDamage() &&
            (event.GetTypeMask() & (PROC_FLAG_TAKEN_MELEE_AUTO_ATTACK | PROC_FLAG_TAKEN_RANGED_AUTO_ATTACK));
    }

    void HealCaster(AuraEffect const*, ProcEventInfo& event)
    {
        PreventDefaultAction();
        Unit* caster = GetCaster();
        SpellInfo const* scalar = sSpellMgr->AssertSpellInfo(SPELL_BITE_WOUND_PERCENT);
        uint32 percent = uint32(std::clamp(scalar->Effects[EFFECT_0].CalcValue(caster), 0, 100));
        uint32 heal = uint32(uint64(event.GetDamageInfo()->GetDamage()) * percent / 100);
        if (heal)
        {
            heal = caster->SpellHealingBonusTaken(caster, GetSpellInfo(), heal, HEAL);
            HealInfo healing(caster, caster, heal, GetSpellInfo(), GetSpellInfo()->GetSchoolMask());
            caster->HealBySpell(healing);
            if (caster->HasAura(SPELL_FESTERING_MAW))
                caster->CastSpell(caster, SPELL_FESTERING_MAW_CDR, true);
        }
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_ascension_bloodmage_bite_wound::Check);
        OnEffectProc += AuraEffectProcFn(aura_ascension_bloodmage_bite_wound::HealCaster,
            EFFECT_0, SPELL_AURA_DUMMY);
    }
};

class aura_ascension_bloodmage_sacrificial_rite : public AuraScript
{
    PrepareAuraScript(aura_ascension_bloodmage_sacrificial_rite);

    bool Validate(SpellInfo const* info) override
    {
        return info && info->Id == SPELL_SACRIFICIAL_RITE &&
            info->Effects[EFFECT_0].IsAura(SPELL_AURA_MOD_MELEE_RANGED_HASTE) &&
            ValidateSpellInfo({SPELL_SACRIFICIAL_RITE_HEALING});
    }

    void GrantHealing(AuraEffect const*, AuraEffectHandleModes)
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;

        Player* player = GetTarget()->ToPlayer();
        if (!player || player->getClass() != CLASS_SON_OF_ARUGAL || !player->IsAlive() || !player->IsInWorld())
            return;

        player->CastSpell(player, SPELL_SACRIFICIAL_RITE_HEALING, TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(aura_ascension_bloodmage_sacrificial_rite::GrantHealing,
            EFFECT_0, SPELL_AURA_MOD_MELEE_RANGED_HASTE, AURA_EFFECT_HANDLE_REAL);
    }
};

class aura_ascension_bloodmage_sacrificial_rite_cursed_blood : public AuraScript
{
    PrepareAuraScript(aura_ascension_bloodmage_sacrificial_rite_cursed_blood);

    bool Validate(SpellInfo const* info) override
    {
        return info && info->Id == SPELL_CURSED_BLOOD &&
            info->Effects[EFFECT_1].IsAura(SPELL_AURA_PROC_TRIGGER_SPELL) &&
            ValidateSpellInfo({SPELL_CURSED_BLOOD_DAMAGE});
    }

    bool Check(ProcEventInfo& event)
    {
        Unit* victim = GetTarget();
        Unit* caster = GetCaster();
        return victim && caster && victim != caster && victim->IsAlive() && caster->IsAlive() &&
            event.GetActor() == victim;
    }

    void TriggerDamage(AuraEffect const*, ProcEventInfo&)
    {
        PreventDefaultAction();
        if (Unit* caster = GetCaster())
            if (Unit* victim = GetTarget(); victim && caster->IsAlive() && victim->IsAlive())
                caster->CastSpell(victim, SPELL_CURSED_BLOOD_DAMAGE, true);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_ascension_bloodmage_sacrificial_rite_cursed_blood::Check);
        OnEffectProc += AuraEffectProcFn(aura_ascension_bloodmage_sacrificial_rite_cursed_blood::TriggerDamage,
            EFFECT_1, SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};

bool IsVampiricFang(uint32 id)
{
    return std::find(std::begin(VampiricFangRanks), std::end(VampiricFangRanks), id) !=
        std::end(VampiricFangRanks);
}

bool IsCursedFormAbility(SpellInfo const* info)
{
    return info->CasterAuraSpell == SPELL_CURSED_FORM_REQUIREMENT ||
        info->CasterAuraSpell == SPELL_CURSED_FORM_REQUIREMENT_2;
}

bool RankOf(uint32 id, uint32 root)
{
    return id == root || sSpellMgr->GetFirstSpellInChain(id) == root;
}

bool IsBloodmoonBlast(uint32 id)
{
    return std::find(BLOODMOON_BLAST_RANKS.begin(), BLOODMOON_BLAST_RANKS.end(), id) !=
        BLOODMOON_BLAST_RANKS.end();
}

Player* Bloodmage(Spell* spell)
{
    Player* player = spell->GetCaster()->ToPlayer();
    return player && player->getClass() == CLASS_SON_OF_ARUGAL &&
        spell->GetSpellInfo()->SpellFamilyName == 26 ? player : nullptr;
}

void CopyDamage(Player* player, Unit* target, uint32 id, uint32 damage)
{
    if (!damage)
        return;
    uint32 maximum = uint32(std::nextafter(float(std::numeric_limits<int32>::max()), 0.0f));
    player->CastCustomSpell(id, SPELLVALUE_BASE_POINT0, int32(std::min(damage, maximum)), target, true);
}

class bloodmage_secondary_casts : public AllSpellScript
{
public:
    bloodmage_secondary_casts() : AllSpellScript("bloodmage_secondary_casts",
        {ALLSPELLHOOK_ON_SPELL_CHECK_CAST, ALLSPELLHOOK_ON_BEFORE_EFFECTS, ALLSPELLHOOK_ON_CAST,
            ALLSPELLHOOK_ON_CALCULATED_TARGET, ALLSPELLHOOK_ON_CRIT_CHANCE, ALLSPELLHOOK_ON_HIT_RESULT,
            ALLSPELLHOOK_ON_SUCCESSFUL_INTERRUPT, ALLSPELLHOOK_ON_GLOBAL_COOLDOWN}) { }

    void OnSpellCheckCast(Spell* spell, bool, SpellCastResult& result) override
    {
        Player* player = Bloodmage(spell);
        if (!player || result != SPELL_CAST_OK || spell->IsTriggered() ||
            spell->GetSpellInfo()->Id != SPELL_ANEURYSM)
            return;
        uint32 const spec = GetAscensionActiveSpecialization(player);
        if (spec != 25 && spec != 27 && spec != 99)
            return;
        if (!AscensionPvE::IsPvEInstance(player->FindMap()))
            result = SPELL_FAILED_NOT_HERE;
        else if (Unit* target = spell->m_targets.GetUnitTarget();
                 target && (target->IsPlayer() || target->IsControlledByPlayer() ||
                            target->GetOwnerGUID().IsPlayer()))
            result = SPELL_FAILED_BAD_TARGETS;
    }

    void OnSpellBeforeEffects(Spell* spell, Unit*, SpellInfo const* info) override
    {
        Player* player = Bloodmage(spell);
        if (!player || spell->IsTriggered() || info->StartRecoveryTime != 1500)
            return;
        if (AuraEffect const* howl = player->GetAuraEffect(SPELL_MONSTROUS_HOWL, EFFECT_0, player->GetGUID()))
            if (howl->IsAffectedOnSpell(info))
            {
                int32 overriddenGcd = CalculatePct(int32(info->StartRecoveryTime), 100 + howl->GetAmount());
                spell->SetScriptValue(SPELL_MONSTROUS_HOWL, uint64(std::max(overriddenGcd, 0)));
            }
    }

    void OnSpellGlobalCooldown(Spell* spell, int32& duration) override
    {
        if (!Bloodmage(spell))
            return;
        if (uint64 saved = spell->GetScriptValue(SPELL_MONSTROUS_HOWL))
            duration = std::min(duration, int32(saved));
    }

    void OnSpellSuccessfulInterrupt(Spell* spell, Unit*) override
    {
        Player* player = Bloodmage(spell);
        if (!player || spell->GetSpellInfo()->Id != SPELL_ANEURYSM ||
            spell->GetScriptValue(SPELL_ANEURYSM_HEAL))
            return;
        uint32 const spec = GetAscensionActiveSpecialization(player);
        if (spec == 25 || spec == 27 || spec == 99)
            return;
        spell->SetScriptValue(SPELL_ANEURYSM_HEAL, 1);
        player->CastSpell(player, SPELL_ANEURYSM_HEAL, true);
    }

    void OnSpellCast(Spell* spell, Unit*, SpellInfo const* info, bool) override
    {
        Player* player = Bloodmage(spell);
        if (!player || spell->IsTriggered())
            return;
        if (player->HasAura(SPELL_DARK_ESSENCE) && (IsCursedFormAbility(info) ||
            AscensionBloodmage::GetEmpowerment(info->Id) == AscensionBloodmage::Bloodbolt))
            player->CastSpell(player, SPELL_DARK_ESSENCE_HEAL, true);
        if (IsBloodmoonBlast(info->Id))
            player->CastSpell(player, SPELL_BLOOD_RITUALS_HEAL, true);
        if (RankOf(info->Id, SPELL_VAMPYRS_KISS) && player->HasAura(SPELL_BLACK_HEART))
            player->CastSpell(player, SPELL_BLACK_HEART_ENERGIZE, true);
        if (player->HasAura(SPELL_SHADOW_STRENGTH) && info->Id != SPELL_BLOOD_CRAVING &&
            (info->SpellFamilyFlags[2] & (128u | 2048u | 131072u)))
            player->CastSpell(player, SPELL_SHADOW_STRENGTH_DAMAGE, true);
        if (!player->HasAura(SPELL_NIGHT_HUNTER))
            return;
        if (RankOf(info->Id, SPELL_VEINBURST))
        {
            if (roll_chance_i(40))
                player->RemoveSpellCooldown(info->Id, true);
        }
        else if (AscensionBloodmage::GetEmpowerment(info->Id) == AscensionBloodmage::Bloodbolt &&
            info->PowerType == POWER_RAGE && spell->GetPowerCost() > 0 && roll_chance_i(40))
            player->ModifyPower(POWER_RAGE, spell->GetPowerCost() / 2);
    }

    void OnSpellCritChance(Spell* spell, Unit* target, float& chance) override
    {
        Player* player = Bloodmage(spell);
        if (!player)
            return;
        if (target && RankOf(spell->GetSpellInfo()->Id, SPELL_HEMOBURST) &&
            target->HasAuraState(AURA_STATE_BLEEDING))
            chance = 100;
        if (AuraEffect const* instinct = player->GetAuraEffect(SPELL_KILLER_INSTINCT, EFFECT_0))
            if (instinct->IsAffectedOnSpell(spell->GetSpellInfo()))
                chance += std::min(float(player->GetPower(POWER_RAGE)) * instinct->GetAmount() / 10000.0f,
                    float(instinct->GetMiscValueB()));
    }

    void OnSpellCalculatedTarget(Spell* spell, Unit* target, TargetInfo& hit) override
    {
        Player* player = Bloodmage(spell);
        if (!player || !target || hit.damage <= 0 || hit.missCondition != SPELL_MISS_NONE)
            return;
        uint32 id = spell->GetSpellInfo()->Id;
        if (RankOf(id, SPELL_VEINBURST) && target->HasAuraState(AURA_STATE_BLEEDING))
        {
            hit.damage = uint32(hit.damage * 1.25f);
            hit.damageBeforeTakenMods = uint32(hit.damageBeforeTakenMods * 1.25f);
        }
        if (!spell->IsTriggered() && RankOf(id, SPELL_REAVE))
        {
            uint32 conditions = target->HasAuraState(AURA_STATE_BLEEDING) ? 1 : 0;
            if (target->HealthBelowPct(35))
                conditions |= 2;
            if (!target->HasInArc(float(M_PI), player))
                conditions |= 4;
            spell->SetScriptValue(SPELL_REAVE, conditions);
        }
        if (IsVampiricFang(id))
        {
            int32 pctPerStack = 0;
            if (SpellInfo const* scalar = sSpellMgr->GetSpellInfo(SPELL_VAMPIRIC_FANG_SCALAR))
                pctPerStack = scalar->Effects[EFFECT_2].BasePoints +
                    (scalar->Effects[EFFECT_2].DieSides ? 1 : 0);
            uint32 stacks = 0;
            if (Aura const* thirst = player->GetAura(SPELL_BLOOD_THIRST))
                stacks = thirst->GetStackAmount();
            if (stacks && pctPerStack > 0)
            {
                uint32 maximum =
                    uint32(std::nextafter(float(std::numeric_limits<int32>::max()), 0.0f));
                double mult = 1.0 + double(stacks) * double(pctPerStack) / 100.0;
                hit.damage = uint32(std::min(double(hit.damage) * mult, double(maximum)));
                hit.damageBeforeTakenMods =
                    uint32(std::min(double(hit.damageBeforeTakenMods) * mult, double(maximum)));
            }
        }
    }

    void OnSpellHitResult(Spell* spell, Unit* target, uint8 miss, uint32 damage, uint32, bool) override
    {
        Player* player = Bloodmage(spell);
        if (!player || !target || miss != SPELL_MISS_NONE)
            return;
        SpellInfo const* info = spell->GetSpellInfo();
        if (info->SpellFamilyName == 26 &&
            (info->Id == SPELL_SANGUINE_RUPTURE_DAMAGE || (info->SpellFamilyFlags[1] & 0x2000)))
        {
            if (Aura* sore = target->GetAura(SPELL_BLOODSORES_DEBUFF, player->GetGUID()))
            {
                int32 keepChance = 0;
                if (AuraEffect const* lord = player->GetAuraEffect(SPELL_BLOOD_LORD_R2, EFFECT_0))
                    keepChance = std::abs(lord->GetAmount());
                else if (AuraEffect const* lord = player->GetAuraEffect(SPELL_BLOOD_LORD_R1, EFFECT_0))
                    keepChance = std::abs(lord->GetAmount());
                if (!keepChance || !roll_chance_i(keepChance))
                    sore->Remove();
            }
        }
        if (spell->IsTriggered())
            return;
        uint32 id = info->Id;
        if (target == player && (id == SPELL_CURSED_FORM || id == SPELL_ACCURSED_FORM))
            player->RemoveAurasDueToSpell(SPELL_HEMOTURGY);
        if (target == player || player->IsFriendlyTo(target))
            return;
        if (RankOf(id, SPELL_HEMOBURST) && !spell->GetScriptValue(SPELL_HEMOTURGY))
        {
            spell->SetScriptValue(SPELL_HEMOTURGY, 1);
            player->CastSpell(player, SPELL_HEMOTURGY, true);
        }
        if (RankOf(id, SPELL_ROTCLAW) && !spell->GetScriptValue(SPELL_ROTCLAW_ENERGIZE))
        {
            spell->SetScriptValue(SPELL_ROTCLAW_ENERGIZE, 1);
            player->CastSpell(player, SPELL_ROTCLAW_ENERGIZE, true);
        }
        if (RankOf(id, SPELL_LUNGE) && !spell->GetScriptValue(SPELL_LUNGE_ENERGIZE))
        {
            spell->SetScriptValue(SPELL_LUNGE_ENERGIZE, 1);
            player->CastSpell(player, SPELL_LUNGE_ENERGIZE, true);
        }
        if (IsVampiricFang(id) && !spell->GetScriptValue(SPELL_VAMPIRIC_FANG))
        {
            spell->SetScriptValue(SPELL_VAMPIRIC_FANG, 1);
            Aura const* thirst = player->GetAura(SPELL_BLOOD_THIRST);
            bool extendTransgression = player->HasAura(SPELL_TORTURE) && thirst &&
                thirst->GetStackAmount() >= TORTURE_MINIMUM_THIRST_STACKS;
            player->RemoveAurasDueToSpell(SPELL_BLOOD_THIRST);
            player->RemoveAurasDueToSpell(SPELL_INSATIABLE);
            player->RemoveAurasDueToSpell(SPELL_INSATIABLE_STACK);
            player->RemoveAurasDueToSpell(SPELL_WRETCHED);
            if (extendTransgression)
                player->CastSpell(player, SPELL_TORTURE_DURATION, true);
        }
        if (!damage)
            return;
        if (RankOf(id, SPELL_REAVE) && !spell->GetScriptValue(SPELL_REAVE_BLEED))
        {
            spell->SetScriptValue(SPELL_REAVE_BLEED, 1);
            uint32 conditions = uint32(spell->GetScriptValue(SPELL_REAVE));
            if (conditions & 1)
                CopyDamage(player, target, SPELL_REAVE_BLEED, damage);
            if (conditions & 2)
                CopyDamage(player, target, SPELL_REAVE_EXECUTE, damage);
            if (conditions & 4)
                CopyDamage(player, target, SPELL_REAVE_BACK, damage);
        }
        if ((IsVampiricFang(id) || RankOf(id, SPELL_VAMPIRIC_FANG)) &&
            !spell->GetScriptValue(SPELL_VAMPIRIC_FANG_HEAL))
        {
            spell->SetScriptValue(SPELL_VAMPIRIC_FANG_HEAL, 1);
            uint64 heal = uint64(damage);
            if (SpellInfo const* share = sSpellMgr->GetSpellInfo(SPELL_VAMPIRIC_FANG_SHARE))
            {
                SpellEffectInfo const& effect = share->Effects[EFFECT_0];
                int32 authored = effect.BasePoints + (effect.DieSides ? 1 : 0);
                if (int32 increase = effect.CalcValue(player) - authored; increase > 0)
                    heal += uint64(damage) * uint64(increase) / 100;
            }
            uint32 const maxInt = uint32(std::nextafter(float(std::numeric_limits<int32>::max()), 0.0f));
            int32 const bp = int32(std::min<uint64>(heal, maxInt));
            player->CastCustomSpell(SPELL_VAMPIRIC_FANG_HEAL, SPELLVALUE_BASE_POINT0, bp, player, true);
        }
    }
};

class bloodmage_kiss_periodic : public UnitScript
{
public:
    bloodmage_kiss_periodic() : UnitScript("bloodmage_kiss_periodic", true,
        {UNITHOOK_ON_PERIODIC_DAMAGE_RESULT}) { }

    void OnPeriodicDamageResult(Unit* target, Unit* attacker, uint32 damage, SpellInfo const* spellInfo) override
    {
        if (!target || !attacker || !target->IsAlive() || !damage || !spellInfo)
            return;
        Player* player = attacker->ToPlayer();
        if (!player || player->getClass() != CLASS_SON_OF_ARUGAL || !player->IsAlive() || !player->IsInWorld() ||
            !player->InSamePhase(target) || !player->IsValidAttackTarget(target))
            return;
        if (!(spellInfo->GetSchoolMask() & SPELL_SCHOOL_MASK_SHADOW) ||
            RankOf(spellInfo->Id, SPELL_VAMPYRS_KISS) || spellInfo->Id == SPELL_VAMPYRS_KISS_COPY ||
            spellInfo->Id == SPELL_CURSED_GROUND_BLEED ||
            spellInfo->HasAttribute(SPELL_ATTR3_SUPPRESS_CASTER_PROCS) ||
            spellInfo->IsAffectingArea())
            return;
        for (auto const& pair : target->GetAppliedAuras())
        {
            Aura* aura = pair.second->GetBase();
            if (RankOf(aura->GetId(), SPELL_VAMPYRS_KISS) && aura->GetCasterGUID() == player->GetGUID())
            {
                CopyDamage(player, target, SPELL_VAMPYRS_KISS_COPY, damage / 4);
                return;
            }
        }
    }
};

class bloodmage_secondary_contracts : public GlobalScript
{
public:
    bloodmage_secondary_contracts() : GlobalScript("bloodmage_secondary_contracts",
        {GLOBALHOOK_ON_LOAD_SPELL_CUSTOM_ATTR}) { }

    void OnLoadSpellCustomAttr(SpellInfo* info) override
    {
        if (!info || info->SpellFamilyName != 26)
            return;
        if (info->Id == SPELL_REAVE || (info->Id >= 802463 && info->Id <= 802469))
            info->AscensionFlatAfterWeaponPercent = true;
        if (info->Id == SPELL_REAVE_BLEED || info->Id == SPELL_REAVE_EXECUTE || info->Id == SPELL_REAVE_BACK ||
            info->Id == SPELL_VAMPYRS_KISS_COPY)
        {
            info->AttributesEx2 |= SPELL_ATTR2_CANT_CRIT;
            info->AttributesEx3 |= SPELL_ATTR3_IGNORE_CASTER_MODIFIERS;
            info->AttributesEx4 |= SPELL_ATTR4_IGNORE_DAMAGE_TAKEN_MODIFIERS;
            info->AscensionInheritsResolvedAmount = true;
            info->AscensionInheritsPowerScaling = true;
            info->Effects[EFFECT_0].BonusMultiplier = 0.0f;
            if (info->Id == SPELL_VAMPYRS_KISS_COPY)
                info->AttributesEx3 |= SPELL_ATTR3_SUPPRESS_CASTER_PROCS;
        }
        if (info->Id == SPELL_CURSED_BLOOD)
        {
            info->Effects[EFFECT_1].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ENEMY);
            info->AttributesCu |= SPELL_ATTR0_CU_NEGATIVE_EFF1;
        }
        if (info->Id == SPELL_CURSED_BLOOD_DAMAGE)
            info->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ENEMY);
        if (info->Id == SPELL_THIRST_FOR_BLOOD &&
            info->Effects[EFFECT_0].ApplyAuraName == SPELL_AURA_DUMMY && info->Effects[EFFECT_0].Amplitude)
            info->Effects[EFFECT_0].ApplyAuraName = SPELL_AURA_PERIODIC_DUMMY;
        if (info->Id == SPELL_ACCURSED_FORM)
            info->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_MOUNT;
    }
};

class aura_ascension_bloodmage_thirst_for_blood : public AuraScript
{
    PrepareAuraScript(aura_ascension_bloodmage_thirst_for_blood);

    bool Validate(SpellInfo const*) override { return ValidateSpellInfo({SPELL_SATED, SPELL_RAVENOUS}); }

    void Evaluate(AuraEffect const*)
    {
        Player* player = GetTarget() ? GetTarget()->ToPlayer() : nullptr;
        if (!player || player->getClass() != CLASS_SON_OF_ARUGAL || !player->IsAlive())
            return;
        Aura const* thirst = player->GetAura(SPELL_BLOOD_THIRST);
        uint32 stacks = thirst ? thirst->GetStackAmount() : 0;
        uint32 wanted = !stacks ? 0u : stacks <= 5 ? uint32(SPELL_SATED) : uint32(SPELL_RAVENOUS);
        for (uint32 id : {uint32(SPELL_SATED), uint32(SPELL_RAVENOUS)})
            if (id != wanted)
                player->RemoveAurasDueToSpell(id, player->GetGUID());
        if (!wanted)
            return;
        if (Aura* tier = player->GetAura(wanted, player->GetGUID()))
            tier->RefreshDuration();
        else
            player->CastSpell(player, wanted, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(aura_ascension_bloodmage_thirst_for_blood::Evaluate,
            EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
    }
};

class spell_ascension_dark_essence : public SpellScript
{
    PrepareSpellScript(spell_ascension_dark_essence);

    void Select(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* object)
        {
            Unit* target = object ? object->ToUnit() : nullptr;
            return !target || !target->HasAura(SPELL_BLOOD_RITUALS);
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_ascension_dark_essence::Select,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ALLY);
    }
};

class spell_ascension_blood_rituals_heal : public SpellScript
{
    PrepareSpellScript(spell_ascension_blood_rituals_heal);

    void Select(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* object)
        {
            Unit* target = object ? object->ToUnit() : nullptr;
            return !target || !target->HasAura(SPELL_BLOOD_RITUALS);
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_ascension_blood_rituals_heal::Select,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ALLY);
    }
};

class spell_ascension_blood_feast_corpses : public SpellScript
{
    PrepareSpellScript(spell_ascension_blood_feast_corpses);

    void Select(std::list<WorldObject*>& targets)
    {
        Unit* caster = GetCaster();
        targets.remove_if([caster](WorldObject* object)
        {
            Unit* target = object ? object->ToUnit() : nullptr;
            return !target || target->IsAlive() || target == caster || caster->IsFriendlyTo(target);
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_ascension_blood_feast_corpses::Select,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ENTRY);
    }
};

class spell_ascension_blood_feast_drain : public SpellScript
{
    PrepareSpellScript(spell_ascension_blood_feast_drain);

    bool Validate(SpellInfo const*) override { return ValidateSpellInfo({SPELL_BLOOD_FEAST_RESTORE}); }

    void Drain(SpellEffIndex)
    {
        Player* player = GetCaster()->ToPlayer();
        Unit* corpse = GetHitUnit();
        if (player && player->getClass() == CLASS_SON_OF_ARUGAL && player->IsAlive() && !player->IsInCombat() &&
            corpse && !corpse->IsAlive() && corpse != player && !player->IsFriendlyTo(corpse))
            player->CastSpell(player, SPELL_BLOOD_FEAST_RESTORE, true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_ascension_blood_feast_drain::Drain, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

class spell_ascension_bloodmage_blood_craving : public SpellScript
{
    PrepareSpellScript(spell_ascension_bloodmage_blood_craving);

    void MissingRage(SpellEffIndex index)
    {
        PreventHitDefaultEffect(index);
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        int32 misc = GetSpellInfo()->Effects[index].MiscValue;
        if (!caster || !target || !target->IsAlive() || misc < 0 || misc >= int32(MAX_POWERS))
            return;
        Powers power = Powers(misc);
        if (target->IsPlayer() && !target->CanReceivePowerFromSpell(power))
            return;
        uint32 maximum = target->GetMaxPower(power);
        uint32 current = target->GetPower(power);
        if (maximum <= current)
            return;
        if (uint32 gain = CalculatePct(maximum - current, GetEffectValue()))
            caster->EnergizeBySpell(target, GetSpellInfo()->Id, gain, power);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_ascension_bloodmage_blood_craving::MissingRage,
            EFFECT_1, SPELL_EFFECT_ENERGIZE_PCT);
    }
};
constexpr uint32 WavesOfBloodHeal = 807652;

class aura_ascension_waves_of_blood : public AuraScript
{
    PrepareAuraScript(aura_ascension_waves_of_blood);

    bool Validate(SpellInfo const*) override { return ValidateSpellInfo({WavesOfBloodHeal}); }

    bool Check(ProcEventInfo& event)
    {
        Unit* player = GetTarget();
        DamageInfo const* damage = event.GetDamageInfo();
        return player->IsPlayer() && player->getClass() == CLASS_SON_OF_ARUGAL && player->IsAlive() &&
            player->IsInWorld() && event.GetActor() == player && damage && damage->GetDamage();
    }

    void Proc(AuraEffect const* effect, ProcEventInfo& event)
    {
        PreventDefaultAction();
        uint64 amount = uint64(event.GetDamageInfo()->GetDamage()) * std::clamp(effect->GetAmount(), 0, 100) / 100;
        if (!amount)
            return;
        GetTarget()->CastCustomSpell(WavesOfBloodHeal, SPELLVALUE_BASE_POINT0,
            int32(std::min<uint64>(amount, std::numeric_limits<int32>::max())), GetTarget(), TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_ascension_waves_of_blood::Check);
        OnEffectProc += AuraEffectProcFn(aura_ascension_waves_of_blood::Proc, EFFECT_0, AuraType(354));
    }
};

constexpr uint32 SPELL_HEMAL_EXCISION = 803681;
constexpr uint32 SPELL_EXCISION = 803733;
constexpr uint32 SPELL_HEMAL_EXCISION_WINDOW = 803734;

struct SiphonedCurse
{
    uint32 spellId;
    ObjectGuid caster;
    int32 duration;
    uint8 stacks;
};

std::unordered_map<ObjectGuid, std::vector<SiphonedCurse>> siphonedCurses;

class spell_ascension_bloodmage_hemal_excision : public SpellScript
{
    PrepareSpellScript(spell_ascension_bloodmage_hemal_excision);

    bool Validate(SpellInfo const*) override { return ValidateSpellInfo({SPELL_HEMAL_EXCISION_WINDOW}); }

    void Capture(SpellMissInfo missInfo)
    {
        _candidates.clear();
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (missInfo != SPELL_MISS_NONE || !caster || !target)
            return;
        DispelChargesList dispellable;
        target->GetDispellableAuraList(caster, SpellInfo::GetDispelMask(DISPEL_CURSE), dispellable,
            GetSpellInfo());
        for (auto const& pair : dispellable)
            if (Aura const* aura = pair.first)
                _candidates.push_back({aura->GetId(), aura->GetCasterGUID(), aura->GetDuration(),
                    aura->GetStackAmount()});
    }

    void Siphon()
    {
        Player* player = GetCaster() ? GetCaster()->ToPlayer() : nullptr;
        Unit* target = GetHitUnit();
        if (!player || !target || _candidates.empty())
            return;
        std::vector<SiphonedCurse> taken;
        for (SiphonedCurse const& curse : _candidates)
            if (!target->GetAura(curse.spellId, curse.caster))
                taken.push_back(curse);
        if (taken.empty())
            return;
        siphonedCurses[player->GetGUID()] = taken;
        player->CastSpell(player, SPELL_HEMAL_EXCISION_WINDOW, true);
    }

    void Register() override
    {
        BeforeHit += BeforeSpellHitFn(spell_ascension_bloodmage_hemal_excision::Capture);
        AfterHit += SpellHitFn(spell_ascension_bloodmage_hemal_excision::Siphon);
    }

    std::vector<SiphonedCurse> _candidates;
};

class aura_ascension_bloodmage_hemal_excision : public AuraScript
{
    PrepareAuraScript(aura_ascension_bloodmage_hemal_excision);

    bool Validate(SpellInfo const*) override { return ValidateSpellInfo({SPELL_EXCISION}); }

    void Offer(AuraEffect const*, AuraEffectHandleModes)
    {
        Player* player = GetTarget() ? GetTarget()->ToPlayer() : nullptr;
        if (!player)
            return;
        if (player->GetSpellMap().find(SPELL_EXCISION) == player->GetSpellMap().end())
            player->learnSpell(SPELL_EXCISION, true);
        player->SetTemporarySpellReplacement(SPELL_HEMAL_EXCISION, SPELL_EXCISION);
    }

    void Withdraw(AuraEffect const*, AuraEffectHandleModes)
    {
        Player* player = GetTarget() ? GetTarget()->ToPlayer() : nullptr;
        if (!player)
            return;
        player->SetTemporarySpellReplacement(SPELL_HEMAL_EXCISION, 0);
        if (player->GetSpellMap().find(SPELL_EXCISION) != player->GetSpellMap().end())
            player->removeSpell(SPELL_EXCISION, SPEC_MASK_ALL, true);
        siphonedCurses.erase(player->GetGUID());
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(aura_ascension_bloodmage_hemal_excision::Offer,
            EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(aura_ascension_bloodmage_hemal_excision::Withdraw,
            EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

class spell_ascension_bloodmage_excision : public SpellScript
{
    PrepareSpellScript(spell_ascension_bloodmage_excision);

    bool Validate(SpellInfo const*) override { return ValidateSpellInfo({SPELL_HEMAL_EXCISION_WINDOW}); }

    SpellCastResult CheckWindow()
    {
        Player* player = GetCaster() ? GetCaster()->ToPlayer() : nullptr;
        if (!player || !player->HasAura(SPELL_HEMAL_EXCISION_WINDOW, player->GetGUID()))
            return SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;
        auto itr = siphonedCurses.find(player->GetGUID());
        return itr != siphonedCurses.end() && !itr->second.empty() ?
            SPELL_CAST_OK : SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;
    }

    void Place(SpellEffIndex)
    {
        Player* player = GetCaster() ? GetCaster()->ToPlayer() : nullptr;
        Unit* target = GetHitUnit();
        if (!player || !target)
            return;
        auto itr = siphonedCurses.find(player->GetGUID());
        if (itr == siphonedCurses.end())
            return;
        for (SiphonedCurse const& curse : itr->second)
            if (Aura* aura = player->AddAura(curse.spellId, target))
            {
                if (curse.stacks > 1)
                    aura->SetStackAmount(curse.stacks);
                if (curse.duration > 0)
                    aura->SetDuration(curse.duration);
            }
        siphonedCurses.erase(itr);
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_ascension_bloodmage_excision::CheckWindow);
        OnEffectHitTarget += SpellEffectFn(spell_ascension_bloodmage_excision::Place,
            EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

void SyncRunningWildJourneyman(Player* player)
{
    bool const wanted = player->HasSpell(SPELL_RUNNING_WILD) &&
        player->GetBaseSkillValue(SKILL_RIDING) >= RIDING_SKILL_JOURNEYMAN;
    bool const journeyman = player->HasSpell(SPELL_RUNNING_WILD_JOURNEYMAN);
    if (wanted && !journeyman)
        player->learnSpell(SPELL_RUNNING_WILD_JOURNEYMAN);
    else if (!wanted && journeyman)
        player->removeSpell(SPELL_RUNNING_WILD_JOURNEYMAN, SPEC_MASK_ALL, false);

    if (AuraEffect* speed = player->GetAuraEffect(SPELL_RUNNING_WILD, EFFECT_0))
        speed->RecalculateAmount();
}

class bloodmage_running_wild_journeyman : public PlayerScript
{
public:
    bloodmage_running_wild_journeyman() : PlayerScript("bloodmage_running_wild_journeyman",
        {PLAYERHOOK_ON_LOGIN, PLAYERHOOK_ON_LEARN_SPELL, PLAYERHOOK_ON_FORGOT_SPELL, PLAYERHOOK_ON_SET_SKILL,
        PLAYERHOOK_ON_MAP_CHANGED}) { }

    void OnPlayerLogin(Player* player) override { SyncRunningWildJourneyman(player); }

    void OnPlayerMapChanged(Player* player) override { SyncRunningWildJourneyman(player); }

    void OnPlayerLearnSpell(Player* player, uint32 spell) override
    {
        if (spell == SPELL_RUNNING_WILD)
            SyncRunningWildJourneyman(player);
    }

    void OnPlayerForgotSpell(Player* player, uint32 spell) override
    {
        if (spell == SPELL_RUNNING_WILD)
            SyncRunningWildJourneyman(player);
    }

    void OnPlayerSetSkill(Player* player, uint32 skill, uint32, uint32, uint32, uint32) override
    {
        if (skill == SKILL_RIDING && player->IsInWorld())
            SyncRunningWildJourneyman(player);
    }
};

constexpr uint32 RunningWildTransformKit = 14140;

class bloodmage_running_wild_transform_visual : public UnitScript
{
public:
    bloodmage_running_wild_transform_visual() : UnitScript("bloodmage_running_wild_transform_visual", true,
        {UNITHOOK_ON_AURA_APPLY}) { }

    void OnAuraApply(Unit* unit, Aura* aura) override
    {
        if (aura->GetId() == SPELL_RUNNING_WILD)
            unit->SendPlaySpellVisual(RunningWildTransformKit);
    }
};

constexpr std::array<uint32, 3> BattlegroundFlagAuras = {23333, 23335, 34976};

class bloodmage_running_wild_flag_carrier : public UnitScript
{
public:
    bloodmage_running_wild_flag_carrier() : UnitScript("bloodmage_running_wild_flag_carrier", true,
        {UNITHOOK_ON_AURA_APPLY}) { }

    void OnAuraApply(Unit* unit, Aura* aura) override
    {
        if (!unit->IsPlayer())
            return;
        if (aura->GetId() == SPELL_RUNNING_WILD)
        {
            for (uint32 flag : BattlegroundFlagAuras)
                unit->RemoveAurasDueToSpell(flag);
        }
        else if (std::find(BattlegroundFlagAuras.begin(), BattlegroundFlagAuras.end(), aura->GetId()) !=
            BattlegroundFlagAuras.end())
            unit->RemoveAurasDueToSpell(SPELL_RUNNING_WILD);
    }
};

constexpr uint32 FemaleWorgenDisplay = 142818;
constexpr uint8 FemaleWorgenHiddenSlots[] = {EQUIPMENT_SLOT_HEAD, EQUIPMENT_SLOT_WAIST};

bool ShowsFemaleWorgen(Player const* player)
{
    return player->GetDisplayId() == FemaleWorgenDisplay;
}

void HideFemaleWorgenSlots(Player* player)
{
    for (uint8 slot : FemaleWorgenHiddenSlots)
    {
        player->SetUInt32Value(PLAYER_VISIBLE_ITEM_1_ENTRYID + slot * 2, 0);
        player->SetUInt32Value(PLAYER_VISIBLE_ITEM_1_ENCHANTMENT + slot * 2, 0);
    }
}

class aura_ascension_bloodmage_female_worgen : public AuraScript
{
    PrepareAuraScript(aura_ascension_bloodmage_female_worgen);

    static bool IsNativelyFemale(Player const* player)
    {
        return player->GetByteValue(PLAYER_BYTES_3, PLAYER_BYTES_3_OFFSET_GENDER) == GENDER_FEMALE;
    }

    void Apply(AuraEffect const*, AuraEffectHandleModes)
    {
        Player* player = GetTarget()->ToPlayer();
        if (!player || !IsNativelyFemale(player) || player->getTransForm() != GetId())
            return;
        player->SetDisplayId(FemaleWorgenDisplay);
        HideFemaleWorgenSlots(player);
    }

    void Remove(AuraEffect const*, AuraEffectHandleModes)
    {
        Player* player = GetTarget()->ToPlayer();
        if (player && IsNativelyFemale(player) && !ShowsFemaleWorgen(player))
            for (uint8 slot : FemaleWorgenHiddenSlots)
                player->SetVisibleItemSlot(slot,
                    player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot));
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(aura_ascension_bloodmage_female_worgen::Apply, EFFECT_ALL,
            SPELL_AURA_TRANSFORM, AURA_EFFECT_HANDLE_SEND_FOR_CLIENT_MASK);
        AfterEffectRemove += AuraEffectRemoveFn(aura_ascension_bloodmage_female_worgen::Remove, EFFECT_ALL,
            SPELL_AURA_TRANSFORM, AURA_EFFECT_HANDLE_SEND_FOR_CLIENT_MASK);
    }
};

class bloodmage_female_worgen_helm : public PlayerScript
{
public:
    bloodmage_female_worgen_helm() : PlayerScript("bloodmage_female_worgen_helm",
        {PLAYERHOOK_ON_AFTER_SET_VISIBLE_ITEM_SLOT}) { }

    void OnPlayerAfterSetVisibleItemSlot(Player* player, uint8 slot, Item*) override
    {
        if (player && (slot == EQUIPMENT_SLOT_HEAD || slot == EQUIPMENT_SLOT_WAIST) && ShowsFemaleWorgen(player))
            HideFemaleWorgenSlots(player);
    }
};

class spell_ascension_bloodmage_dark_liturgy : public SpellScript
{
    PrepareSpellScript(spell_ascension_bloodmage_dark_liturgy);

    void PrioritizePlayers(std::list<WorldObject*>& targets)
    {
        if (targets.empty())
            return;

        if (_hasSelection)
        {
            targets.remove_if([this](WorldObject* obj)
            {
                return !obj || !_selectedGuids.contains(obj->GetGUID());
            });
            return;
        }

        uint32 maxTargets = GetSpellValue()->MaxAffectedTargets;
        if (!maxTargets)
            return;

        if (Unit* caster = GetCaster())
        {
            int32 limit = int32(maxTargets) +
                caster->GetTotalAuraModifierByAffectMask(SPELL_AURA_MOD_MAX_AFFECTED_TARGETS, GetSpellInfo());
            if (limit <= 0)
            {
                _hasSelection = true;
                targets.clear();
                return;
            }
            maxTargets = uint32(limit);
            if (Player* modOwner = caster->GetSpellModOwner())
                modOwner->ApplySpellMod(GetSpellInfo()->Id, SPELLMOD_MAX_TARGETS, maxTargets, GetSpell());
        }
        if (!maxTargets)
        {
            _hasSelection = true;
            targets.clear();
            return;
        }

        _hasSelection = true;
        if (targets.size() <= maxTargets)
        {
            for (WorldObject* obj : targets)
                if (obj)
                    _selectedGuids.insert(obj->GetGUID());
            return;
        }

        AscensionSmartHeal::SelectTargets(targets, maxTargets, AscensionSmartHeal::TieBreak::Random,
            GetExplTargetUnit());
        for (WorldObject* obj : targets)
            if (obj)
                _selectedGuids.insert(obj->GetGUID());
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(
            spell_ascension_bloodmage_dark_liturgy::PrioritizePlayers, EFFECT_ALL, TARGET_UNIT_DEST_AREA_ALLY);
    }

    bool _hasSelection = false;
    std::unordered_set<ObjectGuid> _selectedGuids;
};

class aura_ascension_bloodmage_shadow_colony : public AuraScript
{
    PrepareAuraScript(aura_ascension_bloodmage_shadow_colony);

    bool Check(Unit* target)
    {
        return target && target->IsPlayer();
    }

    void CallTheDarkwing(AuraEffect const* aurEff, ProcEventInfo& eventInfo)
    {
        PreventDefaultAction();

        Unit* ally = GetTarget();
        Unit* enemy = eventInfo.GetActor();
        if (!ally || !enemy)
            return;

        ally->CastSpell(enemy, SPELL_CALL_OF_THE_DARKWING, TRIGGERED_FULL_MASK, nullptr, aurEff, ally->GetGUID());
        RedirectThreat(aurEff, ally, enemy);
    }

    void RedirectThreat(AuraEffect const* aurEff, Unit* ally, Unit* enemy)
    {
        Unit* bloodmage = ObjectAccessor::GetUnit(*ally, aurEff->GetCasterGUID());
        if (!bloodmage || bloodmage == ally || !bloodmage->IsAlive() || !enemy->IsValidAttackTarget(bloodmage))
            return;

        if (ally->GetHealthPct() >= bloodmage->GetHealthPct())
            return;

        float threat = float(bloodmage->GetLevel()) * 10.0f;
        float const allyThreat = enemy->GetThreatMgr().GetThreat(ally);
        if (allyThreat > 0.0f)
        {
            enemy->GetThreatMgr().ModifyThreatByPercent(ally, -50);
            threat += allyThreat * 0.5f;
        }

        enemy->GetThreatMgr().AddThreat(bloodmage, threat, GetSpellInfo(), true, true);
    }

    void Register() override
    {
        DoCheckAreaTarget += AuraCheckAreaTargetFn(aura_ascension_bloodmage_shadow_colony::Check);
        OnEffectProc += AuraEffectProcFn(aura_ascension_bloodmage_shadow_colony::CallTheDarkwing, EFFECT_0,
            SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};
}

void AddSC_AscensionBloodmageSecondary()
{
    RegisterSpellScript(aura_ascension_bloodmage_shadow_colony);
    RegisterSpellScript(aura_ascension_bloodmage_female_worgen);
    RegisterSpellScript(spell_ascension_bloodmage_dark_liturgy);
    new bloodmage_female_worgen_helm();
    RegisterSpellScript(spell_ascension_bloodmage_bloodfang_bite);
    RegisterSpellScript(aura_ascension_bloodmage_bite_wound);
    RegisterSpellScript(aura_ascension_bloodmage_sacrificial_rite);
    RegisterSpellScript(aura_ascension_bloodmage_sacrificial_rite_cursed_blood);
    new bloodmage_secondary_casts();
    new bloodmage_kiss_periodic();
    new bloodmage_secondary_contracts();
    RegisterSpellScript(spell_ascension_blood_rituals_heal);
    RegisterSpellScript(spell_ascension_blood_feast_corpses);
    RegisterSpellScript(spell_ascension_blood_feast_drain);
    RegisterSpellScript(spell_ascension_bloodmage_blood_craving);
    RegisterSpellScript(aura_ascension_bloodmage_thirst_for_blood);
    RegisterSpellScript(spell_ascension_dark_essence);
    RegisterSpellScript(aura_ascension_waves_of_blood);
    RegisterSpellScript(spell_ascension_bloodmage_hemal_excision);
    RegisterSpellScript(aura_ascension_bloodmage_hemal_excision);
    RegisterSpellScript(spell_ascension_bloodmage_excision);
    new bloodmage_running_wild_journeyman();
    new bloodmage_running_wild_transform_visual();
    new bloodmage_running_wild_flag_carrier();
}
