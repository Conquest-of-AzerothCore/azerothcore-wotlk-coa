/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionBattlegroundCombat.h"
#include "CellImpl.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "TemporarySummon.h"

#include <algorithm>
#include <mutex>
#include <unordered_map>
#include <vector>

namespace
{
enum LifeSpiritEntries : uint32
{
    SpiritOfLife = 840002,
    PrimordialSummon = 572853,
    EternallyChosen = 802888,
    ChosenSummon = 572826,
    LesserSpiritCharge = 572830
};

constexpr size_t MaxLifeSpirits = 6;
std::mutex LifeSpiritMutex;
std::unordered_map<ObjectGuid, std::vector<ObjectGuid>> ActiveLifeSpirits;

bool IsLiveLifeSpirit(Creature* creature, ObjectGuid ownerGuid)
{
    TempSummon const* temp = creature ? creature->ToTempSummon() : nullptr;
    return temp && creature->IsInWorld() && creature->IsAlive() &&
        temp->GetSummonType() != TEMPSUMMON_DESPAWNED &&
        creature->GetEntry() == SpiritOfLife && creature->GetOwnerGUID() == ownerGuid;
}

struct npc_ascension_spirit_of_life : public ScriptedAI
{
    explicit npc_ascension_spirit_of_life(Creature* creature) : ScriptedAI(creature) { }

    void UpdateAI(uint32) override
    {
        Unit* victim = me->GetVictim();
        if (_struck || !victim || me->HasUnitState(UNIT_STATE_CANNOT_AUTOATTACK) || !me->IsWithinMeleeRange(victim) ||
            !me->IsWithinLOSInMap(victim))
            return;

        _struck = true;
        me->AttackerStateUpdate(victim);
    }

private:
    bool _struck = false;
};

void SetLevelMeleeDamage(Creature* spirit)
{
    CreatureTemplate const* info = spirit->GetCreatureTemplate();
    CreatureBaseStats const* stats = sObjectMgr->GetCreatureBaseStats(spirit->GetLevel(), info->unit_class);
    float const damage = stats->GenerateBaseDamage(info);
    spirit->SetBaseWeaponDamage(BASE_ATTACK, MINDAMAGE, damage);
    spirit->SetBaseWeaponDamage(BASE_ATTACK, MAXDAMAGE, damage * 1.5f);
    spirit->SetStatFlatModifier(UNIT_MOD_ATTACK_POWER, BASE_VALUE, float(stats->AttackPower));
    spirit->UpdateAttackPowerAndDamage();
}

void AttackOwnerTarget(Creature* spirit, Player* owner)
{
    Unit* target = owner->GetVictim();
    if (!target)
    {
        target = owner->GetSelectedUnit();
        if (target && !owner->IsInCombatWith(target))
            return;
    }
    if (!target || !owner->IsValidAttackTarget(target))
        return;

    spirit->SetNoCallAssistance(true);
    spirit->AI()->AttackStart(target);
    spirit->SetAssistanceTimer(0);
}

class primalist_life_spirit_metadata : public GlobalScript
{
public:
    primalist_life_spirit_metadata() : GlobalScript("primalist_life_spirit_metadata",
        {GLOBALHOOK_ON_LOAD_SPELL_CUSTOM_ATTR})
    {
    }

    void OnLoadSpellCustomAttr(SpellInfo* info) override
    {
        if (info && info->Id == LesserSpiritCharge && info->SpellFamilyName == 37)
            info->AttributesEx2 |= SPELL_ATTR2_CANT_CRIT;
    }
};

class primalist_life_spirit_lifecycle : public PlayerScript
{
public:
    primalist_life_spirit_lifecycle() : PlayerScript("primalist_life_spirit_lifecycle", {PLAYERHOOK_ON_LOGOUT}) { }

    void OnPlayerLogout(Player* player) override
    {
        std::lock_guard<std::mutex> lock(LifeSpiritMutex);
        ActiveLifeSpirits.erase(player->GetGUID());
    }
};

class spell_ascension_primordial_spirit : public SpellScript
{
    PrepareSpellScript(spell_ascension_primordial_spirit);

