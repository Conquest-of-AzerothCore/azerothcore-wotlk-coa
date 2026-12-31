/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "AscensionReaperDarkSoul.h"
#include "AscensionArmorPenetration.h"
#include "AscensionClientSpellPatches.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "Unit.h"
#include <algorithm>
#include <deque>
#include <limits>
#include <memory>

namespace
{
constexpr uint32 DarkSoul = 706784;
constexpr uint32 DarkSoulStamina = 707091;
constexpr uint32 LivingSoulArmorBuff = 707099;
constexpr uint32 ReaperSpellFamily = 36;
constexpr uint32 LivingSoulArmorOverhealPercent = 30;
constexpr Milliseconds LivingSoulArmorDuration = 25s;
constexpr char DarkSoulScript[] = "aura_ascension_reaper_dark_soul";

float ArmorPenetrationPercent(Player const* player)
{
    return std::clamp(AscensionArmorPenetration::GetPercent(player), 0.0f, 100.0f);
}

class LivingSoulArmor
{
public:
    void Add(Player* player, uint32 overheal);
    void Refresh(Player* player);
    void Clear(Player* player);

private:
    using Gain = std::shared_ptr<uint32>;

    uint32 Total() const;
    void TrimOldestTo(uint32 limit);

    std::deque<Gain> _gains;
};

class aura_ascension_reaper_dark_soul : public AuraScript
{
    PrepareAuraScript(aura_ascension_reaper_dark_soul);

public:
    LivingSoulArmor& Armor() { return _livingSoulArmor; }

private:
    bool Validate(SpellInfo const*) override { return ValidateSpellInfo({DarkSoulStamina}); }

    bool Load() override
    {
        Player* player = GetUnitOwner() ? GetUnitOwner()->ToPlayer() : nullptr;
        return player && player->getClass() == CLASS_REAPER && GetCasterGUID() == player->GetGUID();
    }

    void UpdateStamina()
    {
        Player* player = GetTarget()->ToPlayer();
        uint32 const rating = AscensionArmorPenetration::GetRatingWithoutBonus(player);
        if (!rating)
            player->RemoveAurasDueToSpell(DarkSoulStamina, player->GetGUID());
        else if (player->IsAlive() && player->IsInWorld())
        {
            uint32 const health = player->GetHealth();
            player->CastCustomSpell(DarkSoulStamina, SPELLVALUE_BASE_POINT0,
                int32(std::min<uint32>(rating, std::numeric_limits<int32>::max())), player, TRIGGERED_FULL_MASK);
            player->SetHealth(std::min(health, player->GetMaxHealth()));
        }
    }

    void Apply(AuraEffect const*, AuraEffectHandleModes)
    {
        UpdateStamina();
        _livingSoulArmor.Refresh(GetTarget()->ToPlayer());
    }

    void Tick(AuraEffect const*)
    {
        PreventDefaultAction();
        UpdateStamina();
        _livingSoulArmor.Refresh(GetTarget()->ToPlayer());
    }

