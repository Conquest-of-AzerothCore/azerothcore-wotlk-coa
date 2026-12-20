/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "AscensionClientSpellPatches.h"
#include "AscensionPooledVitality.h"
#include "AscensionRealmClock.h"
#include "DBCStores.h"
#include "DisableMgr.h"
#include "DynamicObject.h"
#include "GameTime.h"
#include "Group.h"
#include "Log.h"
#include "Map.h"
#include "MapCollisionData.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "PathGenerator.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellScript.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "TemporarySummon.h"
#include "ThreatManager.h"
#include "Timer.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <list>
#include <utility>
#include <limits>
#include <mutex>
#include <unordered_map>
#include <vector>

namespace
{
enum BloodmageTalentSpells : uint32
{
    SPELL_LIQUIFY = 806310,
    SPELL_VAMPIRIC_POOLS = 504088,
    SPELL_VAMPIRIC_POOLS_LEECH = 806311,
    SPELL_DARKCASTING = 712383,
    SPELL_BLOOD_TEAR_SPAWN = 712417,
    SPELL_ACCURSED_FORM = 562572,
    SPELL_SANGUINE_SCRIPTURE = 804851,
    SPELL_SANGUINE_SCRIPTURE_BUFF = 504264,
    SPELL_CURSED_FORM_REQUIREMENT = 525031,
    SPELL_CURSED_FORM_REQUIREMENT_2 = 524861,
    SPELL_BLOODMOON_POWER = 801961,
    SPELL_ETERNAL_CURSE = 800157,
    SPELL_ETERNAL_CURSE_ARMOR = 804320,
    SPELL_ETERNAL_CURSE_TANK_STANCE = 807736,
    SPELL_BLOOD_SHIELD = 504296,
    SPELL_COAGULATION_DISPEL = 504102,
    SPELL_DARK_MARK = 705731,
    SPELL_DARK_MARK_AURA = 707375,
    SPELL_TERRORIZER = 806210,
    SPELL_ENDURING = 300585,
    SPELL_CLOTTING = 704115,
    SPELL_ADRENALINE_BOOST = 680675,
    SPELL_BLOOD_PLAGUE = 575335,
    SPELL_APPETITE_FOR_BLOOD = 560479,
    SPELL_DARK_SIGIL = 560535,
    SPELL_BLOODLORDS_CURSE = 707449,
    SPELL_BLOOD_MOON = 707623,
    SPELL_BLOOD_MOON_HEAL = 572786,
    SPELL_APOTHEOSIS = 804195,
    SPELL_DARK_FEAST = 804203,
    SPELL_APOTHEOSIS_HEAL = 807857,
    SPELL_DARK_FEAST_HEAL = 807934,
    SPELL_CURSED_BLOOD = 707435,
    SPELL_CURSED_BLOOD_RUPTURE = 707708,
    SPELL_BLOODSURGE = 553267,
    SPELL_BLOODCHASER = 523721,
    SPELL_BLOOD_BOND_REWARD = 505325,
    SPELL_BLOOD_BOND_SPEED = 505169,
    SPELL_GORE_TOME = 807788,
    SPELL_GORE_TOME_WINDOW = 808014,
    SPELL_ONE_MANS_CURSE = 680661,
    SPELL_ONE_MANS_CURSE_HEAL = 680662,
    SPELL_BLOOD_CONSTRUCTOR = 561196,
    SPELL_THIRST = 706613,
    SPELL_THIRST_ANIMATED_BLOOD = 300796,
    SPELL_BLOOD_STRIKE = 589023,
    SPELL_ANIMATED_BLOOD_LEECH = 504711,
    SPELL_CRIMSON_EXPEDITION = 523727,
    SPELL_SANGUINE_SCION = 807292,
    SPELL_BLOOD_RUNS_COLD = 560257,
    SPELL_CURSED_GROUND = 561195,
    SPELL_BLOOD_SCENT = 804223,
    SPELL_BLOOD_SCENT_LEECH = 807300,
    SPELL_ATHERANNS_ANGUISH = 680680,
    SPELL_ATHERANNS_ANGUISH_EXPLOSION = 680681,
    SPELL_NIGHT_STALKER_BUFF = 808013,
    SPELL_TRANSGRESSION = 801076,
    SPELL_TRANSGRESSION_VAMPIRIC_FANG = 803551,
    SPELL_TRANSGRESSION_SPIRIT_POWER = 801102,
    SPELL_CRIMSON_TERROR = 560073,
    SPELL_VAMPIRIC_FEAST = 804934,
    SPELL_CARDIAC_ARREST_LEECH = 806946,
    SPELL_BLOOD_ORB_PERIODIC = 712418,
    SPELL_BLOOD_ORB_CDR = 712385,
    SPELL_SANGUINE_ESSENCE = 680692,
    SPELL_SANGUINE_ESSENCE_HEAL = 680693,
    SPELL_SANGUINE_ESSENCE_DAMAGE = 681399,
    SPELL_NIGHTMARE_TALENT = 300226,
    SPELL_NIGHTMARE_BUFF = 301273,
    SPELL_NIGHTMARE_SELF_DAMAGE = 704257,
    SPELL_BLOOD_VEIL = 504263,
    SPELL_HUNTER_AND_HUNTED = 807487,
    SPELL_DARK_EMBRACE = 804854,
    SPELL_BLOODGALE = 681310,
    SPELL_INFUSE = 681403,
    SPELL_INFUSE_UNLEASH = 681404,
    SPELL_DARK_FRENZY = 704644,
    SPELL_DARK_FRENZY_GCD = 804845,
    SPELL_CRIMSON_SCION_INSTANT = 806425,
    SPELL_SATURATING_SUTURES_COST = 504137,
    SPELL_TALDARAMS_TORMENT_ENERGIZE_RAGE = 582765,
    SPELL_THE_COUNCIL_ASSEMBLED = 504103,
    SPELL_ATHERANNS_ACUITY = 504105,
    SPELL_RED_THIRST = 520493,
    SPELL_SANGUINE_RUPTURE_ENERGIZE = 802496,
    SPELL_CURSED_GROUND_BLEED = 561303,
    SPELL_BLOOD_BURST = 803326,
    SPELL_HEMATOMA = 803392,
    SPELL_ULTRA_INSTINCT = 704654,
    SPELL_ULTRA_INSTINCT_BUFF = 504166,
    SPELL_CORRUPTED_BLOOD_DEBUFF = 532623,
    SPELL_FINAL_EMBRACE = 524865,
    SPELL_FINAL_EMBRACE_SHAPESHIFT = 525047,
    SPELL_CRIMSON_MAW = 803388,
    SPELL_ACCURSED_FORM_AGILITY = 804699,
    SPELL_BLOOD_BOND = 504627,
    SPELL_BLOODWELL_ERUPTION = 560072,
    SPELL_HEART_RUPTURER = 680685,
    SPELL_DARKFALLEN_LAMENT = 680828,
    SPELL_DARKFALLEN_LAMENT_HEAL = 524180,
    SPELL_THE_CUP_RUNNETH_OVER = 807544,
    SPELL_GORE_BARRAGE = 807345,
    SPELL_DARK_BLOOD_RANK_1 = 804807,
    SPELL_DARK_BLOOD_RANK_2 = 807919,
    SPELL_FEARMONGER = 501132,
    SPELL_SHADOW_VIGIL = 806182,
    SPELL_AORTIC_AEGIS = 806274,
    SPELL_BLOOD_TRAIL = 804857,
    SPELL_TRAIL_OF_BLOOD = 804859,
    SPELL_ANIMATED_BLOOD_HEAL = 592015,
    SPELL_BLOOD_MARK = 707624,
    SPELL_BLOOD_MARK_AURA = 707625,
    SPELL_BLOOD_HOWL = 800782,
    SPELL_BLOOD_FEAST = 706605,
    SPELL_ARTERIAL_BIND = 681077,
    SPELL_LIFES_ESSENCE = 520312,
    SPELL_MORTAL_WOUNDS_BLEED = 504291
};

constexpr uint32 NPC_BLOOD_WORM = 325301;
constexpr uint32 NPC_BLOOD_ORB = 315303;
constexpr char const* BloodgaleArmedKey = "bloodmage_bloodgale_armed";

struct BloodgaleArmedState : public DataMap::Base
{
    bool Armed = false;
};
constexpr int32 AtherannsAnguishPercent = 30;
constexpr uint32 AtherannsAnguishScale = 100;
constexpr uint32 CardiacArrestDamagePercent = 50;

constexpr uint32 InfuseAccumulationPercent = 10;
constexpr uint32 InfuseDamageCapMultiplier = 3;
constexpr uint32 InfusePoolScale = 100;
constexpr uint32 InfuseRemainderScriptValue = SPELL_INFUSE_UNLEASH;

bool HasCursedForm(Player const* player, Aura const* ignored = nullptr);

void SyncDarkFrenzy(Player* player)
{
    if (!player || !player->IsAlive() || !player->IsInWorld() || !player->HasAura(SPELL_DARK_FRENZY))
        return;

    if (HasCursedForm(player))
    {
        if (!player->HasAura(SPELL_DARK_FRENZY_GCD))
            player->CastSpell(player, SPELL_DARK_FRENZY_GCD, true);
    }
    else
        player->RemoveAurasDueToSpell(SPELL_DARK_FRENZY_GCD);
}

constexpr uint32 SanguineRuptureMinimumTargets = 5;

constexpr uint32 BloodboltClassMask1 = 0x00020000;
constexpr uint32 SanguineRuptureDamageClassMask1 = 0x00200000;
constexpr uint32 AcuityConsumerClassMask0 = 0x00060000;
constexpr int32 AscensionBloodmageBonusMultiplierMod = 40;
constexpr int32 ShapeshiftFormCursed = 57;
constexpr uint32 DarkfallenLamentMaxTargets = 12;
constexpr uint32 BloodBondThreatRedirectPercent = 10;
constexpr float AorticAegisRange = 45.0f;
constexpr int32 UltraInstinctDurationCutMs = 1000;

enum AscensionRawCombatSelector : int32
{
    RAW_MASKED_CRIT = 20000,
    RAW_MASKED_CRIT_DAMAGE = 20001,
    RAW_CREATURE_DAMAGE = 20014
};

constexpr uint32 AnimatedBloodSummons[] = {325301, 335301, 315301};

constexpr uint32 CursedForms[] = {562572, 562720, 680692, 800157, 801076, 524865};
constexpr uint32 MortalAbilityForms[] = {680692, 801076};

constexpr float BloodVeilSpiritScale = 1.5f;
constexpr float BloodVeilAttackPowerScale = 0.75f;
constexpr uint32 BloodVeilRanks[] = {504263, 572277, 572278, 572279};
constexpr uint32 SlaughterhouseOfferingRanks[] = {1108459, 1108463, 1108493};
constexpr uint32 BloodfangBiteRanks[] = {800156, 501695, 501696, 501697, 503613, 503614, 503615, 572549, 572550, 572551};
constexpr uint32 VampyrBiteRanks[] = {801563, 801564, 803581, 803582, 803583, 803584, 803585, 803586, 803587};

bool IsCursedForm(uint32 id)
{
    return std::find(std::begin(CursedForms), std::end(CursedForms), id) != std::end(CursedForms);
}

bool IsInCursedForm(Unit const* target)
{
    if (!target)
        return false;
    if (target->HasAura(SPELL_CURSED_FORM_REQUIREMENT) ||
        target->HasAura(SPELL_CURSED_FORM_REQUIREMENT_2) ||
        target->HasAura(SPELL_FINAL_EMBRACE_SHAPESHIFT))
        return true;
    for (uint32 id : CursedForms)
        if (target->HasAura(id))
            return true;
    return false;
}

bool IsBloodVeilRank(uint32 id)
{
    return std::find(std::begin(BloodVeilRanks), std::end(BloodVeilRanks), id) != std::end(BloodVeilRanks);
}

bool IsSlaughterhouseOfferingRank(uint32 id)
{
    return std::find(std::begin(SlaughterhouseOfferingRanks), std::end(SlaughterhouseOfferingRanks), id) !=
        std::end(SlaughterhouseOfferingRanks);
}

void CarrySpellModifier(SpellEffectInfo& carrier, SpellEffectInfo const& modifier)
{
    if (!carrier.Effect)
    {
        carrier.Effect = SPELL_EFFECT_APPLY_AURA;
        carrier.TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
    }
    carrier.ApplyAuraName = modifier.ApplyAuraName;
    carrier.MiscValue = modifier.MiscValue;
    carrier.BasePoints = modifier.BasePoints;
    carrier.DieSides = modifier.DieSides;
    carrier.RealPointsPerLevel = modifier.RealPointsPerLevel;
    carrier.SpellClassMask = modifier.SpellClassMask;
}

void CarryEmpoweredModifier(SpellInfo* indicator, SpellEffIndex slot, uint32 empoweredSpell, SpellModOp op)
{
    SpellEffectInfo& carrier = indicator->Effects[slot];
    if (carrier.Effect && !carrier.IsAura(SPELL_AURA_DUMMY))
        return;
    SpellInfo const* empowered = sSpellMgr->GetSpellInfo(empoweredSpell);
    if (!empowered)
        return;
    for (SpellEffectInfo const& modifier : empowered->Effects)
        if (modifier.IsAura(SPELL_AURA_ADD_PCT_MODIFIER) && modifier.MiscValue == op)
        {
            CarrySpellModifier(carrier, modifier);
            return;
        }
}

bool IsVampyrBiteRank(uint32 id)
{
    return std::find(std::begin(VampyrBiteRanks), std::end(VampyrBiteRanks), id) != std::end(VampyrBiteRanks);
}

bool BloodScentTarget(Unit const* player, Unit const* target)
{
    return player && target && target != player && !player->IsFriendlyTo(target) &&
        target->GetHealthPct() < 35.0f;
}

uint32 BloodScentDamage(Unit* target, Unit* attacker, uint32 amount)
{
    Player* player = attacker ? attacker->ToPlayer() : nullptr;
    if (!player || player->getClass() != CLASS_SON_OF_ARUGAL || !player->IsAlive() || !amount ||
        !BloodScentTarget(player, target) || !player->HasAura(SPELL_ACCURSED_FORM, player->GetGUID()))
        return amount;
    AuraEffect const* effect = player->GetAuraEffect(SPELL_BLOOD_SCENT, EFFECT_0, player->GetGUID());
    if (!effect || effect->GetAmount() <= 0)
        return amount;
    uint64 const result = uint64(amount) * (100 + uint64(effect->GetAmount())) / 100;
    return uint32(std::min<uint64>(result, std::numeric_limits<uint32>::max()));
}

class bloodmage_blood_scent_damage : public UnitScript
{
public:
    bloodmage_blood_scent_damage() : UnitScript("bloodmage_blood_scent_damage", true,
        {UNITHOOK_MODIFY_MELEE_DAMAGE, UNITHOOK_MODIFY_SPELL_DAMAGE_TAKEN,
        UNITHOOK_MODIFY_PERIODIC_DAMAGE_AURAS_TICK}) { }

    void ModifyMeleeDamage(Unit* target, Unit* attacker, uint32& amount) override
    {
        amount = BloodScentDamage(target, attacker, amount);
        if (attacker && target && amount)
            if (Player* player = attacker->ToPlayer(); player && player->getClass() == CLASS_SON_OF_ARUGAL)
                if (AuraEffect const* corrupted =
                    target->GetAuraEffect(SPELL_CORRUPTED_BLOOD_DEBUFF, EFFECT_0, player->GetGUID()))
                    AddPct(amount, corrupted->GetAmount());
    }

    void ModifySpellDamageTaken(Unit* target, Unit* attacker, int32& amount, SpellInfo const* info) override
    {
        if (amount > 0 && info && !info->AscensionInheritsResolvedAmount)
            amount = int32(std::min<uint32>(BloodScentDamage(target, attacker, uint32(amount)),
                std::numeric_limits<int32>::max()));
    }

