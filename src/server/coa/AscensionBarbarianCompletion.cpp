/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionBarbarianCompletion.h"
#include "AscensionBattlegroundCombat.h"
#include "CharmInfo.h"
#include "Creature.h"
#include "DBCStores.h"
#include "Item.h"
#include "ObjectMgr.h"
#include "Pet.h"
#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <utility>

namespace AscensionBarbarian
{
Player* Owner(Unit* unit)
{
    Player* player = unit ? unit->ToPlayer() : nullptr;
    return player && player->getClass() == CLASS_BARBARIAN ? player : nullptr;
}

Unit* Ancestor(Player* player)
{
    Unit* pet = player ? player->GetGuardianPet() : nullptr;
    return pet && pet->GetEntry() == 51265 && pet->GetOwnerGUID() == player->GetGUID() && pet->IsAlive() ?
        pet : nullptr;
}

namespace
{
struct AncestorSyncState final : DataMap::Base
{
    float InheritedAttackSpeedPct = 1.0f;
    float InheritedMeleeHit = 0.0f;
    float InheritedSpellHit = 0.0f;
    int32 InheritedBaseSpellCritDelta = 0;
    uint32 SyncTimerMs = 0;
    bool CrushingBlowAutocastInitialized = false;
    bool CreatedFresh = false;
};

struct BarbarianGrabState final : DataMap::Base
{
    ObjectGuid CasterGuid;
};

constexpr uint32 NPC_HONORED_ANCESTOR = 51265;
constexpr uint32 SPELL_CRUSHING_BLOW = 800478;
constexpr uint32 SPELL_GRAB = 800477;
constexpr uint32 SPELL_CLANLORDS_TOTEM_AURA = 560530;
constexpr uint32 ANCESTOR_SYNC_INTERVAL_MS = 500;

float AttackTimeModPct(float speed)
{
    return (1.0f / speed - 1.0f) * 100.0f;
}

void SyncAncestorTotem(Player* player, Unit* ancestor)
{
    if (!player || player->getClass() != CLASS_BARBARIAN || !ancestor ||
        ancestor->GetEntry() != NPC_HONORED_ANCESTOR)
        return;
    Aura const* ownerAura = player->GetAura(SPELL_CLANLORDS_TOTEM_AURA);
    AuraEffect const* ownerEffect = ownerAura ? ownerAura->GetEffect(EFFECT_0) : nullptr;
    if (!ownerAura || !ownerEffect || ownerEffect->GetAmount() <= 0 || !ancestor->IsAlive())
    {
        ancestor->RemoveAurasDueToSpell(SPELL_CLANLORDS_TOTEM_AURA);
        return;
    }
    Aura* petAura = ancestor->GetAura(SPELL_CLANLORDS_TOTEM_AURA);
    if (!petAura)
        petAura = player->AddAura(SPELL_CLANLORDS_TOTEM_AURA, ancestor);
    if (!petAura)
        return;
    if (petAura->GetMaxDuration() != ownerAura->GetMaxDuration())
        petAura->SetMaxDuration(ownerAura->GetMaxDuration());
    if (std::abs(petAura->GetDuration() - ownerAura->GetDuration()) > 600)
        petAura->SetDuration(ownerAura->GetDuration());
    if (AuraEffect* petEffect = petAura->GetEffect(EFFECT_0); petEffect &&
        petEffect->GetAmount() != ownerEffect->GetAmount())
        petEffect->SetAmount(ownerEffect->GetAmount());
}

void EnsureCrushingBlowAutocast(Player* player, Pet* pet)
{
    if (!player || player->getClass() != CLASS_BARBARIAN || !pet ||
        pet->GetEntry() != NPC_HONORED_ANCESTOR || pet->isBeingLoaded())
        return;
    auto* state = pet->CustomData.GetDefault<AncestorSyncState>("barbarian_ancestor_sync");
    if (state->CrushingBlowAutocastInitialized)
        return;
    auto itr = pet->m_spells.find(SPELL_CRUSHING_BLOW);
    if (itr == pet->m_spells.end())
        return;
    state->CrushingBlowAutocastInitialized = true;
    if (!state->CreatedFresh && itr->second.state != PETSPELL_NEW)
        return;
    if (SpellInfo const* crushingBlow = sSpellMgr->GetSpellInfo(SPELL_CRUSHING_BLOW))
    {
        pet->ToggleAutocast(crushingBlow, true);
        if (CharmInfo* charm = pet->GetCharmInfo())
            charm->SetSpellAutocast(crushingBlow, true);
        player->PetSpellInitialize();
    }
}

void SyncAncestorStats(Player* player, Guardian* ancestor)
{
    if (!player || player->getClass() != CLASS_BARBARIAN || !ancestor || ancestor->GetEntry() != NPC_HONORED_ANCESTOR)
        return;

    CreatureTemplate const* info = ancestor->GetCreatureTemplate();
    if (!info)
        return;
    CreatureBaseStats const* stats = sObjectMgr->GetCreatureBaseStats(ancestor->GetLevel(), info->unit_class);
    if (!stats)
        return;

    float const baseDamage = stats->GenerateBaseDamage(info);
    float const ownerAp = std::max(0.0f, player->GetTotalAttackPowerValue(BASE_ATTACK));
    float const ownerAgility = std::max(0.0f, player->GetStat(STAT_AGILITY));
    ancestor->SetBaseWeaponDamage(BASE_ATTACK, MINDAMAGE, baseDamage);
    ancestor->SetBaseWeaponDamage(BASE_ATTACK, MAXDAMAGE, baseDamage * 1.5f);
    ancestor->SetStatFlatModifier(UNIT_MOD_ATTACK_POWER, BASE_VALUE,
        float(stats->AttackPower) + ownerAp + ownerAgility);
    ancestor->UpdateAttackPowerAndDamage();

    auto* state = ancestor->CustomData.GetDefault<AncestorSyncState>("barbarian_ancestor_sync");
    float const meleeHit = std::max(0.0f, player->m_modMeleeHitChance);
    float const spellHit = std::max(0.0f, player->m_modSpellHitChance);
    int32 const spellCritDelta = std::max<int32>(0,
        int32(std::lround(player->GetFloatValue(PLAYER_SPELL_CRIT_PERCENTAGE1 + SPELL_SCHOOL_ARCANE))) - 5);
    ancestor->m_modMeleeHitChance += meleeHit - state->InheritedMeleeHit;
    state->InheritedMeleeHit = meleeHit;
    ancestor->m_modSpellHitChance += spellHit - state->InheritedSpellHit;
    state->InheritedSpellHit = spellHit;
    ancestor->m_baseSpellCritChance += spellCritDelta - state->InheritedBaseSpellCritDelta;
    state->InheritedBaseSpellCritDelta = spellCritDelta;

    float const speed = std::clamp(player->m_modAttackSpeedPct[BASE_ATTACK], 0.1f, 1.0f);
    if (std::abs(speed - state->InheritedAttackSpeedPct) > 0.0001f)
    {
        if (state->InheritedAttackSpeedPct != 1.0f)
            ancestor->ApplyAttackTimePercentMod(BASE_ATTACK, AttackTimeModPct(state->InheritedAttackSpeedPct), false);
        if (speed != 1.0f)
            ancestor->ApplyAttackTimePercentMod(BASE_ATTACK, AttackTimeModPct(speed), true);
        state->InheritedAttackSpeedPct = speed;
    }

    SyncAncestorTotem(player, ancestor);
}
}

class barbarian_ancestor_appearance : public PetScript
{
public:
    barbarian_ancestor_appearance() : PetScript("barbarian_ancestor_appearance", {PETHOOK_ON_PET_ADD_TO_WORLD}) { }

