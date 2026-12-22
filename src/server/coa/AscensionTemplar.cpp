/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "AscensionTemplar.h"
#include "AscensionTemplarData.h"
#include "CellImpl.h"
#include "Creature.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellMgr.h"
#include "WorldSession.h"
#include <algorithm>
#include <memory>
#include <mutex>
#include <set>
#include <unordered_map>

namespace AscensionTemplar
{
namespace
{
std::unordered_map<ObjectGuid, std::unique_ptr<TemplarState>> states;
std::mutex stateMutex;
constexpr uint32 oaths[] = {804903, 804904, 804922, 804924, 805332};
TemplarState* FindState(Player* player)
{
    if (!player)
        return nullptr;
    std::lock_guard<std::mutex> lock(stateMutex);
    auto itr = states.find(player->GetGUID());
    return itr != states.end() ? itr->second.get() : nullptr;
}
}
Player* Owner(Unit const* unit)
{
    Player* player = unit ? const_cast<Unit*>(unit)->ToPlayer() : nullptr;
    return player && player->getClass() == CLASS_MONK ? player : nullptr;
}
TemplarState& State(Player* player)
{
    std::lock_guard<std::mutex> lock(stateMutex);
    return *states.try_emplace(player->GetGUID(), std::make_unique<TemplarState>()).first->second;
}
bool Named(SpellInfo const* info, uint32 root)
{
    return info && sSpellMgr->GetFirstSpellInChain(info->Id) == sSpellMgr->GetFirstSpellInChain(root);
}
bool Libram(SpellInfo const* info)
{
    return Named(info, 801441) ||
           (info && (info->Id == 801461 || info->Id == 801463 || info->Id == 801466 || info->Id == 805423));
}
bool HasLibram(Player* player)
{
    for (uint32 sid : {801441, 803890, 803891, 803892, 803893, 801461, 801463, 801466, 805423})
        if (player->HasAura(sid))
            return true;
    return false;
}
bool Derived(SpellInfo const* info)
{
    if (!info)
        return false;
    for (uint32 sid : TemplarCopies)
        if (info->Id == sid)
            return true;
    for (uint32 sid : {801450, 801832, 680398, 524619, 804148, 804150, 504809, 803160, 527269, 520544, 706466, 707111,
                       806352, 803237, 807763})
        if (info->Id == sid)
            return true;
    return false;
}
bool Ability(SpellInfo const* info)
{
    return info && info->SpellFamilyName == 25 && !Derived(info) &&
           (info->HasEffect(SPELL_EFFECT_SCHOOL_DAMAGE) || info->HasEffect(SPELL_EFFECT_WEAPON_PERCENT_DAMAGE) ||
            info->HasEffect(SPELL_EFFECT_HEALTH_LEECH) || Named(info, 804906) || Named(info, 803872));
}
int32 Amount(uint32 spell, uint8 effect, Unit* caster)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(spell);
    return info ? info->Effects[effect].CalcValue(caster) : 0;
}
float Radius(uint32 spell, uint8 effect, Unit* caster)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(spell);
    return info ? info->Effects[effect].CalcRadius(caster) : 0.0f;
}
void Cast(Unit* caster, Unit* target, uint32 spell)
{
    if (caster && target && target->IsAlive() && caster->IsInWorld())
        caster->CastSpell(target, spell, true);
}
void Copy(Unit* caster, Unit* target, uint32 spell, uint32 amount)
{
    if (caster && target && target->IsAlive() && amount)
        caster->CastCustomSpell(spell, SPELLVALUE_BASE_POINT0, int32(std::min(amount, uint32(INT32_MAX))), target,
                                true);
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
bool Chance(Player* player, uint32 talent, uint32 cooldown)
{
    SpellInfo const* info = sSpellMgr->GetSpellInfo(talent);
    if (!player->HasAura(talent) || !info || State(player).cooldowns.HasTimeUntilEvent(talent) ||
        !roll_chance_f(float(info->ProcChance)))
        return false;
    if (cooldown)
        State(player).cooldowns.ScheduleEvent(talent, Milliseconds(cooldown));
    return true;
}
void Reduce(Player* player, uint32 root, int32 milliseconds)
{
    for (auto const& pair : player->GetSpellMap())
        if (player->HasSpell(pair.first) && Named(sSpellMgr->GetSpellInfo(pair.first), root))
            if (milliseconds == INT32_MAX)
                player->RemoveSpellCooldown(pair.first, true);
            else
                player->ModifySpellCooldown(pair.first, -milliseconds);
}
void ReduceLibrams(Player* player, int32 milliseconds)
{
    for (uint32 sid : {801441, 801461, 801463, 801466, 805423})
        Reduce(player, sid, milliseconds);
}
void Replacement(Player* player, uint32 root, uint32 replacement)
{
    if (replacement && !player->HasActiveSpell(replacement))
        player->learnSpell(replacement, true);
    std::set<uint32> lent;
    for (auto const& pair : player->GetSpellMap())
        if (player->HasSpell(pair.first) && Named(sSpellMgr->GetSpellInfo(pair.first), root))
        {
            if (!replacement)
                lent.insert(player->GetTemporarySpellReplacement(pair.first));
            player->SetTemporarySpellReplacement(pair.first, replacement);
        }
    for (uint32 id : lent)
        player->removeSpell(id, SPEC_MASK_ALL, true);
}
void ClearOaths(Player* player)
{
    if (State(player).oath)
        return;
    State(player).oath = true;
    ClearBreakerDamageMods(player);
    for (uint32 sid : oaths)
        player->RemoveAurasDueToSpell(sid);
    player->RemoveAurasDueToSpell(704576);
    player->RemoveAurasDueToSpell(706426);
    player->RemoveAurasDueToSpell(807764);
    State(player).oath = false;
    SyncBreakerDamageMods(player);
}
void SyncOaths(Player* player)
{
    if (Aura* chain = player->GetAura(704576))
        for (uint32 held : oaths)
            if (Aura* granted = player->GetAura(held))
                granted->SetDuration(chain->GetDuration());
}
void GrantOath(Player* player, uint32 oath)
{
    bool const keepingOath = player->HasAura(92109) || player->HasAura(803149);
    Aura* existing = player->GetAura(704576);
    if (keepingOath && existing && existing->GetStackAmount() >= 10)
        return;
    bool const hadChain = existing != nullptr;
    int32 const remaining = existing ? existing->GetDuration() : 0;
    Cast(player, player, oath);
    Cast(player, player, 704576);
    if (Aura* chain = player->GetAura(704576))
    {
        if (keepingOath)
            chain->SetDuration(std::max(remaining, chain->GetMaxDuration()));
        else if (hadChain)
            chain->SetDuration(remaining);
    }
    SyncOaths(player);
}
bool IsBreakerDamageAura(uint32 spellId)
{
    switch (spellId)
    {
        case 804903:
        case 804904:
        case 804922:
        case 804924:
        case 805332:
        case 807764:
            return true;
        default:
            return false;
    }
}
int32 OathHolyCleaveBreakerBonus(Player* player)
{
    Aura const* cleave = player ? player->GetAura(804903) : nullptr;
    SpellInfo const* bonus = cleave ? sSpellMgr->GetSpellInfo(805136) : nullptr;
    if (!bonus)
        return 0;
    return std::max(0, bonus->Effects[EFFECT_0].CalcValue(player)) * int32(cleave->GetStackAmount());
}
void ClearBreakerDamageMods(Player* player)
{
    TemplarState* state = FindState(player);
    if (!state)
        return;
    for (SpellModifier** slot : {&state->breakerDamageMod, &state->upheavalDamageMod})
        if (*slot)
        {
            if (player->GetSession())
                player->AddSpellMod(*slot, false);
            delete *slot;
            *slot = nullptr;
        }
}
void SyncBreakerDamageMods(Player* player, AuraEffect const* overrideEff, int32 overrideAmount)
{
    if (!player)
        return;
    if (!player->GetSession() || player->GetSession()->PlayerLogout())
    {
        ClearBreakerDamageMods(player);
        return;
    }
    if (TemplarState* state = FindState(player); state && state->oath)
        return;
    auto effectAmount = [&](Aura* aura, uint8 index) -> int32 {
        AuraEffect const* eff = aura ? aura->GetEffect(index) : nullptr;
        if (!eff)
            return 0;
        return eff == overrideEff ? overrideAmount : eff->GetAmount();
    };
    Aura* breakerOwner = nullptr;
    int32 oathSum = 0;
    for (uint32 sid : {804904u, 804922u, 804924u, 805332u})
        if (Aura* aura = player->GetAura(sid))
        {
            if (!breakerOwner)
                breakerOwner = aura;
            if (sid == 804904u)
                oathSum += effectAmount(aura, EFFECT_0);
            oathSum += effectAmount(aura, EFFECT_2);
        }
    if (Aura* cleave = player->GetAura(804903))
    {
        if (!breakerOwner)
            breakerOwner = cleave;
        oathSum += OathHolyCleaveBreakerBonus(player);
    }
    Aura* upheavalAura = player->GetAura(807764);
    int32 upheavalSum = effectAmount(upheavalAura, EFFECT_0);
    Aura* upheavalOwner = upheavalAura ? upheavalAura : breakerOwner;
    int32 totalUpheaval = oathSum + upheavalSum;
    if (!breakerOwner && !upheavalOwner)
    {
        ClearBreakerDamageMods(player);
        return;
    }
    TemplarState& state = State(player);
    auto applySlot = [&](SpellModifier*& slot, Aura* owner, flag96 mask, int32 value) {
        if (!owner || !value)
        {
            if (slot)
            {
                player->AddSpellMod(slot, false);
                delete slot;
                slot = nullptr;
            }
            return;
        }
        if (slot && slot->ownerAura == owner && slot->value == value)
            return;
        if (slot)
        {
            player->AddSpellMod(slot, false);
            delete slot;
            slot = nullptr;
        }
        SpellModifier* mod = new SpellModifier(owner);
        mod->op = SPELLMOD_DAMAGE;
        mod->type = SPELLMOD_PCT;
        mod->mask = mask;
        mod->value = value;
        mod->spellId = 704576;
        slot = mod;
        player->AddSpellMod(mod, true);
    };
    applySlot(state.breakerDamageMod, breakerOwner, flag96(0, 0, TEMPLAR_NON_UPHEAVAL_BREAKER_MASK_WORD2), oathSum);
    applySlot(state.upheavalDamageMod, upheavalOwner, flag96(0, 128, 0), totalUpheaval);
}
void Delay(Player* player, uint32 amount)
{
    if (!amount)
        return;
    Aura* aura = player->GetAura(803237);
    int32 old = aura && aura->GetEffect(EFFECT_0) ? aura->GetEffect(EFFECT_0)->GetAmount() : 0;
    if (!aura)
    {
        Cast(player, player, 803237);
        aura = player->GetAura(803237);
    }
    if (aura && aura->GetEffect(EFFECT_0))
    {
        aura->GetEffect(EFFECT_0)->ChangeAmount(int32(std::min<uint64>(INT32_MAX, uint64(std::max(0, old)) + amount)));
        aura->SetDuration(aura->GetMaxDuration());
        aura->GetEffect(EFFECT_0)->ResetTicks();
    }
}
void ReduceDebt(Player* player, uint32 percent, bool oneTick)
{
    if (Aura* aura = player->GetAura(803237))
        if (AuraEffect* effect = aura->GetEffect(EFFECT_0))
        {
            uint32 amount = std::max(0, effect->GetAmount());
            uint32 ticks = std::max(1, (aura->GetDuration() + 999) / 1000);
            uint32 reduction = oneTick ? (amount + ticks - 1) / ticks : uint64(amount) * std::min(100u, percent) / 100;
            if (reduction >= amount)
                aura->Remove();
            else
            {
                effect->ChangeAmount(amount - reduction);
                if (oneTick)
                    aura->SetDuration(std::max(0, aura->GetDuration() - 1000));
            }
        }
}
void Zealotry(Player* player, Unit* target, bool repeat)
{
    if (!target || !player->IsValidAttackTarget(target))
        return;
    Cast(player, target, 801450);
    uint32 sermon = player->HasAura(572554) ? 572554 : player->HasAura(572548) ? 572548 : 0;
    SpellInfo const* info = sermon ? sSpellMgr->GetSpellInfo(sermon) : nullptr;
    if (!repeat && info && roll_chance_i(info->ProcChance))
        Zealotry(player, target, true);
}
void SpreadCondemn(Player* player, Unit* target)
{
    Aura* source = nullptr;
    for (auto const& pair : target->GetAppliedAuras())
        if (Aura* aura = pair.second->GetBase();
            Named(aura->GetSpellInfo(), 804906) && aura->GetCasterGUID() == player->GetGUID())
        {
            source = aura;
            break;
        }
    if (!source)
        return;
    for (Unit* enemy : Nearby(target, 10.0f))
    {
        if (enemy == target || !player->IsValidAttackTarget(enemy) || !target->IsWithinLOSInMap(enemy))
            continue;
        bool already = false;
        for (auto const& pair : enemy->GetAppliedAuras())
            if (Aura* aura = pair.second->GetBase();
                Named(aura->GetSpellInfo(), 804906) && aura->GetCasterGUID() == player->GetGUID())
                already = true;
        if (already)
            continue;
        if (Aura* copy = player->AddAura(source->GetId(), enemy))
        {
            copy->SetStackAmount(source->GetStackAmount());
            copy->SetMaxDuration(source->GetMaxDuration());
            copy->SetDuration(source->GetDuration());
            for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
                if (AuraEffect* old = source->GetEffect(i))
                    if (AuraEffect* effect = copy->GetEffect(i))
                    {
                        effect->ChangeAmount(old->GetAmount());
                        effect->SetPeriodicTimer(old->GetPeriodicTimer());
                    }
            break;
        }
    }
}
bool DivineSteed(Unit const* unit)
{
    Aura const* aura = unit ? unit->GetAura(527272) : nullptr;
    return aura && unit->IsMounted() && unit->GetMountID() == 14584 && Owner(aura->GetCaster());
}
}