    void ModifyPeriodicDamageAurasTick(Unit* target, Unit* attacker, uint32& amount,
        SpellInfo const* info) override
    {
        if (info && !info->AscensionInheritsResolvedAmount && !info->IsPositive() &&
            !info->HasAura(SPELL_AURA_PERIODIC_DAMAGE_PERCENT))
            amount = BloodScentDamage(target, attacker, amount);
    }
};

constexpr uint8 CursedFormWeaponSlots[] = {EQUIPMENT_SLOT_MAINHAND, EQUIPMENT_SLOT_OFFHAND, EQUIPMENT_SLOT_RANGED};

bool HasCursedForm(Player const* player, Aura const* ignored)
{
    for (uint32 form : CursedForms)
        if (Aura const* aura = player->GetAura(form, player->GetGUID()); aura && aura != ignored)
            return true;
    return false;
}

bool IsMortalAbilityForm(uint32 form)
{
    return std::find(std::begin(MortalAbilityForms), std::end(MortalAbilityForms), form) !=
        std::end(MortalAbilityForms);
}

bool HasWeaponHidingForm(Player const* player, Aura const* ignored = nullptr)
{
    for (uint32 form : CursedForms)
        if (!IsMortalAbilityForm(form))
            if (Aura const* aura = player->GetAura(form, player->GetGUID()); aura && aura != ignored)
                return true;
    return false;
}

bool HasCursedFormRestrictingMortalAbilities(Player const* player)
{
    for (uint32 form : CursedForms)
    {
        if (std::find(std::begin(MortalAbilityForms), std::end(MortalAbilityForms), form) !=
            std::end(MortalAbilityForms))
            continue;
        if (player->HasAura(form, player->GetGUID()))
            return true;
    }
    return false;
}

void ClearVisibleWeapon(Player* player, uint8 slot)
{
    player->SetUInt32Value(PLAYER_VISIBLE_ITEM_1_ENTRYID + slot * 2, 0);
    player->SetUInt32Value(PLAYER_VISIBLE_ITEM_1_ENCHANTMENT + slot * 2, 0);
}

void UpdateCursedFormWeapons(Player* player, bool hidden)
{
    for (uint8 slot : CursedFormWeaponSlots)
        if (hidden)
            ClearVisibleWeapon(player, slot);
        else
            player->SetVisibleItemSlot(slot, player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot));
}

void SyncCursedFormRequirement(Player* player)
{
    bool active = HasCursedForm(player);

    for (uint32 marker : {uint32(SPELL_CURSED_FORM_REQUIREMENT), uint32(SPELL_CURSED_FORM_REQUIREMENT_2)})
    {
        if (!active)
            player->RemoveAurasDueToSpell(marker, player->GetGUID());
        else if (player->IsInWorld() && player->IsAlive() && !player->HasAura(marker, player->GetGUID()))
            player->CastSpell(player, marker, true);
    }

    if (!HasCursedFormRestrictingMortalAbilities(player))
        player->RemoveAurasDueToSpell(AscensionBloodmage::CursedForm, player->GetGUID());
    else if (player->IsInWorld() && player->IsAlive() &&
        !player->HasAura(AscensionBloodmage::CursedForm, player->GetGUID()))
        player->CastSpell(player, AscensionBloodmage::CursedForm, true);
}

void ApplyBloodmageConditionalContracts(SpellInfo* info)
{
    auto scoped = [info](uint8 index, int32 raw, AuraType aura)
    {
        SpellEffectInfo& effect = info->Effects[index];
        if (effect.Effect != SPELL_EFFECT_APPLY_AURA ||
            effect.ApplyAuraName != SPELL_AURA_OVERRIDE_CLASS_SCRIPTS || effect.MiscValue != raw ||
            effect.MiscValueB <= 0 || !effect.SpellClassMask)
        {
            LOG_ERROR("coa", "Skipped unexpected Bloodmage scoped damage record {}",
                info->Id);
            return;
        }
        effect.ApplyAuraName = aura;
        std::swap(effect.MiscValue, effect.MiscValueB);
    };

    auto conditional = [info](uint8 index, int32 raw, int32 selector)
    {
        SpellEffectInfo& effect = info->Effects[index];
        if (effect.Effect != SPELL_EFFECT_APPLY_AURA ||
            effect.ApplyAuraName != SPELL_AURA_OVERRIDE_CLASS_SCRIPTS || effect.MiscValue != raw ||
            effect.MiscValueB <= 0 || !effect.SpellClassMask)
        {
            LOG_ERROR("coa", "Skipped unexpected Bloodmage conditional record {}",
                info->Id);
            return;
        }
        effect.MiscValue = selector;
    };

    switch (info->Id)
    {
        case SPELL_TERRORIZER:
        case SPELL_ENDURING:
            scoped(EFFECT_0, ASCENSION_CLASSMASK_AURASTATE_DAMAGE, SPELL_AURA_MOD_DAMAGE_DONE_VERSUS_AURASTATE);
            break;
        case SPELL_CLOTTING:
            scoped(EFFECT_1, ASCENSION_CLASSMASK_AURASTATE_DAMAGE, SPELL_AURA_MOD_DAMAGE_DONE_VERSUS_AURASTATE);
            break;
        case SPELL_APPETITE_FOR_BLOOD:
            scoped(EFFECT_0, RAW_CREATURE_DAMAGE, SPELL_AURA_MOD_DAMAGE_DONE_VERSUS);
            break;
        case SPELL_ADRENALINE_BOOST:
            conditional(EFFECT_0, RAW_MASKED_CRIT, ASCENSION_STATE_MASKED_CRIT);
            conditional(EFFECT_2, RAW_MASKED_CRIT, ASCENSION_STATE_MASKED_CRIT);
            break;
        case SPELL_BLOOD_PLAGUE:
            conditional(EFFECT_0, RAW_MASKED_CRIT, ASCENSION_STATE_MASKED_CRIT);
            conditional(EFFECT_1, RAW_MASKED_CRIT_DAMAGE, ASCENSION_STATE_MASKED_CRIT_DAMAGE);
            break;
        default:
            break;
    }
}

class spell_ascension_animated_blood : public SpellScript
{
    PrepareSpellScript(spell_ascension_animated_blood);

    bool Validate(SpellInfo const*) override
    {
        return ValidateSpellInfo({SPELL_DARKCASTING, SPELL_BLOOD_TEAR_SPAWN});
    }

    void HandleExtraWorms(SpellEffIndex index)
    {
        if (GetSpellInfo()->Effects[index].TriggerSpell != SPELL_BLOOD_TEAR_SPAWN)
            return;
        PreventHitDefaultEffect(index);
        Unit* caster = GetCaster();
        Aura* darkcasting = caster->GetAura(SPELL_DARKCASTING, caster->GetGUID());
        if (!darkcasting)
            return;
        uint8 const count = darkcasting->GetStackAmount();
        darkcasting->Remove();
        if (count)
            caster->CastCustomSpell(SPELL_BLOOD_TEAR_SPAWN, SPELLVALUE_BASE_POINT0, count, caster, true);
    }

    void ReplacePreviousBrood()
    {
        if (Unit* caster = GetCaster())
            for (uint32 entry : AnimatedBloodSummons)
                caster->RemoveAllMinionsByEntry(entry);
    }

    void Register() override
    {
        BeforeCast += SpellCastFn(spell_ascension_animated_blood::ReplacePreviousBrood);
        OnEffectLaunch += SpellEffectFn(spell_ascension_animated_blood::HandleExtraWorms,
            EFFECT_1, SPELL_EFFECT_TRIGGER_SPELL);
    }
};

struct npc_ascension_animated_blood : public ScriptedAI
{
    npc_ascension_animated_blood(Creature* creature) : ScriptedAI(creature)
    {
        if (me->GetEntry() != NPC_BLOOD_WORM)
            return;
        scheduler.Schedule(1s, [this](TaskContext context)
        {
            double const fraction = 0.005 + 0.002 * double(context.GetRepeatCounter());
            uint32 const drain = std::max<uint32>(1u,
                uint32(std::lround(double(me->GetMaxHealth()) * fraction)));
            if (drain >= me->GetHealth())
            {
                me->KillSelf();
                return;
            }
            me->ModifyHealth(-int32(drain));
            context.Repeat();
        });
    }

    void IsSummonedBy(WorldObject* summoner) override
    {
        me->SetReactState(REACT_DEFENSIVE);
        me->AddAura(SPELL_ANIMATED_BLOOD_LEECH, me);
        Unit* owner = summoner ? summoner->ToUnit() : nullptr;
        if (!owner || !owner->IsInCombat())
            return;
        Unit* target = owner->GetVictim();
        if (!target || (owner->IsPlayer() && !owner->IsInCombatWith(target)))
            target = owner->getAttackerForHelper();
        if (target && me->CanStartAttack(target, true))
            AttackStart(target);
    }

    void UpdateAI(uint32 diff) override
    {
        scheduler.Update(diff);
        if (!me->IsAlive())
            return;
        if (Player* owner = ObjectAccessor::GetPlayer(*me, me->GetOwnerGUID()))
            if (bool travelling = owner->IsMounted() || owner->IsInFlight(); travelling != Travelling)
            {
                Travelling = travelling;
                me->SetImmuneToNPC(travelling);
            }
        if (!UpdateVictim())
            return;
        if (BloodStrikeTimer <= diff)
        {
            BloodStrikeTimer = 3000;
            if (Unit* victim = me->GetVictim(); victim && me->IsWithinCombatRange(victim, 20.0f))
                if (Player* owner = ObjectAccessor::GetPlayer(*me, me->GetOwnerGUID()))
                    if (SpellInfo const* strike = sSpellMgr->GetSpellInfo(SPELL_BLOOD_STRIKE))
                    {
                        float sp = float(owner->SpellBaseDamageBonusDone(SPELL_SCHOOL_MASK_SHADOW));
                        float ap = owner->GetTotalAttackPowerValue(BASE_ATTACK);
                        uint8 const level = owner->GetLevel();
                        double const factor = 0.0267291844060354 + 0.0048541098014737 * level +
                            0.0001859597762293 * level * level;
                        int32 const base = strike->Effects[EFFECT_0].BasePoints +
                            (strike->Effects[EFFECT_0].DieSides ? 1 : 0);
                        int32 const damage = int32(double(base) * factor) + int32(sp * 0.4f + ap * 0.15f);
                        me->CastCustomSpell(SPELL_BLOOD_STRIKE, SPELLVALUE_BASE_POINT0,
                            damage, victim, true);
                    }
        }
        else
            BloodStrikeTimer -= diff;
        DoMeleeAttackIfReady();
    }

    uint32 BloodStrikeTimer = 2000;
    bool Travelling = false;
};

void HunterAndHuntedCharge(Player* player)
{
    if (!player || !player->IsAlive() || !player->IsInWorld())
        return;
    Unit* target = ObjectAccessor::GetUnit(*player, player->GetTarget());
    if (!target)
        target = player->GetVictim();
    SpellInfo const* darkEmbrace = sSpellMgr->GetSpellInfo(SPELL_DARK_EMBRACE);
    if (!darkEmbrace || !target || target == player || !target->IsAlive() || !target->IsInWorld() ||
        player->GetMap() != target->GetMap() ||
        !player->IsWithinDistInMap(target, darkEmbrace->GetMaxRange()))
        return;
    if (player->IsValidAttackTarget(target))
    {
        player->CastSpell(target, SPELL_DARK_EMBRACE, true);
        return;
    }
    if (!player->IsValidAssistTarget(target) || player->HasUnitState(UNIT_STATE_CHARGING | UNIT_STATE_ROOT))
        return;
    if (!target->IsWithinLOSInMap(player))
        return;
    float const speed = G3D::fuzzyGt(darkEmbrace->Speed, 0.0f) ? darkEmbrace->Speed : SPEED_CHARGE;
    float const reach = target->GetCombatReach();
    if (sDisableMgr->IsPathfindingEnabled(player->FindMap()))
    {
        PathGenerator path(player);
        path.SetPathLengthLimit(darkEmbrace->GetMaxRange(true, player) * 1.5f + reach);
        bool const ok = path.CalculatePath(target->GetPositionX(), target->GetPositionY(),
            target->GetPositionZ(), false);
        if (!ok || (path.GetPathType() & (PATHFIND_SHORT | PATHFIND_NOPATH | PATHFIND_INCOMPLETE)) ||
            path.IsInvalidDestinationZ(target))
            return;
        path.ShortenPathUntilDist(G3D::Vector3(target->GetPositionX(), target->GetPositionY(),
            target->GetPositionZ()), reach);
        player->SetFallInformation(GameTime::GetGameTime().count(), player->GetPositionZ());
        player->SetCanTeleport(true);
        player->GetMotionMaster()->MoveCharge(path, speed);
        sScriptMgr->AnticheatSetUnderACKmount(player);
        return;
    }
    Position pos = target->GetFirstCollisionPosition(reach, target->GetRelativeAngle(player));
    player->SetFallInformation(GameTime::GetGameTime().count(), player->GetPositionZ());
    player->SetCanTeleport(true);
    player->GetMotionMaster()->MoveCharge(pos.m_positionX, pos.m_positionY, pos.m_positionZ, speed);
    sScriptMgr->AnticheatSetUnderACKmount(player);
}

void EnsureHunterAndHuntedBloodgale(Player* player)
{
    if (!player || player->getClass() != CLASS_SON_OF_ARUGAL ||
        !player->HasAura(SPELL_HUNTER_AND_HUNTED, player->GetGUID()))
        return;
    if (!player->HasSpell(SPELL_BLOODGALE))
        player->learnSpell(SPELL_BLOODGALE, true);
}

bool IsBloodgaleArmed(Player const* player)
{
    BloodgaleArmedState const* state =
        player ? player->CustomData.Get<BloodgaleArmedState>(BloodgaleArmedKey) : nullptr;
    return state && state->Armed;
}

void ArmHunterAndHuntedReactivation(Player* player)
{
    if (!player || !player->HasAura(SPELL_HUNTER_AND_HUNTED, player->GetGUID()))
        return;
    EnsureHunterAndHuntedBloodgale(player);
    player->CustomData.GetDefault<BloodgaleArmedState>(BloodgaleArmedKey)->Armed = true;
}

void ClearHunterAndHuntedReactivation(Player* player)
{
    if (player)
        player->CustomData.Erase(BloodgaleArmedKey);
}

void ApplyFinalEmbraceCrimsonMaw(Player* player)
{
    if (!player)
        return;
    if (player->GetSpellMap().find(SPELL_CRIMSON_MAW) == player->GetSpellMap().end())
        player->learnSpell(SPELL_CRIMSON_MAW, true);
    for (uint32 rank : BloodfangBiteRanks)
        if (player->HasSpell(rank))
            player->SetTemporarySpellReplacement(rank, SPELL_CRIMSON_MAW);
}

void ClearFinalEmbraceCrimsonMaw(Player* player)
{
    if (!player)
        return;
    for (uint32 rank : BloodfangBiteRanks)
        if (player->GetTemporarySpellReplacement(rank) == SPELL_CRIMSON_MAW)
            player->SetTemporarySpellReplacement(rank, 0);
    if (auto itr = player->GetSpellMap().find(SPELL_CRIMSON_MAW);
        itr != player->GetSpellMap().end() && itr->second->State == PLAYERSPELL_TEMPORARY)
        player->removeSpell(SPELL_CRIMSON_MAW, SPEC_MASK_ALL, true);
}

void SyncMarkAura(Player* player, uint32 auraId, bool apply)
{
    if (!player)
        return;
    if (apply)
        player->CastSpell(player, auraId, true);
    else
        player->RemoveAurasDueToSpell(auraId, player->GetGUID());
}

void CleanseBloodmoonPower(Player* player)
{
    if (!player || !player->HasAura(SPELL_BLOODMOON_POWER))
        return;
    std::vector<std::pair<uint32, ObjectGuid>> remove;
    for (auto const& pair : player->GetAppliedAuras())
    {
        AuraApplication const* app = pair.second;
        Aura const* applied = app ? app->GetBase() : nullptr;
        SpellInfo const* info = applied ? applied->GetSpellInfo() : nullptr;
        if (!applied || !info || app->IsPositive() || applied->IsPassive() || applied->GetDuration() <= 0 ||
            applied->GetId() == SPELL_LIQUIFY || info->HasAttribute(SPELL_ATTR0_NO_IMMUNITIES))
            continue;
        remove.emplace_back(applied->GetId(), applied->GetCasterGUID());
    }
    for (auto const& [id, casterGuid] : remove)
        player->RemoveAura(id, casterGuid);
}

class bloodmage_talent_events : public UnitScript
{
public:
    bloodmage_talent_events() : UnitScript("bloodmage_talent_events", true,
        {UNITHOOK_ON_AURA_APPLY, UNITHOOK_ON_AURA_REMOVE}) { }

