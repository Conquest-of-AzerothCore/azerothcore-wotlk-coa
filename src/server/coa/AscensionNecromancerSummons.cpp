/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionNecromancer.h"
#include "AscensionNecromancerData.h"
#include "CombatManager.h"
#include "Creature.h"
#include "DBCStores.h"
#include "MotionMaster.h"
#include "MoveSpline.h"
#include "ObjectAccessor.h"
#include "ObjectMgr.h"
#include "Opcodes.h"
#include "Player.h"
#include "RaceMgr.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "TemporarySummon.h"
#include "WorldPacket.h"
#include "WorldSession.h"
#include <algorithm>
#include <cmath>
#include <map>
#include <optional>
#include <vector>

namespace AscensionNecromancer
{
namespace
{
bool Stationary(uint32 entry)
{
    return entry == 50132 || entry == 542064 || entry == 575091;
}
bool Ranged(uint32 entry)
{
    return entry == 50076 || entry == 50075 || entry == 50323 || entry == 50177;
}
bool InReach(Creature const* minion, Unit const* target)
{
    return !Ranged(minion->GetEntry()) ||
           (minion->IsWithinDistInMap(target, 40.0f) && minion->IsWithinLOSInMap(target));
}
bool WithinOwnerLeash(Player const* player, Unit const* target)
{
    return target->IsInMap(player) && target->IsWithinDist(player, DEFAULT_VISIBILITY_DISTANCE);
}
bool AggressiveTarget(Player const* player, Creature const* minion, Unit const* unit)
{
    return unit && player->IsValidAttackTarget(unit) && player->IsHostileTo(unit) && unit->IsHostileTo(player) &&
           InReach(minion, unit) && minion->IsWithinLOSInMap(unit);
}
bool Follows(uint32 entry)
{
    return !Stationary(entry) && entry != 523032 && entry != 542065;
}
bool EmitsZombiePlague(uint32 entry)
{
    return entry == 503030 || entry == 503031 || entry == 503032;
}
Milliseconds ZombiePlaguePeriod()
{
    return Milliseconds(sSpellMgr->GetSpellInfo(504023)->Effects[EFFECT_0].Amplitude);
}
Milliseconds BonestormSpinAndRest()
{
    return Milliseconds(2 * sSpellMgr->GetSpellInfo(801412)->GetDuration());
}
bool Travelling(Player const* player)
{
    return player->IsMounted() || player->IsInFlight();
}
void Formation(uint32 slot, float& distance, float& angle)
{
    uint32 ring = 0;
    uint32 places = 6;
    while (slot >= places && ring < 4)
    {
        slot -= places;
        places += 6;
        ++ring;
    }
    distance = PET_FOLLOW_DIST + 2.5f * float(ring);
    angle = Position::NormalizeOrientation(PET_FOLLOW_ANGLE + float(ring) * 0.4f +
                                           float(slot % places) * 2.0f * float(M_PI) / float(places));
}
uint32 Followers(Player* player)
{
    uint32 count = 0;
    for (Creature const* unit : Minions(player))
        if (Follows(unit->GetEntry()))
            ++count;
    return count;
}
uint8 SummonCount(Player const* player, SpellInfo const* info, NecromancerSummon const& row)
{
    int32 count = int32(player->ApplyEffectModifiers(info, row.effect, float(row.count)));
    return uint8(std::clamp(count, 1, 16));
}
uint32 FormationSlot(Player* player, Creature const* minion)
{
    uint32 slot = 0;
    for (Creature const* other : Minions(player))
    {
        if (other == minion)
            break;
        if (Follows(other->GetEntry()))
            ++slot;
    }
    return slot;
}
uint32 ChampionAura(uint32 entry)
{
    switch (entry)
    {
    case 500482:
        return 805050;
    case 500483:
        return 808017;
    case 500484:
        return 807812;
    case 50115:
        return 520376;
    default:
        return 0;
    }
}
uint32 AttackSpell(uint32 entry)
{
    switch (entry)
    {
    case 50067:
        return 805976;
    case 500650:
        return 572211;
    case 50075:
        return 805955;
    case 50076:
        return 800609;
    case 50323:
        return 803406;
    default:
        return 0;
    }
}
}
bool FollowsOwner(uint32 entry)
{
    return Follows(entry);
}
bool Responds(uint32 entry, uint32 command)
{
    switch (command)
    {
    case 504020:
    case 504489:
        return entry == 50075;
    case 504021:
        return entry == 50073;
    case 504052:
        return entry == 50067;
    case 504318:
        return entry == 50078;
    case 504319:
        return entry == 50076;
    case 504334:
    case 504905:
        return entry == 50065 || entry == 51065;
    case 504860:
        return entry == 50323;
    case 504862:
    case 504864:
        return entry == 500650;
    case 504050:
    case 504863:
        return entry == 50115;
    case 504316:
    case 504865:
        return entry == 50068;
    case 500991:
    case 504868:
    case 504907:
    case 504908:
    case 805871:
        return !Stationary(entry) && entry != 523032 && entry != 542065;
    default:
        return false;
    }
}
constexpr float OwnerStaminaPerLifeForce = 0.2714f;
uint32 LegacyStaminaGain(Classes legacyClass, uint8 level)
{
    for (uint8 race = RACE_HUMAN; race < sRaceMgr->GetMaxRaces(); ++race)
    {
        if (!sObjectMgr->GetPlayerInfo(race, legacyClass))
            continue;

        PlayerLevelInfo first;
        PlayerLevelInfo current;
        sObjectMgr->GetPlayerLevelInfo(race, legacyClass, 1, &first);
        sObjectMgr->GetPlayerLevelInfo(race, legacyClass, level, &current);
        return current.stats[STAT_STAMINA] - first.stats[STAT_STAMINA];
    }

    return 0;
}
uint32 LegacyBaseHealthGain(Classes legacyClass, uint8 level)
{
    PlayerClassLevelInfo first;
    PlayerClassLevelInfo current;
    sObjectMgr->GetPlayerClassLevelInfo(legacyClass, 1, &first);
    sObjectMgr->GetPlayerClassLevelInfo(legacyClass, level, &current);
    return current.basehealth - first.basehealth;
}
float LegacyNakedStamina(Player const* player)
{
    PlayerLevelInfo firstLevel;
    sObjectMgr->GetPlayerLevelInfo(player->getRace(true), player->getClass(), 1, &firstLevel);
    Classes const legacyClass = GetLegacyClassForCustomClass(Classes(player->getClass()));
    return float(firstLevel.stats[STAT_STAMINA] + LegacyStaminaGain(legacyClass, player->GetLevel()));
}
float LegacyOwnerStamina(Player const* player)
{
    float const legacyBaseDelta = LegacyNakedStamina(player) - player->GetCreateStat(STAT_STAMINA);
    float const multiplier = player->GetPctModifierValue(UNIT_MOD_STAT_STAMINA, BASE_PCT) *
                             player->GetPctModifierValue(UNIT_MOD_STAT_STAMINA, TOTAL_PCT);
    return std::max(0.0f, player->GetStat(STAT_STAMINA) + legacyBaseDelta * multiplier);
}
float NakedHealth(Player const* player)
{
    Classes const legacyClass = GetLegacyClassForCustomClass(Classes(player->getClass()));
    PlayerClassLevelInfo firstClassLevel;
    sObjectMgr->GetPlayerClassLevelInfo(player->getClass(), 1, &firstClassLevel);
    float stamina = LegacyNakedStamina(player);
    float baseHealth = float(firstClassLevel.basehealth + LegacyBaseHealthGain(legacyClass, player->GetLevel()));
    float firstTwenty = std::min(stamina, 20.0f);
    return baseHealth + firstTwenty + (stamina - firstTwenty) * 10.0f;
}
float HealthShare(uint32 entry, uint8 cost)
{
    switch (entry)
    {
    case 50065:
    case 51065:
        return 0.54f;
    case 50073:
    case 50075:
        return 0.66f;
    case 50115:
        return 0.79f;
    case 50323:
        return 0.94f;
    case 50068:
        return 1.38f;
    case 51275:
        return 1.44f;
    case 50177:
        return 2.53f;
    case 500482:
    case 500483:
    case 500484:
        return 4.0f;
    default:
        break;
    }
    switch (cost)
    {
    case 1:
        return 0.54f;
    case 2:
        return 0.94f;
    case 3:
        return 1.38f;
    default:
        return 1.0f;
    }
}
float HealthPerStamina(uint32 entry)
{
    return entry == 50073 ? 5.0f : 10.0f;
}
float SpellPowerWeight(uint32 entry, uint8 cost)
{
    switch (entry)
    {
    case 542064:
    case 500482:
    case 500483:
    case 500484:
        return 0.0f;
    case 503032:
        return 0.55f;
    case 503030:
    case 503031:
    case 50076:
        return 1.0f;
    case 51065:
        return 1.45f;
    case 50309:
        return 1.5f;
    case 50320:
    case 51275:
        return 1.9f;
    case 50385:
    case 50177:
        return 2.15f;
    default:
        return float(std::max<uint8>(1, cost));
    }
}
float AttackTimeModPct(float speed)
{
    return speed <= 1.0f ? (1.0f / speed - 1.0f) * 100.0f : -(speed - 1.0f) * 100.0f;
}
int32 SpellCritBeyondOwner(Player const* player, Creature const* minion)
{
    constexpr AuraType critTypes[] = { SPELL_AURA_MOD_CRIT_PCT, SPELL_AURA_MOD_SPELL_CRIT_CHANCE };
    auto const addToGroups = [](AuraEffect const* effect, std::map<SpellGroup, int32>& groups)
    {
        return sSpellMgr->AddSameEffectStackRuleSpellGroups(effect->GetSpellInfo(), effect->GetEffIndex(),
            effect->GetAuraType(), effect->GetAmount(), groups);
    };

    std::map<SpellGroup, int32> inherited;
    for (AuraType type : critTypes)
        for (AuraEffect const* effect : player->GetAuraEffectsByType(type))
            addToGroups(effect, inherited);

    std::map<SpellGroup, int32> combined = inherited;
    int32 crit = 0;
    for (AuraType type : critTypes)
        for (AuraEffect const* effect : minion->GetAuraEffectsByType(type))
            if (!addToGroups(effect, combined))
                crit += effect->GetAmount();

    for (auto const& [group, amount] : combined)
        crit += amount - inherited[group];
    return crit;
}
void Scale(Player* player, Creature* minion, uint8 cost, float& inheritedSpeed)
{
    float weight = float(std::max<uint8>(1, cost));
    float healthFraction = minion->GetHealthPct() / 100.0f;
    float manaFraction =
        minion->GetMaxPower(POWER_MANA) ? float(minion->GetPower(POWER_MANA)) / minion->GetMaxPower(POWER_MANA) : 1.0f;
    float stamina = LegacyOwnerStamina(player) * OwnerStaminaPerLifeForce * cost;
    float intellect = player->GetStat(STAT_INTELLECT);
    float spellPower = float(std::max(player->SpellBaseDamageBonusDone(SPELL_SCHOOL_MASK_FROST),
                                      player->SpellBaseDamageBonusDone(SPELL_SCHOOL_MASK_SHADOW)));
    minion->SetLevel(player->GetLevel());
    minion->SetStatFlatModifier(UNIT_MOD_STAT_STAMINA, BASE_VALUE, stamina);
    minion->SetStatFlatModifier(UNIT_MOD_STAT_INTELLECT, BASE_VALUE, intellect * 0.3f * weight);
    minion->UpdateStats(STAT_STAMINA);
    minion->UpdateStats(STAT_INTELLECT);
    float minionStamina = std::max(0.0f, minion->GetStat(STAT_STAMINA) - minion->GetCreateStat(STAT_STAMINA));
    minion->SetStatFlatModifier(UNIT_MOD_HEALTH, BASE_VALUE,
                                NakedHealth(player) * HealthShare(minion->GetEntry(), cost) +
                                    minionStamina * HealthPerStamina(minion->GetEntry()));
    minion->UpdateMaxHealth();
    minion->SetHealth(std::max(1u, uint32(healthFraction * minion->GetMaxHealth())));
    minion->setPowerType(POWER_MANA);
    minion->SetStatFlatModifier(UNIT_MOD_MANA, BASE_VALUE, player->GetLevel() * 30.0f + intellect * 5 * weight);
    minion->UpdateMaxPower(POWER_MANA);
    minion->SetPower(POWER_MANA, int32(manaFraction * minion->GetMaxPower(POWER_MANA)));
    float ap = (intellect + std::max(0.0f, spellPower)) * 0.4f * weight;
    if (AuraEffect* inherited = minion->GetAuraEffect(805015, EFFECT_1))
        inherited->ChangeAmount(
            int32((intellect + std::max(0.0f, spellPower)) * 0.2f * SpellPowerWeight(minion->GetEntry(), cost)));
    minion->SetStatFlatModifier(UNIT_MOD_ATTACK_POWER, BASE_VALUE, ap);
    minion->SetStatFlatModifier(UNIT_MOD_ATTACK_POWER_RANGED, BASE_VALUE, ap);
    minion->SetBaseWeaponDamage(BASE_ATTACK, MINDAMAGE, player->GetLevel() * weight);
    minion->SetBaseWeaponDamage(BASE_ATTACK, MAXDAMAGE, player->GetLevel() * weight * 1.5f);
    minion->SetBaseWeaponDamage(RANGED_ATTACK, MINDAMAGE, player->GetLevel() * weight);
    minion->SetBaseWeaponDamage(RANGED_ATTACK, MAXDAMAGE, player->GetLevel() * weight * 1.5f);
    minion->UpdateAttackPowerAndDamage();
    minion->UpdateAttackPowerAndDamage(true);
    for (uint8 school = 0; school < MAX_SPELL_SCHOOL; ++school)
    {
        float value = player->GetResistance(SpellSchools(school)) * (school ? 0.4f : 0.35f);
        minion->SetStatFlatModifier(UnitMods(UNIT_MOD_RESISTANCE_START + school), BASE_VALUE, value);
        minion->UpdateResistances(school);
    }
    minion->m_modMeleeHitChance = player->m_modMeleeHitChance;
    minion->m_modRangedHitChance = player->m_modRangedHitChance;
    minion->m_modSpellHitChance = player->m_modSpellHitChance;
    minion->m_baseSpellCritChance = int32(player->GetFloatValue(PLAYER_SPELL_CRIT_PERCENTAGE1 + SPELL_SCHOOL_FROST)) +
                                    SpellCritBeyondOwner(player, minion);
    float speed = std::max(0.1f, player->GetFloatValue(UNIT_MOD_CAST_SPEED));
    if (speed != inheritedSpeed)
    {
        minion->SetFloatValue(UNIT_MOD_CAST_SPEED, minion->GetFloatValue(UNIT_MOD_CAST_SPEED) * speed / inheritedSpeed);
        if (inheritedSpeed != 1.0f)
        {
            float oldMod = AttackTimeModPct(inheritedSpeed);
            minion->ApplyAttackTimePercentMod(BASE_ATTACK, oldMod, false);
            minion->ApplyAttackTimePercentMod(RANGED_ATTACK, oldMod, false);
        }
        if (speed != 1.0f)
        {
            float newMod = AttackTimeModPct(speed);
            minion->ApplyAttackTimePercentMod(BASE_ATTACK, newMod, true);
            minion->ApplyAttackTimePercentMod(RANGED_ATTACK, newMod, true);
        }
        inheritedSpeed = speed;
    }
}

bool Summon(Player* player, uint32 spell, Unit* target, Position const& position, int32 duration)
{
    if (!player || !player->IsAlive() || !player->IsInWorld())
        return false;
    SpellInfo const* info = sSpellMgr->GetSpellInfo(spell);
    if (!info)
        return false;
    uint8 cost = Cost(player, spell);
    if (cost > Capacity(player))
        return false;
    if (cost)
    {
        int32 count = 0;
        for (auto const& row : NecromancerSummons)
            if (row.spell == spell)
                count += SummonCount(player, info, row);
        Evict(player, std::min<int32>(count, Capacity(player) / cost) * cost);
    }
    int32 lifetime = duration;
    if (!lifetime)
    {
        lifetime = info->GetDuration();
        if (lifetime > 0)
            player->ApplySpellMod(spell, SPELLMOD_DURATION, lifetime);
    }
    bool created = false;
    for (auto const& row : NecromancerSummons)
        if (row.spell == spell)
            for (uint8 i = 0, count = SummonCount(player, info, row); i < count; ++i)
            {
                if (cost && int32(Capacity(player)) - Used(player) < cost)
                {
                    Sync(player);
                    return created;
                }
                Position point = position;
                bool stationary = Stationary(row.creature);
                float distance = 1.5f + i * 0.5f;
                float angle = float(i) * 2.4f;
                if (Follows(row.creature))
                    Formation(Followers(player), distance, angle);
                bool const march = row.creature == 523032;
                Position aim;
                if (march)
                {
                    Unit* enemy = target && player->IsValidAttackTarget(target) ? target : nullptr;
                    if (!enemy)
                        if (Unit* selected = player->GetSelectedUnit())
                            if (player->IsValidAttackTarget(selected))
                                enemy = selected;
                    if (!enemy)
                        enemy = player->GetVictim();
                    if (!enemy)
                    {
                        float best = 30.0f;
                        for (Unit* nearby : Nearby(player, best))
                            if (player->IsValidAttackTarget(nearby) && player->GetExactDist(nearby) < best)
                            {
                                best = player->GetExactDist(nearby);
                                enemy = nearby;
                            }
                    }
                    if (enemy)
                        aim = enemy->GetPosition();
                    else if (player->GetExactDist2d(&position) > 3.0f)
                        aim = position;
                    else
                    {
                        aim = player->GetPosition();
                        player->MovePositionToFirstCollision(aim, 25.0f, 0.0f);
                    }
                    float const heading = player->GetAbsoluteAngle(aim.GetPositionX(), aim.GetPositionY());
                    point = player->GetPosition();
                    point.SetOrientation(heading);
                    player->MovePositionToFirstCollision(point, 2.0f, heading - player->GetOrientation());
                    float const lateral = (float(i) - (count - 1) / 2.0f) * 1.0f;
                    float const lateralX = std::cos(heading + float(M_PI) / 2) * lateral;
                    float const lateralY = std::sin(heading + float(M_PI) / 2) * lateral;
                    point.m_positionX += lateralX;
                    point.m_positionY += lateralY;
                    aim.m_positionX += lateralX;
                    aim.m_positionY += lateralY;
                    point.SetOrientation(heading);
                }
                else
                    player->MovePositionToFirstCollision(point, distance, angle);
                auto properties = sSummonPropertiesStore.LookupEntry(stationary ? 64 : 61);
                if (!properties)
                    return created;
                TempSummon* unit = player->GetMap()->SummonCreature(row.creature, point, properties,
                                                                    lifetime > 0 ? uint32(lifetime) : 0, player, spell);
                if (!unit)
                    continue;
                if (!IsMinion(player, unit))
                {
                    unit->DespawnOrUnsummon();
                    continue;
                }
                unit->SetTempSummonType(lifetime > 0 ? TEMPSUMMON_TIMED_DESPAWN : TEMPSUMMON_DEAD_DESPAWN);
                created = true;
                WorldPacket log(SMSG_SPELLLOGEXECUTE, 8 + 4 + 4 + 4 + 4 + 8);
                log << player->GetPackGUID() << uint32(spell) << uint32(1) << uint32(SPELL_EFFECT_SUMMON) << uint32(1)
                    << unit->GetPackGUID();
                player->SendMessageToSet(&log, true);
                if (Follows(row.creature) && unit->IsGuardian())
                    static_cast<Minion*>(unit)->SetFollowAngle(angle);
                unit->GetMotionMaster()->Clear();
                if (row.creature == 523032)
                {
                    unit->SetWalk(true);
                    unit->GetMotionMaster()->MovePoint(1, aim);
                }
                else if (stationary)
                    unit->GetMotionMaster()->MoveIdle();
                else if (target && player->IsValidAttackTarget(target) && !player->HasAura(500983))
                    unit->AI()->AttackStart(target);
                else
                    unit->GetMotionMaster()->MoveFollow(player, distance, angle);
            }
    Sync(player);
    return created;
}

void Order(Player* player, Unit* target, uint32 spell)
{
    if (!target || !player->IsValidAttackTarget(target))
        target = player->GetVictim();
    if (!target || !player->IsValidAttackTarget(target))
        target = ObjectAccessor::GetUnit(*player, player->GetTarget());
    if (!target || !player->IsValidAttackTarget(target) || player->HasAura(500983))
        return;
    if (Creature* creature = target->ToCreature())
        if (!creature->IsDamageEnoughForLootingAndReward())
            creature->LowerPlayerDamageReq(creature->GetHealth(), true, player->GetLevel());
    State(player).focus = target->GetGUID();
    for (Creature* minion : Minions(player))
    {
        if (!Responds(minion->GetEntry(), spell) || !WithinOwnerLeash(player, target))
            continue;
        minion->AI()->SetGUID(target->GetGUID(), 1);
        minion->AI()->SetData(1, spell);
        minion->AI()->DoAction(1);
    }
}
}

