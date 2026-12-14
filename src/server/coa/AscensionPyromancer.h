/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#ifndef ASCENSION_PYROMANCER_H
#define ASCENSION_PYROMANCER_H
#include "EventMap.h"
#include "ObjectGuid.h"
#include "SpellInfo.h"
#include "TaskScheduler.h"
#include "UnitDefines.h"
#include <list>
#include <map>
#include <set>
class Player;
class Spell;
class Unit;
class Creature;
class Aura;
namespace AscensionPyromancer
{
constexpr uint32 HeatAura = 807389;
constexpr uint32 EmberAura = 807533;
constexpr uint32 FlamecastingAura = 804301;
constexpr uint32 BlazeRoot = 805500;
constexpr uint32 BlazeHealingReduction = 806958;
constexpr uint32 DeathFromAboveSoar = 520404;
constexpr uint32 DeathFromAboveGround = 520403;
struct PyromancerState
{
    EventMap timers;
    TaskScheduler scheduler;
    ObjectGuid phoenix, pyre;
    uint64 sequence = 0;
    uint32 aspectRemaining = 0, earth = 0, ignis = 0;
    uint32 surgeMs = 0;
    float surgeRate = 0.0f;
    UnitMoveType surgeMove = MOVE_RUN;
    bool event = false, refreshing = false, invoking = false;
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
void Accumulate(Player* player, Unit* target, uint32 id, uint32 total);
uint32 Remaining(Aura const* aura);
void AspectChain(Player* player, Unit* target, uint32 copy, uint32 damage, uint32 remaining);
void Aspect(Player* player, Unit* target, uint32 copy, uint32 damage, bool guaranteed = false);
void Summon(Player* player, uint32 entry, uint32 propertiesId, Position const& position, uint32 duration,
            uint32 spellId);
void PhoenixCommand(Player* player, Unit* target, bool dive);
bool CanPhoenixCommand(Player* player, Unit* target, bool dive);
void StartDash(Player* player);
void UpdateDash(Player* player, uint32 diff);
void ApplyContracts(SpellInfo* info);
}
#endif