    void OnAuraApply(Unit* unit, Aura* aura) override
    {
        Player* player = unit ? unit->ToPlayer() : nullptr;
        if (!player || player->getClass() != CLASS_SON_OF_ARUGAL || !aura)
            return;
        if (IsCursedForm(aura->GetId()))
        {
            SyncCursedFormRequirement(player);
            SyncDarkFrenzy(player);
        }
        if (IsCursedForm(aura->GetId()) && !IsMortalAbilityForm(aura->GetId()))
            UpdateCursedFormWeapons(player, true);
        if (aura->GetId() == SPELL_ETERNAL_CURSE)
        {
            player->CastSpell(player, SPELL_ETERNAL_CURSE_ARMOR, true);
            player->CastSpell(player, SPELL_ETERNAL_CURSE_TANK_STANCE, true);
        }
        if (aura->GetId() == SPELL_DARK_MARK)
            SyncMarkAura(player, SPELL_DARK_MARK_AURA, true);
        if (aura->GetId() == SPELL_BLOOD_MARK)
            SyncMarkAura(player, SPELL_BLOOD_MARK_AURA, true);
        if (aura->GetId() == SPELL_FINAL_EMBRACE)
            ApplyFinalEmbraceCrimsonMaw(player);
        if (aura->GetId() == SPELL_ACCURSED_FORM)
            player->CastSpell(player, SPELL_ACCURSED_FORM_AGILITY, true);
        if (aura->GetId() == SPELL_LIQUIFY)
        {
            player->SetUnitFlag(UNIT_FLAG_PACIFIED);
            if (aura->GetCasterGUID() == player->GetGUID())
                CleanseBloodmoonPower(player);
        }
        if ((aura->GetId() == SPELL_TRANSGRESSION || aura->GetId() == SPELL_TRANSGRESSION_VAMPIRIC_FANG) &&
            aura->GetCasterGUID() == player->GetGUID() && player->HasAura(SPELL_CRIMSON_TERROR))
            if (Aura* spiritPower = player->AddAura(SPELL_TRANSGRESSION_SPIRIT_POWER, player))
            {
                spiritPower->SetMaxDuration(aura->GetMaxDuration());
                spiritPower->SetDuration(aura->GetDuration());
            }
        if (IsCursedForm(aura->GetId()) && aura->GetCasterGUID() == player->GetGUID() &&
            player->HasAura(SPELL_GORE_TOME, player->GetGUID()))
            player->CastSpell(player, SPELL_GORE_TOME_WINDOW, true);
        if (aura->GetId() == SPELL_HUNTER_AND_HUNTED && aura->GetCasterGUID() == player->GetGUID())
            EnsureHunterAndHuntedBloodgale(player);
        if (IsCursedForm(aura->GetId()) && aura->GetCasterGUID() == player->GetGUID() &&
            player->HasAura(SPELL_HUNTER_AND_HUNTED, player->GetGUID()))
        {
            ClearHunterAndHuntedReactivation(player);
            HunterAndHuntedCharge(player);
        }
        if (aura->GetId() == SPELL_ACCURSED_FORM && aura->GetCasterGUID() == player->GetGUID() &&
            player->HasAura(SPELL_ONE_MANS_CURSE, player->GetGUID()))
            player->CastSpell(player, SPELL_ONE_MANS_CURSE_HEAL, true);
        if (aura->GetId() == SPELL_ACCURSED_FORM && aura->GetCasterGUID() == player->GetGUID() &&
            player->HasAura(SPELL_BLOODSURGE, player->GetGUID()))
        {
            player->RemoveAurasDueToSpell(SPELL_BLOODSURGE, player->GetGUID());
            player->CastSpell(player, SPELL_BLOODCHASER, true);
        }
    }

    void OnAuraRemove(Unit* unit, AuraApplication* application, AuraRemoveMode mode) override
    {
        Player* player = unit ? unit->ToPlayer() : nullptr;
        if (!player || player->getClass() != CLASS_SON_OF_ARUGAL || !application)
            return;
        Aura* aura = application->GetBase();
        if (IsCursedForm(aura->GetId()))
        {
            SyncCursedFormRequirement(player);
            SyncDarkFrenzy(player);
        }
        if (IsCursedForm(aura->GetId()) && !HasWeaponHidingForm(player, aura))
            UpdateCursedFormWeapons(player, false);
        if (aura->GetId() == SPELL_ETERNAL_CURSE)
        {
            player->RemoveAurasDueToSpell(SPELL_ETERNAL_CURSE_ARMOR);
            player->RemoveAurasDueToSpell(SPELL_ETERNAL_CURSE_TANK_STANCE);
        }
        if (aura->GetId() == SPELL_DARK_MARK)
            SyncMarkAura(player, SPELL_DARK_MARK_AURA, false);
        if (aura->GetId() == SPELL_BLOOD_MARK)
            SyncMarkAura(player, SPELL_BLOOD_MARK_AURA, false);
        if (aura->GetId() == SPELL_FINAL_EMBRACE)
            ClearFinalEmbraceCrimsonMaw(player);
        if (aura->GetId() == SPELL_ACCURSED_FORM)
            player->RemoveAurasDueToSpell(SPELL_ACCURSED_FORM_AGILITY);
        if (aura->GetId() == SPELL_LIQUIFY && !player->HasAura(SPELL_LIQUIFY) &&
            !player->HasPacifyAura() && !player->HasPacifySilenceAura())
            player->RemoveUnitFlag(UNIT_FLAG_PACIFIED);
        if (aura->GetId() == SPELL_TRANSGRESSION || aura->GetId() == SPELL_TRANSGRESSION_VAMPIRIC_FANG)
            player->RemoveAurasDueToSpell(SPELL_TRANSGRESSION_SPIRIT_POWER, player->GetGUID());
        if (aura->GetId() == SPELL_NIGHTMARE_TALENT)
            player->RemoveAurasDueToSpell(SPELL_NIGHTMARE_BUFF);
        if (aura->GetId() == SPELL_HUNTER_AND_HUNTED)
        {
            ClearHunterAndHuntedReactivation(player);
            player->removeSpell(SPELL_BLOODGALE, SPEC_MASK_ALL, true);
        }
        if (!player->IsAlive() || !player->IsInWorld() || mode == AURA_REMOVE_BY_DEATH)
            return;
        if (aura->GetId() == SPELL_LIQUIFY && aura->GetCasterGUID() == player->GetGUID() &&
            player->HasAura(SPELL_VAMPIRIC_POOLS))
            player->CastSpell(player, SPELL_VAMPIRIC_POOLS_LEECH, true);
        if (aura->GetId() == SPELL_ACCURSED_FORM && aura->GetCasterGUID() == player->GetGUID() &&
            player->HasAura(SPELL_SANGUINE_SCRIPTURE))
            player->CastSpell(player, SPELL_SANGUINE_SCRIPTURE_BUFF, true);
        if (aura->GetId() == SPELL_ACCURSED_FORM && aura->GetCasterGUID() == player->GetGUID() &&
            (mode == AURA_REMOVE_BY_EXPIRE || mode == AURA_REMOVE_BY_CANCEL) &&
            player->HasAura(SPELL_HUNTER_AND_HUNTED, player->GetGUID()))
            ArmHunterAndHuntedReactivation(player);
        if (aura->GetId() == SPELL_BLOODSURGE && aura->GetCasterGUID() == player->GetGUID() &&
            mode == AURA_REMOVE_BY_EXPIRE)
            player->CastSpell(player, SPELL_BLOODCHASER, true);
    }
};

class bloodmage_cursed_form_death : public PlayerScript
{
public:
    bloodmage_cursed_form_death() : PlayerScript("bloodmage_cursed_form_death", {PLAYERHOOK_ON_PLAYER_JUST_DIED}) { }

    void OnPlayerJustDied(Player* player) override
    {
        if (!player || player->getClass() != CLASS_SON_OF_ARUGAL)
            return;
        for (uint32 form : CursedForms)
            player->RemoveAurasDueToSpell(form);
        SyncCursedFormRequirement(player);
        player->RemoveAurasDueToSpell(SPELL_DARK_FRENZY_GCD);
        player->RemoveAurasDueToSpell(SPELL_ACCURSED_FORM_AGILITY);
        ClearHunterAndHuntedReactivation(player);
        ClearFinalEmbraceCrimsonMaw(player);
    }
};

class bloodmage_cursed_form_weapons : public PlayerScript
{
public:
    bloodmage_cursed_form_weapons() : PlayerScript("bloodmage_cursed_form_weapons",
        {PLAYERHOOK_ON_AFTER_SET_VISIBLE_ITEM_SLOT}) { }

    void OnPlayerAfterSetVisibleItemSlot(Player* player, uint8 slot, Item*) override
    {
        if (!player || player->getClass() != CLASS_SON_OF_ARUGAL)
            return;
        if (std::find(std::begin(CursedFormWeaponSlots), std::end(CursedFormWeaponSlots), slot) ==
            std::end(CursedFormWeaponSlots) || !HasWeaponHidingForm(player))
            return;
        ClearVisibleWeapon(player, slot);
    }
};

class bloodmage_blood_constructor : public PlayerScript
{
public:
    bloodmage_blood_constructor() : PlayerScript("bloodmage_blood_constructor",
        {PLAYERHOOK_ON_BEFORE_TEMP_SUMMON_INIT_STATS}) { }

    void OnPlayerBeforeTempSummonInitStats(Player* player, TempSummon* summon, uint32& duration) override
    {
        if (!player || player->getClass() != CLASS_SON_OF_ARUGAL || !summon)
            return;
        if (std::find(std::begin(AnimatedBloodSummons), std::end(AnimatedBloodSummons), summon->GetEntry())
            == std::end(AnimatedBloodSummons))
            return;
        summon->SetLevel(player->GetLevel());
        float intellect = player->GetStat(STAT_INTELLECT);
        float spellPower = float(player->SpellBaseDamageBonusDone(SPELL_SCHOOL_MASK_SHADOW));
        float ap = (intellect + std::max(0.0f, spellPower)) * 0.4f;
        summon->SetStatFlatModifier(UNIT_MOD_ATTACK_POWER, BASE_VALUE, ap);
        summon->SetBaseWeaponDamage(BASE_ATTACK, MINDAMAGE, player->GetLevel());
        summon->SetBaseWeaponDamage(BASE_ATTACK, MAXDAMAGE, player->GetLevel() * 1.5f);
        summon->UpdateAttackPowerAndDamage();
        summon->m_modMeleeHitChance = player->m_modMeleeHitChance;
        summon->m_modRangedHitChance = player->m_modRangedHitChance;
        summon->m_modSpellHitChance = player->m_modSpellHitChance;
        if (!duration)
            return;
        if (!player->HasAura(SPELL_BLOOD_CONSTRUCTOR, player->GetGUID()))
            return;
        Aura const* thirst = player->GetAura(SPELL_THIRST, player->GetGUID());
        SpellInfo const* helper = sSpellMgr->GetSpellInfo(SPELL_THIRST_ANIMATED_BLOOD);
        if (!thirst || !helper)
            return;
        int32 const perStack = helper->Effects[EFFECT_0].CalcValue(player);
        if (perStack > 0)
            duration += uint32(perStack) * thirst->GetStackAmount();
    }
};

bool IsBloodmageDamageProc(Unit* player, Unit* caster, ProcEventInfo& event)
{
    Unit* victim = event.GetActionTarget();
    DamageInfo const* damage = event.GetDamageInfo();
    return player->IsPlayer() && player->getClass() == CLASS_SON_OF_ARUGAL && player->IsAlive() &&
        caster == player && event.GetActor() == player && victim && victim != player &&
        !player->IsFriendlyTo(victim) && damage && damage->GetDamage();
}

int32 BloodmageProcShare(AuraEffect const* effect, ProcEventInfo& event)
{
    uint64 share = uint64(event.GetDamageInfo()->GetDamage()) * std::clamp(effect->GetAmount(), 0, 100) / 100;
    return int32(std::min<uint64>(share, std::numeric_limits<int32>::max()));
}

class spell_ascension_bloodmage_sanguine_rupture : public SpellScript
{
    PrepareSpellScript(spell_ascension_bloodmage_sanguine_rupture);

    void HandleBleed(SpellEffIndex effIndex)
    {
        bool shouldBleed = GetCaster()->HasAura(SPELL_CURSED_GROUND);
        if (shouldBleed)
        {
            uint32 successfulTargets = 0;
            for (auto const& target : *GetSpell()->GetUniqueTargetInfo())
                if ((target.effectMask & (1 << EFFECT_1)) && target.missCondition == SPELL_MISS_NONE)
                    ++successfulTargets;

            shouldBleed = successfulTargets >= SanguineRuptureMinimumTargets;
        }

        if (!shouldBleed)
            PreventHitDefaultEffect(effIndex);
    }

    void Register() override
    {
        OnEffectLaunchTarget += SpellEffectFn(spell_ascension_bloodmage_sanguine_rupture::HandleBleed,
            EFFECT_1, SPELL_EFFECT_TRIGGER_SPELL);
    }
};

class aura_ascension_bloodmage_blood_scent : public AuraScript
{
    PrepareAuraScript(aura_ascension_bloodmage_blood_scent);

    bool Validate(SpellInfo const*) override { return ValidateSpellInfo({SPELL_BLOOD_SCENT_LEECH}); }

    bool Check(ProcEventInfo& event)
    {
        SpellInfo const* info = event.GetSpellInfo();
        return IsBloodmageDamageProc(GetTarget(), GetCaster(), event) &&
            BloodScentTarget(GetTarget(), event.GetActionTarget()) &&
            !(event.GetTypeMask() & PROC_FLAG_DONE_PERIODIC) && (!info || info->Id != SPELL_BLOOD_SCENT_LEECH);
    }

    void Proc(AuraEffect const* effect, ProcEventInfo& event)
    {
        PreventDefaultAction();
        if (int32 amount = BloodmageProcShare(effect, event))
            GetTarget()->CastCustomSpell(SPELL_BLOOD_SCENT_LEECH, SPELLVALUE_BASE_POINT0, amount,
                event.GetActionTarget(), TRIGGERED_FULL_MASK, nullptr, effect);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_ascension_bloodmage_blood_scent::Check);
        OnEffectProc += AuraEffectProcFn(aura_ascension_bloodmage_blood_scent::Proc, EFFECT_1, AuraType(354));
    }
};

class aura_ascension_bloodmage_dark_sigil : public AuraScript
{
    PrepareAuraScript(aura_ascension_bloodmage_dark_sigil);

    bool Check(ProcEventInfo& event)
    {
        return IsBloodmageDamageProc(GetTarget(), GetCaster(), event) && (event.GetHitMask() & PROC_HIT_CRITICAL);
    }

    void Proc(AuraEffect const* effect, ProcEventInfo& event)
    {
        PreventDefaultAction();
        if (int32 heal = BloodmageProcShare(effect, event))
            GetTarget()->CastCustomSpell(SPELL_BLOODLORDS_CURSE, SPELLVALUE_BASE_POINT0, heal, GetTarget(),
                TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_ascension_bloodmage_dark_sigil::Check);
        OnEffectProc += AuraEffectProcFn(aura_ascension_bloodmage_dark_sigil::Proc, EFFECT_1, AuraType(354));
    }
};

class aura_ascension_bloodmage_thick_pelt : public AuraScript
{
    PrepareAuraScript(aura_ascension_bloodmage_thick_pelt);

    void Calculate(AuraEffect const*, int32& amount, bool&)
    {
        if (Unit* caster = GetCaster())
            amount = -(std::abs(GetSpellInfo()->Effects[EFFECT_0].CalcValue()) +
                int32(caster->GetTotalAttackPowerValue(BASE_ATTACK) * 0.2f));
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(aura_ascension_bloodmage_thick_pelt::Calculate,
            EFFECT_0, SPELL_AURA_MOD_DAMAGE_TAKEN);
    }
};

constexpr float BloodMoonHealthThreshold = 75.0f;

class aura_ascension_bloodmage_blood_moon : public AuraScript
{
    PrepareAuraScript(aura_ascension_bloodmage_blood_moon);

    bool Check(ProcEventInfo& event)
    {
        return IsBloodmageDamageProc(GetTarget(), GetCaster(), event) &&
            GetTarget()->GetHealthPct() < BloodMoonHealthThreshold;
    }