    void OnPetAddToWorld(Pet* pet) override
    {
        Player* player = pet ? pet->GetOwner() : nullptr;
        if (!player || player->getClass() != CLASS_BARBARIAN || pet->GetEntry() != NPC_HONORED_ANCESTOR)
            return;

        auto* state = pet->CustomData.GetDefault<AncestorSyncState>("barbarian_ancestor_sync");
        if (!state->CrushingBlowAutocastInitialized)
            state->CreatedFresh = !pet->isBeingLoaded();

        SyncAncestorStats(player, pet);

        uint32 const displayId = player->getRace() == RACE_DWARF ? 260901 : 173031;
        CreatureDisplayInfoEntry const* display = sCreatureDisplayInfoStore.LookupEntry(displayId);
        if (!display || !sCreatureModelDataStore.LookupEntry(display->ModelId))
            return;

        pet->SetNativeDisplayId(display->Displayid);
        if (!pet->HasAuraType(SPELL_AURA_TRANSFORM) && !pet->HasAuraType(SPELL_AURA_CLONE_CASTER) &&
            !pet->HasAuraType(SPELL_AURA_MOD_SHAPESHIFT))
            pet->SetDisplayId(display->Displayid, pet->GetObjectScale());
    }
};

class barbarian_ancestor_sync : public PlayerScript
{
public:
    barbarian_ancestor_sync() : PlayerScript("barbarian_ancestor_sync",
        { PLAYERHOOK_ON_AFTER_GUARDIAN_INIT_STATS_FOR_LEVEL, PLAYERHOOK_ON_UPDATE }) { }

    void OnPlayerAfterGuardianInitStatsForLevel(Player* player, Guardian* guardian) override
    {
        if (player && player->getClass() == CLASS_BARBARIAN && guardian && guardian->GetEntry() == NPC_HONORED_ANCESTOR)
        {
            SyncAncestorStats(player, guardian);
            guardian->UpdateAllStats();
        }
    }

    void OnPlayerUpdate(Player* player, uint32 diff) override
    {
        if (!player || player->getClass() != CLASS_BARBARIAN)
            return;
        if (Pet* pet = player->GetPet())
            EnsureCrushingBlowAutocast(player, pet);
        Guardian* ancestor = player->GetGuardianPet();
        if (!ancestor || ancestor->GetEntry() != NPC_HONORED_ANCESTOR || !ancestor->IsAlive() || !ancestor->IsInWorld())
            return;
        auto* state = ancestor->CustomData.GetDefault<AncestorSyncState>("barbarian_ancestor_sync");
        if (state->SyncTimerMs > diff)
        {
            state->SyncTimerMs -= diff;
            return;
        }
        state->SyncTimerMs = ANCESTOR_SYNC_INTERVAL_MS;
        SyncAncestorStats(player, ancestor);
    }
};

class barbarian_ancestor_totem : public UnitScript
{
public:
    barbarian_ancestor_totem() : UnitScript("barbarian_ancestor_totem", true,
        { UNITHOOK_ON_AURA_APPLY, UNITHOOK_ON_AURA_REMOVE }) { }

    void OnAuraApply(Unit* unit, Aura* aura) override
    {
        if (!aura)
            return;
        if (aura->GetId() == SPELL_GRAB)
        {
            if (Unit* caster = aura->GetCaster(); caster && caster->GetEntry() == NPC_HONORED_ANCESTOR)
                if (Player* owner = Owner(caster->GetOwner()))
                    owner->CustomData.GetDefault<BarbarianGrabState>("barbarian_grab_state")->CasterGuid =
                        caster->GetGUID();
            return;
        }
        if (aura->GetId() != SPELL_CLANLORDS_TOTEM_AURA)
            return;
        if (Player* player = Owner(unit))
            if (Unit* ancestor = Ancestor(player))
                SyncAncestorTotem(player, ancestor);
    }

