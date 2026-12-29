/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "AscensionBattlegroundCombat.h"
#include "AscensionSmartHeal.h"
#include "AscensionStarcaller.h"
#include "CellImpl.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellMgr.h"
#include <algorithm>
#include <array>
#include <memory>
#include <mutex>
#include <unordered_map>
namespace AscensionStarcaller
{
namespace
{
std::unordered_map<ObjectGuid, std::unique_ptr<StarcallerState>> states;
std::mutex stateMutex;
struct ClassMount
{
    uint32 SpellId;
    uint32 AuraId;
    uint32 DisplayId;
};
constexpr std::array<ClassMount, 2> ClassMounts = {{{524643, 704772, 9991}, {525075, 707752, 141231}}};
}
bool CanLearnMount(Player const* player, uint32 spellId)
{
    if (!player)
        return false;
    if (std::none_of(ClassMounts.begin(), ClassMounts.end(),
            [spellId](ClassMount const& mount) { return mount.SpellId == spellId; }))
        return true;
    auto const bounds = sSpellMgr->GetSkillLineAbilityMapBounds(spellId);
    for (auto itr = bounds.first; itr != bounds.second; ++itr)
        if (itr->second->RaceMask && !(itr->second->RaceMask & player->getRaceMask()))
            return false;
    return true;
}
uint32 MountDisplay(uint32 auraId)
{
    for (ClassMount const& mount : ClassMounts)
        if (mount.AuraId == auraId)
            return mount.DisplayId;
    return 0;
}
Player* Owner(Unit const* unit)
{
    Player* player = unit ? const_cast<Unit*>(unit)->ToPlayer() : nullptr;
    return player && player->getClass() == 26 ? player : nullptr;
}
StarcallerState& State(Player* player)
{
    std::lock_guard<std::mutex> lock(stateMutex);
    return *states.try_emplace(player->GetGUID(), std::make_unique<StarcallerState>()).first->second;
}
bool Named(SpellInfo const* info, uint32 root)
{
    return info && sSpellMgr->GetFirstSpellInChain(info->Id) == sSpellMgr->GetFirstSpellInChain(root);
}
bool Any(SpellInfo const* info, std::initializer_list<uint32> roots)
{
    for (uint32 root : roots)
        if (Named(info, root))
            return true;
    return false;
}
bool IsStarfireShot(SpellInfo const* info)
{
    return Named(info, 801978) || (info && info->Id == 802682);
}
bool Lunar(SpellInfo const* info, Player* player)
{
    return Any(info, {575030, 575039, 800370, 574328}) || (Named(info, 680220) && player->HasAura(92134)) ||
           (IsStarfireShot(info) && player->HasAura(500205));
}
bool Derived(SpellInfo const* info)
{
    return info && Any(info, {801129, 807672, 524703, 804736, 707759, 805357, 954791});
}
bool Burning(Unit const* unit)
{
    if (!unit)
        return false;
    for (auto const& pair : unit->GetAppliedAuras())
        if (SpellInfo const* info = pair.second->GetBase()->GetSpellInfo();
            !pair.second->IsPositive() && (info->GetSchoolMask() & SPELL_SCHOOL_MASK_FIRE) &&
            (info->HasAura(SPELL_AURA_PERIODIC_DAMAGE) || info->HasAura(SPELL_AURA_PERIODIC_LEECH)))
            return true;
    return false;
}
uint32 Count(Unit const* unit, uint32 id)
{
    Aura const* aura = unit ? unit->GetAura(id) : nullptr;
    return aura ? aura->GetStackAmount() : 0;
}
uint32 MaxPhase(Player* player)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(802985);
    return info ? info->CalcMaxAuraStacks(player) : 4;
}
int32 Amount(uint32 id, uint8 slot, Unit* caster)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(id);
    return info ? info->Effects[slot].CalcValue(caster) : 0;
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
    if (player && amount)
        player->EnergizeBySpell(player, spell, int32(std::min<uint32>(amount, INT32_MAX)), POWER_MANA);
}
bool DelayDamage(Player* player, uint32 amount)
{
    if (!player || !amount)
        return false;
    Aura* aura = player->GetAura(954791);
    if (!aura)
    {
        Cast(player, player, 954791);
        aura = player->GetAura(954791);
    }
    if (!aura)
        return false;
    State(player).stagger += amount;
    aura->RefreshDuration();
    return true;
}
void PayDelayedDamage(Player* player, uint32 ticks)
{
    auto& state = State(player);
    uint64 payment = (state.stagger + std::max(1u, ticks) - 1) / std::max(1u, ticks);
    state.stagger -= payment;
    SpellInfo const* info = sSpellMgr->GetSpellInfo(954791);
    while (payment && player->IsAlive())
    {
        uint32 amount = uint32(std::min<uint64>(INT32_MAX, payment));
        payment -= amount;
        uint32 dealt = Unit::DealDamage(player, player, amount, nullptr, DOT, SPELL_SCHOOL_MASK_ARCANE, info, false);
        player->SendSpellNonMeleeDamageLog(player, info, dealt, SPELL_SCHOOL_MASK_ARCANE, 0, 0, false, 0);
    }
    if (!player->IsAlive())
        state.stagger = 0;
}
void FinishCharge(Player* player)
{
    auto& state = State(player);
    state.chargeReady = player->HasAura(680215);
    state.chargeAura = 0;
}
std::list<Unit*> Nearby(Unit* center, float range)
{
    std::list<Unit*> units;
    if (!center || !center->IsInWorld())
        return units;
    Acore::AnyUnitInObjectRangeCheck check(center, range);
    Acore::UnitListSearcher<Acore::AnyUnitInObjectRangeCheck> search(center, units, check);
    Cell::VisitObjects(center, search, range);
    units.remove_if([center](Unit* unit) { return !unit->IsAlive() || !center->InSamePhase(unit); });
    units.sort([center](Unit* a, Unit* b) {
        float first = center->GetDistance(a), second = center->GetDistance(b);
        return first == second ? a->GetGUID() < b->GetGUID() : first < second;
    });
    return units;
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
void ReduceHealing(Player* player, uint32 percent)
{
    for (auto const& pair : player->GetSpellMap())
        if (player->HasSpell(pair.first))
            if (SpellInfo const* info = sSpellMgr->GetSpellInfo(pair.first);
                info && info->SpellFamilyName == 32 &&
                (info->HasEffect(SPELL_EFFECT_HEAL) || info->HasAura(SPELL_AURA_PERIODIC_HEAL)))
                player->ModifySpellCooldown(pair.first,
                                            -int32(CalculatePct(player->GetSpellCooldownDelay(pair.first), percent)));
}
uint32 Highest(Player* player, uint32 root)
{
    uint32 id = root;
    for (auto const& pair : player->GetSpellMap())
        if (player->HasSpell(pair.first) && Named(sSpellMgr->GetSpellInfo(pair.first), root) &&
            sSpellMgr->GetSpellInfo(pair.first)->SpellLevel >= sSpellMgr->GetSpellInfo(id)->SpellLevel)
            id = pair.first;
    return id;
}
void Replace(Player* player, uint32 root, uint32 replacement)
{
    for (auto const& pair : player->GetSpellMap())
        if (player->HasSpell(pair.first) && Named(sSpellMgr->GetSpellInfo(pair.first), root))
            player->SetTemporarySpellReplacement(pair.first, replacement);
}
bool Chance(Player* player, uint32 id, uint32 cooldown)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(id);
    if (!player->HasAura(id) || !info || State(player).timers.HasTimeUntilEvent(id))
        return false;
    float chance = float(info->ProcChance);
    player->ApplySpellMod(id, SPELLMOD_CHANCE_OF_SUCCESS, chance);
    if (!roll_chance_f(std::clamp(chance, 0.0f, 100.0f)))
        return false;
    if (cooldown)
        State(player).timers.ScheduleEvent(id, Milliseconds(cooldown));
    return true;
}
void GainPhase(Player* player, uint32 count)
{
    if (!player || !player->IsAlive() || !player->HasAura(524781))
        return;
    uint32 max = MaxPhase(player);
    uint32 before = Count(player, 802985);
    if (Aura* aura = player->AddAura(802985, player))
        aura->SetStackAmount(std::min(max, before + count));
    if (Count(player, 802985) >= LunarPhaseThreshold && !player->HasAura(704519))
        Cast(player, player, 704519);
}
void Stars(Player* player, Unit* target, uint32 count)
{
    if (!player || !target || !player->IsValidAttackTarget(target))
        return;
    for (uint32 i = 0; i < std::min(32u, count); ++i)
        Cast(player, target, 804378);
}
void StartConsume(Player* player, Unit* target)
{
    if (player && target && player->IsInWorld() && target->HasAura(804378, player->GetGUID()))
        player->CastSpell(target, 804716, true);
}
bool Consume(Player* player, Unit* target)
{
    if (!player || !target || !player->IsValidAttackTarget(target, sSpellMgr->GetSpellInfo(804716)))
        return false;
    Aura* stars = target->GetAura(804378, player->GetGUID());
    if (!stars || !stars->GetStackAmount())
        return false;
    stars->ModStackAmount(-1);
    Cast(player, target, 804995);
    float effectiveness = (player->HasAura(807659) ? 1.5f : 1) * (player->HasAura(805524) ? 1.5f : 1);
    if (player->HasAura(574348))
        effectiveness *= 1.0f + Amount(574348, 1, player) / 100.0f;
    float moonwell = player->HasAura(574360) ? 1.0f + Amount(574360, EFFECT_1, player) / 100.0f : 1.0f;
    Mana(player, uint32(player->GetMaxPower(POWER_MANA) * .08f * effectiveness * moonwell));
    for (uint32 helper : {804994, 504024, 706573})
        if (SpellInfo const* info = sSpellMgr->GetSpellInfo(helper))
            for (auto const& effect : info->Effects)
                if (effect.Effect == 165)
                    Reduce(player, effect.MiscValue, int32(-effect.CalcValue(player) * effectiveness));
    auto& state = State(player);
    if (player->HasAura(300252) && ++state.secondMoon == 10)
        state.secondMoon = 0, Cast(player, target, 520422);
    if (player->HasAura(704765) && ++state.cascade == 8)
        state.cascade = 0, Cast(player, player, 707425);
    if (Chance(player, 802680))
        Cast(player, player, 802681);
    if (player->HasAura(802203))
    {
        SpellInfo const* heal = sSpellMgr->AssertSpellInfo(801401);
        std::list<Unit*> allies = Nearby(target, heal->Effects[EFFECT_0].CalcRadius(player));
        allies.remove_if([player](Unit* ally)
        {
            return !player->IsValidAssistTarget(ally) || (ally != player && !player->IsInRaidWith(ally));
        });
        uint32 remaining = std::max(1u, heal->MaxAffectedTargets);
        AscensionSmartHeal::SelectUnits(allies, remaining, AscensionSmartHeal::TieBreak::Deterministic, true);
        for (Unit* ally : allies)
            Cast(player, ally, 801401);
    }
    return true;
}
void MarkedHeal(Player* player)
{
    for (Unit* ally : Nearby(player, 100))
        if (player->IsValidAssistTarget(ally) && ally->HasAura(574154, player->GetGUID()))
            Cast(player, ally, 704232);
}
void Aspect(Player* player, Unit* target, uint32 damage, bool forced)
{
    for (uint32 id : {801128, 805356, 801123, 800510, 803887, 803888})
    {
        if (!player->HasAura(id) || (!forced && !Chance(player, id)))
            continue;
        Stars(player, target);
        if (id == 801128)
        {
            uint32 manaBonus = player->HasAura(680777)
                ? AscensionBattlegroundCombat::ScaledOutput(
                    player, target, player->GetMaxPower(POWER_MANA) / 100, nullptr, false)
                : 0;
            uint32 percent = uint32(std::max(0, Amount(id, 0, player)));
            uint32 value = uint32(uint64(damage) * percent / 100) + manaBonus;
            for (uint32 i = 0; i < 3; ++i)
                Copy(player, target, 801129, value);
        }
        else if (id == 805356)
            Copy(player, target, 805357, uint32(uint64(damage) * uint32(std::max(0, Amount(id, 0, player))) / 100));
        else if (id == 801123)
        {
            if (!player->HasAura(300772))
                Cast(player, target, 801124);
        }
        else
        {
            Copy(player, target, 800507, std::max(0, Amount(id, 1, player)));
        }
        break;
    }
}
void Refresh(Player* player)
{
    auto& state = State(player);
    if (state.refreshing || !player->IsAlive())
        return;
    state.refreshing = true;
    if (player->HasSpell(800386) && !player->HasAura(524781))
        Cast(player, player, 524781);
    if (Aura* driver = player->GetAura(524781))
        if (SpellInfo const* info = sSpellMgr->GetSpellInfo(524781))
            if (AuraEffect* effect = driver->GetEffect(EFFECT_0))
            {
                int32 period = info->Effects[EFFECT_0].Amplitude;
                player->ApplySpellMod(524781, SPELLMOD_ACTIVATION_TIME, period);
                if (period != effect->GetAmplitude())
                    driver->RefreshTimers();
            }
    player->RemoveAurasDueToSpell(706301);
    auto scale = [player](uint32 id, bool active, std::initializer_list<int32> amounts) {
        if (!active)
        {
            player->RemoveAurasDueToSpell(id);
            return;
        }
        Aura* aura = player->GetAura(id);
        if (!aura)
            aura = player->AddAura(id, player);
        uint8 slot = 0;
        for (int32 amount : amounts)
        {
            if (aura && aura->GetEffect(SpellEffIndex(slot)) &&
                aura->GetEffect(SpellEffIndex(slot))->GetAmount() != amount)
                aura->GetEffect(SpellEffIndex(slot))->ChangeAmount(amount);
            ++slot;
        }
    };
    uint32 mana = player->GetPower(POWER_MANA);
    scale(100250, player->HasAura(92132), {int32(player->GetMaxPower(POWER_MANA) / 10)});
    scale(801148, player->HasAura(574349), {int32(mana / 200), int32(mana / 200), int32(mana / 50)});
    scale(680790, player->HasAura(680789) && player->GetHealthPct() < 35, {-10});
    scale(706436, player->HasAura(704787) && player->GetHealthPct() < 50, {10, 10});
    scale(561096, player->HasAura(561022) && player->HasAura(805356), {3, 3});
    for (WeaponAttackType type : {BASE_ATTACK, OFF_ATTACK, RANGED_ATTACK})
        player->UpdateDamagePhysical(type);
    if (Count(player, 802985) < LunarPhaseThreshold)
        player->RemoveAurasDueToSpell(704519);
    if (!player->HasAura(300252))
        state.secondMoon = 0;
    if (!player->HasAura(704765))
        state.cascade = 0;
    if (!player->HasAura(680742))
        state.spentPercent = 0;
    if (!player->HasAura(680215))
        state.chargeReady = false;
    state.refreshing = false;
}
}
namespace
{
class starcaller_player : public PlayerScript
{
  public:
    starcaller_player()
        : PlayerScript("starcaller_player", {PLAYERHOOK_ON_LOGIN, PLAYERHOOK_ON_UPDATE,
                                              PLAYERHOOK_ON_BEFORE_LOGOUT, PLAYERHOOK_ON_LOGOUT})
    {
    }
    void OnPlayerLogin(Player* player) override
    {
        using namespace AscensionStarcaller;
        if (!Owner(player))
            return;
        for (uint32 spellId : {573711u, 805527u})
            if (!player->HasSpell(spellId) && sSpellMgr->GetSpellInfo(spellId))
                player->learnSpell(spellId, false);
    }
    void OnPlayerBeforeLogout(Player* player) override
    {
        using namespace AscensionStarcaller;
        if (Owner(player))
        {
            PayDelayedDamage(player);
            player->RemoveAurasDueToSpell(954791);
            player->RemoveAurasDueToSpell(572319);
            player->RemoveAurasDueToSpell(572318);
        }
    }
    void OnPlayerUpdate(Player* player, uint32 diff) override
    {
        using namespace AscensionStarcaller;
        if (!Owner(player))
            return;
        auto& state = State(player);
        state.clock += diff;
        state.timers.Update(diff);
        state.scheduler.Update(diff);
        while (state.timers.ExecuteEvent())
        {
        }
        if (!state.timers.HasTimeUntilEvent(1))
        {
            Refresh(player);
            state.timers.ScheduleEvent(1, 250ms);
            for (auto it = state.counters.begin(); it != state.counters.end();)
                if (it->second <= state.clock)
                    it = state.counters.erase(it);
                else
                    ++it;
        }
    }
    void OnPlayerLogout(Player* player) override
    {
        using namespace AscensionStarcaller;
        if (Owner(player))
        {
            std::lock_guard<std::mutex> lock(stateMutex);
            states.erase(player->GetGUID());
        }
    }
};
}
void AddSC_AscensionStarcaller()
{
    new starcaller_player();
}
