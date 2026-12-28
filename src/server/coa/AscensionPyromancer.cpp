/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "AscensionPyromancer.h"
#include "AscensionPyromancerData.h"
#include "AscensionSmartHeal.h"
#include "CellImpl.h"
#include "GameTime.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "MotionMaster.h"
#include "MoveSpline.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellMgr.h"
#include <algorithm>
#include <memory>
#include <mutex>
#include <unordered_map>
namespace AscensionPyromancer
{
namespace
{
std::unordered_map<ObjectGuid, std::unique_ptr<PyromancerState>> states;
std::mutex stateMutex;
}
Player* Owner(Unit const* unit)
{
    if (!unit)
        return nullptr;
    Player* player = const_cast<Unit*>(unit)->ToPlayer();
    if (!player && unit->GetOwner())
        player = unit->GetOwner()->ToPlayer();
    return player && player->getClass() == CLASS_PYROMANCER ? player : nullptr;
}
PyromancerState& State(Player* player)
{
    std::lock_guard<std::mutex> lock(stateMutex);
    return *states.try_emplace(player->GetGUID(), std::make_unique<PyromancerState>()).first->second;
}
bool Named(SpellInfo const* info, uint32 root)
{
    if (info && root == 802174 &&
        std::find(std::begin(PyromancerEchoRanks), std::end(PyromancerEchoRanks), info->Id) !=
            std::end(PyromancerEchoRanks))
        return true;
    return info && sSpellMgr->GetFirstSpellInChain(info->Id) == sSpellMgr->GetFirstSpellInChain(root);
}
bool Any(SpellInfo const* info, std::initializer_list<uint32> roots)
{
    for (uint32 root : roots)
        if (Named(info, root))
            return true;
    return false;
}
bool Spender(SpellInfo const* info)
{
    return Any(info, {800792, 802174, 801915, 805500, 800818, 520019, 680369, 704278, 706854, 802791});
}
bool Derived(SpellInfo const* info)
{
    return info && Any(info, {503864, 504751, 704817, 804103, 680962, 704274, 707892, 707595, 807403});
}
uint32 Count(Unit const* unit, uint32 id)
{
    Aura const* aura = unit ? unit->GetAura(id) : nullptr;
    return aura ? aura->GetStackAmount() : 0;
}
int32 Amount(uint32 id, uint8 slot, Unit* caster)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(id);
    return info ? info->Effects[slot].CalcValue(caster) : 0;
}
int32 LevelPoints(Unit const* caster, uint32 id, uint8 slot)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(id);
    if (!caster || !info || info->Effects[slot].RealPointsPerLevel == 0.0f)
        return 0;
    int32 level = int32(caster->GetLevel());
    if (info->MaxLevel > 0 && level > int32(info->MaxLevel))
        level = int32(info->MaxLevel);
    else if (level < int32(info->BaseLevel))
        level = int32(info->BaseLevel);
    level -= int32(std::max(info->BaseLevel, info->SpellLevel));
    return int32(level * info->Effects[slot].RealPointsPerLevel);
}
void Cast(Unit* caster, Unit* target, uint32 id)
{
    if (caster && target && target->IsAlive() && caster->IsInWorld())
        caster->CastSpell(target, id, true);
}
void Copy(Unit* caster, Unit* target, uint32 id, uint32 amount)
{
    if (caster && target && target->IsAlive() && amount)
        caster->CastCustomSpell(id, SPELLVALUE_BASE_POINT0, int32(std::min<uint32>(amount, INT32_MAX)), target, true);
}
void Mana(Player* player, uint32 amount, uint32 spell)
{
    if (amount)
        player->EnergizeBySpell(player, spell, int32(std::min<uint32>(amount, INT32_MAX)), POWER_MANA);
}
bool Chance(Player* player, uint32 id, uint32 cooldown)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(id);
    if (!info || !player->HasAura(id) || State(player).timers.HasTimeUntilEvent(id))
        return false;
    float chance = float(info->ProcChance);
    player->ApplySpellMod(id, SPELLMOD_CHANCE_OF_SUCCESS, chance);
    if (!roll_chance_f(std::clamp(chance, 0.0f, 100.0f)))
        return false;
    if (cooldown)
        State(player).timers.ScheduleEvent(id, Milliseconds(cooldown));
    return true;
}
void Reduce(Player* player, uint32 root, int32 milliseconds)
{
    for (auto const& pair : player->GetSpellMap())
        if (player->HasSpell(pair.first) && Named(sSpellMgr->GetSpellInfo(pair.first), root))
        {
            if (milliseconds == INT32_MAX)
                player->RemoveSpellCooldown(pair.first, true);
            else
                player->ModifySpellCooldown(pair.first, -milliseconds);
        }
}
void ReduceShareOfFullCooldown(Player* player, uint32 spell, uint32 percent)
{
    SpellCooldowns const& cooldowns = player->GetSpellCooldownMap();
    auto const cooldown = cooldowns.find(spell);
    if (cooldown == cooldowns.end())
        return;
    uint32 const share = CalculatePct(cooldown->second.maxduration, percent);
    if (share)
        player->ModifySpellCooldown(spell, -int32(std::min<uint32>(share, INT32_MAX)));
}
void ReducePercent(Player* player, uint32 root, uint32 percent)
{
    for (auto const& pair : player->GetSpellMap())
        if (player->HasSpell(pair.first) && Named(sSpellMgr->GetSpellInfo(pair.first), root))
            ReduceShareOfFullCooldown(player, pair.first, percent);
}
uint32 Highest(Player* player, uint32 root)
{
    uint32 result = root;
    for (auto const& pair : player->GetSpellMap())
        if (player->HasSpell(pair.first) && Named(sSpellMgr->GetSpellInfo(pair.first), root) &&
            sSpellMgr->GetSpellInfo(pair.first)->SpellLevel >= sSpellMgr->GetSpellInfo(result)->SpellLevel)
            result = pair.first;
    return result;
}
void SyncActionBars(Player* player)
{
    bool changed = false;
    bool const converted = player->HasAura(520937);
    uint32 const echo = converted ? Highest(player, 802174) : 0;
    uint32 fallback = 0;
    if (!converted)
        for (auto const& pair : player->GetSpellMap())
            if (player->HasSpell(pair.first) && Named(sSpellMgr->GetSpellInfo(pair.first), 800792) &&
                (!fallback ||
                    sSpellMgr->GetSpellInfo(pair.first)->SpellLevel < sSpellMgr->GetSpellInfo(fallback)->SpellLevel))
                fallback = pair.first;
    for (uint8 button = 0; button < MAX_ACTION_BUTTONS; ++button)
    {
        ActionButton const* action = player->GetActionButton(button);
        if (!action || action->GetType() != ACTION_BUTTON_SPELL)
            continue;
        uint32 const current = action->GetAction();
        uint32 desired = current;
        if (converted && player->HasSpell(current) && Named(sSpellMgr->GetSpellInfo(current), 800792))
            desired = echo;
        else if (!converted && fallback &&
            std::find(std::begin(PyromancerEchoRanks), std::end(PyromancerEchoRanks), current) !=
                std::end(PyromancerEchoRanks))
            desired = fallback;
        if (desired != current && desired && player->HasSpell(desired) &&
            player->addActionButton(button, desired, ACTION_BUTTON_SPELL))
            changed = true;
    }
    if (changed)
        player->SendActionButtons(1);
}
void Flames(Player* player, uint32 count)
{
    Aura* old = player->GetAura(FlamecastingAura);
    int32 remaining = old ? old->GetDuration() : -1;
    uint32 stacks = old ? old->GetStackAmount() : 0;
    if (Aura* aura = player->AddAura(FlamecastingAura, player))
    {
        aura->SetStackAmount(std::min<uint32>(aura->GetSpellInfo()->CalcMaxAuraStacks(player), stacks + count));
        if (remaining >= 0)
            aura->SetDuration(remaining);
    }
}
void Generated(Player* player, uint32 count)
{
    for (uint32 i = 0; i < std::min(5u, count); ++i)
    {
        if (Chance(player, 681196))
            Cast(player, player, 681366);
        if (player->HasAura(704849))
            Cast(player, player, 707480);
        if (player->HasAura(704862))
            Cast(player, player, 680367);
    }
}
void Spent(Player* player, uint32 count)
{
    for (uint32 i = 0; i < std::min(5u, count); ++i)
    {
        if (Chance(player, 681196))
            Cast(player, player, 681366);
        if (player->HasAura(503915))
            Cast(player, player, 806783);
        if (player->HasAura(504394))
            for (uint32 root : {803950, 805496})
                ReducePercent(player, root, std::max(0, Amount(572807)));
        if (player->HasAura(681334))
            Cast(player, player, 681517);
        if (player->HasAura(807126))
            Mana(player, CalculatePct(player->GetMaxPower(POWER_MANA), Amount(807220)), 807220);
        if (Chance(player, 802164))
            for (Unit* target : Nearby(player, 60))
                if (target->GetAuraOfRankedSpell(805500, player->GetGUID()) && player->IsValidAttackTarget(target))
                    Cast(player, target, 802173);
        if (Chance(player, 704823))
            Resource(player, EmberAura, 1);
        if (Chance(player, 707217))
        {
            Reduce(player, 802107, INT32_MAX);
            Reduce(player, 801905, INT32_MAX);
            Cast(player, player, 520823);
        }
    }
}
bool Resource(Player* player, uint32 id, int32 delta)
{
    if (!player || player->getClass() != CLASS_PYROMANCER || (id != HeatAura && id != EmberAura))
        return false;
    int32 before = Count(player, id);
    int64 total = std::max<int64>(0, int64(before) + delta);
    int32 after = int32(id == HeatAura ? total % 100 : std::min<int64>(5, total));
    if (!after)
        player->RemoveAurasDueToSpell(id);
    else if (Aura* aura = player->GetAura(id))
        aura->SetStackAmount(after);
    else if (Aura* created = player->AddAura(id, player))
        created->SetStackAmount(after);
    after = Count(player, id);
    if (id == EmberAura)
    {
        if (delta > 0 && !State(player).invoking)
            Generated(player, uint32(delta));
        if (after < before)
            Spent(player, before - after);
        Refresh(player);
    }
    else if (delta > 0)
    {
        if (Chance(player, 804300))
            Flames(player);
        if (Chance(player, 520381, 1000))
            for (uint32 root : {802119, 802120})
                ReducePercent(player, root, std::max(0, Amount(520824)));
        if (total >= 100)
            Resource(player, EmberAura, int32(std::min<int64>(5, total / 100)));
    }
    return true;
}
std::list<Unit*> Nearby(Unit* center, float range)
{
    std::list<Unit*> result;
    if (!center || !center->IsInWorld())
        return result;
    Acore::AnyUnitInObjectRangeCheck check(center, range);
    Acore::UnitListSearcher<Acore::AnyUnitInObjectRangeCheck> search(center, result, check);
    Cell::VisitObjects(center, search, range);
    result.remove_if([center](Unit* unit) { return !unit->IsAlive() || !center->InSamePhase(unit); });
    result.sort([](Unit* a, Unit* b) { return a->GetGUID() < b->GetGUID(); });
    return result;
}
std::list<Unit*> Allies(Player* player, Unit* center, float range, uint32 count)
{
    return AscensionSmartHeal::CollectRaidAllies(player, center, range, count, false);
}
uint32 Burning(Player* player, Unit* target)
{
    uint32 result = 0;
    if (target)
        for (auto const& pair : target->GetAppliedAuras())
        {
            Aura* aura = pair.second->GetBase();
            if (aura->GetCasterGUID() == player->GetGUID() && aura->GetSpellInfo()->SpellFamilyName == 30 &&
                aura->GetSpellInfo()->HasAura(SPELL_AURA_PERIODIC_DAMAGE))
                ++result;
        }
    return result;
}
void ExtendOwned(Player* player, Unit* target, uint32 root, uint32 milliseconds, uint32 cap)
{
    if (Aura* aura = target->GetAuraOfRankedSpell(root, player->GetGUID()))
    {
        uint32 used = uint32(std::min<uint64>(UINT32_MAX, aura->GetScriptValue(704856)));
        bool stoke = Any(aura->GetSpellInfo(), {800791, 706874}) && cap == 12000;
        if (stoke && aura->GetEffect(EFFECT_1))
            used = std::max(0, aura->GetEffect(EFFECT_1)->GetAmount());
        uint32 extra = std::min(milliseconds, cap > used ? cap - used : 0);
        aura->SetScriptValue(704856, used + extra);
        if (stoke && aura->GetEffect(EFFECT_1))
            aura->GetEffect(EFFECT_1)->SetAmount(used + extra);
        aura->SetMaxDuration(int32(std::min<int64>(INT32_MAX, int64(aura->GetMaxDuration()) + extra)));
        aura->SetDuration(int32(std::min<int64>(INT32_MAX, int64(aura->GetDuration()) + extra)));
        if (Named(aura->GetSpellInfo(), BlazeRoot))
            SyncBlazeHealingReduction(player, target, aura);
    }
}
void SyncBlazeHealingReduction(Player* player, Unit* target, Aura const* blaze)
{
    if (!player || !target || !blaze || target == player)
        return;
    Aura* reduction = target->GetAura(BlazeHealingReduction, player->GetGUID());
    if (!reduction)
    {
        Cast(player, target, BlazeHealingReduction);
        reduction = target->GetAura(BlazeHealingReduction, player->GetGUID());
    }
    if (!reduction)
        return;
    reduction->SetMaxDuration(blaze->GetMaxDuration());
    reduction->SetDuration(blaze->GetDuration());
}
namespace
{
uint32 PoolTotalKey(uint32 id)
{
    return id + 2;
}
std::array<uint32, 4> SpreadValueKeys(uint32 id)
{
    return {704856u, id, id + 1, PoolTotalKey(id)};
}
SpreadEffect Snapshot(Aura const* aura)
{
    SpreadEffect result;
    result.id = aura->GetId();
    result.stacks = aura->GetStackAmount();
    result.maxDuration = aura->GetMaxDuration();
    result.duration = aura->GetDuration();
    auto const keys = SpreadValueKeys(result.id);
    for (size_t i = 0; i < keys.size(); ++i)
        result.values[i] = aura->GetScriptValue(keys[i]);
    for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
        if (AuraEffect const* effect = aura->GetEffect(i))
            result.parts[i] = {true, effect->GetAmount(), effect->GetPeriodicTimer(), effect->GetCritChance(),
                               effect->GetPctMods()};
    return result;
}
bool CopyEffect(Player* player, Unit* target, SpreadEffect const& effect)
{
    if (Aura* old = target->GetAura(effect.id, player->GetGUID()); old && old->GetDuration() >= effect.duration)
        return false;
    Aura* copy = player->AddAura(effect.id, target);
    if (!copy)
        return false;
    copy->SetStackAmount(effect.stacks);
    copy->SetMaxDuration(effect.maxDuration);
    copy->SetDuration(effect.duration);
    if (Named(copy->GetSpellInfo(), BlazeRoot))
        SyncBlazeHealingReduction(player, target, copy);
    auto const keys = SpreadValueKeys(effect.id);
    for (size_t i = 0; i < keys.size(); ++i)
        copy->SetScriptValue(keys[i], effect.values[i]);
    for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
        if (effect.parts[i].present)
            if (AuraEffect* next = copy->GetEffect(i))
            {
                next->ChangeAmount(effect.parts[i].amount);
                next->SetCritChance(effect.parts[i].critChance);
                next->SetPctMods(effect.parts[i].pctMods);
                next->SetPeriodicTimer(effect.parts[i].periodicTimer);
            }
    return true;
}
bool SpreadTarget(Player* player, Unit* source, Unit* target)
{
    return target != source && player->IsValidAttackTarget(target) && player->IsWithinLOSInMap(target);
}
using SpreadNeed = std::pair<bool, int32>;
SpreadNeed Need(Player* player, Unit* target, std::vector<SpreadEffect> const& effects)
{
    bool carries = false;
    int32 least = INT32_MAX;
    for (SpreadEffect const& effect : effects)
    {
        Aura const* aura = target->GetAura(effect.id, player->GetGUID());
        carries |= aura != nullptr;
        least = std::min(least, !aura ? 0 : aura->GetDuration() < 0 ? INT32_MAX : aura->GetDuration());
    }
    return {carries, least};
}
std::vector<SpreadEffect> FieryPassionEffects(Player* player, Unit* source)
{
    std::vector<SpreadEffect> result;
    PyromancerState& state = State(player);
    bool const fallen = !source->IsAlive() && state.fallen == source->GetGUID() &&
                        state.fallenAtMs == uint64(GameTime::GetGameTimeMS().count());
    for (uint32 root : FieryPassionRoots)
        if (fallen)
        {
            auto const found = std::find_if(state.fallenEffects.begin(), state.fallenEffects.end(),
                                            [root](SpreadEffect const& effect)
                                            { return Named(sSpellMgr->GetSpellInfo(effect.id), root); });
            if (found != state.fallenEffects.end())
                result.push_back(*found);
        }
        else if (Aura const* aura = source->GetAuraOfRankedSpell(root, player->GetGUID()))
            result.push_back(Snapshot(aura));
    if (fallen)
    {
        state.fallen.Clear();
        state.fallenEffects.clear();
    }
    return result;
}
}
void Spread(Player* player, Unit* source, std::initializer_list<uint32> roots, uint32 count, float radius)
{
    if (!source || !count)
        return;
    for (Unit* target : Nearby(source, radius))
    {
        if (!SpreadTarget(player, source, target))
            continue;
        bool copied = false;
        for (uint32 root : roots)
            if (Aura* aura = source->GetAuraOfRankedSpell(root, player->GetGUID()))
                copied |= CopyEffect(player, target, Snapshot(aura));
        if (copied && !--count)
            break;
    }
}
void RememberFallenEffect(Player* player, Unit* fallen, Aura const* aura)
{
    if (!player || !fallen || !aura || aura->GetCasterGUID() != player->GetGUID() || !player->HasAura(FieryPassion) ||
        std::none_of(FieryPassionRoots.begin(), FieryPassionRoots.end(),
                     [aura](uint32 root) { return Named(aura->GetSpellInfo(), root); }))
        return;
    PyromancerState& state = State(player);
    uint64 const now = uint64(GameTime::GetGameTimeMS().count());
    if (state.fallen != fallen->GetGUID() || state.fallenAtMs != now)
    {
        state.fallen = fallen->GetGUID();
        state.fallenAtMs = now;
        state.fallenEffects.clear();
    }
    state.fallenEffects.push_back(Snapshot(aura));
}
void SpreadFieryPassion(Player* player, Unit* source)
{
    if (!player || !source)
        return;
    std::vector<SpreadEffect> const effects = FieryPassionEffects(player, source);
    if (effects.empty())
        return;
    float const radius = sSpellMgr->GetSpellInfo(FieryPassionArea)->Effects[0].CalcRadius(player);
    std::vector<std::pair<SpreadNeed, Unit*>> candidates;
    for (Unit* target : Nearby(source, radius))
        if (SpreadTarget(player, source, target))
            candidates.emplace_back(Need(player, target, effects), target);
    std::stable_sort(candidates.begin(), candidates.end(),
                     [](auto const& a, auto const& b) { return a.first < b.first; });
    for (auto const& candidate : candidates)
    {
        bool copied = false;
        for (SpreadEffect const& effect : effects)
            copied |= CopyEffect(player, candidate.second, effect);
        if (copied)
            break;
    }
}
uint32 Remaining(Aura const* aura)
{
    AuraEffect const* effect = aura ? aura->GetEffect(0) : nullptr;
    if (!effect || !effect->GetAmplitude() || aura->GetDuration() < effect->GetPeriodicTimer())
        return 0;
    if (Any(aura->GetSpellInfo(), {680962, 807403, 520826}) && aura->GetEffect(EFFECT_2) &&
        aura->GetEffect(EFFECT_2)->GetAmount() > 0)
        return std::max(0, aura->GetEffect(EFFECT_1)->GetAmount());
    uint32 ticks = 1 + (aura->GetDuration() - effect->GetPeriodicTimer()) / effect->GetAmplitude();
    return uint32(std::min<uint64>(INT32_MAX, uint64(std::max(0, effect->GetAmount())) * ticks));
}
uint32 FullDamage(Aura const* aura)
{
    AuraEffect const* effect = aura ? aura->GetEffect(0) : nullptr;
    if (!effect || !effect->GetAmplitude())
        return 0;
    if (Any(aura->GetSpellInfo(), {680962, 807403, 520826}) && aura->GetEffect(EFFECT_2))
        return uint32(std::min<uint64>(INT32_MAX,
            std::max<uint64>(aura->GetScriptValue(PoolTotalKey(aura->GetId())), Remaining(aura))));
    return uint32(std::min<uint64>(INT32_MAX,
        uint64(std::max(0, effect->GetAmount())) * uint64(std::max(0, effect->GetTotalTicks()))));
}
void Accumulate(Player* player, Unit* target, uint32 id, uint32 total)
{
    if (!total || !target)
        return;
    if (Aura* old = target->GetAura(id, player->GetGUID()))
        total = uint32(std::min<uint64>(INT32_MAX, uint64(total) + Remaining(old)));
    SpellInfo const* info = sSpellMgr->GetSpellInfo(id);
    uint32 ticks = info ? std::max(1, info->GetDuration() / int32(std::max(1u, info->Effects[0].Amplitude))) : 1;
    Copy(player, target, id, std::max(1u, total / ticks));
    if (Aura* aura = target->GetAura(id, player->GetGUID()))
    {
        if (aura->GetEffect(EFFECT_1) && aura->GetEffect(EFFECT_2))
        {
            aura->GetEffect(EFFECT_1)->SetAmount(total);
            aura->GetEffect(EFFECT_2)->SetAmount(ticks);
        }
        aura->SetScriptValue(id, total);
        aura->SetScriptValue(id + 1, ticks);
        aura->SetScriptValue(PoolTotalKey(id), total);
    }
}
void AspectCopy(Player* player, Unit* target, uint32 copy, uint32 damage, uint64 chainId)
{
    uint32 const next = CalculatePct(damage, Amount(504750));
    if (!next || !target || !target->IsAlive())
        return;
    auto& state = State(player);
    bool const previousEvent = state.event;
    uint64 const previousChain = state.aspectChain;
    state.event = true;
    state.aspectChain = chainId;
    Copy(player, target, copy, next);
    state.aspectChain = previousChain;
    state.event = previousEvent;
}
void Aspect(Player* player, Unit* target, uint32 copy, uint32 damage, bool guaranteed)
{
    if (!damage || !target || !target->IsAlive() || (!guaranteed && !Chance(player, 504750)))
        return;
    if (!CalculatePct(damage, Amount(504750)))
        return;
    auto& state = State(player);
    while (state.aspectPools.size() >= 64)
        state.aspectPools.erase(state.aspectPools.begin());
    uint64 const chainId = ++state.sequence;
    state.aspectPools[chainId] = AspectPool{3, 1};
    AspectCopy(player, target, copy, damage, chainId);
}
void Refresh(Player* player)
{
    auto& state = State(player);
    if (state.refreshing)
        return;
    state.refreshing = true;
    if (player->HasAura(92128) && !player->HasSpell(802117))
        player->learnSpell(802117, true);
    if (!player->HasAura(92128))
        player->removeSpell(802117, SPEC_MASK_ALL, true);
    if (player->HasAura(802117) && player->GetDisplayId() == player->GetNativeDisplayId())
        player->SetDisplayId(PyromancerDraconicDisplay);
    if (player->HasAura(520937))
        for (uint32 id : PyromancerEchoRanks)
            if ((id == 802174 || sSpellMgr->GetSpellInfo(id)->SpellLevel <= player->GetLevel()) &&
                !player->HasSpell(id))
                player->learnSpell(id);
    for (auto const& pair : player->GetSpellMap())
        if (player->HasSpell(pair.first) && Named(sSpellMgr->GetSpellInfo(pair.first), 800792))
            player->SetTemporarySpellReplacement(pair.first, player->HasAura(520937) ? Highest(player, 802174) : 0);
    SyncActionBars(player);
    if (!player->HasAura(520937))
        for (uint32 id : PyromancerEchoRanks)
            player->removeSpell(id, SPEC_MASK_ALL, false);
    if (player->HasAura(300751) && Count(player, EmberAura))
    {
        if (!player->HasAura(807542))
            Cast(player, player, 807542);
        if (Aura* aura = player->GetAura(807542))
            if (AuraEffect* effect = aura->GetEffect(0))
                effect->ChangeAmount(-int32(Count(player, EmberAura)) * std::abs(Amount(300751)));
    }
    else
        player->RemoveAurasDueToSpell(807542);
    if (player->HasAura(300755))
    {
        if (!player->HasAura(900755))
            Cast(player, player, 900755);
        if (Aura* aura = player->GetAura(900755))
            if (AuraEffect* effect = aura->GetEffect(0))
            {
                int32 const desired = int32(std::min<uint32>(
                    player->GetUInt32Value(PLAYER_FIELD_COMBAT_RATING_1 + CR_CRIT_SPELL),
                    uint32(INT32_MAX)));
                if (effect->GetAmount() != desired)
                {
                    uint32 const manaBefore = player->GetPower(POWER_MANA);
                    effect->ChangeAmount(desired);
                    uint32 const restored = std::min(manaBefore, player->GetMaxPower(POWER_MANA));
                    if (player->GetPower(POWER_MANA) < restored)
                        player->SetPower(POWER_MANA, restored);
                }
            }
    }
    else
        player->RemoveAurasDueToSpell(900755);
    state.refreshing = false;
}
void StartDash(Player* player)
{
    auto& state = State(player);
    player->RemoveMovementImpairingAuras(true);
    player->RemoveAurasByType(SPELL_AURA_MOD_STUN);
    Cast(player, player, 803459);
    float forward = player->HasUnitMovementFlag(MOVEMENTFLAG_BACKWARD)  ? -1
                    : player->HasUnitMovementFlag(MOVEMENTFLAG_FORWARD) ? 1
                                                                        : 0;
    float strafe = player->HasUnitMovementFlag(MOVEMENTFLAG_STRAFE_LEFT)    ? 1
                   : player->HasUnitMovementFlag(MOVEMENTFLAG_STRAFE_RIGHT) ? -1
                                                                            : 0;
    float angle = forward || strafe ? std::atan2(strafe, forward) : 0;
    float distance = sSpellMgr->GetSpellInfo(801929)->Effects[0].CalcRadius(player);
    if (distance <= 0)
        distance = 15;
    if (forward || strafe)
    {
        UnitMoveType const move = player->HasUnitMovementFlag(MOVEMENTFLAG_SWIMMING) ? MOVE_SWIM : MOVE_RUN;
        float rate = player->GetSpeedRate(move);
        float speed = player->GetSpeed(move);
        if (speed > 0 && speed < 35.0f)
        {
            float surge = rate * 35.0f / speed;
            state.surgeMs = uint32(1000.0f * distance / 35.0f);
            state.surgeRate = surge;
            state.surgeMove = move;
            player->SetSpeed(move, surge, true);
        }
        return;
    }
    Position end = player->GetPosition();
    player->MovePositionToFirstCollision(end, distance, angle);
    player->GetMotionMaster()->MoveCharge(end.GetPositionX(), end.GetPositionY(), end.GetPositionZ(), 35);
}
void UpdateDash(Player* player, uint32 diff)
{
    auto& state = State(player);
    if (state.surgeMs)
    {
        if (player->IsAlive() && player->GetSpeedRate(state.surgeMove) != state.surgeRate)
            player->SetSpeed(state.surgeMove, state.surgeRate, true);
        state.surgeMs = state.surgeMs > diff ? state.surgeMs - diff : 0;
        if (!state.surgeMs)
            player->UpdateSpeed(state.surgeMove, true);
    }
}
void StartDeathFromAbove(Player* player, SpellInfo const* info)
{
    float const speedXY = DeathFromAboveFlightYards * 1000.0f / DeathFromAboveFlightMs;
    float const speedZ = info->Effects[EFFECT_0].CalcValue(player) / 10.0f;
    Position end = player->GetPosition();
    player->MovePositionToFirstCollision(end, DeathFromAboveFlightYards, 0.0f);
    State(player).deathFromAboveFlight = true;
    player->SetCanTeleport(true);
    player->GetMotionMaster()->MoveJump(end.GetPositionX(), end.GetPositionY(), end.GetPositionZ(), speedXY, speedZ);
    sScriptMgr->AnticheatSetUnderACKmount(player);
    State(player).scheduler.Schedule(50ms,
                                     [guid = player->GetGUID()](TaskContext context)
                                     {
                                         Player* player = ObjectAccessor::FindConnectedPlayer(guid);
                                         if (!player)
                                             return;
                                         if (player->IsAlive() && player->IsInWorld() &&
                                             !player->movespline->Finalized())
                                         {
                                             context.Repeat(50ms);
                                             return;
                                         }
                                         State(player).deathFromAboveFlight = false;
                                         player->RemoveAurasDueToSpell(DeathFromAboveSoar, player->GetGUID());
                                     });
}
}
namespace
{
class pyromancer_player : public PlayerScript
{
  public:
    pyromancer_player() : PlayerScript("pyromancer_player", {PLAYERHOOK_ON_UPDATE, PLAYERHOOK_ON_LOGOUT}) {}
    void OnPlayerUpdate(Player* player, uint32 diff) override
    {
        if (AscensionPyromancer::Owner(player) != player)
            return;
        auto& state = AscensionPyromancer::State(player);
        state.timers.Update(diff);
        while (state.timers.ExecuteEvent())
        {
        }
        state.scheduler.Update(diff);
        AscensionPyromancer::UpdateDash(player, diff);
        if (!state.timers.HasTimeUntilEvent(AscensionPyromancer::EmberAura))
        {
            state.timers.ScheduleEvent(AscensionPyromancer::EmberAura, 500ms);
            AscensionPyromancer::Refresh(player);
        }
    }
    void OnPlayerLogout(Player* player) override
    {
        std::lock_guard<std::mutex> lock(AscensionPyromancer::stateMutex);
        AscensionPyromancer::states.erase(player->GetGUID());
    }
};
}
void AddSC_AscensionPyromancer()
{
    new pyromancer_player();
}