namespace
{
using namespace AscensionNecromancer;
class npc_ascension_necromancer : public ScriptedAI
{
  public:
    explicit npc_ascension_necromancer(Creature* creature) : ScriptedAI(creature) {}
    ObjectGuid _owner;
    ObjectGuid _target;
    ObjectGuid _breathTarget;
    EventMap _events;
    uint32 _command = 0;
    uint32 _spell = 0;
    uint8 _cost = 0;
    uint8 _raises = 0;
    bool _exploded = false;
    bool _expelling = false;
    float _inheritedSpeed = 1.0f;
    float _followRange = 0.0f;
    bool _travelling = false;
    bool _charmed = false;

    bool Pacified(Player const* player) const
    {
        return _travelling || player->HasAura(500983) || player->IsCharmed();
    }
    void IsSummonedBy(WorldObject* summoner) override
    {
        Player* player = summoner ? summoner->ToPlayer() : nullptr;
        if (!player || player->getClass() != CLASS_NECROMANCER)
            return;
        _owner = player->GetGUID();
        _spell = me->GetUInt32Value(UNIT_CREATED_BY_SPELL);
        _cost = Cost(player, _spell);
        if (_cost && int32(Capacity(player)) - Used(player) < _cost)
        {
            me->DespawnOrUnsummon();
            return;
        }
        me->SetOwnerGUID(_owner);
        me->SetCreatorGUID(_owner);
        me->SetFaction(player->IsCharmed() ? player->GetOldFactionId() : player->GetFaction());
        me->SetReactState(REACT_DEFENSIVE);
        me->SetCombatMovement(!Stationary(me->GetEntry()) && !Ranged(me->GetEntry()));
        State(player).minions.push_back({me->GetGUID(), _spell, _cost});
        me->AddAura(805015, me);
        if (me->GetEntry() == 50115)
        {
            me->SetAttackTime(BASE_ATTACK, 3000);
            me->SetAttackTime(OFF_ATTACK, 3000);
            me->SetAttackTime(RANGED_ATTACK, 3000);
        }
        Scale(player, me, _cost, _inheritedSpeed);
        me->SetHealth(me->GetMaxHealth());
        me->SetPower(POWER_MANA, me->GetMaxPower(POWER_MANA));
        if (_cost && player->HasAura(504866))
            player->CastCustomSpell(SummonShield, SPELLVALUE_BASE_POINT0, int32(me->CountPctFromMaxHealth(40)), me,
                                    true);
        if (me->GetEntry() == 50073)
            player->AddAura(805290, me);
        if (uint32 occupancy = OccupancyAura(me->GetEntry()))
            me->CastSpell(me, occupancy, true);
        if (uint32 champion = ChampionAura(me->GetEntry()))
            me->CastSpell(me, champion, true);
        for (uint32 ward : {680388, 681460, 681529})
            if (Aura const* active = player->GetAura(ward))
            {
                SpellInfo const* wardInfo = sSpellMgr->GetSpellInfo(ward);
                if (Aura* copy = player->AddAura(wardInfo, WardMinionEffectMask(wardInfo), me))
                    copy->SetDuration(active->GetDuration());
            }
        if (me->GetEntry() == 50132)
        {
            ObjectGuid previous = State(player).phylactery;
            State(player).phylactery = me->GetGUID();
            if (Creature* old = ObjectAccessor::GetCreature(*me, previous))
                old->DespawnOrUnsummon();
        }
        _events.ScheduleEvent(1, 1ms);
        _events.ScheduleEvent(2, 2s);
        if (me->GetEntry() == 50385)
            _events.ScheduleEvent(10, 1s);
        if (me->GetEntry() == 50133 || me->GetEntry() == 50303)
            _events.ScheduleEvent(3, Milliseconds(sSpellMgr->GetSpellInfo(807640)->Effects[1].Amplitude));
        if (me->GetEntry() == 542064)
            _events.ScheduleEvent(4, 500ms);
        if (EmitsZombiePlague(me->GetEntry()))
            _events.ScheduleEvent(11, ZombiePlaguePeriod());
        if (me->GetEntry() == 50309)
            _events.ScheduleEvent(12, 1s);
        if (me->GetEntry() == 50177)
        {
            me->SetFloatValue(UNIT_FIELD_HOVERHEIGHT, 3.0f);
            me->SetHover(true);
            me->SetAnimTier(AnimTier::Fly);
            _events.ScheduleEvent(8, 2s);
        }
        if (me->GetEntry() == 503200)
            me->CastSpell(me, 531133, true);
        if (me->GetEntry() == 542065)
        {
            me->ToTempSummon()->SetTempSummonType(TEMPSUMMON_CORPSE_TIMED_DESPAWN);
            _events.ScheduleEvent(7, 500ms);
        }
        if (me->GetEntry() == 575091)
        {
            me->CastSpell(me, 807317, true);
            if (!player->HasSpell(807098))
                player->learnSpell(807098, true);
            auto previous = State(player).minions;
            for (auto const& row : previous)
                if (row.guid != me->GetGUID())
                    if (Creature* circle = ObjectAccessor::GetCreature(*player, row.guid))
                        if (circle->GetEntry() == 575091 && circle->GetOwnerGUID() == player->GetGUID())
                            circle->DespawnOrUnsummon();
        }
    }
    void SetGUID(ObjectGuid const& guid, int32 key) override
    {
        if (key == 1)
            _target = guid;
    }
    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType, SpellSchoolMask) override
    {
        Player* player = Owner(me);
        if (me->GetEntry() == 50068 && damage && attacker && player && !Pacified(player) &&
            !me->HasUnitState(UNIT_STATE_CONTROLLED) && player->IsValidAttackTarget(attacker))
            Cast(me, me, 802353);
    }
    void JustDied(Unit*) override
    {
        if (uint32 champion = ChampionAura(me->GetEntry()))
            me->RemoveOwnedAura(champion);
    }
    void MovementInform(uint32 type, uint32 id) override
    {
        if (me->GetEntry() == 523032 && type == POINT_MOTION_TYPE && id == 1)
            _events.RescheduleEvent(3, 1ms);
    }
    void SetData(uint32 key, uint32 value) override
    {
        if (key == 1)
            _command = value;
    }
    uint32 GetData(uint32 key) const override
    {
        return key == DataExpellingPlague && _expelling;
    }
    void MoveInLineOfSight(Unit* who) override
    {
        Player* player = Owner(me);
        if (!player || me->IsEngaged() || !me->HasReactState(REACT_AGGRESSIVE) || Pacified(player) ||
            Stationary(me->GetEntry()) || me->GetEntry() == 523032)
            return;
        if (AggressiveTarget(player, me, who) && me->CanStartAttack(who))
            AttackStart(who);
    }
    void AttackStart(Unit* target) override
    {
        Player* player = Owner(me);
        if (player && !Stationary(me->GetEntry()) && me->GetEntry() != 523032 && !Pacified(player) && target &&
            player->IsValidAttackTarget(target) && InReach(me, target))
        {
            if (!me->IsCombatMovementAllowed() && me->GetVictim() != target)
            {
                me->GetMotionMaster()->Clear(false);
                me->StopMoving();
            }
            ScriptedAI::AttackStart(target);
        }
    }
    void Regroup(Player* player)
    {
        float distance = PET_FOLLOW_DIST;
        float angle = PET_FOLLOW_ANGLE;
        Formation(FormationSlot(player, me), distance, angle);
        if (me->GetEntry() == 50177)
            angle = float(M_PI);
        if (std::fabs(_followRange - distance) < 0.01f && std::fabs(me->GetFollowAngle() - angle) < 0.01f &&
            me->GetMotionMaster()->GetCurrentMovementGeneratorType() == FOLLOW_MOTION_TYPE)
            return;
        if (me->IsGuardian())
            static_cast<Minion*>(me)->SetFollowAngle(angle);
        _followRange = distance;
        me->GetMotionMaster()->MoveFollow(player, distance, angle);
    }
    Unit* BreathTarget(Player* player)
    {
        if (Unit* victim = me->GetVictim(); victim && player->IsValidAttackTarget(victim))
            return victim;
        Unit* nearest = nullptr;
        for (auto const& [guid, reference] : player->GetCombatManager().GetPvECombatRefs())
            if (Unit* enemy = reference->GetOther(player); player->IsValidAttackTarget(enemy) &&
                me->IsWithinDistInMap(enemy, 40.0f) && me->IsWithinLOSInMap(enemy) &&
                (!nearest || me->GetDistance(enemy) < me->GetDistance(nearest)))
                nearest = enemy;
        return nearest;
    }
    void EnterEvadeMode(EvadeReason why) override
    {
        ScriptedAI::EnterEvadeMode(why);
        _followRange = 0.0f;
        Player* player = Owner(me);
        if (!player || !me->IsAlive() || !Follows(me->GetEntry()) || Pacified(player) ||
            me->GetMotionMaster()->GetCurrentMovementGeneratorType() != FOLLOW_MOTION_TYPE)
            return;
        Regroup(player);
    }
    void DoAction(int32 action) override
    {
        Player* player = Owner(me);
        Unit* target = ObjectAccessor::GetUnit(*me, _target);
        if (action != 1 || !player || Pacified(player) || !target || !target->IsAlive() || !InReach(me, target) ||
            !Responds(me->GetEntry(), _command) || me->HasUnitState(UNIT_STATE_CONTROLLED))
            return;
        AttackStart(target);
        if (_command == 500991)
            return;
        uint32 entry = me->GetEntry();
        if ((_command == 504316 && entry != 50068) || (_command == 504489 && entry != 50075) ||
            (_command == 504050 && entry != 50115))
            return;
        if (_command == 504316)
        {
            if (!target->IsImmuneToForcedMovement() &&
                !target->m_spellImmune[IMMUNITY_EFFECT].count(SPELL_EFFECT_PULL_TOWARDS) &&
                !target->IsImmunedToSpellEffect(sSpellMgr->GetSpellInfo(800043), EFFECT_1, me))
                target->GetMotionMaster()->MoveJump(me->GetPosition(), 24.0f, 8.0f);
            Cast(me, target, 800043);
            return;
        }
        if (_command == 504489)
        {
            Cast(me, target, 504845);
            return;
        }
        if (_command == 504050)
        {
            Cast(me, me, 801534);
            return;
        }
        switch (entry)
        {
        case 50065:
        case 51065:
            me->SetInFront(target);
            Cast(me, target, 570042);
            break;
        case 50073:
            Cast(me, target, 801514);
            break;
        case 50075:
            Cast(me, target, 801513);
            break;
        case 50068:
            _expelling = true;
            Cast(me, me, 504022);
            _expelling = false;
            break;
        case 50115:
            me->SetInFront(target);
            Cast(me, target, 505229);
            break;
        case 50078:
            me->GetMotionMaster()->MoveJump(target->GetPosition(), 24.0f, 8.0f);
            _events.RescheduleEvent(6, std::max(500ms, Milliseconds(me->movespline->Duration())));
            break;
        case 500650:
        {
            uint32 mana = std::min<uint32>(target->GetPower(POWER_MANA), std::min(target->GetMaxPower(POWER_MANA) / 10,
                                                                                  player->GetMaxPower(POWER_MANA) / 5));
            target->ModifyPower(POWER_MANA, -int32(mana));
            if (_command != 504864)
                Copy(me, target, 505225, mana);
            break;
        }
        case 50067:
            Cast(me, target, 707598);
            break;
        case 50076:
            if (_command == 504319)
                Cast(me, target, 801516);
            break;
        case 50323:
            Cast(me, target, 822074);
            break;
        default:
            break;
        }
    }
    void UpdateAI(uint32 diff) override
    {
        Player* player = ObjectAccessor::FindPlayer(_owner);
        if (!player || !player->IsAlive() || !player->IsInMap(me) || !player->InSamePhase(me))
        {
            me->DespawnOrUnsummon();
            return;
        }
        if (bool travelling = Follows(me->GetEntry()) && Travelling(player); travelling != _travelling)
        {
            _travelling = travelling;
            me->SetImmuneToNPC(travelling);
            _events.RescheduleEvent(1, 1ms);
        }
        if (bool charmed = player->IsCharmed(); charmed != _charmed)
        {
            _charmed = charmed;
            _events.RescheduleEvent(1, 1ms);
        }
        _events.Update(diff);
        while (uint32 event = _events.ExecuteEvent())
        {
            if (event == 1)
            {
                Scale(player, me, Cost(player, _spell), _inheritedSpeed);
                bool passive = Pacified(player) || Stationary(me->GetEntry());
                me->SetReactState(passive                   ? REACT_PASSIVE
                                  : player->HasAura(500982) ? REACT_AGGRESSIVE
                                                            : REACT_DEFENSIVE);
                if (me->GetEntry() == 523032)
                {
                    me->SetReactState(REACT_PASSIVE);
                }
                if (Unit* victim = me->GetVictim();
                    victim && (!InReach(me, victim) || !WithinOwnerLeash(player, victim)))
                    me->AttackStop();
                if (Unit* focus = ObjectAccessor::GetUnit(*me, State(player).focus);
                    !focus || !player->IsValidAttackTarget(focus))
                    State(player).focus.Clear();
                if (passive)
                {
                    me->AttackStop();
                    me->InterruptNonMeleeSpells(false);
                    if (Follows(me->GetEntry()))
                        Regroup(player);
                    else
                        me->GetMotionMaster()->MoveIdle();
                }
                else if (!me->GetVictim() && me->GetEntry() != 523032)
                {
                    Unit* target = ObjectAccessor::GetUnit(*me, State(player).focus);
                    if (target && (!InReach(me, target) || !WithinOwnerLeash(player, target)))
                        target = nullptr;
                    if (!target)
                        if (Unit* victim = player->GetVictim(); victim && victim->IsAlive() &&
                            player->IsValidAttackTarget(victim) && player->IsInCombatWith(victim) &&
                            InReach(me, victim) && WithinOwnerLeash(player, victim))
                            target = victim;
                    if (!target)
                        for (Unit* attacker : player->getAttackers())
                            if (attacker && attacker->IsAlive() && player->IsValidAttackTarget(attacker) &&
                                !attacker->HasBreakableByDamageCrowdControlAura() &&
                                InReach(me, attacker) && WithinOwnerLeash(player, attacker))
                            {
                                target = attacker;
                                break;
                            }
                    if (!target)
                    {
                        auto consider = [&](Unit* candidate)
                        {
                            if (!candidate || !candidate->IsAlive() || !player->IsValidAttackTarget(candidate) ||
                                candidate->HasBreakableByDamageCrowdControlAura() ||
                                !InReach(me, candidate) || !WithinOwnerLeash(player, candidate))
                                return;
                            if (!target || me->GetDistance(candidate) < me->GetDistance(target))
                                target = candidate;
                        };
                        for (auto const& [guid, reference] : player->GetCombatManager().GetPvECombatRefs())
                            if (!reference->IsSuppressedFor(player))
                                consider(reference->GetOther(player));
                        for (auto const& [guid, reference] : player->GetCombatManager().GetPvPCombatRefs())
                            if (!reference->IsSuppressedFor(player))
                                consider(reference->GetOther(player));
                    }
                    if (!target && player->HasAura(500982))
                        for (Unit* unit : Nearby(me, 20.0f))
                            if (AggressiveTarget(player, me, unit))
                            {
                                target = unit;
                                break;
                            }
                    if (target && WithinOwnerLeash(player, target))
                        AttackStart(target);
                    if (!me->GetVictim() && Follows(me->GetEntry()))
                        Regroup(player);
                }
                if (me->GetEntry() == 50078 && me->IsAlive() && !me->GetVictim() && me->getAttackers().empty() &&
                    !me->HasAuraType(SPELL_AURA_MOD_STEALTH))
                    if (Aura* stealth = me->AddAura(1784, me))
                        if (AuraEffect* slow = stealth->GetEffect(EFFECT_2))
                            slow->ChangeAmount(0);
                if (me->GetEntry() == 50132 && player->HasAura(500730) && me->IsWithinDistInMap(player, 3.0f))
                {
                    State(player).shade = false;
                    player->RemoveAurasDueToSpell(500730);
                    player->RemoveAurasDueToSpell(500729);
                    player->SetHealth(player->CountPctFromMaxHealth(40));
                    me->DespawnOrUnsummon();
                    return;
                }
                _events.ScheduleEvent(1, 1s);
            }
            if (event == 2)
            {
                if (!Pacified(player) && !me->HasUnitState(UNIT_STATE_CONTROLLED))
                {
                    if (Unit* victim = me->GetVictim(); victim && InReach(me, victim))
                        if (uint32 ability = AttackSpell(me->GetEntry()))
                            if (!me->GetCurrentSpell(CURRENT_CHANNELED_SPELL))
                                Cast(me, victim, ability);
                }
                _events.ScheduleEvent(2, 3s);
            }
            if (event == 3 && !_exploded)
            {
                _exploded = true;
                if (me->GetEntry() == 523032)
                    Cast(me, me, 707010);
                else
                    Cast(me, me, 500585);
                me->DespawnOrUnsummon(100ms);
            }
            if (event == 4 && _raises < 5)
            {
                ++_raises;
                player->CastSpell(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), 500365, true);
                if (_raises < 5)
                    _events.ScheduleEvent(4, 5s);
            }
            if (event == 6 && !Pacified(player) && !me->HasUnitState(UNIT_STATE_CONTROLLED))
                if (Unit* victim = ObjectAccessor::GetUnit(*me, _target))
                    if (me->IsWithinMeleeRange(victim))
                    {
                        int32 const strikes = victim->HealthBelowPct(35) ? 5 : Amount(805938, 0, me);
                        for (int32 hit = 0; hit < strikes; ++hit)
                            me->AttackerStateUpdate(victim, BASE_ATTACK, true);
                    }
            if (event == 7)
            {
                me->ToTempSummon()->SetTempSummonType(TEMPSUMMON_CORPSE_TIMED_DESPAWN);
                Unit::Kill(me, me);
                return;
            }
            if (event == 8)
            {
                if (!Pacified(player) && !me->HasUnitState(UNIT_STATE_CONTROLLED))
                    if (Unit* enemy = BreathTarget(player))
                    {
                        _breathTarget = enemy->GetGUID();
                        Cast(me, enemy, 45200);
                        _events.ScheduleEvent(9, Milliseconds(uint32(me->GetDistance(enemy) * 1000.0f /
                                                                     sSpellMgr->GetSpellInfo(45200)->Speed)));
                    }
                _events.ScheduleEvent(8, 2s);
            }
            if (event == 9)
                if (Unit* enemy = ObjectAccessor::GetUnit(*me, _breathTarget))
                    for (Unit* blasted : Nearby(enemy, 10.0f))
                        if (player->IsValidAttackTarget(blasted))
                            Cast(me, blasted, 807339);
            if (event == 10)
            {
                if (!Pacified(player) && !me->HasUnitState(UNIT_STATE_CONTROLLED))
                    if (Unit* victim = me->GetVictim(); victim && player->IsValidAttackTarget(victim))
                        Cast(me, victim, 704706);
                _events.ScheduleEvent(10, 1s);
            }
            if (event == 11)
            {
                if (!Pacified(player) && !me->HasUnitState(UNIT_STATE_CONTROLLED) && me->GetVictim())
                    Cast(me, me, 504022);
                _events.ScheduleEvent(11, ZombiePlaguePeriod());
            }
            if (event == 12)
            {
                if (!Pacified(player) && !me->HasUnitState(UNIT_STATE_CONTROLLED) && me->GetVictim() &&
                    !me->HasAura(801412))
                {
                    Cast(me, me, 801412);
                    _events.ScheduleEvent(12, BonestormSpinAndRest());
                }
                else
                    _events.ScheduleEvent(12, 1s);
            }
        }
        if (me->GetEntry() == 523032 && !_exploded)
            for (Unit* nearby : Nearby(me, 2.5f))
                if (player->IsValidAttackTarget(nearby))
                {
                    _events.RescheduleEvent(3, 1ms);
                    break;
                }
        if (!Pacified(player) && !Stationary(me->GetEntry()) && !Ranged(me->GetEntry()) && UpdateVictim())
            DoMeleeAttackIfReady();
    }
};

