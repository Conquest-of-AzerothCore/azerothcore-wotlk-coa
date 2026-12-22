/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#ifndef ASCENSION_PYROMANCER_H
#define ASCENSION_PYROMANCER_H
#include "EventMap.h"
#include "ObjectGuid.h"
#include "SpellInfo.h"
#include "TaskScheduler.h"
#include "UnitDefines.h"
#include <array>
#include <list>
#include <map>
#include <set>
#include <vector>
class Player;
class Spell;
class Unit;
class Creature;
class Aura;
namespace AscensionPyromancer
{
constexpr uint32 HeatAura = 807389;
constexpr uint32 ConjureCampfire = 570121;
constexpr uint32 ConjureCampfireDurationEntry = 5;
constexpr uint32 ConjureCampfireCooldownMs = 300000;
constexpr uint32 EmberAura = 807533;
constexpr uint32 FlamecastingAura = 804301;
constexpr uint32 BlazeRoot = 805500;
constexpr uint32 BlazeHealingReduction = 806958;
constexpr uint32 DeathFromAbove = 520402;
constexpr uint32 DeathFromAboveSoar = 520404;
constexpr uint32 DeathFromAboveGround = 520403;
constexpr float DeathFromAboveFlightYards = 35.0f;
constexpr uint32 DeathFromAboveFlightMs = 2000;
constexpr uint32 FieryPassion = 560525;
constexpr uint32 FieryPassionArea = 573277;
constexpr std::array<uint32, 5> FieryPassionRoots = {800791, 805500, 680962, 706874, 520826};
struct SpreadEffect
{
    struct Part
    {
        bool present = false;
        int32 amount = 0, periodicTimer = 0;
        float critChance = 0.0f, pctMods = 1.0f;
    };
    uint32 id = 0;
    uint8 stacks = 0;
    int32 maxDuration = 0, duration = 0;
    std::array<uint64, 4> values{};
    std::array<Part, MAX_SPELL_EFFECTS> parts{};
};
struct AspectPool
{
    uint8 remaining = 0;
    uint8 inFlight = 0;
};
struct PyromancerState
{
    EventMap timers;
    TaskScheduler scheduler;
    ObjectGuid phoenix, pyre;
    uint64 sequence = 0;
    uint64 aspectChain = 0;
    std::map<uint64, AspectPool> aspectPools;
    uint32 earth = 0, ignis = 0;
    uint32 surgeMs = 0;
    float surgeRate = 0.0f;
    UnitMoveType surgeMove = MOVE_RUN;
    bool event = false, refreshing = false, invoking = false, deathFromAboveFlight = false;
    ObjectGuid fallen;
    uint64 fallenAtMs = 0;
    std::vector<SpreadEffect> fallenEffects;
};
Player* Owner(Unit const* unit);
PyromancerState& State(Player* player);
bool Named(SpellInfo const* info, uint32 root);
bool Any(SpellInfo const* info, std::initializer_list<uint32> roots);
bool Spender(SpellInfo const* info);
bool Derived(SpellInfo const* info);
uint32 Count(Unit const* unit, uint32 id);
int32 Amount(uint32 id, uint8 slot = 0, Unit* caster = nullptr);
int32 LevelPoints(Unit const* caster, uint32 id, uint8 slot = 0);
void Cast(Unit* caster, Unit* target, uint32 id);
void Copy(Unit* caster, Unit* target, uint32 id, uint32 amount);
void Mana(Player* player, uint32 amount, uint32 spell = 807768);
bool Resource(Player* player, uint32 id, int32 delta);
void Generated(Player* player, uint32 count);
void Spent(Player* player, uint32 count);
void Flames(Player* player, uint32 count = 1);
void Refresh(Player* player);
bool Chance(Player* player, uint32 id, uint32 cooldown = 0);
std::list<Unit*> Nearby(Unit* center, float range);
std::list<Unit*> Allies(Player* player, Unit* center, float range, uint32 count);
uint32 Highest(Player* player, uint32 root);
void Reduce(Player* player, uint32 root, int32 milliseconds);
void ReducePercent(Player* player, uint32 root, uint32 percent);
void ReduceShareOfFullCooldown(Player* player, uint32 spell, uint32 percent);
void ExtendOwned(Player* player, Unit* target, uint32 root, uint32 milliseconds, uint32 cap);
void SyncBlazeHealingReduction(Player* player, Unit* target, Aura const* blaze);
uint32 Burning(Player* player, Unit* target);
void Spread(Player* player, Unit* source, std::initializer_list<uint32> roots, uint32 count, float radius = 10);
void RememberFallenEffect(Player* player, Unit* fallen, Aura const* aura);
void SpreadFieryPassion(Player* player, Unit* source);
void Accumulate(Player* player, Unit* target, uint32 id, uint32 total);
uint32 Remaining(Aura const* aura);
uint32 FullDamage(Aura const* aura);
void AspectCopy(Player* player, Unit* target, uint32 copy, uint32 damage, uint64 chainId);
void Aspect(Player* player, Unit* target, uint32 copy, uint32 damage, bool guaranteed = false);
void Summon(Player* player, uint32 entry, uint32 propertiesId, Position const& position, uint32 duration,
            uint32 spellId);
void PhoenixCommand(Player* player, Unit* target, bool dive);
bool CanPhoenixCommand(Player* player, Unit* target, bool dive);
void StartDash(Player* player);
void UpdateDash(Player* player, uint32 diff);
void StartDeathFromAbove(Player* player, SpellInfo const* info);
void ApplyContracts(SpellInfo* info);
}
#endif