    void OnAuraRemove(Unit* unit, AuraApplication* application, AuraRemoveMode) override
    {
        if (!application || application->GetBase()->GetId() != SPELL_CLANLORDS_TOTEM_AURA)
            return;
        if (Player* player = Owner(unit))
            if (Unit* ancestor = Ancestor(player))
                ancestor->RemoveAurasDueToSpell(SPELL_CLANLORDS_TOTEM_AURA);
    }
};

bool Enraged(Unit const* unit)
{
    return unit && (unit->HasAuraState(AURA_STATE_ENRAGE) || unit->HasAura(801761) || unit->HasAura(805804));
}

void ReadyToKill(Player* player)
{
    for (uint32 rank : {850021u, 850038u, 850039u, 850040u, 850041u, 850042u, 850043u})
        if (player->HasSpell(rank))
        {
            player->CastSpell(player, 850025, true);
            return;
        }
}

void Extend(Unit* owner, uint32 id, int32 amount, int32 cap)
{
    Aura* aura = owner->GetOwnedAura(id, owner->GetGUID());
    if (!aura)
        aura = owner->GetAura(id, owner->GetGUID());
    if (aura)
    {
        int32 duration = aura->GetDuration();
        if (duration <= 0)
            return;
        duration = int32(std::min<int64>(int64(duration) + amount, cap > 0 ? cap : 3600000));
        aura->SetMaxDuration(std::max(aura->GetMaxDuration(), duration));
        aura->SetDuration(duration);
    }
}

static bool FlatAfterWeaponPercent(uint32 id)
{
    static constexpr std::array<std::pair<uint32, uint32>, 20> smashThrowSwingDecapitateAndSpears =
    {{
        {801755, 801755}, {501027, 501035}, {570724, 570724}, {578277, 578285},
        {804136, 804136}, {806876, 806881}, {572614, 572614},
        {500913, 500913}, {500996, 501002},
        {804414, 804414}, {806905, 806908}, {573228, 573228},
        {804137, 804137}, {503402, 503407}, {504712, 504712},
        {560881, 560881}, {560555, 560559},
        {500984, 500984}, {503088, 503093},
        {504217, 504217}
    }};
    return std::any_of(smashThrowSwingDecapitateAndSpears.begin(), smashThrowSwingDecapitateAndSpears.end(),
        [id](std::pair<uint32, uint32> const& ranks) { return id >= ranks.first && id <= ranks.second; });
}

void ApplyContracts(SpellInfo* info)
{
    if (!info || info->SpellFamilyName != 18)
        return;
    uint32 id = info->Id;
    if (id == 707775)
        info->AttributesCu |= SPELL_ATTR0_CU_POSITIVE_EFF1;
    if (id == 707763)
        info->AttributesCu |= SPELL_ATTR0_CU_POSITIVE_EFF2;
    if (id == 500919 || (id >= 504912 && id <= 504916))
        info->AttributesCu |= SPELL_ATTR0_CU_CONE_LINE;
    if (id == 560932)
        info->AttributesEx &= ~SPELL_ATTR1_NO_THREAT;
    if (id == 705171)
        info->Effects[EFFECT_2].Effect = 0;
    if (id == 705186)
        info->Effects[EFFECT_0].SpellClassMask = flag96(0, 64 | 2 | 2048, 0);
    if (id == 705234 || id == 707779)
    {
        info->Effects[EFFECT_0].MiscValue = ASCENSION_STATE_MASKED_CRIT;
        info->Effects[EFFECT_0].SpellClassMask = flag96(5120, 4 | 256 | 8 | 524288, 0);
    }
    if (id == 705152 || id == 707766)
    {
        info->Effects[EFFECT_0].ApplyAuraName = SPELL_AURA_ADD_PCT_MODIFIER;
        info->Effects[EFFECT_0].SpellClassMask[0] |= 33554432;
    }
    if (id == 804750)
    {
        info->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
        info->Effects[EFFECT_1].ApplyAuraName = SPELL_AURA_DUMMY;
    }
    if (id == 807047)
        info->Effects[EFFECT_1].ApplyAuraName = SPELL_AURA_DUMMY;
    if (id == 570242 || id == 560446)
    {
        info->Effects[EFFECT_0].ApplyAuraName = SPELL_AURA_DUMMY;
        info->Effects[EFFECT_0].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
    }
    if (id == 705235)
    {
        info->Effects[EFFECT_1].ApplyAuraName = SPELL_AURA_DUMMY;
        info->Effects[EFFECT_2].ApplyAuraName = SPELL_AURA_DUMMY;
    }
    if (id == 570337 || id == 561330 || id == 706421)
        for (SpellEffectInfo& effect : info->Effects)
            if (effect.IsAura())
                effect.ApplyAuraName = SPELL_AURA_DUMMY;
    if (id == 806228)
        info->Effects[EFFECT_1].ApplyAuraName = SPELL_AURA_DUMMY;
    if (id == 570106)
        info->Effects[EFFECT_1].Effect = 0;
    if (id == 804862)
        info->Effects[EFFECT_1].Effect = 0;
    if (id == 804341)
    {
        info->Effects[EFFECT_0].Effect = 0;
        info->ProcCharges = 3;
    }
    if (id == 524684)
        info->ProcCharges = 1;
    if (id == 706487)
        info->StackAmount = 1;
    if (id == 707584)
    {
        info->Effects[EFFECT_0].Effect = 0;
        info->Effects[EFFECT_2].Effect = 0;
    }
    if (id == 805232)
    {
        info->Effects[EFFECT_1].BasePoints = -1;
        info->Effects[EFFECT_2].Effect = 0;
        for (uint8 i : { uint8(EFFECT_0), uint8(EFFECT_1) })
        {
            info->Effects[i].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ENEMY);
            info->Effects[i].TargetB = SpellImplicitTargetInfo();
        }
    }
    if (id == 801783)
    {
        info->Effects[EFFECT_0].BasePoints = 99;
        info->Effects[EFFECT_1].Effect = 0;
    }
    if (id == 573077 || id == 804771 || id == 500534)
        for (SpellEffectInfo& effect : info->Effects)
            if (effect.IsEffect())
                effect.TargetA = SpellImplicitTargetInfo(TARGET_UNIT_TARGET_ALLY);
    if (id == 560125 || id == 560626 || id == 561333)
        info->Effects[EFFECT_0].SpellClassMask = flag96(0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
    if (id == 783054 || id == 782801 || id == 300870 || id == 707660 || id == 524675 || id == 500534)
    {
        info->AttributesEx2 |= SPELL_ATTR2_CANT_CRIT;
        info->AttributesEx3 |= SPELL_ATTR3_IGNORE_CASTER_MODIFIERS;
        info->AttributesEx4 |= SPELL_ATTR4_IGNORE_DAMAGE_TAKEN_MODIFIERS;
        info->AttributesCu |= SPELL_ATTR0_CU_IGNORE_ARMOR;
    }
    if (id == 707410)
    {
        SpellEffectInfo& cost = info->Effects[EFFECT_0];
        cost.ApplyAuraName = SPELL_AURA_ADD_PCT_MODIFIER;
        cost.MiscValue = SPELLMOD_COST;
        cost.SpellClassMask = flag96(65536, 0, 0);
        cost.TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
    }
    if (id == 560441)
    {
        SpellEffectInfo& critDamage = info->Effects[EFFECT_0];
        critDamage.ApplyAuraName = SPELL_AURA_MOD_CRIT_DAMAGE_BONUS;
        critDamage.MiscValue = SPELL_SCHOOL_MASK_ALL;
        critDamage.SpellClassMask = flag96(0, 0, 0);
    }
    if (id == 706558)
    {
        SpellEffectInfo& armorPenetration = info->Effects[EFFECT_0];
        armorPenetration.ApplyAuraName = SPELL_AURA_MOD_ARMOR_PENETRATION_PCT;
        armorPenetration.MiscValue = 0;
        armorPenetration.SpellClassMask = flag96(0, 0, 0);
    }
    if (id == 800401)
        info->AttributesCu &= ~SPELL_ATTR0_CU_NEGATIVE;
    if (id == 712681)
    {
        info->TargetAuraState = 0;
        info->AttributesEx |= SPELL_ATTR1_NO_THREAT;
        info->Effects[EFFECT_0].ApplyAuraName = SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN;
    }
    if (Family(info, 1, 262144) && id != 807236 &&
        info->Effects[EFFECT_0].Effect == SPELL_EFFECT_NORMALIZED_WEAPON_DMG &&
        info->Effects[EFFECT_0].TargetA.GetTarget() == TARGET_UNIT_TARGET_ENEMY &&
        info->Effects[EFFECT_1].Effect == SPELL_EFFECT_WEAPON_PERCENT_DAMAGE &&
        info->Effects[EFFECT_1].TargetA.GetTarget() == TARGET_UNIT_TARGET_ENEMY)
    {
        if (!info->Effects[EFFECT_0].ChainTarget)
            info->Effects[EFFECT_0].ChainTarget = 1;
        if (!info->Effects[EFFECT_1].ChainTarget)
            info->Effects[EFFECT_1].ChainTarget = 1;
    }
    if (Family(info, 0, 262144) || id == 805785 || id == 573226 || id == 573227 || id == 573065)
        info->AttributesEx4 |= SPELL_ATTR4_BOUNCY_CHAIN_MISSILES;
    if (id == 806960)
        if (SpellRangeEntry const* range = sSpellRangeStore.LookupEntry(13))
            info->RangeEntry = range;
    if (id == 801761)
        info->Effects[EFFECT_1].TargetA = SpellImplicitTargetInfo(TARGET_UNIT_CASTER);
    if (id == 560521)
        info->Effects[EFFECT_0].RealPointsPerLevel = 0.0f;
    if (id == 803513)
        info->Effects[EFFECT_1].BasePoints = 1;
    if (id == 805813 && info->Effects[EFFECT_0].ApplyAuraName == SPELL_AURA_ADD_PCT_MODIFIER &&
        info->Effects[EFFECT_1].ApplyAuraName == SPELL_AURA_MOD_DAMAGE_PERCENT_TAKEN &&
        info->Effects[EFFECT_2].ApplyAuraName == SPELL_AURA_MOD_DAMAGE_PERCENT_DONE)
        info->AttributesEx3 &= ~SPELL_ATTR3_IGNORE_CASTER_MODIFIERS;
    if (id == SPELL_GRAB)
        info->Effects[EFFECT_2].ApplyAuraName = SPELL_AURA_DUMMY;
    if (FlatAfterWeaponPercent(id))
        info->AscensionFlatAfterWeaponPercent = true;
}
}

