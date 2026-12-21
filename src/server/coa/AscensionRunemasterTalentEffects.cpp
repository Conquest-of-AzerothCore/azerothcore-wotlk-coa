/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionClientLua.h"
#include "Player.h"
#include "PlayerScript.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include <algorithm>
#include <array>
#include <cstdlib>
#include <set>
#include <string>

namespace
{
enum RunemasterTalentEffectSpells : uint32
{
    SPELL_EARTH_WIND_AND_FIRE = 706531,
    SPELL_WILD_STEAM = 803737,
    SPELL_FRACTURE = 803018,
    SPELL_HARNESSED_LEYLINES = 804316,
    SPELL_LEYFROST_BUFF = 712464,
    SPELL_ANCIENT_TEACHINGS = 806797,
    SPELL_ETCHING_OF_THE_LEYLINES = 561236,
    SPELL_GREATER_ETCHING_OF_THE_LEYLINES = 561242,
    SPELL_ETCHING_OF_THE_MAGI = 560295,
    SPELL_GREATER_ETCHING_OF_THE_MAGI = 561243
};

constexpr std::size_t WILD_STEAM_STRUCK_ENEMIES = 5;
constexpr float FRACTURE_MANA_BURN_ATTACK_POWER = 0.35f;
constexpr int32 HARNESSED_LEYLINES_DURATION = 15000;
constexpr uint8 HARNESSED_LEYLINES_STACKS = 10;
constexpr SpellEffIndex ANCIENT_TEACHINGS_EFFECTIVENESS = EFFECT_2;
constexpr char ANCIENT_TEACHINGS_TOOLTIP_TOKEN[] = "COA_RUNEMASTER_ANCIENT_TEACHINGS_TOOLTIPS";

struct AncientTeachingsEtching
{
    uint32 Spell;
    SpellEffIndex Effect;
    AuraType Aura;
};

constexpr std::array<AncientTeachingsEtching, 4> ANCIENT_TEACHINGS_ETCHINGS = {{
    {SPELL_ETCHING_OF_THE_LEYLINES, EFFECT_0, SPELL_AURA_MOD_TOTAL_STAT_PERCENTAGE},
    {SPELL_GREATER_ETCHING_OF_THE_LEYLINES, EFFECT_0, SPELL_AURA_MOD_TOTAL_STAT_PERCENTAGE},
    {SPELL_ETCHING_OF_THE_MAGI, EFFECT_1, SPELL_AURA_MOD_POWER_COST_SCHOOL_PCT},
    {SPELL_GREATER_ETCHING_OF_THE_MAGI, EFFECT_1, SPELL_AURA_MOD_POWER_COST_SCHOOL_PCT}
}};

bool IsRunemaster(Unit const* unit)
{
    return unit && unit->IsPlayer() && unit->getClass() == CLASS_SPIRIT_MAGE;
}

bool IsAncientTeachingsEtching(SpellInfo const* info, uint8 index)
{
    return std::any_of(ANCIENT_TEACHINGS_ETCHINGS.begin(), ANCIENT_TEACHINGS_ETCHINGS.end(),
        [info, index](AncientTeachingsEtching const& etching)
        {
            return info->Id == etching.Spell && index == etching.Effect &&
                info->Effects[index].IsAura(etching.Aura);
        });
}

int32 AncientTeachingsEffectiveness(Unit const* caster)
{
    AuraEffect const* effect = caster->GetAuraEffect(SPELL_ANCIENT_TEACHINGS, ANCIENT_TEACHINGS_EFFECTIVENESS);
    return effect && effect->GetAuraType() == SPELL_AURA_ADD_PCT_MODIFIER &&
        effect->GetMiscValue() == SPELLMOD_ALL_EFFECTS ? effect->GetAmount() : 0;
}

class spell_ascension_runemaster_earth_wind_and_fire : public SpellScript
{
    PrepareSpellScript(spell_ascension_runemaster_earth_wind_and_fire);

    bool Validate(SpellInfo const*) override
    {
        return ValidateSpellInfo({SPELL_EARTH_WIND_AND_FIRE, SPELL_WILD_STEAM});
    }

    bool Load() override
    {
        return IsRunemaster(GetCaster());
    }