class spell_ascension_necromancer_summon : public SpellScript
{
    PrepareSpellScript(spell_ascension_necromancer_summon);
    bool _summoned = false;
    void SummonEffect(SpellEffIndex index)
    {
        bool selected = false;
        for (auto const& row : NecromancerSummons)
            selected |= row.spell == GetSpellInfo()->Id && row.effect == index;
        if (!selected)
            return;
        Player* player = Owner(GetCaster());
        if (!player)
            return;
        PreventHitDefaultEffect(index);
        if (_summoned)
            return;
        _summoned = true;
        Position position = GetExplTargetDest() ? GetExplTargetDest()->GetPosition() : player->GetPosition();
        if (GetSpellInfo()->Id == 804681)
        {
            float const heading = player->GetAbsoluteAngle(position.GetPositionX(), position.GetPositionY());
            position = player->GetNearPosition(3.0f, heading - player->GetOrientation());
        }
        Summon(player, GetSpellInfo()->Id, GetExplTargetUnit(), position);
    }
    void Register() override
    {
        OnEffectHit += SpellEffectFn(spell_ascension_necromancer_summon::SummonEffect, EFFECT_ALL, SPELL_EFFECT_ANY);
    }
};

class necromancer_minion_dismiss : public ServerScript
{
  public:
    necromancer_minion_dismiss() : ServerScript("necromancer_minion_dismiss", {SERVERHOOK_CAN_PACKET_RECEIVE}) {}
    bool CanPacketReceive(WorldSession* session, WorldPacket const& packet) override
    {
        if (packet.GetOpcode() != CMSG_CANCEL_AURA || packet.size() < sizeof(uint32) || !session)
            return true;
        Player* player = Owner(session->GetPlayer());
        uint32 creature = OccupancyCreature(packet.read<uint32>(0));
        if (!player || !creature || !player->IsInWorld())
            return true;
        auto minions = Minions(player, true);
        for (auto itr = minions.rbegin(); itr != minions.rend(); ++itr)
            if ((*itr)->GetEntry() == creature && (*itr)->IsAlive())
            {
                (*itr)->DespawnOrUnsummon();
                Sync(player);
                break;
            }
        return false;
    }
};