namespace
{
class templar_player : public PlayerScript
{
  public:
    templar_player() : PlayerScript("templar_player", {PLAYERHOOK_ON_UPDATE, PLAYERHOOK_ON_LOGOUT}) {}
    void OnPlayerUpdate(Player* player, uint32 diff) override
    {
        if (AscensionTemplar::Owner(player))
        {
            auto& state = AscensionTemplar::State(player);
            state.cooldowns.Update(diff);
            while (state.cooldowns.ExecuteEvent())
            {
            }
            state.copies.erase(std::remove_if(state.copies.begin(), state.copies.end(),
                                              [player](ObjectGuid guid) {
                                                  Creature* unit = ObjectAccessor::GetCreature(*player, guid);
                                                  return !unit || !unit->IsAlive() ||
                                                         unit->GetOwnerGUID() != player->GetGUID();
                                              }),
                               state.copies.end());
            if (!player->IsAlive())
                AscensionTemplar::ClearOaths(player);
            if (player->HasAura(705303) && !player->CanParry())
                player->SetCanParry(true);
            if (player->HasAura(560096) && !player->HasAura(567572))
                AscensionTemplar::Cast(player, player, 567572);
            else if (!player->HasAura(560096) && player->HasAura(567572, player->GetGUID()))
                player->RemoveAurasDueToSpell(567572, player->GetGUID());
        }
    }
    void OnPlayerLogout(Player* player) override
    {
        using namespace AscensionTemplar;
        ClearBreakerDamageMods(player);
        if (Owner(player))
            for (ObjectGuid guid : State(player).copies)
                if (Creature* unit = ObjectAccessor::GetCreature(*player, guid))
                    unit->DespawnOrUnsummon();
        std::lock_guard<std::mutex> lock(stateMutex);
        states.erase(player->GetGUID());
    }
};
class templar_misc : public MiscScript
{
  public:
    templar_misc() : MiscScript("templar_misc", {MISCHOOK_ON_DESTRUCT_PLAYER}) {}
    void OnDestructPlayer(Player* player) override
    {
        if (!player)
            return;
        std::lock_guard<std::mutex> lock(AscensionTemplar::stateMutex);
        auto itr = AscensionTemplar::states.find(player->GetGUID());
        if (itr != AscensionTemplar::states.end())
        {
            delete itr->second->breakerDamageMod;
            itr->second->breakerDamageMod = nullptr;
            delete itr->second->upheavalDamageMod;
            itr->second->upheavalDamageMod = nullptr;
            AscensionTemplar::states.erase(itr);
        }
    }
};
}
void AddSC_AscensionTemplar()
{
    new templar_player();
    new templar_misc();
}