    void Proc(AuraEffect const* effect, ProcEventInfo& event)
    {
        PreventDefaultAction();
        if (int32 heal = BloodmageProcShare(effect, event))
            GetTarget()->CastCustomSpell(SPELL_BLOOD_MOON_HEAL, SPELLVALUE_BASE_POINT0, heal, GetTarget(),
                TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_ascension_bloodmage_blood_moon::Check);
        OnEffectProc += AuraEffectProcFn(aura_ascension_bloodmage_blood_moon::Proc, EFFECT_0, AuraType(354));
    }
};

class aura_ascension_bloodmage_apotheosis : public AuraScript
{
    PrepareAuraScript(aura_ascension_bloodmage_apotheosis);

    bool Validate(SpellInfo const* info) override
    {
        SpellInfo const* shadow = sSpellMgr->GetSpellInfo(SPELL_APOTHEOSIS_HEAL);
        SpellInfo const* feast = sSpellMgr->GetSpellInfo(SPELL_DARK_FEAST_HEAL);
        return (info->Id == SPELL_APOTHEOSIS || info->Id == SPELL_DARK_FEAST) &&
            info->Effects[EFFECT_0].IsAura(AuraType(354)) &&
            ((info->Id == SPELL_APOTHEOSIS && info->Effects[EFFECT_0].TriggerSpell == SPELL_APOTHEOSIS_HEAL && shadow &&
                shadow->Effects[EFFECT_0].Effect == SPELL_EFFECT_HEAL) ||
            (info->Id == SPELL_DARK_FEAST && info->Effects[EFFECT_0].TriggerSpell == SPELL_DARK_FEAST_HEAL && feast &&
                feast->Effects[EFFECT_0].Effect == SPELL_EFFECT_HEAL));
    }

    bool Check(ProcEventInfo& event)
    {
        if (!IsBloodmageDamageProc(GetTarget(), GetCaster(), event))
            return false;
        return GetSpellInfo()->Id != SPELL_APOTHEOSIS ||
            (event.GetDamageInfo()->GetSchoolMask() & SPELL_SCHOOL_MASK_SHADOW);
    }

    void Proc(AuraEffect const* effect, ProcEventInfo& event)
    {
        PreventDefaultAction();
        if (int32 heal = BloodmageProcShare(effect, event))
            GetTarget()->CastCustomSpell(GetSpellInfo()->Effects[EFFECT_0].TriggerSpell, SPELLVALUE_BASE_POINT0,
                heal, GetTarget(), TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_ascension_bloodmage_apotheosis::Check);
        OnEffectProc += AuraEffectProcFn(aura_ascension_bloodmage_apotheosis::Proc, EFFECT_0, AuraType(354));
    }
};

class aura_ascension_bloodmage_animated_blood_leech : public AuraScript
{
    PrepareAuraScript(aura_ascension_bloodmage_animated_blood_leech);

    bool Validate(SpellInfo const* info) override
    {
        return info->Id == SPELL_ANIMATED_BLOOD_LEECH && info->Effects[EFFECT_0].IsAura(AuraType(354)) &&
            ValidateSpellInfo({SPELL_ANIMATED_BLOOD_HEAL});
    }

    bool Check(ProcEventInfo& event)
    {
        DamageInfo const* damage = event.GetDamageInfo();
        Unit* actor = event.GetActor();
        Unit* victim = event.GetActionTarget();
        Player* owner = actor ? ObjectAccessor::GetPlayer(*actor, actor->GetOwnerGUID()) : nullptr;
        return owner && owner->getClass() == CLASS_SON_OF_ARUGAL && owner->IsAlive() &&
            victim && victim != owner && !owner->IsFriendlyTo(victim) && damage && damage->GetDamage();
    }

    void Proc(AuraEffect const* effect, ProcEventInfo& event)
    {
        PreventDefaultAction();
        Unit* actor = event.GetActor();
        Player* owner = actor ? ObjectAccessor::GetPlayer(*actor, actor->GetOwnerGUID()) : nullptr;
        if (!owner)
            return;
        if (int32 heal = BloodmageProcShare(effect, event))
            actor->CastCustomSpell(SPELL_ANIMATED_BLOOD_HEAL, SPELLVALUE_BASE_POINT0, heal, owner,
                TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_ascension_bloodmage_animated_blood_leech::Check);
        OnEffectProc += AuraEffectProcFn(aura_ascension_bloodmage_animated_blood_leech::Proc, EFFECT_0, AuraType(354));
    }
};

class aura_ascension_bloodmage_cursed_blood : public AuraScript
{
    PrepareAuraScript(aura_ascension_bloodmage_cursed_blood);

    bool Check(ProcEventInfo& event)
    {
        return IsBloodmageDamageProc(GetTarget(), GetCaster(), event);
    }

    void Proc(AuraEffect const* effect, ProcEventInfo& event)
    {
        PreventDefaultAction();
        if (int32 damage = BloodmageProcShare(effect, event))
            GetTarget()->CastCustomSpell(SPELL_CURSED_BLOOD_RUPTURE, SPELLVALUE_BASE_POINT0, damage,
                event.GetActionTarget(), TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_ascension_bloodmage_cursed_blood::Check);
        OnEffectProc += AuraEffectProcFn(aura_ascension_bloodmage_cursed_blood::Proc, EFFECT_0, AuraType(354));
    }
};

class aura_ascension_bloodmage_transgression : public AuraScript
{
    PrepareAuraScript(aura_ascension_bloodmage_transgression);

    bool Validate(SpellInfo const* info) override
    {
        return info->Id == SPELL_TRANSGRESSION &&
            info->Effects[EFFECT_2].IsAura(AuraType(354)) &&
            info->Effects[EFFECT_2].TriggerSpell == SPELL_VAMPIRIC_FEAST &&
            ValidateSpellInfo({SPELL_VAMPIRIC_FEAST});
    }

    bool Check(ProcEventInfo& event)
    {
        return IsBloodmageDamageProc(GetTarget(), GetCaster(), event);
    }

    void Proc(AuraEffect const* effect, ProcEventInfo& event)
    {
        PreventDefaultAction();
        if (int32 damage = BloodmageProcShare(effect, event))
            GetTarget()->CastCustomSpell(SPELL_VAMPIRIC_FEAST, SPELLVALUE_BASE_POINT0, damage,
                event.GetActionTarget(), TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_ascension_bloodmage_transgression::Check);
        OnEffectProc += AuraEffectProcFn(aura_ascension_bloodmage_transgression::Proc, EFFECT_2, AuraType(354));
    }
};

class aura_ascension_bloodmage_crimson_feast : public AuraScript
{
    PrepareAuraScript(aura_ascension_bloodmage_crimson_feast);