class spell_ascension_necromancer_warrior_strike : public SpellScript
{
    PrepareSpellScript(spell_ascension_necromancer_warrior_strike);

    bool Validate(SpellInfo const*) override
    {
        return ValidateSpellInfo({570216});
    }

    void Pierce()
    {
        Creature* warrior = GetCaster()->ToCreature();
        Unit* target = GetHitUnit();
        if (warrior && warrior->GetEntry() == 51065 && target && target->IsAlive() && GetHitDamage() > 0)
            warrior->CastSpell(target, 570216, true);
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_ascension_necromancer_warrior_strike::Pierce);
    }
};

class spell_ascension_necromancer_command_area : public SpellScript
{
    PrepareSpellScript(spell_ascension_necromancer_command_area);

    static std::optional<Targets> EnemyArea(SpellEffectInfo const& effect)
    {
        for (Targets target : {effect.TargetA.GetTarget(), effect.TargetB.GetTarget()})
            switch (target)
            {
                case TARGET_UNIT_SRC_AREA_ENEMY:
                case TARGET_UNIT_CONE_ENEMY_24:
                case TARGET_UNIT_CONE_ENEMY_54:
                case TARGET_UNIT_CONE_ENEMY_104:
                    return target;
                default:
                    break;
            }
        return std::nullopt;
    }