    void CountStruckEnemy()
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (!target || target == caster || caster->IsFriendlyTo(target) || !_struck.insert(target->GetGUID()).second)
            return;
        if (_struck.size() % WILD_STEAM_STRUCK_ENEMIES == 0 && caster->IsAlive() &&
            caster->HasAura(SPELL_EARTH_WIND_AND_FIRE, caster->GetGUID()))
            caster->CastSpell(caster, SPELL_WILD_STEAM, TRIGGERED_FULL_MASK);
    }

    void Register() override
    {
        AfterHit += SpellHitFn(spell_ascension_runemaster_earth_wind_and_fire::CountStruckEnemy);
    }

    std::set<ObjectGuid> _struck;
};

class spell_ascension_runemaster_harnessed_leylines : public SpellScript
{
    PrepareSpellScript(spell_ascension_runemaster_harnessed_leylines);

    bool Validate(SpellInfo const* info) override
    {
        return info->Id == SPELL_HARNESSED_LEYLINES && info->SpellFamilyName == 38 &&
            info->GetDuration() == HARNESSED_LEYLINES_DURATION && info->StackAmount == HARNESSED_LEYLINES_STACKS &&
            info->Effects[EFFECT_0].IsAura(SPELL_AURA_ADD_PCT_MODIFIER) &&
            info->Effects[EFFECT_0].MiscValue == SPELLMOD_DAMAGE;
    }

    bool Load() override { return IsRunemaster(GetCaster()); }

    void SnapshotDuration()
    {
        Unit* caster = GetCaster();
        if (Aura* aura = caster->GetAura(SPELL_HARNESSED_LEYLINES, caster->GetGUID()))
        {
            _remainingDuration = aura->GetDuration();
            if (!_remainingDuration)
                caster->RemoveAurasDueToSpell(SPELL_HARNESSED_LEYLINES, caster->GetGUID());
        }
    }

    void RestoreDuration()
    {
        Aura* aura = GetHitAura();
        if (_remainingDuration > 0 && GetHitUnit() == GetCaster() && aura &&
            aura->GetCasterGUID() == GetCaster()->GetGUID())
            aura->SetDuration(_remainingDuration);
    }

    void Register() override
    {
        BeforeCast += SpellCastFn(spell_ascension_runemaster_harnessed_leylines::SnapshotDuration);
        AfterHit += SpellHitFn(spell_ascension_runemaster_harnessed_leylines::RestoreDuration);
    }

    int32 _remainingDuration = 0;
};

class runemaster_fracture_mana_burn : public UnitScript
{
public:
    runemaster_fracture_mana_burn() : UnitScript("runemaster_fracture_mana_burn", true,
        {UNITHOOK_MODIFY_SPELL_EFFECT_BASE_VALUE}) { }

    void ModifySpellEffectBaseValue(Unit const* caster, SpellInfo const* info, uint8 index, float& value) override
    {
        if (info->Id != SPELL_FRACTURE || index != EFFECT_2 || !IsRunemaster(caster) ||
            info->Effects[EFFECT_2].Effect != SPELL_EFFECT_POWER_BURN)
            return;
        value += std::max(0.0f, caster->GetTotalAttackPowerValue(BASE_ATTACK)) * FRACTURE_MANA_BURN_ATTACK_POWER;
    }
};

class runemaster_fracture_frozen_critical : public AllSpellScript
{
public:
    runemaster_fracture_frozen_critical() : AllSpellScript("runemaster_fracture_frozen_critical",
        {ALLSPELLHOOK_ON_CALCULATED_TARGET}) { }

    void OnSpellCalculatedTarget(Spell* spell, Unit* target, TargetInfo& hit) override
    {
        SpellInfo const* info = spell->GetSpellInfo();
        Unit* caster = spell->GetCaster();
        if (info->Id != SPELL_FRACTURE || !target || !IsRunemaster(caster) || hit.missCondition != SPELL_MISS_NONE ||
            !info->IsCritCapable() || info->HasAttribute(SPELL_ATTR2_CANT_CRIT) ||
            (!spell->GetScriptValue(SPELL_LEYFROST_BUFF) && !target->HasAuraState(AURA_STATE_FROZEN, info, caster)))
            return;
        hit.crit = true;
    }
};

class runemaster_ancient_teachings_etchings : public UnitScript
{
public:
    runemaster_ancient_teachings_etchings() : UnitScript("runemaster_ancient_teachings_etchings", true,
        {UNITHOOK_MODIFY_SPELL_EFFECT_BASE_VALUE}) { }