namespace
{
using namespace AscensionBarbarian;

constexpr uint32 SPELL_BARBARIC_RAGE = 804337;
constexpr uint32 SPELL_SAVAGE = 560441;
constexpr uint32 SPELL_HUNTING_FOR_SPORT = 706558;
constexpr uint32 SPELL_UNBRIDLED_RAGE = 801761;
constexpr uint32 SPELL_SKULL_SMASH = 560532;
constexpr uint32 SPELL_PLUGGING_THE_HOLE = 561314;
constexpr uint32 SPELL_ANCESTRAL_KEG_DRINK = 570762;
constexpr uint32 SPELL_FROZEN_TANKARD_STUN = 800280;
constexpr uint32 SPELL_BARBED_SPEAR_HEALING_DEBUFF = 560879;
constexpr uint32 SPELL_NO_SURVIVORS = 805864;
constexpr uint32 SPELL_SENJINS_GUIDANCE = 707661;
constexpr uint32 SPELL_JAVELIN_TOSS = 504217;

bool EnrageSource(SpellInfo const* info)
{
    return info->GetAuraState() == AURA_STATE_ENRAGE || info->Id == 801761 || info->Id == 805804;
}

class barbarian_barbaric_rage : public UnitScript
{
public:
    barbarian_barbaric_rage() : UnitScript("barbarian_barbaric_rage", true, { UNITHOOK_ON_AURA_APPLY,
        UNITHOOK_ON_AURA_REMOVE, UNITHOOK_ON_AFTER_AURA_EFFECT_CALCULATE_AMOUNT }) { }

    void OnAfterAuraEffectCalculateAmount(AuraEffect const* effect, Unit*, int32& amount) override
    {
        if (effect->GetId() == SPELL_BARBARIC_RAGE && effect->GetEffIndex() == EFFECT_0 &&
            effect->GetBase()->GetType() == UNIT_AURA_TYPE && !Enraged(effect->GetBase()->GetUnitOwner()))
            amount = 0;
    }