    static bool AvoidsArea(Creature const* creature)
    {
        if (creature->IsAvoidingAOE())
            return true;
        CreatureImmunities const* immunities =
            sSpellMgr->GetCreatureImmunities(creature->GetCreatureTemplate()->CreatureImmunitiesId);
        return immunities && immunities->ImmuneAoE;
    }

    static float Radians(float degrees)
    {
        return degrees * static_cast<float>(M_PI) / 180.0f;
    }

    float ConeAngle(Targets target)
    {
        if (SpellCone const* cone = sSpellMgr->GetSpellCone(GetSpellInfo()->Id))
            return Radians(static_cast<float>(cone->cone_degrees));
        switch (target)
        {
            case TARGET_UNIT_CONE_ENEMY_24:
                return Radians(24.0f);
            case TARGET_UNIT_CONE_ENEMY_54:
                return Radians(54.0f);
            case TARGET_UNIT_CONE_ENEMY_104:
                return Radians(104.0f);
            default:
                return Radians(60.0f);
        }
    }

    void Reach(std::list<WorldObject*>& targets, SpellEffIndex effIndex)
    {
        Unit* caster = GetCaster();
        Player* player = Owner(caster);
        if (!player || !IsMinion(player, caster))
            return;
        Creature* focus = ObjectAccessor::GetCreature(*caster, State(player).focus);
        if (!focus || !focus->IsAlive() || !AvoidsArea(focus) ||
            std::find(targets.begin(), targets.end(), focus) != targets.end())
            return;
        SpellEffectInfo const& effect = GetSpellInfo()->Effects[effIndex];
        Targets target = *EnemyArea(effect);
        float radius = effect.CalcRadius(caster) + caster->GetLeewayBonusRadius();
        if (!caster->IsWithinDistInMap(focus, radius) || !caster->IsWithinLOSInMap(focus) ||
            !caster->IsValidAttackTarget(focus, GetSpellInfo()))
            return;
        if (target != TARGET_UNIT_SRC_AREA_ENEMY && !caster->isInFront(focus, ConeAngle(target)))
            return;
        targets.push_back(focus);
    }