    void ModifySpellEffectBaseValue(Unit const* caster, SpellInfo const* info, uint8 index, float& value) override
    {
        if (!IsRunemaster(caster) || !IsAncientTeachingsEtching(info, index))
            return;
        if (int32 effectiveness = AncientTeachingsEffectiveness(caster))
            AddPct(value, effectiveness);
    }
};

class spell_ascension_runemaster_etching_cast_amount : public AuraScript
{
    PrepareAuraScript(spell_ascension_runemaster_etching_cast_amount);

    void KeepCastAmount(AuraEffect const* effect, int32& /*amount*/, bool& canBeRecalculated)
    {
        if (IsAncientTeachingsEtching(GetSpellInfo(), effect->GetEffIndex()))
            canBeRecalculated = false;
    }

    void Register() override
    {
        DoEffectCalcAmount += AuraEffectCalcAmountFn(spell_ascension_runemaster_etching_cast_amount::KeepCastAmount,
            EFFECT_ALL, SPELL_AURA_ANY);
    }
};

std::string AncientTeachingsTooltipLua()
{
    SpellInfo const* teachings = sSpellMgr->GetSpellInfo(SPELL_ANCIENT_TEACHINGS);
    if (!teachings)
        return {};

    int32 effectiveness = teachings->Effects[ANCIENT_TEACHINGS_EFFECTIVENESS].CalcValue();
    std::string etchings;
    for (AncientTeachingsEtching const& etching : ANCIENT_TEACHINGS_ETCHINGS)
        if (SpellInfo const* info = sSpellMgr->GetSpellInfo(etching.Spell))
        {
            int32 base = std::abs(info->Effects[etching.Effect].CalcValue());
            etchings += "[" + std::to_string(etching.Spell) + "] = { \"by " + std::to_string(base) + "%\", \"by " +
                std::to_string(base + CalculatePct(base, effectiveness)) + "%\" }, ";
        }

    std::string const guard = ANCIENT_TEACHINGS_TOOLTIP_TOKEN;
    return "\nif not " + guard + " then\n    " + guard + R"lua( = true
    local teachings = )lua" + std::to_string(SPELL_ANCIENT_TEACHINGS) + R"lua(
    local etchings = { )lua" + etchings + R"lua(}
    local function replace(tip, from, to)
        local name = tip:GetName()
        for i = 1, tip:NumLines() do
            local line = _G[name .. "TextLeft" .. i]
            local text = line and line:GetText()
            local first, last = nil, nil
            if text then
                first, last = text:find(from, 1, true)
            end
            if first then
                line:SetText(text:sub(1, first - 1) .. to .. text:sub(last + 1))
                tip:Show()
                return
            end
        end
    end
    local function rewrite(tip)
        local _, _, id = tip:GetSpell()
        if id == teachings then
            replace(tip, "|cFFFFFFFFEtching of the Dextrous|r by", "your |cFFFFFFFFEtchings|r by")
        elseif id and etchings[id] and C_CharacterAdvancement.IsKnownSpellID(teachings) then
            replace(tip, etchings[id][1], etchings[id][2])
        end
    end
    for _, tip in ipairs({ GameTooltip, ItemRefTooltip }) do
        tip:HookScript("OnTooltipSetSpell", rewrite)
    end
end
)lua";
}

class runemaster_ancient_teachings_tooltips : public PlayerScript
{
public:
    runemaster_ancient_teachings_tooltips() : PlayerScript("runemaster_ancient_teachings_tooltips",
        {PLAYERHOOK_ON_LOGIN}) { }

    void OnPlayerLogin(Player* player) override
    {
        if (!IsRunemaster(player))
            return;
        AscensionClientLuaChunk chunk;
        chunk.Token = ANCIENT_TEACHINGS_TOOLTIP_TOKEN;
        chunk.Lua = AncientTeachingsTooltipLua();
        if (!chunk.Lua.empty())
            RunAscensionClientLua(player, chunk);
    }
};
}

void AddSC_AscensionRunemasterTalentEffects()
{
    RegisterSpellScript(spell_ascension_runemaster_earth_wind_and_fire);
    RegisterSpellScript(spell_ascension_runemaster_harnessed_leylines);
    new runemaster_fracture_mana_burn();
    new runemaster_fracture_frozen_critical();
    new runemaster_ancient_teachings_etchings();
    RegisterSpellScript(spell_ascension_runemaster_etching_cast_amount);
}

void AddSC_AscensionRunemasterAncientTeachingsTooltips()
{
    new runemaster_ancient_teachings_tooltips();
}