    void OnAuraApply(Unit* unit, Aura* aura) override
    {
        if (aura)
            Synchronize(Owner(unit), aura->GetSpellInfo());
    }

    void OnAuraRemove(Unit* unit, AuraApplication* application, AuraRemoveMode) override
    {
        if (application)
            Synchronize(Owner(unit), application->GetBase()->GetSpellInfo());
    }

private:
    static void Synchronize(Player* player, SpellInfo const* changed)
    {
        if (player && EnrageSource(changed))
            if (AuraEffect* effect = player->GetAuraEffect(SPELL_BARBARIC_RAGE, EFFECT_0, player->GetGUID()))
                effect->RecalculateAmount(player);
    }
};

class barbarian_frozen_tankard : public UnitScript
{
public:
    barbarian_frozen_tankard() : UnitScript("barbarian_frozen_tankard", true, { UNITHOOK_ON_AURA_APPLY,
        UNITHOOK_ON_AURA_REMOVE }) { }

    void OnAuraApply(Unit* unit, Aura* aura) override
    {
        if (!unit || !aura || aura->GetId() != SPELL_FROZEN_TANKARD_STUN)
            return;
        if (AuraApplication const* application = aura->GetApplicationOfTarget(unit->GetGUID()))
            if (StunApplied(application))
                unit->ModifyAuraState(AURA_STATE_FROZEN, true);
    }

    void OnAuraRemove(Unit* unit, AuraApplication* application, AuraRemoveMode) override
    {
        if (!unit || !application)
            return;
        SpellInfo const* removed = application->GetBase()->GetSpellInfo();
        if (removed->Id == SPELL_FROZEN_TANKARD_STUN || removed->GetAuraState() == AURA_STATE_FROZEN)
            unit->ModifyAuraState(AURA_STATE_FROZEN, StillFrozen(unit));
    }

private:
    static bool StunApplied(AuraApplication const* application)
    {
        return !application->GetRemoveMode() && application->HasEffect(EFFECT_0);
    }

    static bool StillFrozen(Unit const* unit)
    {
        for (auto const& [id, application] : unit->GetAppliedAuras())
        {
            bool const tankardStun = id == SPELL_FROZEN_TANKARD_STUN && StunApplied(application);
            if (tankardStun || (!application->GetRemoveMode() &&
                application->GetBase()->GetSpellInfo()->GetAuraState() == AURA_STATE_FROZEN))
                return true;
        }
        return false;
    }
};

class barbarian_senjins_guidance_javelin : public GlobalScript
{
public:
    barbarian_senjins_guidance_javelin() : GlobalScript("barbarian_senjins_guidance_javelin",
        { GLOBALHOOK_ON_SPELL_MOD_FAMILY_MASK }) { }

    void OnSpellModFamilyMask(SpellInfo const* affect, SpellInfo const* check, SpellModifier const*,
        bool& affected) override
    {
        if (affect->Id == SPELL_SENJINS_GUIDANCE && check->Id == SPELL_JAVELIN_TOSS)
            affected = true;
    }
};

class barbarian_scaling : public UnitScript
{
public:
    barbarian_scaling() : UnitScript("barbarian_scaling", true, { UNITHOOK_MODIFY_SPELL_EFFECT_BASE_VALUE,
        UNITHOOK_ON_AFTER_AURA_EFFECT_CALCULATE_AMOUNT }) { }

    void OnAfterAuraEffectCalculateAmount(AuraEffect const* effect, Unit*, int32& amount) override
    {
        if ((effect->GetId() == SPELL_SAVAGE || effect->GetId() == SPELL_HUNTING_FOR_SPORT) &&
            effect->GetEffIndex() == EFFECT_0 &&
            effect->GetBase()->GetType() == UNIT_AURA_TYPE &&
            !effect->GetBase()->GetUnitOwner()->HasAura(SPELL_UNBRIDLED_RAGE))
            amount = 0;
    }

    void ModifySpellEffectBaseValue(Unit const* caster, SpellInfo const* info, uint8 index, float& value) override
    {
        if (caster && caster->IsPet() && caster->GetEntry() == NPC_HONORED_ANCESTOR &&
            info && info->Id == SPELL_CRUSHING_BLOW && !index)
        {
            value += caster->GetTotalAttackPowerValue(BASE_ATTACK) * 0.22f;
            return;
        }
        Player const* player = caster ? caster->ToPlayer() : nullptr;
        if (!player || player->getClass() != CLASS_BARBARIAN || info->SpellFamilyName != 18)
            return;
        AscensionBattlegroundCombat::StatTermReader const terms(const_cast<Player*>(player), info, index);
        if (index == EFFECT_1 && (info->Id == 805815 || (info->Id >= 807806 && info->Id <= 807810)))
            value += terms.AttackPower(BASE_ATTACK) * 0.35f;
        if (!index && Family(info, 1, 262144) && player->HasAura(570242))
            value += terms.Stat(STAT_AGILITY) * 0.2f;
        if (player->HasAura(560446) && ((!index && Family(info, 1, 1048576)) ||
            (index == 2 && Family(info, 1, 64))))
            value += terms.Stat(STAT_STRENGTH) * 0.3f;
        if (!index && info->Id == 560521 && player->HasAura(705235))
            value += player->GetStat(STAT_AGILITY) * 0.1f;
        if (!index && info->Id == 560521)
            value += terms.AttackPower(BASE_ATTACK) * 0.05f;
        if (info->Id == 255846 && index == 1)
            value += terms.AttackPower(RANGED_ATTACK) * 0.15f;
        if (info->Id == 804143 && !index)
            value += player->GetTotalAttackPowerValue(RANGED_ATTACK) * 0.055f;
        if ((info->Id == 801753 || info->Id == 803908) && index == 1)
            value += player->GetTotalAttackPowerValue(BASE_ATTACK);
        if (info->Id == 707410 && !index)
            value = player->HasAura(801761) ? -100.0f : 0.0f;
    }
};

class aura_ascension_barbarian_tankard : public AuraScript
{
    PrepareAuraScript(aura_ascension_barbarian_tankard);