    void ScaleAreaSplit()
    {
        uint32 const id = GetSpellInfo()->Id;
        if (id != 505229 && id != 801411)
            return;
        size_t const count = GetSpell()->GetUniqueTargetInfo()->size();
        int32 const damage = GetHitDamage();
        if (!count || damage <= 0)
            return;
        float const targets = static_cast<float>(count);
        float factor = (id == 505229 ? 2.0f : 1.0f) * (0.5f + 0.5f / targets);
        if (count > 10)
            factor *= 10.0f / targets;
        SetHitDamage(static_cast<int32>(std::lround(static_cast<float>(damage) * factor)));
    }

    void Reach0(std::list<WorldObject*>& targets) { Reach(targets, EFFECT_0); }
    void Reach1(std::list<WorldObject*>& targets) { Reach(targets, EFFECT_1); }
    void Reach2(std::list<WorldObject*>& targets) { Reach(targets, EFFECT_2); }

    void Register() override
    {
        SpellInfo const* info = sSpellMgr->GetSpellInfo(m_scriptSpellId);
        for (uint8 index = EFFECT_0; index < MAX_SPELL_EFFECTS; ++index)
        {
            std::optional<Targets> target = EnemyArea(info->Effects[index]);
            if (!target)
                continue;
            switch (index)
            {
                case EFFECT_0:
                    OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(
                        spell_ascension_necromancer_command_area::Reach0, EFFECT_0, *target);
                    break;
                case EFFECT_1:
                    OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(
                        spell_ascension_necromancer_command_area::Reach1, EFFECT_1, *target);
                    break;
                default:
                    OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(
                        spell_ascension_necromancer_command_area::Reach2, EFFECT_2, *target);
                    break;
            }
        }
        if (m_scriptSpellId == 505229 || m_scriptSpellId == 801411)
            OnHit += SpellHitFn(spell_ascension_necromancer_command_area::ScaleAreaSplit);
    }
};

class npc_ascension_necromancer_script : public GenericCreatureScript<npc_ascension_necromancer>
{
public:
    npc_ascension_necromancer_script() : GenericCreatureScript("npc_ascension_necromancer") {}

    bool OnGossipHello(Player* player, Creature* creature) override
    {
        if (creature->GetEntry() != 50261)
            return false;
        player->PlayerTalkClass->ClearMenus();
        player->GetSession()->SendListInventory(creature->GetGUID());
        return true;
    }
};
}
void AddAscensionNecromancerSummonScripts()
{
    new npc_ascension_necromancer_script();
    RegisterSpellScript(spell_ascension_necromancer_warrior_strike);
    RegisterSpellScript(spell_ascension_necromancer_command_area);
    RegisterSpellScript(spell_ascension_necromancer_summon);
    new necromancer_minion_dismiss();
}