    bool Validate(SpellInfo const* info) override
    {
        return (info->Id == PrimordialSummon || info->Id == ChosenSummon) &&
            ValidateSpellInfo({LesserSpiritCharge});
    }

    bool Load() override
    {
        return GetCaster()->IsPlayer() && GetCaster()->getClass() == CLASS_WILDWALKER;
    }

    void Summon(SpellEffIndex index)
    {
        PreventHitDefaultEffect(index);
        Player* owner = GetCaster()->ToPlayer();
        WorldLocation const* destination = GetHitDest();
        int32 duration = GetSpellInfo()->GetDuration();
        if (!owner || !destination || duration <= 0)
            return;

        ObjectGuid const ownerGuid = owner->GetGUID();
        std::vector<ObjectGuid> tracked;
        {
            std::lock_guard<std::mutex> lock(LifeSpiritMutex);
            auto itr = ActiveLifeSpirits.find(ownerGuid);
            if (itr != ActiveLifeSpirits.end())
                tracked = itr->second;
        }

        std::vector<Creature*> liveSpirits;
        liveSpirits.reserve(tracked.size() + 2);
        for (ObjectGuid guid : tracked)
            if (Creature* creature = ObjectAccessor::GetCreature(*owner, guid))
                if (IsLiveLifeSpirit(creature, ownerGuid))
                    liveSpirits.push_back(creature);

        for (int32 i = 0; i < std::clamp(GetEffectValue(), 1, 2); ++i)
        {
            if (TempSummon* spirit = owner->SummonCreature(SpiritOfLife, *destination,
                TEMPSUMMON_TIMED_DESPAWN, uint32(duration)))
            {
                spirit->SetOwnerGUID(ownerGuid);
                spirit->SetUnitFlag(UNIT_FLAG_PLAYER_CONTROLLED);
                spirit->SetFaction(owner->GetFaction());
                spirit->SetLevel(owner->GetLevel());
                spirit->SetReactState(REACT_PASSIVE);
                spirit->SetUInt32Value(UNIT_CREATED_BY_SPELL, GetSpellInfo()->Id);
                SetLevelMeleeDamage(spirit);
                AttackOwnerTarget(spirit, owner);
                spirit->CastSpell(nullptr, LesserSpiritCharge, TRIGGERED_FULL_MASK, nullptr, nullptr, ownerGuid);
                if (IsLiveLifeSpirit(spirit, ownerGuid))
                    liveSpirits.push_back(spirit);
            }

            while (liveSpirits.size() > MaxLifeSpirits)
            {
                liveSpirits.front()->DespawnOrUnsummon();
                liveSpirits.erase(liveSpirits.begin());
            }
        }

        std::vector<ObjectGuid> kept;
        kept.reserve(liveSpirits.size());
        for (Creature* creature : liveSpirits)
            if (IsLiveLifeSpirit(creature, ownerGuid))
                kept.push_back(creature->GetGUID());

        std::lock_guard<std::mutex> lock(LifeSpiritMutex);
        if (owner->IsInWorld() && !kept.empty())
            ActiveLifeSpirits[ownerGuid] = std::move(kept);
        else
            ActiveLifeSpirits.erase(ownerGuid);
    }

    void IgnoreLegacyCooldown(SpellEffIndex index)
    {
        PreventHitDefaultEffect(index);
    }

    void Register() override
    {
        OnEffectHit += SpellEffectFn(spell_ascension_primordial_spirit::Summon, EFFECT_0, SPELL_EFFECT_SUMMON);
        if (m_scriptSpellId == ChosenSummon)
            OnEffectHitTarget += SpellEffectFn(spell_ascension_primordial_spirit::IgnoreLegacyCooldown,
                EFFECT_1, SPELL_EFFECT_ASCENSION_MODIFY_COOLDOWN);
    }
};

class aura_ascension_eternally_chosen : public AuraScript
{
    PrepareAuraScript(aura_ascension_eternally_chosen);