    void Tick(AuraEffect const*)
    {
        Player* player = GetTarget() ? GetTarget()->ToPlayer() : nullptr;
        if (!player || player->getClass() != CLASS_SON_OF_ARUGAL || !HasCursedForm(player))
            PreventDefaultAction();
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(aura_ascension_bloodmage_crimson_feast::Tick,
            EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

class aura_ascension_bloodmage_coagulation : public AuraScript
{
    PrepareAuraScript(aura_ascension_bloodmage_coagulation);

    void Tick(AuraEffect const*)
    {
        Unit* target = GetTarget();
        if (!target || !target->HasAura(SPELL_BLOOD_SHIELD, target->GetGUID()))
            PreventDefaultAction();
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(aura_ascension_bloodmage_coagulation::Tick,
            EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

class aura_ascension_bloodmage_taldarams_torment : public AuraScript
{
    PrepareAuraScript(aura_ascension_bloodmage_taldarams_torment);

    bool Validate(SpellInfo const*) override
    {
        return ValidateSpellInfo({SPELL_TALDARAMS_TORMENT_ENERGIZE_RAGE, SPELL_ATHERANNS_ACUITY});
    }

    void CalcPeriodic(AuraEffect const*, bool&, int32& amplitude)
    {
        Unit* caster = GetCaster();
        Player* owner = caster ? caster->GetSpellModOwner() : nullptr;
        AuraEffect const* fearmonger = owner ? owner->GetAuraEffect(SPELL_FEARMONGER, EFFECT_0) : nullptr;
        if (!fearmonger || amplitude <= 0)
            return;
        int32 const modifier = fearmonger->GetAmount();
        if (modifier <= -100 || modifier >= 100)
            return;
        double const target = std::round(double(amplitude) * 100.0 / (100.0 - modifier));
        amplitude = int32(std::ceil(target * 100.0 / (100.0 + modifier)));
    }

    void EnablePeriodicCrit(AuraEffect const* effect, AuraEffectHandleModes)
    {
        Unit* caster = GetCaster();
        Player* modOwner = caster ? caster->GetSpellModOwner() : nullptr;
        if (!modOwner)
            return;
        SpellInfo const* info = GetSpellInfo();
        float crit = modOwner->SpellDoneCritChance(nullptr, info, info->GetSchoolMask(), BASE_ATTACK, true);
        if (Unit* target = GetTarget())
            crit = target->SpellTakenCritChance(caster, info, info->GetSchoolMask(), crit, BASE_ATTACK, true);
        const_cast<AuraEffect*>(effect)->SetCritChance(std::max(0.0f, crit));
    }

    void Tick(AuraEffect const*)
    {
        Unit* caster = GetCaster();
        if (!caster)
            return;
        SpellInfo const* energize = sSpellMgr->GetSpellInfo(SPELL_TALDARAMS_TORMENT_ENERGIZE_RAGE);
        int32 rage = caster->CalculateSpellDamage(caster, energize, EFFECT_0);
        caster->EnergizeBySpell(caster, GetId(), uint32(std::max(rage, 0)), POWER_RAGE);
        if (caster->HasAura(SPELL_THE_COUNCIL_ASSEMBLED))
            caster->CastSpell(caster, SPELL_ATHERANNS_ACUITY, true);
    }

    void Register() override
    {
        DoEffectCalcPeriodic += AuraEffectCalcPeriodicFn(aura_ascension_bloodmage_taldarams_torment::CalcPeriodic,
            EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
        AfterEffectApply += AuraEffectApplyFn(aura_ascension_bloodmage_taldarams_torment::EnablePeriodicCrit,
            EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
        OnEffectPeriodic += AuraEffectPeriodicFn(aura_ascension_bloodmage_taldarams_torment::Tick,
            EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
    }
};

class aura_ascension_bloodmage_forbidden_power : public AuraScript
{
    PrepareAuraScript(aura_ascension_bloodmage_forbidden_power);

    void Calculate(AuraEffect const*, int32& amount, bool&)
    {
        amount = 0;
        Player* player = GetUnitOwner() ? GetUnitOwner()->ToPlayer() : nullptr;
        if (!player || player->getClass() != CLASS_SON_OF_ARUGAL)
            return;
        uint32 rating = player->GetUInt32Value(
            static_cast<uint16>(PLAYER_FIELD_COMBAT_RATING_1) + static_cast<uint16>(CR_ARMOR_PENETRATION));
        amount = -int32(std::min<uint32>(rating, uint32(std::numeric_limits<int32>::max())));
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(aura_ascension_bloodmage_forbidden_power::Calculate,
            EFFECT_0, SPELL_AURA_MOD_TARGET_RESISTANCE);
    }
};

constexpr float EssenceHarvesterHealthThreshold = 35.0f;

class aura_ascension_bloodmage_essence_harvester : public AuraScript
{
    PrepareAuraScript(aura_ascension_bloodmage_essence_harvester);

    bool Check(ProcEventInfo& event)
    {
        Unit* target = GetTarget();
        Unit* attacker = event.GetActor();
        return target && target->IsPlayer() && target->IsAlive() && attacker && attacker != target &&
            !target->IsFriendlyTo(attacker) && target->GetHealthPct() < EssenceHarvesterHealthThreshold;
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_ascension_bloodmage_essence_harvester::Check);
    }
};

class aura_ascension_bloodmage_blood_bond : public AuraScript
{
    PrepareAuraScript(aura_ascension_bloodmage_blood_bond);

    bool Validate(SpellInfo const*) override
    {
        return ValidateSpellInfo({SPELL_BLOOD_BOND_REWARD, SPELL_BLOOD_BOND_SPEED});
    }

    bool Check(ProcEventInfo& event)
    {
        Unit* owner = GetCaster();
        DamageInfo const* damage = event.GetDamageInfo();
        return owner && owner->IsPlayer() && owner->IsAlive() && owner->IsInWorld() && GetTarget() &&
            GetTarget() != owner && damage && damage->GetDamage();
    }

    void Proc(AuraEffect const*, ProcEventInfo&)
    {
        PreventDefaultAction();
        if (Unit* owner = GetCaster())
            owner->CastSpell(owner, SPELL_BLOOD_BOND_REWARD, true);
    }

    void Speed(AuraEffect const*)
    {
        Unit* target = GetTarget();
        Unit* caster = GetCaster();
        if (!target->IsInCombat() && !target->IsPetInCombat() &&
            (!caster || (!caster->IsInCombat() && !caster->IsPetInCombat())))
            return;
        PreventDefaultAction();
        target->RemoveAurasDueToSpell(SPELL_BLOOD_BOND_SPEED, GetCasterGUID());
        if (caster)
            caster->RemoveAurasDueToSpell(SPELL_BLOOD_BOND_SPEED, GetCasterGUID());
    }

    void ApplyRedirect(AuraEffect const*, AuraEffectHandleModes)
    {
        if (Unit* caster = GetCaster())
            if (Unit* target = GetTarget(); target && target != caster)
                target->GetThreatMgr().RegisterRedirectThreat(GetId(), caster->GetGUID(),
                    BloodBondThreatRedirectPercent);
    }

    void RemoveRedirect(AuraEffect const*, AuraEffectHandleModes)
    {
        if (Unit* target = GetTarget())
            target->GetThreatMgr().UnregisterRedirectThreat(GetId(), GetCasterGUID());
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_ascension_bloodmage_blood_bond::Check);
        OnEffectProc += AuraEffectProcFn(aura_ascension_bloodmage_blood_bond::Proc, EFFECT_0,
            SPELL_AURA_PROC_TRIGGER_SPELL);
        AfterEffectApply += AuraEffectApplyFn(aura_ascension_bloodmage_blood_bond::ApplyRedirect, EFFECT_0,
            SPELL_AURA_PROC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(aura_ascension_bloodmage_blood_bond::RemoveRedirect, EFFECT_0,
            SPELL_AURA_PROC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
        OnEffectPeriodic += AuraEffectPeriodicFn(aura_ascension_bloodmage_blood_bond::Speed, EFFECT_1,
            SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

class aura_ascension_bloodmage_atheranns_anguish : public AuraScript
{
    PrepareAuraScript(aura_ascension_bloodmage_atheranns_anguish);

    bool Validate(SpellInfo const* spellInfo) override
    {
        return spellInfo->Effects[EFFECT_0].IsAura(SPELL_AURA_DUMMY) &&
            spellInfo->Effects[EFFECT_0].TriggerSpell == SPELL_ATHERANNS_ANGUISH_EXPLOSION &&
            spellInfo->Effects[EFFECT_1].IsAura(SPELL_AURA_DUMMY) &&
            spellInfo->Effects[EFFECT_1].MiscValueB == AtherannsAnguishPercent &&
            spellInfo->Effects[EFFECT_2].IsAura(SPELL_AURA_DUMMY) &&
            ValidateSpellInfo({SPELL_ATHERANNS_ANGUISH_EXPLOSION});
    }

    void Calculate(AuraEffect const*, int32& amount, bool& canBeRecalculated)
    {
        amount = 0;
        canBeRecalculated = false;
    }

    bool Check(ProcEventInfo& event)
    {
        DamageInfo const* damage = event.GetDamageInfo();
        Unit* caster = GetCaster();
        return caster && damage && damage->GetDamage() && event.GetActor() == caster &&
            damage->GetAttacker() == caster && damage->GetVictim() == GetTarget() &&
            (!damage->GetSpellInfo() || damage->GetSpellInfo()->Id != SPELL_ATHERANNS_ANGUISH_EXPLOSION);
    }

    void Accumulate(AuraEffect const* effect, ProcEventInfo& event)
    {
        PreventDefaultAction();
        AuraEffect* remainder = GetEffect(EFFECT_2);
        uint64 total = uint64(std::max(0, effect->GetAmount())) * AtherannsAnguishScale;
        if (remainder)
            total += uint64(std::clamp(remainder->GetAmount(), 0, int32(AtherannsAnguishScale - 1)));
        total += uint64(event.GetDamageInfo()->GetDamage()) * AtherannsAnguishPercent;
        total = std::min(total, uint64(std::numeric_limits<int32>::max()) * AtherannsAnguishScale);
        GetEffect(EFFECT_0)->SetAmount(int32(total / AtherannsAnguishScale));
        if (remainder)
            remainder->SetAmount(int32(total % AtherannsAnguishScale));
    }

    void Explode(AuraEffect const* effect, AuraEffectHandleModes)
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;

        Unit* caster = GetCaster();
        Unit* target = GetTarget();
        int32 const amount = effect->GetAmount();
        if (!caster || !caster->IsAlive() || !caster->IsInWorld() || !target->IsAlive() || !target->IsInWorld() ||
            caster->GetMap() != target->GetMap() || amount <= 0)
            return;

        caster->CastCustomSpell(SPELL_ATHERANNS_ANGUISH_EXPLOSION, SPELLVALUE_BASE_POINT0, amount, target,
            TRIGGERED_FULL_MASK, nullptr, effect);
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(aura_ascension_bloodmage_atheranns_anguish::Calculate,
            EFFECT_ALL, SPELL_AURA_DUMMY);
        DoCheckProc += AuraCheckProcFn(aura_ascension_bloodmage_atheranns_anguish::Check);
        OnEffectProc += AuraEffectProcFn(aura_ascension_bloodmage_atheranns_anguish::Accumulate,
            EFFECT_0, SPELL_AURA_DUMMY);
        AfterEffectRemove += AuraEffectRemoveFn(aura_ascension_bloodmage_atheranns_anguish::Explode,
            EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

class spell_ascension_bloodmage_atheranns_anguish_explosion : public SpellScript
{
    PrepareSpellScript(spell_ascension_bloodmage_atheranns_anguish_explosion);

    bool Validate(SpellInfo const* spellInfo) override
    {
        SpellEffectInfo const& effect = spellInfo->Effects[EFFECT_0];
        return effect.Effect == SPELL_EFFECT_SCHOOL_DAMAGE && effect.DieSides == 1 &&
            !effect.RealPointsPerLevel && !effect.PointsPerComboPoint;
    }

    bool Load() override
    {
        return GetSpell()->IsTriggered();
    }

    void SetAccumulatedDamage(SpellEffIndex index)
    {
        PreventHitDefaultEffect(index);
        int64 const amount = int64(GetSpellValue()->EffectBasePoints[EFFECT_0]) + 1;
        SetHitDamage(int32(std::clamp<int64>(amount, 0, std::numeric_limits<int32>::max())));
    }

    void Register() override
    {
        OnEffectLaunchTarget += SpellEffectFn(
            spell_ascension_bloodmage_atheranns_anguish_explosion::SetAccumulatedDamage,
            EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

bool IsInfuseContributor(Unit* caster, Unit* attacker)
{
    if (!caster || !attacker)
        return false;
    if (attacker == caster)
        return true;

    Player* casterPlayer = caster->GetCharmerOrOwnerPlayerOrPlayerItself();
    Unit* source = attacker->GetCharmerOrOwnerPlayerOrPlayerItself();
    if (!casterPlayer || !source)
        return false;
    if (source == casterPlayer)
        return true;

    Group* group = casterPlayer->GetGroup();
    return group && group->IsMember(source->GetGUID());
}

class spell_ascension_bloodmage_infuse_unleash : public SpellScript
{
    PrepareSpellScript(spell_ascension_bloodmage_infuse_unleash);

    bool Validate(SpellInfo const* spellInfo) override
    {
        SpellEffectInfo const& effect = spellInfo->Effects[EFFECT_0];
        return spellInfo->Id == SPELL_INFUSE_UNLEASH && effect.Effect == SPELL_EFFECT_SCHOOL_DAMAGE &&
            effect.DieSides == 1 && !effect.RealPointsPerLevel && !effect.PointsPerComboPoint;
    }

    bool Load() override
    {
        return GetSpell()->IsTriggered();
    }

    void SetStoredDamage(SpellEffIndex index)
    {
        PreventHitDefaultEffect(index);
        SetHitDamage(GetSpellValue()->EffectBasePoints[EFFECT_0] + 1);
    }

    void Register() override
    {
        OnEffectLaunchTarget += SpellEffectFn(
            spell_ascension_bloodmage_infuse_unleash::SetStoredDamage,
            EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

class aura_ascension_bloodmage_infuse : public AuraScript
{
    PrepareAuraScript(aura_ascension_bloodmage_infuse);

    bool Validate(SpellInfo const* spellInfo) override
    {
        return spellInfo->SpellFamilyName == 26 &&
            spellInfo->Effects[EFFECT_0].IsAura(SPELL_AURA_DUMMY) &&
            spellInfo->Effects[EFFECT_0].TriggerSpell == SPELL_INFUSE_UNLEASH &&
            spellInfo->Effects[EFFECT_1].IsAura() &&
            ValidateSpellInfo({SPELL_INFUSE_UNLEASH});
    }

    void Unleash(AuraEffect const* effect, AuraEffectHandleModes)
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;

        Unit* caster = GetCaster();
        Unit* target = GetTarget();
        uint64 const stored = GetAura()->GetScriptValue(SPELL_INFUSE);
        if (!caster || !caster->IsAlive() || !caster->IsInWorld() || !target->IsAlive() ||
            !target->IsInWorld() || caster->GetMap() != target->GetMap() || !stored)
            return;

        caster->CastCustomSpell(SPELL_INFUSE_UNLEASH, SPELLVALUE_BASE_POINT0,
            int32(std::min<uint64>(stored, uint64(std::numeric_limits<int32>::max()))), target,
            TRIGGERED_FULL_MASK, nullptr, effect);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(aura_ascension_bloodmage_infuse::Unleash,
            EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

class bloodmage_infuse_accumulation : public UnitScript
{
public:
    bloodmage_infuse_accumulation() : UnitScript("bloodmage_infuse_accumulation", true,
        {UNITHOOK_MODIFY_MELEE_DAMAGE, UNITHOOK_MODIFY_SPELL_DAMAGE_TAKEN,
        UNITHOOK_MODIFY_PERIODIC_DAMAGE_AURAS_TICK, UNITHOOK_ON_BEFORE_HEAL_ABSORB}) { }

    void ModifyMeleeDamage(Unit* target, Unit* attacker, uint32& amount) override
    {
        Accumulate(target, attacker, amount);
    }

    void ModifySpellDamageTaken(Unit* target, Unit* attacker, int32& amount,
        SpellInfo const* info) override
    {
        if (amount > 0 && info && !info->AscensionInheritsResolvedAmount)
            Accumulate(target, attacker, uint32(amount));
    }

    void ModifyPeriodicDamageAurasTick(Unit* target, Unit* attacker, uint32& amount,
        SpellInfo const* info) override
    {
        if (info && !info->AscensionInheritsResolvedAmount && !info->IsPositive() &&
            !info->HasAura(SPELL_AURA_PERIODIC_DAMAGE_PERCENT))
            Accumulate(target, attacker, amount);
    }

private:
    void Accumulate(Unit* victim, Unit* attacker, uint32 damage)
    {
        if (!damage || !attacker || !victim || attacker == victim || !victim->HasAura(SPELL_INFUSE))
            return;

        for (AuraEffect* effect : victim->GetAuraEffectsByType(SPELL_AURA_DUMMY))
        {
            if (effect->GetId() != SPELL_INFUSE || effect->GetEffIndex() != EFFECT_0)
                continue;

            Aura* aura = effect->GetBase();
            Unit* caster = aura->GetCaster();
            if (aura->IsRemoved() || !caster || !IsInfuseContributor(caster, attacker))
                continue;

            uint64 const cap = uint64(caster->GetMaxHealth()) * InfuseDamageCapMultiplier;
            uint64 const pool = aura->GetScriptValue(SPELL_INFUSE);
            uint64 const remainder = aura->GetScriptValue(InfuseRemainderScriptValue);
            uint64 const total = pool * InfusePoolScale + remainder +
                uint64(damage) * InfuseAccumulationPercent;
            uint64 const scaled = total / InfusePoolScale;
            uint64 const stored = std::min<uint64>(scaled, cap);
            uint32 const leftover = scaled <= cap ? uint32(total % InfusePoolScale) : 0;
            if (stored == pool && leftover == remainder)
                continue;

            aura->SetScriptValue(SPELL_INFUSE, stored);
            aura->SetScriptValue(InfuseRemainderScriptValue, leftover);
            if (AuraEffect* absorb = aura->GetEffect(EFFECT_1))
                absorb->SetAmount(int32(std::min<uint64>(stored, uint64(std::numeric_limits<int32>::max()))));
        }
    }

    void OnBeforeHealAbsorb(HealInfo& healInfo) override
    {
        Unit* target = healInfo.GetTarget();
        if (!healInfo.GetHeal() || !target || !target->HasAura(SPELL_INFUSE))
            return;

        for (AuraEffect* effect : target->GetAuraEffectsByType(SPELL_AURA_DUMMY))
        {
            if (effect->GetId() != SPELL_INFUSE || effect->GetEffIndex() != EFFECT_0)
                continue;

            AuraEffect* absorb = effect->GetBase()->GetEffect(EFFECT_1);
            int32 const capacity = absorb ? absorb->GetAmount() : 0;
            uint32 const absorbed = std::min<uint32>(uint32(std::max(0, capacity)), healInfo.GetHeal());
            if (!absorbed)
                continue;

            absorb->SetAmount(capacity - int32(absorbed));
            healInfo.AbsorbHeal(absorbed);
        }
    }
};

class aura_ascension_bloodmage_night_stalker : public AuraScript
{
    PrepareAuraScript(aura_ascension_bloodmage_night_stalker);

    void Tick(AuraEffect const*)
    {
        Unit* target = GetTarget();
        if (AscensionRealmClock::IsNight() || !target->IsOutdoors() || target->GetMap()->IsDungeon())
            return;

        PreventDefaultAction();
        target->RemoveAurasDueToSpell(SPELL_NIGHT_STALKER_BUFF, target->GetGUID());
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(aura_ascension_bloodmage_night_stalker::Tick,
            EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

class aura_ascension_bloodmage_sanguine_essence : public AuraScript
{
    PrepareAuraScript(aura_ascension_bloodmage_sanguine_essence);

    bool Validate(SpellInfo const* info) override
    {
        SpellInfo const* heal = sSpellMgr->GetSpellInfo(SPELL_SANGUINE_ESSENCE_HEAL);
        SpellInfo const* damage = sSpellMgr->GetSpellInfo(SPELL_SANGUINE_ESSENCE_DAMAGE);
        return info->Id == SPELL_SANGUINE_ESSENCE && info->Effects[EFFECT_0].IsAura(AuraType(354)) &&
            info->Effects[EFFECT_0].TriggerSpell == SPELL_SANGUINE_ESSENCE_HEAL && heal &&
            heal->Effects[EFFECT_0].IsAura(SPELL_AURA_PERIODIC_HEAL) && damage &&
            damage->Effects[EFFECT_0].IsAura(SPELL_AURA_PERIODIC_DAMAGE);
    }

    bool Check(ProcEventInfo& event)
    {
        SpellInfo const* info = event.GetSpellInfo();
        HealInfo const* heal = event.GetHealInfo();
        DamageInfo const* damage = event.GetDamageInfo();
        if (!info || event.GetActor() != GetTarget())
            return false;
        if (AscensionBloodmage::GetEmpowerment(info->Id) == AscensionBloodmage::Mend)
            return heal && heal->GetHeal() && heal->GetTarget() && heal->GetTarget()->IsAlive();
        return info->SpellFamilyName == 26 && (info->SpellFamilyFlags[1] & 8192) && damage &&
            damage->GetDamage() && damage->GetVictim() && damage->GetVictim()->IsAlive();
    }

    void Replicate(AuraEffect const* effect, ProcEventInfo& event)
    {
        PreventDefaultAction();
        HealInfo const* healing = event.GetHealInfo();
        uint64 const resolved = healing ? healing->GetHeal() : event.GetDamageInfo()->GetDamage();
        uint64 const amount = resolved *
            uint32(std::clamp(effect->GetAmount(), 0, 100)) / 100;
        if (!amount)
            return;

        int32 const perTick = int32(std::min<uint64>(amount, std::numeric_limits<int32>::max()));
        Unit* target = healing ? healing->GetTarget() : event.GetDamageInfo()->GetVictim();
        uint32 const spellId = healing ? SPELL_SANGUINE_ESSENCE_HEAL : SPELL_SANGUINE_ESSENCE_DAMAGE;
        GetTarget()->CastCustomSpell(spellId, SPELLVALUE_BASE_POINT0,
            perTick, target, TRIGGERED_FULL_MASK, nullptr, effect);
        if (AuraEffect* echo = target->GetAuraEffect(spellId, EFFECT_0,
            GetTarget()->GetGUID()))
        {
            echo->SetAmount(perTick);
            echo->SetCritChance(0.0f);
        }
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_ascension_bloodmage_sanguine_essence::Check);
        OnEffectProc += AuraEffectProcFn(aura_ascension_bloodmage_sanguine_essence::Replicate,
            EFFECT_0, AuraType(354));
    }
};

class aura_ascension_bloodmage_cardiac_arrest : public AuraScript
{
    PrepareAuraScript(aura_ascension_bloodmage_cardiac_arrest);

    bool Validate(SpellInfo const*) override { return ValidateSpellInfo({SPELL_CARDIAC_ARREST_LEECH}); }

    bool Check(ProcEventInfo& event)
    {
        return IsBloodmageDamageProc(GetTarget(), GetCaster(), event);
    }

    void Proc(AuraEffect const*, ProcEventInfo& event)
    {
        PreventDefaultAction();
        SpellInfo const* leech = sSpellMgr->AssertSpellInfo(SPELL_CARDIAC_ARREST_LEECH);
        int32 const amplitude = leech->Effects[EFFECT_0].Amplitude;
        int32 const duration = leech->GetMaxDuration();
        if (amplitude <= 0 || duration < amplitude)
            return;

        uint64 const ticks = uint64(duration / amplitude);
        uint64 const perTick = uint64(event.GetDamageInfo()->GetDamage()) * CardiacArrestDamagePercent / 100 / ticks;
        if (perTick)
            GetTarget()->CastCustomSpell(SPELL_CARDIAC_ARREST_LEECH, SPELLVALUE_BASE_POINT0,
                int32(std::min<uint64>(perTick, std::numeric_limits<int32>::max())), event.GetActionTarget(),
                TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_ascension_bloodmage_cardiac_arrest::Check);
        OnEffectProc += AuraEffectProcFn(aura_ascension_bloodmage_cardiac_arrest::Proc, EFFECT_0, AuraType(354));
    }
};

class spell_ascension_bloodmage_lunge : public SpellScript
{
    PrepareSpellScript(spell_ascension_bloodmage_lunge);

    SpellCastResult CheckJumpPath()
    {
        Unit* caster = GetCaster();
        Unit* target = GetExplTargetUnit();
        if (!caster || !target || !caster->IsInWorld())
            return SPELL_CAST_OK;
        if (!sDisableMgr->IsPathfindingEnabled(caster->FindMap()))
            return SPELL_CAST_OK;
        if (!target->IsWithinLOSInMap(caster))
            return SPELL_FAILED_LINE_OF_SIGHT;
        float const dist = GetSpellInfo()->Effects[EFFECT_0].CalcRadius(nullptr) +
            target->GetFloatValue(UNIT_FIELD_BOUNDINGRADIUS);
        Position dest = target->GetPosition();
        target->MovePositionToFirstCollision(dest, dist, static_cast<float>(M_PI));
        float const range = GetSpellInfo()->GetMaxRange(false, caster, GetSpell()) * 1.5f +
            target->GetCombatReach();
        PathGenerator path(caster);
        path.SetPathLengthLimit(range);
        bool const ok = path.CalculatePath(dest.GetPositionX(), dest.GetPositionY(), dest.GetPositionZ(), false);
        if (!ok || (path.GetPathType() & (PATHFIND_SHORT | PATHFIND_NOPATH | PATHFIND_INCOMPLETE)) ||
            path.IsInvalidDestinationZ(target))
            return SPELL_FAILED_NOPATH;
        return SPELL_CAST_OK;
    }

    void FaceTarget(SpellEffIndex)
    {
        Unit* target = GetExplTargetUnit();
        WorldLocation const* destination = GetExplTargetDest();
        if (target && destination)
            GetSpell()->SetJumpFinalOrientation(destination->GetAngle(target));
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_ascension_bloodmage_lunge::CheckJumpPath);
        OnEffectLaunch += SpellEffectFn(spell_ascension_bloodmage_lunge::FaceTarget,
            EFFECT_0, SPELL_EFFECT_JUMP_DEST);
    }
};

constexpr size_t MaxBloodOrbs = 6;
std::mutex BloodOrbMutex;
std::unordered_map<ObjectGuid, std::vector<ObjectGuid>> ActiveBloodOrbs;

bool IsLiveBloodOrb(Creature* creature, ObjectGuid ownerGuid)
{
    TempSummon const* temp = creature ? creature->ToTempSummon() : nullptr;
    return temp && creature->IsInWorld() && creature->IsAlive() &&
        temp->GetSummonType() != TEMPSUMMON_DESPAWNED &&
        creature->GetEntry() == NPC_BLOOD_ORB && creature->GetOwnerGUID() == ownerGuid;
}

class bloodmage_blood_orb_lifecycle : public PlayerScript
{
public:
    bloodmage_blood_orb_lifecycle() : PlayerScript("bloodmage_blood_orb_lifecycle", {PLAYERHOOK_ON_LOGOUT}) { }

    void OnPlayerLogout(Player* player) override
    {
        std::lock_guard<std::mutex> lock(BloodOrbMutex);
        ActiveBloodOrbs.erase(player->GetGUID());
    }
};

class spell_ascension_bloodmage_blood_orb_spawn : public SpellScript
{
    PrepareSpellScript(spell_ascension_bloodmage_blood_orb_spawn);

    void Summon(SpellEffIndex index)
    {
        PreventHitDefaultEffect(index);
        Player* player = GetCaster()->ToPlayer();
        int32 duration = GetSpellInfo()->GetDuration();
        if (!player || duration <= 0)
            return;

        ObjectGuid const ownerGuid = player->GetGUID();
        std::vector<ObjectGuid> tracked;
        {
            std::lock_guard<std::mutex> lock(BloodOrbMutex);
            auto itr = ActiveBloodOrbs.find(ownerGuid);
            if (itr != ActiveBloodOrbs.end())
                tracked = itr->second;
        }

        std::vector<Creature*> liveOrbs;
        liveOrbs.reserve(tracked.size() + 1);
        for (ObjectGuid guid : tracked)
            if (Creature* creature = ObjectAccessor::GetCreature(*player, guid))
                if (IsLiveBloodOrb(creature, ownerGuid))
                    liveOrbs.push_back(creature);

        player->ApplySpellMod(GetSpellInfo()->Id, SPELLMOD_DURATION, duration);
        Position const position =
            player->GetRandomPoint(*player, GetSpellInfo()->Effects[index].CalcRadius(player));
        if (TempSummon* orb = player->SummonCreature(NPC_BLOOD_ORB, position, TEMPSUMMON_TIMED_DESPAWN,
            uint32(duration)))
        {
            orb->SetOwnerGUID(ownerGuid);
            orb->SetUInt32Value(UNIT_CREATED_BY_SPELL, GetSpellInfo()->Id);
            if (IsLiveBloodOrb(orb, ownerGuid))
                liveOrbs.push_back(orb);
        }

        while (liveOrbs.size() > MaxBloodOrbs)
        {
            liveOrbs.front()->DespawnOrUnsummon();
            liveOrbs.erase(liveOrbs.begin());
        }

        std::vector<ObjectGuid> kept;
        kept.reserve(liveOrbs.size());
        for (Creature* creature : liveOrbs)
            if (IsLiveBloodOrb(creature, ownerGuid))
                kept.push_back(creature->GetGUID());

        std::lock_guard<std::mutex> lock(BloodOrbMutex);
        if (player->IsInWorld() && !kept.empty())
            ActiveBloodOrbs[ownerGuid] = std::move(kept);
        else
            ActiveBloodOrbs.erase(ownerGuid);
    }

    void Register() override
    {
        OnEffectHit += SpellEffectFn(spell_ascension_bloodmage_blood_orb_spawn::Summon,
            EFFECT_0, SPELL_EFFECT_SUMMON);
    }
};

struct npc_ascension_bloodmage_blood_orb : public ScriptedAI
{
    explicit npc_ascension_bloodmage_blood_orb(Creature* creature) : ScriptedAI(creature) { }

    void AttackStart(Unit*) override { }
    void MoveInLineOfSight(Unit*) override { }
    void EnterEvadeMode(EvadeReason) override { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        Player* player = summoner ? summoner->ToPlayer() : nullptr;
        if (!player)
        {
            me->DespawnOrUnsummon();
            return;
        }

        me->SetOwnerGUID(player->GetGUID());
        me->SetReactState(REACT_PASSIVE);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
        me->CastSpell(me, SPELL_BLOOD_ORB_PERIODIC, true);
    }
};

class spell_ascension_bloodmage_blood_orb_pickup : public SpellScript
{
    PrepareSpellScript(spell_ascension_bloodmage_blood_orb_pickup);

    bool Validate(SpellInfo const*) override
    {
        return ValidateSpellInfo({SPELL_DARKCASTING, SPELL_BLOOD_ORB_PERIODIC, SPELL_BLOOD_ORB_CDR});
    }

    void SelectOwner(std::list<WorldObject*>& targets)
    {
        ObjectGuid const owner = GetCaster()->GetOwnerGUID();
        targets.remove_if([owner](WorldObject* object)
        {
            Unit* unit = object->ToUnit();
            return !unit || unit->GetGUID() != owner || !unit->IsAlive();
        });
    }

    void Collect(SpellEffIndex index)
    {
        PreventHitDefaultEffect(index);
        Creature* orb = GetCaster()->ToCreature();
        Unit* owner = GetHitUnit();
        if (!orb || !owner || !orb->HasAura(SPELL_BLOOD_ORB_PERIODIC))
            return;

        orb->RemoveAurasDueToSpell(SPELL_BLOOD_ORB_PERIODIC);
        owner->CastSpell(owner, SPELL_DARKCASTING, true);
        owner->CastSpell(owner, SPELL_BLOOD_ORB_CDR, true);
        orb->DespawnOrUnsummon();
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(
            spell_ascension_bloodmage_blood_orb_pickup::SelectOwner, EFFECT_0, TARGET_UNIT_SRC_AREA_ALLY);
        OnEffectLaunchTarget += SpellEffectFn(spell_ascension_bloodmage_blood_orb_pickup::Collect,
            EFFECT_0, SPELL_EFFECT_TRIGGER_SPELL);
    }
};

class aura_ascension_blood_veil : public AuraScript
{
    PrepareAuraScript(aura_ascension_blood_veil);

    bool Validate(SpellInfo const* spellInfo) override
    {
        return spellInfo->SpellFamilyName == 26 &&
            spellInfo->Effects[EFFECT_0].IsAura(SPELL_AURA_DUMMY) &&
            spellInfo->Effects[EFFECT_1].IsAura(SPELL_AURA_SCHOOL_ABSORB) &&
            spellInfo->Effects[EFFECT_0].BasePoints + 1 > 0;
    }

    void Calculate(AuraEffect const*, int32& amount, bool& recalculate)
    {
        Player* caster = GetCaster() ? GetCaster()->ToPlayer() : nullptr;
        if (!caster)
            return;
        amount += int32(caster->GetStat(STAT_SPIRIT) * BloodVeilSpiritScale +
            caster->GetTotalAttackPowerValue(BASE_ATTACK) * BloodVeilAttackPowerScale);
        recalculate = false;
    }

    void Absorb(AuraEffect*, DamageInfo& damage, uint32& absorb)
    {
        uint32 const percent = uint32(std::clamp(GetSpellInfo()->Effects[EFFECT_0].BasePoints + 1, 0, 100));
        absorb = uint32(std::min<uint64>(absorb, uint64(damage.GetDamage()) * percent / 100));
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(aura_ascension_blood_veil::Calculate,
            EFFECT_1, SPELL_AURA_SCHOOL_ABSORB);
        OnEffectAbsorb += AuraEffectAbsorbFn(aura_ascension_blood_veil::Absorb, EFFECT_1);
    }
};

class bloodmage_hunter_and_hunted_login : public PlayerScript
{
public:
    bloodmage_hunter_and_hunted_login() : PlayerScript("bloodmage_hunter_and_hunted_login",
        {PLAYERHOOK_ON_LOGIN}) { }

    void OnPlayerLogin(Player* player) override
    {
        EnsureHunterAndHuntedBloodgale(player);
    }
};

class spell_ascension_bloodmage_bloodgale : public SpellScript
{
    PrepareSpellScript(spell_ascension_bloodmage_bloodgale);

    SpellCastResult CheckArmed()
    {
        Player* player = GetCaster() ? GetCaster()->ToPlayer() : nullptr;
        if (player && player->getClass() == CLASS_SON_OF_ARUGAL &&
            (IsInCursedForm(player) || !IsBloodgaleArmed(player)))
            return SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;
        return SPELL_CAST_OK;
    }

    void AdjustDestination(SpellDestination& dest)
    {
        Unit* caster = GetCaster();
        if (!caster)
            return;
        Map* map = caster->FindMap();
        if (!map)
            return;
        float const dist = GetSpellInfo()->Effects[EFFECT_1].CalcRadius(caster);
        if (dist <= 0.0f)
            return;
        Position const start = caster->GetPosition();
        float const angle = start.GetOrientation() + static_cast<float>(M_PI);
        float const dirX = std::cos(angle);
        float const dirY = std::sin(angle);
        float destX = start.GetPositionX() + dirX * dist;
        float destY = start.GetPositionY() + dirY * dist;
        float destZ = start.GetPositionZ();
        Acore::NormalizeMapCoord(destX);
        Acore::NormalizeMapCoord(destY);
        if (!Acore::IsValidMapCoord(start.GetPositionX(), start.GetPositionY(), start.GetPositionZ()) ||
            !Acore::IsValidMapCoord(destX, destY, destZ) ||
            !map->CheckCollisionAndGetValidCoords(caster, start.GetPositionX(), start.GetPositionY(),
                start.GetPositionZ(), destX, destY, destZ, false))
        {
            destX = start.GetPositionX();
            destY = start.GetPositionY();
            destZ = start.GetPositionZ();
        }
        else
        {
            uint32 const phasemask = caster->GetPhaseMask();
            float const halfHeight = std::max(0.5f, caster->GetCollisionHeight() * 0.5f);
            float hitX = destX;
            float hitY = destY;
            float hitZ = destZ + halfHeight;
            bool const staticCol = map->GetMapCollisionData().GetStaticTree().GetObjectHitPos(
                start.GetPositionX(), start.GetPositionY(), start.GetPositionZ() + halfHeight,
                destX, destY, destZ + halfHeight, hitX, hitY, hitZ, -0.5f);
            float dynX = hitX;
            float dynY = hitY;
            float dynZ = hitZ;
            bool const dynCol = map->GetMapCollisionData().GetDynamicTree().GetObjectHitPos(
                phasemask, start.GetPositionX(), start.GetPositionY(), start.GetPositionZ() + halfHeight,
                hitX, hitY, hitZ, dynX, dynY, dynZ, -0.5f);
            if (staticCol || dynCol)
            {
                float const colX = dynCol ? dynX : hitX;
                float const colY = dynCol ? dynY : hitY;
                if ((colX - start.GetPositionX()) * dirX + (colY - start.GetPositionY()) * dirY <= 0.0f)
                {
                    destX = start.GetPositionX();
                    destY = start.GetPositionY();
                    destZ = start.GetPositionZ();
                }
                else
                {
                    destX = colX;
                    destY = colY;
                    float const groundZ =
                        map->GetHeight(phasemask, destX, destY, start.GetPositionZ() + 2.0f, true, 10.0f);
                    destZ = groundZ > INVALID_HEIGHT ? groundZ : start.GetPositionZ();
                }
            }
        }
        if (std::fabs(destZ - start.GetPositionZ()) > 6.0f)
        {
            destX = start.GetPositionX();
            destY = start.GetPositionY();
            destZ = start.GetPositionZ();
        }
        Position landed(destX, destY, destZ, start.GetOrientation());
        dest.Relocate(landed);
    }

    void Disarm()
    {
        Player* player = GetCaster() ? GetCaster()->ToPlayer() : nullptr;
        if (player && player->getClass() == CLASS_SON_OF_ARUGAL && !GetSpell()->IsTriggered())
            ClearHunterAndHuntedReactivation(player);
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_ascension_bloodmage_bloodgale::CheckArmed);
        OnDestinationTargetSelect += SpellDestinationTargetSelectFn(
            spell_ascension_bloodmage_bloodgale::AdjustDestination, EFFECT_1, TARGET_DEST_DEST_BACK);
        AfterCast += SpellCastFn(spell_ascension_bloodmage_bloodgale::Disarm);
    }
};

class bloodmage_nightmare_casts : public AllSpellScript
{
public:
    bloodmage_nightmare_casts() : AllSpellScript("bloodmage_nightmare_casts",
        {ALLSPELLHOOK_ON_BEFORE_EFFECTS, ALLSPELLHOOK_ON_CAST}) { }

    void OnSpellBeforeEffects(Spell* spell, Unit* caster, SpellInfo const* info) override
    {
        Player* player = caster ? caster->ToPlayer() : nullptr;
        if (!player || player->getClass() != CLASS_SON_OF_ARUGAL || !info || spell->IsTriggered() ||
            info->PowerType != POWER_RAGE || spell->GetPowerCost() <= 0 ||
            !player->HasAura(SPELL_NIGHTMARE_TALENT) || player->GetHealthPct() <= 50.0f)
            return;
        SpellInfo const* selfDamage = sSpellMgr->GetSpellInfo(SPELL_NIGHTMARE_SELF_DAMAGE);
        SpellInfo const* bonus = sSpellMgr->GetSpellInfo(SPELL_NIGHTMARE_BUFF);
        if (!selfDamage || !bonus)
            return;
        int32 const cost = int32(player->CountPctFromMaxHealth(selfDamage->Effects[EFFECT_1].CalcValue()));
        int32 const increase = bonus->Effects[EFFECT_0].CalcValue();
        if (cost <= 0 || increase <= 0)
            return;
        player->ModifyHealth(-cost);
        spell->SetScriptValue(AscensionBloodmage::NightmareTalent, uint64(increase));
    }

    void OnSpellCast(Spell* spell, Unit* caster, SpellInfo const* info, bool) override
    {
        Player* player = caster ? caster->ToPlayer() : nullptr;
        if (player && player->getClass() == CLASS_SON_OF_ARUGAL && info && !spell->IsTriggered() &&
            info->SpellFamilyName == 26 && (info->SpellFamilyFlags[0] & AcuityConsumerClassMask0))
            player->RemoveAurasDueToSpell(SPELL_ATHERANNS_ACUITY);
    }
};

class aura_ascension_bloodmage_ultra_instinct : public AuraScript
{
    PrepareAuraScript(aura_ascension_bloodmage_ultra_instinct);

    bool Validate(SpellInfo const*) override
    {
        return ValidateSpellInfo({SPELL_ULTRA_INSTINCT_BUFF});
    }

    void HandleProc(AuraEffect const*, ProcEventInfo&)
    {
        PreventDefaultAction();
        Unit* owner = GetTarget();
        if (!owner)
            return;
        if (Aura* buff = owner->GetAura(SPELL_ULTRA_INSTINCT_BUFF))
        {
            int32 const remaining = buff->GetDuration();
            if (remaining <= UltraInstinctDurationCutMs)
            {
                buff->Remove();
                return;
            }
            buff->ModStackAmount(1);
            buff->SetDuration(remaining - UltraInstinctDurationCutMs);
            return;
        }
        owner->CastSpell(owner, SPELL_ULTRA_INSTINCT_BUFF, true);
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(aura_ascension_bloodmage_ultra_instinct::HandleProc,
            EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};

class aura_ascension_bloodmage_shadow_vigil : public AuraScript
{
    PrepareAuraScript(aura_ascension_bloodmage_shadow_vigil);

    void SyncThreat(AuraEffect const*, AuraEffectHandleModes)
    {
        if (Unit* target = GetTarget(); target && target->IsAlive() && target->IsPlayer())
            target->GetThreatMgr().UpdateMyTempModifiers();
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(aura_ascension_bloodmage_shadow_vigil::SyncThreat,
            EFFECT_0, SPELL_AURA_MOD_TOTAL_THREAT, AURA_EFFECT_HANDLE_CHANGE_AMOUNT_MASK);
        AfterEffectRemove += AuraEffectRemoveFn(aura_ascension_bloodmage_shadow_vigil::SyncThreat,
            EFFECT_0, SPELL_AURA_MOD_TOTAL_THREAT, AURA_EFFECT_HANDLE_CHANGE_AMOUNT_MASK);
    }
};

class aura_ascension_bloodmage_aortic_aegis : public AuraScript
{
    PrepareAuraScript(aura_ascension_bloodmage_aortic_aegis);

    bool Check(ProcEventInfo& event)
    {
        return event.GetActor() == GetTarget() && event.GetSpellInfo() &&
            IsBloodVeilRank(event.GetSpellInfo()->Id) && event.GetActionTarget();
    }

    void HandleProc(AuraEffect const*, ProcEventInfo& event)
    {
        PreventDefaultAction();
        Unit* caster = GetTarget();
        Unit* shieldTarget = event.GetActionTarget();
        SpellInfo const* castInfo = event.GetSpellInfo();
        if (!caster || !shieldTarget || !castInfo)
            return;
        Player* targetPlayer = shieldTarget->ToPlayer();
        Group* group = targetPlayer ? targetPlayer->GetGroup() : nullptr;
        if (!group)
            return;
        uint8 const subgroup = targetPlayer->GetSubGroup();
        for (GroupReference* itr = group->GetFirstMember(); itr != nullptr; itr = itr->next())
        {
            Player* member = itr->GetSource();
            if (!member || member == targetPlayer || itr->getSubGroup() != subgroup)
                continue;
            if (!member->IsAlive() || !member->IsInMap(targetPlayer) || !caster->IsFriendlyTo(member) ||
                !targetPlayer->IsWithinDistInMap(member, AorticAegisRange))
                continue;
            caster->AddAura(castInfo->Id, member);
        }
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_ascension_bloodmage_aortic_aegis::Check);
        OnEffectProc += AuraEffectProcFn(aura_ascension_bloodmage_aortic_aegis::HandleProc,
            EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};

constexpr uint32 MaxBloodTrailPools = 8;
constexpr float BloodTrailOverlapRange = 2.5f;
constexpr uint32 BloodTrailRefreshCooldownMs = 1200;

struct BloodTrailPool
{
    ObjectGuid guid;
    uint32 mapId;
    uint32 instanceId;
};

std::mutex bloodTrailMutex;
std::unordered_map<ObjectGuid, std::vector<BloodTrailPool>> bloodTrailPools;

void RememberBloodTrailPool(ObjectGuid casterGuid, DynamicObject const* pool)
{
    if (!casterGuid || !pool)
        return;
    std::lock_guard<std::mutex> lock(bloodTrailMutex);
    bloodTrailPools[casterGuid].push_back({pool->GetGUID(), pool->GetMapId(), pool->GetInstanceId()});
}

void ForgetBloodTrailPool(ObjectGuid casterGuid, ObjectGuid poolGuid, uint32 mapId, uint32 instanceId)
{
    if (!casterGuid || !poolGuid)
        return;
    std::lock_guard<std::mutex> lock(bloodTrailMutex);
    auto itr = bloodTrailPools.find(casterGuid);
    if (itr == bloodTrailPools.end())
        return;
    auto& entries = itr->second;
    entries.erase(std::remove_if(entries.begin(), entries.end(),
        [poolGuid, mapId, instanceId](BloodTrailPool const& entry)
        {
            return entry.guid == poolGuid && entry.mapId == mapId && entry.instanceId == instanceId;
        }), entries.end());
    if (entries.empty())
        bloodTrailPools.erase(itr);
}

class spell_ascension_bloodmage_blood_trail : public SpellScript
{
    PrepareSpellScript(spell_ascension_bloodmage_blood_trail);

    bool Validate(SpellInfo const* info) override
    {
        return info && info->Id == SPELL_BLOOD_TRAIL &&
            info->Effects[EFFECT_1].Effect == SPELL_EFFECT_PERSISTENT_AREA_AURA;
    }

    void HandlePool(SpellEffIndex effIndex)
    {
        Unit* caster = GetCaster();
        if (caster && caster->GetEntry() == WORLD_TRIGGER)
            caster = GetOriginalCaster();
        WorldLocation const* dest = GetHitDest();
        Map* map = caster ? caster->FindMap() : nullptr;
        if (!caster || !dest || !map || !caster->IsInWorld() ||
            !ObjectAccessor::GetUnit(*caster, caster->GetGUID()) || !dest->IsPositionValid())
            return;

        struct LivePool
        {
            BloodTrailPool entry;
            DynamicObject* dyn;
            int32 duration;
            uint32 ageMs;
            bool overlaps;
        };

        std::vector<DynamicObject*> toRemove;
        bool suppress = false;
        ObjectGuid const casterGuid = caster->GetGUID();
        uint32 const mapId = map->GetId();
        uint32 const instanceId = map->GetInstanceId();
        uint32 const nowMs = uint32(GameTime::GetGameTimeMS().count());

        {
            std::lock_guard<std::mutex> lock(bloodTrailMutex);
            auto itr = bloodTrailPools.find(casterGuid);
            if (itr != bloodTrailPools.end())
            {
                std::vector<LivePool> live;
                live.reserve(itr->second.size());
                for (BloodTrailPool const& entry : itr->second)
                {
                    if (entry.mapId != mapId || entry.instanceId != instanceId)
                        continue;
                    DynamicObject* dyn = map->GetDynamicObject(entry.guid);
                    if (!dyn || !dyn->IsInWorld() || dyn->GetSpellId() != SPELL_BLOOD_TRAIL ||
                        dyn->GetCasterGUID() != casterGuid)
                        continue;
                    uint32 const ageMs = getMSTimeDiff(dyn->GetUInt32Value(DYNAMICOBJECT_CASTTIME), nowMs);
                    bool const overlaps = dyn->InSamePhase(caster) &&
                        dyn->GetExactDist(dest) <= BloodTrailOverlapRange;
                    live.push_back({entry, dyn, dyn->GetDuration(), ageMs, overlaps});
                }

                for (LivePool const& pool : live)
                {
                    if (pool.overlaps && pool.ageMs < BloodTrailRefreshCooldownMs)
                    {
                        suppress = true;
                        break;
                    }
                }

                if (suppress)
                {
                    if (live.empty())
                        bloodTrailPools.erase(itr);
                    else
                    {
                        itr->second.clear();
                        for (LivePool const& pool : live)
                            itr->second.push_back(pool.entry);
                    }
                }
                else
                {
                    std::vector<LivePool> remaining;
                    remaining.reserve(live.size());
                    for (LivePool const& pool : live)
                    {
                        if (pool.overlaps)
                            toRemove.push_back(pool.dyn);
                        else
                            remaining.push_back(pool);
                    }

                    while (remaining.size() >= MaxBloodTrailPools)
                    {
                        auto oldest = std::min_element(remaining.begin(), remaining.end(),
                            [](LivePool const& a, LivePool const& b) { return a.duration < b.duration; });
                        toRemove.push_back(oldest->dyn);
                        remaining.erase(oldest);
                    }

                    if (remaining.empty())
                        bloodTrailPools.erase(itr);
                    else
                    {
                        itr->second.clear();
                        for (LivePool const& pool : remaining)
                            itr->second.push_back(pool.entry);
                    }
                }
            }
        }

        if (suppress)
        {
            PreventHitDefaultEffect(effIndex);
            return;
        }

        for (DynamicObject* dyn : toRemove)
            dyn->Remove();
    }

    void Register() override
    {
        OnEffectHit += SpellEffectFn(spell_ascension_bloodmage_blood_trail::HandlePool,
            EFFECT_1, SPELL_EFFECT_PERSISTENT_AREA_AURA);
    }
};

class aura_ascension_bloodmage_blood_trail : public AuraScript
{
    PrepareAuraScript(aura_ascension_bloodmage_blood_trail);

    bool Validate(SpellInfo const* info) override
    {
        return info && info->Id == SPELL_BLOOD_TRAIL &&
            info->Effects[EFFECT_1].IsAura(SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }

    bool Load() override
    {
        if (GetType() == DYNOBJ_AURA_TYPE)
        {
            if (DynamicObject const* pool = GetDynobjOwner())
            {
                _casterGuid = GetCasterGUID();
                _poolGuid = pool->GetGUID();
                _mapId = pool->GetMapId();
                _instanceId = pool->GetInstanceId();
                RememberBloodTrailPool(_casterGuid, pool);
            }
        }
        return true;
    }

    void Unload() override
    {
        ForgetBloodTrailPool(_casterGuid, _poolGuid, _mapId, _instanceId);
    }

    void GuardCursedForm(AuraEffect const*)
    {
        if (!IsInCursedForm(GetTarget()))
            PreventDefaultAction();
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(aura_ascension_bloodmage_blood_trail::GuardCursedForm,
            EFFECT_1, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }

    ObjectGuid _casterGuid;
    ObjectGuid _poolGuid;
    uint32 _mapId = 0;
    uint32 _instanceId = 0;
};

class aura_ascension_bloodmage_aortic_assault : public AuraScript
{
    PrepareAuraScript(aura_ascension_bloodmage_aortic_assault);

    void GuardClotting(AuraEffect const*)
    {
        Unit* target = GetTarget();
        if (!target || !target->HasAura(SPELL_CLOTTING))
            PreventDefaultAction();
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(aura_ascension_bloodmage_aortic_assault::GuardClotting,
            EFFECT_2, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

class aura_ascension_bloodmage_blood_howl : public AuraScript
{
    PrepareAuraScript(aura_ascension_bloodmage_blood_howl);

    void ApplyTaunt(AuraEffect const*, AuraEffectHandleModes)
    {
        Unit* caster = GetCaster();
        Unit* target = GetTarget();
        if (caster && target && target->CanHaveThreatList() && !target->IsFriendlyTo(caster))
        {
            if (target->GetThreatMgr().GetThreat(caster) <= 0.0f)
                target->GetThreatMgr().AddThreat(caster, 1.0f, GetSpellInfo(), true, true);
            target->GetThreatMgr().TauntUpdate();
        }
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(aura_ascension_bloodmage_blood_howl::ApplyTaunt,
            EFFECT_0, SPELL_AURA_MOD_TAUNT, AURA_EFFECT_HANDLE_REAL);
    }
};

class aura_ascension_bloodmage_blood_feast : public AuraScript
{
    PrepareAuraScript(aura_ascension_bloodmage_blood_feast);

    bool Validate(SpellInfo const*) override
    {
        return ValidateSpellInfo({SPELL_ARTERIAL_BIND, SPELL_LIFES_ESSENCE});
    }

    void Burst(AuraEffect const*, AuraEffectHandleModes)
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;
        Unit* target = GetTarget();
        if (!target || !target->IsAlive() || !target->IsInWorld())
            return;
        Player* player = target->ToPlayer();
        if (!player || (!player->HasSpell(SPELL_ARTERIAL_BIND) && !player->HasAura(SPELL_ARTERIAL_BIND)))
            return;
        target->CastSpell(target, SPELL_LIFES_ESSENCE, true);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(aura_ascension_bloodmage_blood_feast::Burst,
            EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

class aura_ascension_bloodmage_darkfallen_lament : public AuraScript
{
    PrepareAuraScript(aura_ascension_bloodmage_darkfallen_lament);

    void SetImmunity(bool apply)
    {
        Unit* target = GetTarget();
        if (!target)
            return;
        target->ApplySpellImmune(GetId(), IMMUNITY_MECHANIC, MECHANIC_SILENCE, apply);
        target->ApplySpellImmune(GetId(), IMMUNITY_MECHANIC, MECHANIC_INTERRUPT, apply);
        target->ApplySpellImmune(GetId(), IMMUNITY_STATE, SPELL_AURA_MOD_SILENCE, apply);
        target->ApplySpellImmune(GetId(), IMMUNITY_EFFECT, SPELL_EFFECT_INTERRUPT_CAST, apply);
    }

    void Apply(AuraEffect const*, AuraEffectHandleModes)
    {
        SetImmunity(true);
    }

    void Remove(AuraEffect const*, AuraEffectHandleModes)
    {
        SetImmunity(false);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(aura_ascension_bloodmage_darkfallen_lament::Apply,
            EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(aura_ascension_bloodmage_darkfallen_lament::Remove,
            EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }
};

class bloodmage_talent_contracts : public GlobalScript
{
public:
    bloodmage_talent_contracts() : GlobalScript("bloodmage_talent_contracts",
        {GLOBALHOOK_ON_LOAD_SPELL_CUSTOM_ATTR}) { }

    void OnLoadSpellCustomAttr(SpellInfo* info) override
    {
        if (!info || info->SpellFamilyName != 26)
            return;

        uint32 const excludeCasterAuraSpell = info->ExcludeCasterAuraSpell;
        info->ExcludeCasterAuraSpell = AscensionBloodmage::RuntimeExcludeCasterAuraSpell(
            info->SpellFamilyName, excludeCasterAuraSpell);
        if (info->ExcludeCasterAuraSpell != excludeCasterAuraSpell)
            Ascension::ClientSpellPatches::Instance().Register(info->Id);

        if (info->Id == SPELL_SANGUINE_ESSENCE_HEAL || info->Id == SPELL_SANGUINE_ESSENCE_DAMAGE)
        {
            info->AscensionInheritsResolvedAmount = true;
            info->AscensionInheritsPowerScaling = true;
        }

        if (IsSlaughterhouseOfferingRank(info->Id) && info->Effects[EFFECT_0].IsAura(SPELL_AURA_MOD_DAMAGE_TAKEN))
            info->AttributesCu &= ~SPELL_ATTR0_CU_NEGATIVE;

        ApplyBloodmageConditionalContracts(info);

        if (info->Id == AscensionBloodmage::EmpoweredIndicator && info->Effects[EFFECT_1].IsAura(SPELL_AURA_DUMMY))
            if (SpellInfo const* mend = sSpellMgr->GetSpellInfo(AscensionBloodmage::EmpoweredMend))
                if (SpellEffectInfo const& instant = mend->Effects[EFFECT_1];
                    instant.IsAura(SPELL_AURA_ADD_PCT_MODIFIER) && instant.MiscValue == SPELLMOD_CASTING_TIME)
                    CarrySpellModifier(info->Effects[EFFECT_1], instant);

        if (info->Id == AscensionBloodmage::EmpoweredIndicator)
            CarryEmpoweredModifier(info, EFFECT_2, AscensionBloodmage::EmpoweredCrimsonTide, SPELLMOD_COST);

        if (info->Id == SPELL_BLOOD_SCENT &&
            info->Effects[EFFECT_0].ApplyAuraName == SPELL_AURA_ADD_FLAT_MODIFIER &&
            info->Effects[EFFECT_0].MiscValue == SPELLMOD_EFFECT2)
            info->Effects[EFFECT_0].ApplyAuraName = SPELL_AURA_DUMMY;
        if (info->Id == SPELL_BLOOD_SCENT_LEECH &&
            info->Effects[EFFECT_0].Effect == SPELL_EFFECT_HEALTH_LEECH)
        {
            info->AscensionInheritsResolvedAmount = true;
            info->AscensionInheritsPowerScaling = true;
            info->AttributesEx3 |= SPELL_ATTR3_IGNORE_CASTER_MODIFIERS | SPELL_ATTR3_SUPPRESS_CASTER_PROCS;
        }

        if (info->Id == SPELL_CARDIAC_ARREST_LEECH || info->Id == SPELL_VAMPIRIC_FEAST)
        {
            info->AscensionInheritsResolvedAmount = true;
            info->AscensionInheritsPowerScaling = true;
            info->AttributesEx2 |= SPELL_ATTR2_CANT_CRIT;
            info->AttributesEx3 |= SPELL_ATTR3_IGNORE_CASTER_MODIFIERS | SPELL_ATTR3_SUPPRESS_CASTER_PROCS;
            info->AttributesEx4 |= SPELL_ATTR4_IGNORE_DAMAGE_TAKEN_MODIFIERS;
            info->Effects[EFFECT_0].BonusMultiplier = 0.0f;
        }

        if (info->Id == SPELL_ATHERANNS_ANGUISH && info->Effects[EFFECT_1].IsAura(SPELL_AURA_SCHOOL_ABSORB) &&
            info->Effects[EFFECT_1].MiscValueB == AtherannsAnguishPercent)
        {
            info->Effects[EFFECT_1].ApplyAuraName = SPELL_AURA_DUMMY;
            info->Effects[EFFECT_1].BasePoints = -1;
        }

        if (IsBloodVeilRank(info->Id) && info->Effects[EFFECT_0].IsAura(SPELL_AURA_SCHOOL_ABSORB) &&
            info->Effects[EFFECT_1].IsAura(SPELL_AURA_SCHOOL_ABSORB))
            info->Effects[EFFECT_0].ApplyAuraName = SPELL_AURA_DUMMY;

        if (info->Id == SPELL_INFUSE && info->Effects[EFFECT_0].IsAura(SPELL_AURA_DUMMY) &&
            info->Effects[EFFECT_0].TriggerSpell == SPELL_INFUSE_UNLEASH &&
            info->Effects[EFFECT_1].IsAura(SPELL_AURA_SCHOOL_ABSORB))
        {
            info->Effects[EFFECT_1].ApplyAuraName = SPELL_AURA_DUMMY;
            info->Effects[EFFECT_1].BasePoints = -1;
        }

        if ((info->Id == SPELL_CRIMSON_EXPEDITION || info->Id == SPELL_SANGUINE_SCION) &&
            info->Effects[EFFECT_0].ApplyAuraName == SPELL_AURA_ADD_FLAT_MODIFIER &&
            info->Effects[EFFECT_0].MiscValue == SPELLMOD_CRITICAL_CHANCE)
            info->Effects[EFFECT_0].SpellClassMask[1] |= BloodboltClassMask1;

        if (info->Id == SPELL_BLOOD_RUNS_COLD &&
            info->Effects[EFFECT_0].ApplyAuraName == SPELL_AURA_ADD_FLAT_MODIFIER &&
            info->Effects[EFFECT_0].MiscValue == SPELLMOD_EFFECT1)
            info->Effects[EFFECT_0].MiscValue = SPELLMOD_EFFECT2;

        if (info->Id == SPELL_COAGULATION_DISPEL &&
            info->Effects[EFFECT_0].Effect == SPELL_EFFECT_DISPEL_MECHANIC &&
            info->Effects[EFFECT_0].MiscValue == int32(MECHANIC_BLEED))
            info->Effects[EFFECT_0].BasePoints = 1;

        if (info->Id == SPELL_NIGHTMARE_BUFF)
        {
            info->DurationEntry = sSpellDurationStore.LookupEntry(21);
            info->AttributesCu |= SPELL_ATTR0_CU_AURA_CANNOT_BE_SAVED;
        }

        if (info->Id == SPELL_RED_THIRST)
        {
            info->Effects[EFFECT_1].RadiusEntry = info->Effects[EFFECT_0].RadiusEntry;
            info->Effects[EFFECT_2].RadiusEntry = info->Effects[EFFECT_0].RadiusEntry;
        }

        if (info->Id == SPELL_SANGUINE_RUPTURE_ENERGIZE &&
            info->Effects[EFFECT_2].IsAura(SPELL_AURA_MOD_DAMAGE_PERCENT_DONE))
        {
            info->Effects[EFFECT_2].Effect = 0;
            info->Effects[EFFECT_2].ApplyAuraName = SPELL_AURA_NONE;
        }

        if (info->Id == SPELL_CURSED_GROUND_BLEED || info->Id == SPELL_BLOOD_BURST || info->Id == SPELL_HEMATOMA)
            info->Effects[EFFECT_0].RealPointsPerLevel = 0.0f;

        if (info->Id == SPELL_ULTRA_INSTINCT_BUFF)
        {
            info->Effects[EFFECT_1].BasePoints = 2;
            Ascension::ClientSpellPatches::Instance().Register(info->Id);
        }

        if (info->Id == SPELL_CORRUPTED_BLOOD_DEBUFF)
        {
            info->Effects[EFFECT_0].SpellClassMask = flag96();
            Ascension::ClientSpellPatches::Instance().Register(info->Id);
        }

        if (info->Id == SPELL_TRANSGRESSION)
        {
            info->Effects[EFFECT_1].Effect = SPELL_EFFECT_APPLY_AURA;
            info->Effects[EFFECT_1].ApplyAuraName = SPELL_AURA_MOD_SHAPESHIFT;
            info->Effects[EFFECT_1].MiscValue = ShapeshiftFormCursed;
            Ascension::ClientSpellPatches::Instance().Register(info->Id);
        }

        if (info->Id == SPELL_FINAL_EMBRACE)
        {
            info->ExcludeCasterAuraSpell = AscensionBloodmage::CursedForm;
            Ascension::ClientSpellPatches::Instance().Register(info->Id);
        }

        if (IsVampyrBiteRank(info->Id))
        {
            info->AuraInterruptFlags |= AURA_INTERRUPT_FLAG_TAKE_DAMAGE;
            Ascension::ClientSpellPatches::Instance().Register(info->Id);
        }

        if (info->Id == SPELL_ACCURSED_FORM_AGILITY)
        {
            info->Effects[EFFECT_0].Effect = 0;
            info->Effects[EFFECT_0].ApplyAuraName = SPELL_AURA_NONE;
            info->Effects[EFFECT_0].Amplitude = 0;
        }

        if (info->Id == SPELL_BLOOD_BOND)
        {
            info->AttributesCu &= ~SPELL_ATTR0_CU_FORCE_AURA_SAVING;
            info->AttributesCu |= SPELL_ATTR0_CU_AURA_CANNOT_BE_SAVED;
        }

        if (info->Id == SPELL_BLOODWELL_ERUPTION &&
            info->Effects[EFFECT_1].ApplyAuraName == SPELL_AURA_ADD_FLAT_MODIFIER &&
            info->Effects[EFFECT_1].MiscValue == SPELLMOD_CRITICAL_CHANCE)
        {
            info->Effects[EFFECT_1].SpellClassMask[1] |= SanguineRuptureDamageClassMask1;
            Ascension::ClientSpellPatches::Instance().Register(info->Id);
        }

        if (info->Id == SPELL_HEART_RUPTURER &&
            info->Effects[EFFECT_0].IsAura(SPELL_AURA_ADD_PCT_MODIFIER) &&
            info->Effects[EFFECT_0].MiscValue == SPELLMOD_DAMAGE)
        {
            info->Effects[EFFECT_0].SpellClassMask[1] |= SanguineRuptureDamageClassMask1;
            info->Effects[EFFECT_1].Effect = 0;
            info->Effects[EFFECT_1].ApplyAuraName = SPELL_AURA_NONE;
            Ascension::ClientSpellPatches::Instance().Register(info->Id);
        }

        if (info->Id == SPELL_DARKFALLEN_LAMENT_HEAL)
            info->MaxAffectedTargets = DarkfallenLamentMaxTargets;

        if (info->Id == SPELL_THE_CUP_RUNNETH_OVER &&
            info->Effects[EFFECT_1].IsAura(SPELL_AURA_ADD_PCT_MODIFIER) &&
            info->Effects[EFFECT_1].MiscValue == AscensionBloodmageBonusMultiplierMod)
            info->Effects[EFFECT_1].MiscValue = SPELLMOD_BONUS_MULTIPLIER;

        if (info->Id == SPELL_BLOOD_PLAGUE)
        {
            flag96 const mask(0, 1, 16384);
            info->Effects[EFFECT_0].SpellClassMask = mask;
            info->Effects[EFFECT_1].SpellClassMask = mask;
            Ascension::ClientSpellPatches::Instance().Register(info->Id);
        }

        if (info->Id == SPELL_GORE_BARRAGE &&
            info->Effects[EFFECT_0].IsAura(SPELL_AURA_ADD_PCT_MODIFIER) &&
            info->Effects[EFFECT_0].MiscValue == SPELLMOD_COST)
        {
            info->Effects[EFFECT_0].SpellClassMask = flag96(0xD1168841u, 0xA8012A05u, 0x90E315B8u);
            Ascension::ClientSpellPatches::Instance().Register(info->Id);
        }

        if (info->Id == SPELL_ETERNAL_CURSE_TANK_STANCE &&
            info->Effects[EFFECT_2].IsAura(SPELL_AURA_ADD_PCT_MODIFIER) &&
            info->Effects[EFFECT_2].MiscValue == SPELLMOD_THREAT)
            info->Effects[EFFECT_2].SpellClassMask = flag96(0x91168840u, 0x88012A05u, 0x906311B0u);

        if ((info->Id == SPELL_DARK_BLOOD_RANK_1 || info->Id == SPELL_DARK_BLOOD_RANK_2) &&
            info->Effects[EFFECT_0].IsAura(SPELL_AURA_ADD_PCT_MODIFIER) &&
            info->Effects[EFFECT_0].MiscValue == SPELLMOD_COST)
        {
            info->Effects[EFFECT_0].SpellClassMask = flag96(0x01400800u, 0x00800605u, 0x000A6880u);
            Ascension::ClientSpellPatches::Instance().Register(info->Id);
        }

        if (info->Id == SPELL_BLOOD_TRAIL &&
            info->Effects[EFFECT_1].Effect == SPELL_EFFECT_PERSISTENT_AREA_AURA &&
            info->Effects[EFFECT_1].IsAura(SPELL_AURA_PERIODIC_TRIGGER_SPELL))
        {
            info->AttributesCu |= SPELL_ATTR0_CU_ONLY_ONE_AREA_AURA;
            info->AttributesEx2 |= SPELL_ATTR2_IGNORE_LINE_OF_SIGHT;
            info->Effects[EFFECT_1].TargetA = info->Effects[EFFECT_0].TargetA;
            info->Effects[EFFECT_0].Effect = 0;
            info->Effects[EFFECT_0].ApplyAuraName = SPELL_AURA_NONE;
            info->Effects[EFFECT_0].Amplitude = 0;
            info->Effects[EFFECT_0].TriggerSpell = 0;
            info->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo();
            info->Effects[EFFECT_0].TargetB = SpellImplicitTargetInfo();
            info->Effects[EFFECT_2].Effect = 0;
            info->Effects[EFFECT_2].ApplyAuraName = SPELL_AURA_NONE;
            info->Effects[EFFECT_2].Amplitude = 0;
            info->Effects[EFFECT_2].TriggerSpell = 0;
            info->Effects[EFFECT_2].TargetA = SpellImplicitTargetInfo();
            info->Effects[EFFECT_2].TargetB = SpellImplicitTargetInfo();
        }

        if (info->Id == SPELL_MORTAL_WOUNDS_BLEED)
            info->AttributesEx3 |= SPELL_ATTR3_ALWAYS_HIT;

        if (info->Id == SPELL_TRAIL_OF_BLOOD)
            info->AttributesEx2 |= SPELL_ATTR2_IGNORE_LINE_OF_SIGHT;

        if (info->Id != SPELL_VAMPIRIC_POOLS_LEECH ||
            info->Effects[EFFECT_0].Effect != SPELL_EFFECT_HEALTH_LEECH)
            return;

        info->DurationEntry = sSpellDurationStore.LookupEntry(32);
        info->AttributesCu |= SPELL_ATTR0_CU_NEGATIVE_EFF1;
        auto& fear = info->Effects[EFFECT_1];
        fear.Effect = SPELL_EFFECT_APPLY_AURA;
        fear.ApplyAuraName = SPELL_AURA_MOD_FEAR;
        fear.Mechanic = MECHANIC_FEAR;
        fear.TargetA = info->Effects[EFFECT_0].TargetA;
        fear.TargetB = info->Effects[EFFECT_0].TargetB;
        fear.RadiusEntry = info->Effects[EFFECT_0].RadiusEntry;
    }
};

class spell_ascension_bloodmage_sanguine_mend : public SpellScript
{
    PrepareSpellScript(spell_ascension_bloodmage_sanguine_mend);

    bool Validate(SpellInfo const*) override
    {
        return ValidateSpellInfo({SPELL_CRIMSON_SCION_INSTANT, SPELL_SATURATING_SUTURES_COST});
    }

    void ConsumeMendBuffs()
    {
        GetCaster()->RemoveAurasDueToSpell(SPELL_CRIMSON_SCION_INSTANT);
        GetCaster()->RemoveAurasDueToSpell(SPELL_SATURATING_SUTURES_COST);
    }

    void Register() override
    {
        AfterCast += SpellCastFn(spell_ascension_bloodmage_sanguine_mend::ConsumeMendBuffs);
    }
};
}

void AddSC_AscensionBloodmageTalents()
{
    new bloodmage_talent_events();
    new bloodmage_blood_scent_damage();
    new bloodmage_cursed_form_death();
    new bloodmage_cursed_form_weapons();
    new bloodmage_hunter_and_hunted_login();
    RegisterSpellScript(spell_ascension_bloodmage_bloodgale);
    new bloodmage_nightmare_casts();
    new bloodmage_blood_constructor();
    new bloodmage_blood_orb_lifecycle();
    new bloodmage_talent_contracts();
    RegisterSpellScript(spell_ascension_bloodmage_sanguine_rupture);
    RegisterSpellScript(spell_ascension_animated_blood);
    RegisterCreatureAI(npc_ascension_animated_blood);
    RegisterSpellScript(aura_ascension_bloodmage_crimson_feast);
    RegisterSpellScript(aura_ascension_bloodmage_coagulation);
    RegisterSpellScript(aura_ascension_bloodmage_taldarams_torment);
    RegisterSpellScript(aura_ascension_bloodmage_forbidden_power);
    RegisterSpellScript(aura_ascension_bloodmage_dark_sigil);
    RegisterSpellScript(aura_ascension_bloodmage_blood_scent);
    RegisterSpellScript(aura_ascension_bloodmage_thick_pelt);
    RegisterSpellScript(aura_ascension_bloodmage_blood_moon);
    RegisterSpellScript(aura_ascension_bloodmage_apotheosis);
    RegisterSpellScript(aura_ascension_bloodmage_animated_blood_leech);
    RegisterSpellScript(aura_ascension_bloodmage_cursed_blood);
    RegisterSpellScript(aura_ascension_bloodmage_transgression);
    RegisterSpellScript(aura_ascension_bloodmage_essence_harvester);
    RegisterSpellScript(aura_ascension_bloodmage_blood_bond);
    RegisterSpellScript(aura_ascension_bloodmage_atheranns_anguish);
    RegisterSpellScript(spell_ascension_bloodmage_atheranns_anguish_explosion);
    RegisterSpellScript(aura_ascension_bloodmage_night_stalker);
    RegisterSpellScript(aura_ascension_bloodmage_cardiac_arrest);
    RegisterSpellScript(aura_ascension_bloodmage_sanguine_essence);
    RegisterSpellScript(aura_ascension_blood_veil);
    RegisterSpellScript(aura_ascension_bloodmage_infuse);
    RegisterSpellScript(spell_ascension_bloodmage_infuse_unleash);
    RegisterSpellScript(spell_ascension_bloodmage_lunge);
    RegisterSpellScript(spell_ascension_bloodmage_blood_orb_spawn);
    RegisterCreatureAI(npc_ascension_bloodmage_blood_orb);
    RegisterSpellScript(spell_ascension_bloodmage_blood_orb_pickup);
    RegisterSpellScript(spell_ascension_bloodmage_sanguine_mend);
    RegisterSpellScript(aura_ascension_bloodmage_ultra_instinct);
    RegisterSpellScript(aura_ascension_bloodmage_shadow_vigil);
    RegisterSpellScript(aura_ascension_bloodmage_aortic_aegis);
    RegisterSpellAndAuraScriptPairWithArgs(spell_ascension_bloodmage_blood_trail,
        aura_ascension_bloodmage_blood_trail, "aura_ascension_bloodmage_blood_trail");
    RegisterSpellScript(aura_ascension_bloodmage_aortic_assault);
    RegisterSpellScript(aura_ascension_bloodmage_blood_howl);
    RegisterSpellScript(aura_ascension_bloodmage_blood_feast);
    RegisterSpellScript(aura_ascension_bloodmage_darkfallen_lament);
}

void AddSC_AscensionBloodmageInfuse()
{
    new bloodmage_infuse_accumulation();
}