    bool Validate(SpellInfo const*) override
    {
        return ValidateSpellInfo({SPELL_FULL_TANKARD, SPELL_EMPTY_TANKARD});
    }

    void Apply(AuraEffect const*, AuraEffectHandleModes)
    {
        Player* player = Owner(GetTarget());
        if (!player)
            return;

        if (GetStackAmount() >= GetSpellInfo()->CalcMaxAuraStacks(player))
        {
            if (!player->HasAura(SPELL_FULL_TANKARD))
                player->AddAura(SPELL_FULL_TANKARD, player);
        }
        else
            player->RemoveAurasDueToSpell(SPELL_FULL_TANKARD);
    }

    void Remove(AuraEffect const*, AuraEffectHandleModes)
    {
        if (Player* player = Owner(GetTarget()))
            player->RemoveAurasDueToSpell(SPELL_FULL_TANKARD);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(aura_ascension_barbarian_tankard::Apply, EFFECT_0,
            SPELL_AURA_ADD_PCT_MODIFIER, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
        AfterEffectRemove += AuraEffectRemoveFn(aura_ascension_barbarian_tankard::Remove, EFFECT_0,
            SPELL_AURA_ADD_PCT_MODIFIER, AURA_EFFECT_HANDLE_REAL);
    }
};

class aura_ascension_barbarian_lifecycle : public AuraScript
{
    PrepareAuraScript(aura_ascension_barbarian_lifecycle);

    std::array<int32, 2> _bornInBloodNextTick = {};

    void KeepBornInBloodRhythm(AuraEffect const* effect, AuraEffectHandleModes mode)
    {
        if (GetId() != 560521 || effect->GetEffIndex() > EFFECT_1)
            return;
        int32 next = std::exchange(_bornInBloodNextTick[effect->GetEffIndex()], 0);
        if (next > 0 && (mode & AURA_EFFECT_HANDLE_REAPPLY) && !(mode & AURA_EFFECT_HANDLE_REAL))
            GetEffect(effect->GetEffIndex())->SetPeriodicTimer(next);
    }

    void LetBrutalFormCritBornInBlood(AuraEffect const* effect)
    {
        if (GetId() != 560521 || effect->GetEffIndex() != EFFECT_0 ||
            effect->GetAuraType() != SPELL_AURA_PERIODIC_HEAL)
            return;
        Player* caster = GetCaster() ? GetCaster()->ToPlayer() : nullptr;
        if (!caster || !caster->GetAuraEffect(705235, EFFECT_0))
            return;
        SpellInfo const* info = GetSpellInfo();
        float chance = caster->GetFloatValue(PLAYER_CRIT_PERCENTAGE);
        caster->ApplySpellMod(info->Id, SPELLMOD_CRITICAL_CHANCE, chance);
        if (chance > 0.0f)
            chance = GetTarget()->SpellTakenCritChance(caster, info, info->GetSchoolMask(), chance, BASE_ATTACK, true);
        GetEffect(EFFECT_0)->SetCritChance(std::max(0.0f, chance));
    }

    void Apply(AuraEffect const* effect, AuraEffectHandleModes mode)
    {
        KeepBornInBloodRhythm(effect, mode);
        LetBrutalFormCritBornInBlood(effect);
        if (Spirit(GetId()) && GetTarget() == GetCaster())
            if (Player* self = Owner(GetTarget()))
                for (uint32 spirit : { 707763, 707764, 707775, 712467, 712468 })
                    if (spirit != GetId())
                        self->RemoveAurasDueToSpell(spirit);
        if (effect->GetEffIndex() != EFFECT_0)
            return;
        if (GetId() == 805804)
            if (Unit* caster = GetCaster())
                caster->AddAura(805843, GetTarget());
        if (Family(GetSpellInfo(), 0, 262144))
            if (Player* caster = Owner(GetCaster()))
            {
                uint32 helper = caster->HasAura(561332) ? 561333 : caster->HasAura(560586) ? 560626 : 0;
                if (helper)
                    caster->CastSpell(GetTarget(), helper, true);
            }
        Player* player = Owner(GetTarget());
        if (!player)
            return;
        uint32 id = GetId();
        if (id == 801761 && player->HasAura(707410))
            player->CastSpell(player, 521240, true);
        if (id == 801761)
            if (AuraEffect const* frostCritical = player->GetAuraEffect(705168, EFFECT_1))
                player->CastCustomSpell(801762, SPELLVALUE_BASE_POINT0, frostCritical->GetAmount(), player, true);
        if (id == 801761)
        {
            if (AuraEffect* cost = player->GetAuraEffect(707410, EFFECT_0))
                cost->RecalculateAmount();
            for (uint32 talent : { SPELL_SAVAGE, SPELL_HUNTING_FOR_SPORT })
                if (AuraEffect* gated = player->GetAuraEffect(talent, EFFECT_0))
                    gated->RecalculateAmount();
        }
        if (id == 560521)
            ReadyToKill(player);
        if (id == 560933 && player->HasAura(560910))
        {
            player->RemoveMovementImpairingAuras(true);
            player->CastSpell(player, 560909, true);
        }
        if (id == 705198 && !player->HasSpell(807482))
            player->learnSpell(807482, true);
        if (id == 706487)
        {
            if (!player->HasSpell(807482))
                player->learnSpell(807482, true);
            for (auto const& [sid, entry] : player->GetSpellMap())
                if (player->HasActiveSpell(sid) &&
                    Family(sSpellMgr->GetSpellInfo(sid), 1, 262144) && sid != 807236)
                    player->SetTemporarySpellReplacement(sid, 807482);
        }
    }