    void Remove(AuraEffect const*, AuraEffectHandleModes)
    {
        GetTarget()->RemoveAurasDueToSpell(DarkSoulStamina, GetCasterGUID());
        _livingSoulArmor.Clear(GetTarget()->ToPlayer());
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(aura_ascension_reaper_dark_soul::Apply,
            EFFECT_1, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
        OnEffectPeriodic += AuraEffectPeriodicFn(aura_ascension_reaper_dark_soul::Tick,
            EFFECT_1, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
        AfterEffectRemove += AuraEffectRemoveFn(aura_ascension_reaper_dark_soul::Remove,
            EFFECT_1, SPELL_AURA_PERIODIC_TRIGGER_SPELL, AURA_EFFECT_HANDLE_REAL);
    }

    LivingSoulArmor _livingSoulArmor;
};

LivingSoulArmor* FindLivingSoulArmor(Player const* player)
{
    if (!player || player->getClass() != CLASS_REAPER)
        return nullptr;

    Aura const* aura = player->GetAura(DarkSoul, player->GetGUID());
    auto* script = aura ? aura->GetScript<aura_ascension_reaper_dark_soul>(DarkSoulScript) : nullptr;
    return script ? &script->Armor() : nullptr;
}

uint32 LivingSoulArmor::Total() const
{
    uint64 total = 0;
    for (Gain const& gain : _gains)
        total += *gain;
    return uint32(std::min<uint64>(total, std::numeric_limits<uint32>::max()));
}

void LivingSoulArmor::TrimOldestTo(uint32 limit)
{
    uint32 excess = Total() - std::min(Total(), limit);
    while (!_gains.empty() && (excess || !*_gains.front()))
    {
        uint32 const removed = std::min(excess, *_gains.front());
        *_gains.front() -= removed;
        excess -= removed;
        if (!*_gains.front())
            _gains.pop_front();
    }
}

void LivingSoulArmor::Add(Player* player, uint32 overheal)
{
    uint32 const amount = uint32(uint64(overheal) * LivingSoulArmorOverhealPercent / 100);
    if (!amount || !player->IsAlive())
        return;

    Gain const gain = std::make_shared<uint32>(amount);
    _gains.push_back(gain);
    Refresh(player);
    if (!*gain)
        return;

    if (sSpellMgr->GetSpellInfo(LivingSoulArmorBuff))
        player->CastSpell(player, LivingSoulArmorBuff, true);
    player->m_Events.AddEventAtOffset([player, expiring = std::weak_ptr<uint32>(gain)]()
    {
        Gain const expired = expiring.lock();
        LivingSoulArmor* ledger = expired ? FindLivingSoulArmor(player) : nullptr;
        if (!ledger)
            return;

        *expired = 0;
        ledger->Refresh(player);
    }, LivingSoulArmorDuration);
}

void LivingSoulArmor::Refresh(Player* player)
{
    TrimOldestTo(uint32(CalculatePct(float(player->GetMaxHealthWithoutBonus()), ArmorPenetrationPercent(player))));

    uint32 const previous = player->GetBonusMaxHealth();
    uint32 const total = Total();
    player->SetBonusMaxHealth(total);
    if (total > previous && player->IsAlive())
        player->SetHealth(std::min(player->GetHealth() + total - previous, player->GetMaxHealth()));
    if (!total)
        player->RemoveAurasDueToSpell(LivingSoulArmorBuff);
}

void LivingSoulArmor::Clear(Player* player)
{
    _gains.clear();
    player->SetBonusMaxHealth(0);
    player->RemoveAurasDueToSpell(LivingSoulArmorBuff);
}

class reaper_armor_of_living_souls_events : public UnitScript
{
public:
    reaper_armor_of_living_souls_events() : UnitScript("reaper_armor_of_living_souls_events", true,
        {UNITHOOK_ON_HEAL_RESOLVED, UNITHOOK_ON_UNIT_DEATH}) { }

    void OnHealResolved(HealInfo const& heal, uint32 restoredHealth) override
    {
        SpellInfo const* info = heal.GetSpellInfo();
        if (!info || info->SpellFamilyName != ReaperSpellFamily || heal.GetHealer() != heal.GetTarget() ||
            heal.GetHeal() <= restoredHealth)
            return;

        if (Player* player = heal.GetTarget() ? heal.GetTarget()->ToPlayer() : nullptr)
            AddAscensionReaperLivingSoulArmor(player, heal.GetHeal() - restoredHealth);
    }

    void OnUnitDeath(Unit* unit, Unit*) override
    {
        Player* player = unit ? unit->ToPlayer() : nullptr;
        if (LivingSoulArmor* ledger = FindLivingSoulArmor(player))
            ledger->Clear(player);
    }
};
}

void AddAscensionReaperLivingSoulArmor(Player* player, uint32 overheal)
{
    if (LivingSoulArmor* ledger = overheal ? FindLivingSoulArmor(player) : nullptr)
        ledger->Add(player, overheal);
}

void AddSC_AscensionReaperDarkSoul()
{
    Ascension::ClientSpellPatches::Instance().Register(LivingSoulArmorBuff);
    RegisterSpellScript(aura_ascension_reaper_dark_soul);
    new reaper_armor_of_living_souls_events();
}