    bool Check(ProcEventInfo& event)
    {
        Unit* owner = GetTarget();
        return owner->IsPlayer() && owner->getClass() == CLASS_WILDWALKER && owner->IsAlive() &&
            GetCaster() == owner && event.GetActor() == owner;
    }

    void Register() override { DoCheckProc += AuraCheckProcFn(aura_ascension_eternally_chosen::Check); }
};

class primalist_life_spirit_scaling : public UnitScript
{
public:
    primalist_life_spirit_scaling() : UnitScript("primalist_life_spirit_scaling",
        true, {UNITHOOK_MODIFY_SPELL_EFFECT_BASE_VALUE}) { }

    void ModifySpellEffectBaseValue(Unit const* caster, SpellInfo const* info, uint8 index,
        float& value) override
    {
        if (!caster || info->Id != LesserSpiritCharge || (index != EFFECT_1 && index != EFFECT_2))
            return;
        Unit const* owner = caster->IsPlayer() ? caster : caster->GetOwner();
        if (!owner || !owner->IsPlayer() || owner->getClass() != CLASS_WILDWALKER)
            return;

        AscensionBattlegroundCombat::StatTermReader const terms(const_cast<Unit*>(owner)->ToPlayer(), info, index);
        value += 0.2f * (std::max(0, terms.SpellPower(SPELL_SCHOOL_MASK_NATURE)) +
            std::max(0.0f, terms.AttackPower(BASE_ATTACK)));
    }
};

class NearestPartyUnitOtherThanSpiritCheck
{
public:
    NearestPartyUnitOtherThanSpiritCheck(float range, Unit* caster, SpellInfo const* info, ConditionList* conditions)
        : _partyCheck(range, caster, info, TARGET_CHECK_PARTY, conditions) { }

    bool operator()(WorldObject* object)
    {
        return !(object->IsCreature() && object->GetEntry() == SpiritOfLife) && _partyCheck(object);
    }

private:
    Acore::WorldObjectSpellNearbyTargetCheck _partyCheck;
};

class spell_ascension_lesser_spirit_charge : public SpellScript
{
    PrepareSpellScript(spell_ascension_lesser_spirit_charge);

    WorldObject* NearestPartyUnitOtherThanSpirit()
    {
        Unit* caster = GetCaster();
        float range = GetSpellInfo()->GetMaxRange(true, caster, GetSpell());
        NearestPartyUnitOtherThanSpiritCheck check(range, caster, GetSpellInfo(),
            GetSpellInfo()->Effects[EFFECT_0].ImplicitTargetConditions);
        WorldObject* nearest = nullptr;
        Acore::WorldObjectLastSearcher<NearestPartyUnitOtherThanSpiritCheck> searcher(caster, nearest, check,
            GRID_MAP_TYPE_MASK_CREATURE | GRID_MAP_TYPE_MASK_PLAYER);
        Cell::VisitObjects(caster, searcher, range);
        return nearest;
    }

    void SelectDestination(WorldObject*& target)
    {
        if (target && target->IsCreature() && target->GetEntry() == SpiritOfLife)
            target = NearestPartyUnitOtherThanSpirit();
        if (!target)
            return;

        WorldLocation destination(target->GetMapId(), target->GetPosition());
        SetExplTargetDest(destination);
    }

    void Register() override
    {
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_ascension_lesser_spirit_charge::SelectDestination,
            EFFECT_0, TARGET_UNIT_NEARBY_PARTY);
        OnObjectTargetSelect += SpellObjectTargetSelectFn(spell_ascension_lesser_spirit_charge::SelectDestination,
            EFFECT_1, TARGET_UNIT_NEARBY_PARTY);
    }
};
}

void AddSC_AscensionPrimalistLifeSpirit()
{
    new primalist_life_spirit_metadata();
    new primalist_life_spirit_scaling();
    new primalist_life_spirit_lifecycle();
    RegisterCreatureAI(npc_ascension_spirit_of_life);
    RegisterSpellScript(spell_ascension_primordial_spirit);
    RegisterSpellScript(aura_ascension_eternally_chosen);
    RegisterSpellScript(spell_ascension_lesser_spirit_charge);
}