    void Remove(AuraEffect const* effect, AuraEffectHandleModes)
    {
        if (effect->GetEffIndex() != EFFECT_0)
            return;
        if (GetId() == 805804)
            GetTarget()->RemoveAurasDueToSpell(805843, GetCasterGUID());
        if (Family(GetSpellInfo(), 0, 262144))
        {
            GetTarget()->RemoveAurasDueToSpell(560626, GetCasterGUID());
            GetTarget()->RemoveAurasDueToSpell(561333, GetCasterGUID());
        }
        Player* player = Owner(GetTarget());
        if (!player)
            return;
        uint32 id = GetId();
        if (id == 706487 || id == 705198)
            for (auto const& [sid, entry] : player->GetSpellMap())
            {
                (void)entry;
                if (player->GetTemporarySpellReplacement(sid) == 807482)
                    player->SetTemporarySpellReplacement(sid, 0);
            }
        if (id == 705198)
            player->RemoveAurasDueToSpell(706487);
        if (id == 705198)
            player->removeSpell(807482, SPEC_MASK_ALL, true);
        if (id == 804141)
            player->RemoveAurasDueToSpell(572531);
        if (id == 801761)
        {
            if (AuraEffect* cost = player->GetAuraEffect(707410, EFFECT_0))
                cost->RecalculateAmount();
            for (uint32 talent : { SPELL_SAVAGE, SPELL_HUNTING_FOR_SPORT })
                if (AuraEffect* gated = player->GetAuraEffect(talent, EFFECT_0))
                    gated->RecalculateAmount();
        }
        if (id == 800637 || id == 355562)
            player->RemoveAurasDueToSpell(800645);
    }

    void Periodic(AuraEffect const* effect, bool&, int32& amplitude)
    {
        if (GetId() != 560521 || effect->GetEffIndex() > EFFECT_1)
            return;
        _bornInBloodNextTick[effect->GetEffIndex()] = effect->GetPeriodicTimer();
        if (Unit* caster = GetCaster())
            if (caster->HasAura(705235))
                amplitude = int32(amplitude / 1.25f);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(aura_ascension_barbarian_lifecycle::Apply,
            EFFECT_ALL, SPELL_AURA_ANY, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
        AfterEffectRemove += AuraEffectRemoveFn(aura_ascension_barbarian_lifecycle::Remove,
            EFFECT_ALL, SPELL_AURA_ANY, AURA_EFFECT_HANDLE_REAL);
        DoEffectCalcPeriodic += AuraEffectCalcPeriodicFn(aura_ascension_barbarian_lifecycle::Periodic,
            EFFECT_ALL, SPELL_AURA_ANY);
    }
};

class barbarian_casts : public AllSpellScript
{
public:
    barbarian_casts() : AllSpellScript("barbarian_casts", { ALLSPELLHOOK_ON_CAST, ALLSPELLHOOK_ON_CALCULATED_TARGET,
        ALLSPELLHOOK_ON_SUCCESSFUL_INTERRUPT, ALLSPELLHOOK_ON_SPELL_CHECK_CAST, ALLSPELLHOOK_ON_BEFORE_EFFECTS,
        ALLSPELLHOOK_ON_CALC_MAX_DURATION, ALLSPELLHOOK_ON_GLOBAL_COOLDOWN }) { }

    void OnSpellGlobalCooldown(Spell* spell, int32& duration) override
    {
        Player* player = Owner(spell->GetCaster());
        SpellInfo const* info = spell->GetSpellInfo();
        if (!player || spell->IsTriggered() || !Family(info, 1, 524288) || !info->StartRecoveryTime)
            return;
        if (AuraEffect const* rage = player->GetAuraEffect(SPELL_BARBARIC_RAGE, EFFECT_0, player->GetGUID()))
            if (rage->GetAmount() < 0 && rage->IsAffectedOnSpell(info))
                duration = std::min(duration, std::max(0, int32(info->StartRecoveryTime) + rage->GetAmount()));
    }

    void OnCalcMaxDuration(Aura const* aura, int32& duration) override
    {
        if (aura && aura->GetId() == 705170)
            duration = -1;
        if (aura && aura->GetId() == SPELL_BARBED_SPEAR_HEALING_DEBUFF && duration > 0)
            if (Player* player = Owner(aura->GetCaster()))
                if (AuraEffect const* noSurvivors = player->GetAuraEffect(SPELL_NO_SURVIVORS, EFFECT_0))
                    duration += noSurvivors->GetAmount();
    }

    void OnSpellBeforeEffects(Spell* spell, Unit* caster, SpellInfo const* info) override
    {
        Player* player = Owner(caster);
        if (!player || spell->IsTriggered() || !Family(info, 1, 2048) || !spell->TryMarkScriptEventHandled(26))
            return;
        bool landed = std::any_of(spell->GetUniqueTargetInfo()->begin(), spell->GetUniqueTargetInfo()->end(),
            [](TargetInfo const& hit) { return hit.missCondition == SPELL_MISS_NONE; });
        if (!landed)
            return;
        uint32 extra = std::min<uint32>(player->GetPower(POWER_ENERGY) / 2,
            std::max(0, info->Effects[EFFECT_2].CalcValue(player)));
        player->ModifyPower(POWER_ENERGY, -int32(extra));
        spell->SetScriptExtraPowerSpent(extra);
    }

    void OnSpellCheckCast(Spell* spell, bool, SpellCastResult& result) override
    {
        Player* player = Owner(spell->GetCaster());
        if (player && !spell->IsTriggered() &&
            (spell->GetSpellInfo()->Id == 801759 || spell->GetSpellInfo()->Id == 803499) && !Enraged(player))
            result = SPELL_FAILED_CASTER_AURASTATE;
    }

    void OnSpellCast(Spell* spell, Unit* caster, SpellInfo const* info, bool) override
    {
        Player* player = Owner(caster);
        if (!player || spell->IsTriggered())
            return;
        auto talent = [&](uint32 passive, uint32 child)
        {
            if (player->HasAura(passive))
                player->CastSpell(player, child, true);
        };
        uint32 id = info->Id;
        if (id == 804834)
            if (Pet* pet = player->GetPet())
                EnsureCrushingBlowAutocast(player, pet);
        if (Family(info, 1, 16777216))
        {
            talent(805812, 570106);
            Item* weapon = player->GetWeaponForAttack(BASE_ATTACK, true);
            if (player->HasAura(805812) && weapon && weapon->GetTemplate()->InventoryType == INVTYPE_2HWEAPON)
                player->CastSpell(player, 570222, true);
        }
        if (id == 801761)
        {
            talent(561359, 560933);
            talent(705202, 560521);
            if (player->HasAura(572799))
                if (Unit* pet = Ancestor(player))
                    player->CastSpell(pet, 804771, true);
        }
        if (Family(info, 1, 8388608))
            talent(560205, 560521);
        if (Spear(info) && Enraged(player) && player->HasAura(560564))
        {
            player->CastSpell(player, 804341, true);
            player->RestoreSpellChargeCategory(60, 3);
        }
        if (Family(info, 1, 262144) && player->HasAura(705198) && roll_chance_i(25))
            player->CastSpell(player, 706487, true);
        if (id == 807482)
        {
            player->RemoveAurasDueToSpell(706487);
            player->CastSpell(player, 560521, true);
        }
        if (id == 560883 && player->HasAura(712429) && !player->HasSpellCooldown(712429))
        {
            player->RemoveSpellCooldown(id, true);
            player->AddSpellCooldown(712429, 0, 90000);
        }
        if (Family(info, 1, 536870912))
        {
            talent(705162, 560946);
            talent(500061, 805813);
        }
        if (Family(info, 0, 268435456))
        {
            uint32 chance = player->HasAura(681466) ? 60 : player->HasAura(681063) ? 30 : 0;
            if (chance && roll_chance_i(chance))
                player->RemoveSpellCooldown(id, true);
        }
    }

    void OnSpellCalculatedTarget(Spell* spell, Unit* target, TargetInfo& hit) override
    {
        if (spell->GetSpellInfo()->Id == SPELL_SKULL_SMASH && !spell->GetCaster()->HasAura(SPELL_PLUGGING_THE_HOLE))
            hit.effectMask &= ~(1 << EFFECT_2);
        Player* player = Owner(spell->GetCaster());
        if (!player || !target || target == player)
            return;
        SpellInfo const* info = spell->GetSpellInfo();
        float multiplier = 1.0f;
        if (Family(info, 1, 2048))
            multiplier *= 1.0f + spell->GetScriptExtraPowerSpent() *
                (target->IsControlledByPlayer() ? 0.015f : 0.025f);
        if (Family(info, 1, 1) || info->Id == 805809 || Family(info, 1, 16777216))
        {
            AuraEffect* grab = nullptr;
            if (auto const* grabState = player->CustomData.Get<BarbarianGrabState>("barbarian_grab_state");
                grabState && !grabState->CasterGuid.IsEmpty())
                grab = target->GetAuraEffect(SPELL_GRAB, EFFECT_2, grabState->CasterGuid);
            if (!grab)
                if (ObjectGuid const petGuid = player->GetPetGUID(); !petGuid.IsEmpty())
                    grab = target->GetAuraEffect(SPELL_GRAB, EFFECT_2, petGuid);
            if (grab && grab->GetAmount() > 0)
            {
                AddPct(multiplier, grab->GetAmount());
                bool const kegPrimarySplash = info->Id == 805809 &&
                    spell->m_targets.GetUnitTargetGUID() == target->GetGUID();
                if (!kegPrimarySplash)
                    grab->SetAmount(0);
            }
        }
        if (Family(info, 1, 1048576))
            if (Item* weapon = player->GetWeaponForAttack(BASE_ATTACK, true))
                multiplier *= weapon->GetTemplate()->Delay / 2700.0f;
        if ((Whirl(info->Id) || info->Id == 805232) && player->HasAura(804750) && target->HealthBelowPct(35))
            multiplier *= 2.0f;
        if (Family(info, 1, 64))
        {
            if (player->HasAura(807047) && !target->IsControlledByPlayer())
                multiplier *= 1.15f;
            if (player->HasAura(804745) &&
                (target->HasAura(520523) || target->HasAura(520710) || target->HasAura(520711)))
                hit.crit = true;
        }
        hit.damage = int32(hit.damage * multiplier);
        hit.damageBeforeTakenMods = int32(hit.damageBeforeTakenMods * multiplier);
    }

    void OnSpellSuccessfulInterrupt(Spell* spell, Unit*) override
    {
        Player* player = Owner(spell->GetCaster());
        if (player && spell->GetSpellInfo()->Id == 802792 && !spell->IsTriggered() && player->HasAura(705196) &&
            spell->TryMarkScriptEventHandled(25))
        {
            player->CastSpell(player, 804862, true);
            player->ModifyPower(POWER_ENERGY, std::max(0, spell->GetPowerCost()) / 2);
        }
    }
};

class barbarian_ancestral_keg_combat : public PlayerScript
{
public:
    barbarian_ancestral_keg_combat() : PlayerScript("barbarian_ancestral_keg_combat",
        { PLAYERHOOK_ON_PLAYER_ENTER_COMBAT }) { }

    void OnPlayerEnterCombat(Player* player, Unit*) override
    {
        player->RemoveAurasDueToSpell(SPELL_ANCESTRAL_KEG_DRINK);
    }
};

class spell_ascension_spirit_of_bloodshed_aura : public SpellScript
{
    PrepareSpellScript(spell_ascension_spirit_of_bloodshed_aura);

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targets.remove_if([](WorldObject* object)
        {
            Unit* unit = object ? object->ToUnit() : nullptr;
            return !unit || !unit->IsAlive() || !unit->HealthBelowPct(35);
        });
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(
            spell_ascension_spirit_of_bloodshed_aura::FilterTargets,
            EFFECT_0, TARGET_UNIT_SRC_AREA_ENEMY);
    }
};
}

void AddAscensionBarbarianCompletionScripts()
{
    new barbarian_ancestor_appearance();
    new barbarian_ancestor_sync();
    new barbarian_ancestor_totem();
    new barbarian_barbaric_rage();
    new barbarian_frozen_tankard();
    new barbarian_senjins_guidance_javelin();
    new barbarian_scaling();
    new barbarian_casts();
    new barbarian_ancestral_keg_combat();
    RegisterSpellScript(aura_ascension_barbarian_tankard);
    RegisterSpellScript(aura_ascension_barbarian_lifecycle);
    RegisterSpellScript(spell_ascension_spirit_of_bloodshed_aura);
}
