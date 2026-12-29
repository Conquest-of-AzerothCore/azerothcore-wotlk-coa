/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionBattlegroundCombat.h"
#include "AscensionReaperSoulStrike.h"
#include "AscensionReaperTalents.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include <array>
#include <span>
#include <vector>

namespace
{
constexpr uint32 SPELL_THRESH_DUMMY = 525058;
constexpr uint32 SPELL_THRESH = 505170;
constexpr uint32 SPELL_BLOODSHATTER_DUMMY = 525299;
constexpr uint32 SPELL_BLOODSHATTER = 505326;
constexpr uint32 SPELL_DECIMATION = 704193;
constexpr uint32 SPELL_DECIMATION_COUNTER = 573289;
constexpr uint32 SPELL_DECIMATE = 500523;

constexpr std::array<uint32, 9> ReapRanks = { 354319, 500357, 504056, 504057, 504058, 504557,
    505151, 573302, 573303 };

uint32 ReapReplacement(Player* player, uint32 ending)
{
    if (ending != SPELL_BLOODSHATTER_DUMMY && player->HasAura(SPELL_BLOODSHATTER_DUMMY))
        return SPELL_BLOODSHATTER;
    if (ending != SPELL_THRESH_DUMMY && player->HasAura(SPELL_THRESH_DUMMY))
        return SPELL_THRESH;
    return 0;
}

bool HasSpellOnActionBar(Player* player, uint32 spellId)
{
    for (uint8 button = 0; button < MAX_ACTION_BUTTONS; ++button)
        if (ActionButton const* action = player->GetActionButton(button);
            action && action->GetType() == ACTION_BUTTON_SPELL && action->GetAction() == spellId)
            return true;
    return false;
}

void ApplyRankReplacement(Player* player, std::span<uint32 const> ranks, uint32 replacement,
    uint32 onlyIfCurrent = 0)
{
    std::vector<uint32> matched;
    matched.reserve(ranks.size());
    for (uint32 rank : ranks)
        if (player->HasActiveSpell(rank) &&
            (!onlyIfCurrent || player->GetTemporarySpellReplacement(rank) == onlyIfCurrent))
            matched.push_back(rank);
    if (matched.empty())
        return;

    uint32 const clientRank = matched.back();
    std::vector<Player::TemporarySpellReplacementChange> batch;
    batch.reserve(matched.size());
    for (uint32 rank : matched)
    {
        if (rank == clientRank)
            continue;
        bool const alreadyClientSwapped = player->GetTemporarySpellReplacement(rank) != rank &&
            !player->IsTemporarySpellReplacementServerOnly(rank);
        bool const clientSwap = !replacement || alreadyClientSwapped || HasSpellOnActionBar(player, rank);
        batch.push_back({ rank, replacement, true, clientSwap });
    }
    batch.push_back({ clientRank, replacement, true, true });
    player->SetTemporarySpellReplacements(batch);
}

void ReplaceReap(Player* player, uint32 ending = 0)
{
    ApplyRankReplacement(player, ReapRanks, ReapReplacement(player, ending));
}

class aura_ascension_reaper_decimation_counter : public AuraScript
{
    PrepareAuraScript(aura_ascension_reaper_decimation_counter);

    bool Validate(SpellInfo const*) override { return ValidateSpellInfo({SPELL_DECIMATE}); }

    bool Load() override
    {
        Unit* owner = GetUnitOwner();
        return owner && owner->IsPlayer() && owner->getClass() == CLASS_REAPER &&
            GetCasterGUID() == owner->GetGUID() && owner->HasAura(SPELL_DECIMATION);
    }

    void Apply(AuraEffect const*, AuraEffectHandleModes)
    {
        Player* player = GetTarget()->ToPlayer();
        if (GetStackAmount() < GetSpellInfo()->StackAmount)
            return;
        if (!player->HasActiveSpell(SPELL_DECIMATE))
            player->addSpell(SPELL_DECIMATE, player->GetActiveSpecMask(), true, true, true);
        ApplyRankReplacement(player, AscensionReaperSoulStrikeRanks, SPELL_DECIMATE);
    }

    void Remove(AuraEffect const*, AuraEffectHandleModes)
    {
        Player* player = GetTarget()->ToPlayer();
        ApplyRankReplacement(player, AscensionReaperSoulStrikeRanks, 0, SPELL_DECIMATE);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(aura_ascension_reaper_decimation_counter::Apply,
            EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL_OR_REAPPLY_MASK);
        AfterEffectRemove += AuraEffectRemoveFn(aura_ascension_reaper_decimation_counter::Remove,
            EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

class reaper_decimation_casts : public AllSpellScript
{
public:
    reaper_decimation_casts() : AllSpellScript("reaper_decimation_casts",
        {ALLSPELLHOOK_ON_SPELL_CHECK_CAST, ALLSPELLHOOK_ON_HIT_RESULT, ALLSPELLHOOK_ON_CAST}) { }

    void OnSpellCheckCast(Spell* spell, bool, SpellCastResult& result) override
    {
        Player* player = spell->GetCaster()->ToPlayer();
        if (!player || player->getClass() != CLASS_REAPER || spell->IsTriggered())
            return;
        if (spell->GetSpellInfo()->Id == SPELL_DECIMATE)
        {
            Aura const* counter = player->GetAura(SPELL_DECIMATION_COUNTER, player->GetGUID());
            if (!counter || uint32(counter->GetStackAmount()) < counter->GetSpellInfo()->CalcMaxAuraStacks(player))
                result = SPELL_FAILED_CANT_DO_THAT_RIGHT_NOW;
            return;
        }
        if (player->GetTemporarySpellReplacement(spell->GetSpellInfo()->Id) != SPELL_DECIMATE)
            return;
        if (Unit* target = spell->m_targets.GetUnitTarget())
        {
            player->CastSpell(target, SPELL_DECIMATE, false);
            result = SPELL_FAILED_DONT_REPORT;
        }
    }

    void OnSpellCast(Spell* spell, Unit* caster, SpellInfo const* info, bool) override
    {
        if (caster->IsPlayer() && caster->getClass() == CLASS_REAPER && !spell->IsTriggered() &&
            info->Id == SPELL_DECIMATE)
        {
            FinishAscensionReaperDecimate(spell, caster->ToPlayer());
            caster->RemoveAurasDueToSpell(SPELL_DECIMATION_COUNTER, caster->GetGUID());
        }
    }

    void OnSpellHitResult(Spell* spell, Unit* target, uint8 missInfo, uint32, uint32, bool) override
    {
        Player* player = spell->GetSpellInfo()->Id == SPELL_DECIMATE && spell->GetCaster() ?
            spell->GetCaster()->ToPlayer() : nullptr;
        if (player && player->getClass() == CLASS_REAPER)
            HandleAscensionReaperDecimateHit(spell, player, target, missInfo);
    }
};

class reaper_decimate_damage : public UnitScript
{
public:
    reaper_decimate_damage() : UnitScript("reaper_decimate_damage", true,
        {UNITHOOK_MODIFY_SPELL_EFFECT_BASE_VALUE}) { }

    void ModifySpellEffectBaseValue(Unit const* caster, SpellInfo const* info, uint8 index, float& value) override
    {
        if (!caster || !info || info->Id != SPELL_DECIMATE || index > EFFECT_1 || !caster->IsPlayer())
            return;
        if (SpellInfo const* rank = sSpellMgr->GetSpellInfo(
                HighestAscensionReaperRank(caster->ToPlayer(), AscensionReaperSoulStrikeRanks.front())))
            value = float(AscensionBattlegroundCombat::RankCatchUpBasePoints(caster, rank, index,
                rank->Effects[index].BasePoints + rank->Effects[index].DieSides));
    }
};

class reaper_redshade_casts : public AllSpellScript
{
public:
    reaper_redshade_casts() : AllSpellScript("reaper_redshade_casts", {ALLSPELLHOOK_ON_CAST}) { }

    void OnSpellCast(Spell* spell, Unit* caster, SpellInfo const* info, bool) override
    {
        if (caster->IsPlayer() && caster->getClass() == CLASS_REAPER && !spell->IsTriggered() &&
            info->Id == SPELL_BLOODSHATTER)
            caster->RemoveAurasDueToSpell(SPELL_BLOODSHATTER_DUMMY);
    }
};

class reaper_decimation_events : public UnitScript
{
public:
    reaper_decimation_events() : UnitScript("reaper_decimation_events", true, {UNITHOOK_ON_AURA_REMOVE}) { }

    void OnAuraRemove(Unit* unit, AuraApplication* application, AuraRemoveMode) override
    {
        if (!unit->IsPlayer() || unit->getClass() != CLASS_REAPER || !application ||
            application->GetBase()->GetId() != SPELL_DECIMATION ||
            application->GetBase()->GetCasterGUID() != unit->GetGUID())
            return;
        unit->RemoveAurasDueToSpell(SPELL_DECIMATION_COUNTER, unit->GetGUID());
        if (Player* player = unit->ToPlayer())
        {
            ApplyRankReplacement(player, AscensionReaperSoulStrikeRanks, 0, SPELL_DECIMATE);
            player->removeSpell(SPELL_DECIMATE, SPEC_MASK_ALL, true);
        }
    }
};

class aura_ascension_reaper_redshade_spells : public AuraScript
{
    PrepareAuraScript(aura_ascension_reaper_redshade_spells);

    bool Validate(SpellInfo const*) override
    {
        return ValidateSpellInfo({ SPELL_THRESH, SPELL_BLOODSHATTER });
    }

    void Apply(AuraEffect const*, AuraEffectHandleModes)
    {
        Player* player = GetTarget()->ToPlayer();
        if (!player)
            return;

        for (uint32 spellId : { SPELL_THRESH, SPELL_BLOODSHATTER })
            if (!player->HasActiveSpell(spellId))
                player->addSpell(spellId, player->GetActiveSpecMask(), true, true, true);
    }

    void Remove(AuraEffect const*, AuraEffectHandleModes)
    {
        Player* player = GetTarget()->ToPlayer();
        if (!player)
            return;

        player->RemoveAurasDueToSpell(SPELL_THRESH_DUMMY);
        player->RemoveAurasDueToSpell(SPELL_BLOODSHATTER_DUMMY);
        for (uint32 spellId : { SPELL_THRESH, SPELL_BLOODSHATTER })
            player->removeSpell(spellId, SPEC_MASK_ALL, true);
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(aura_ascension_reaper_redshade_spells::Apply,
            EFFECT_0, SPELL_AURA_ANY, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(aura_ascension_reaper_redshade_spells::Remove,
            EFFECT_0, SPELL_AURA_ANY, AURA_EFFECT_HANDLE_REAL);
    }
};

class aura_ascension_reaper_redshade_transform : public AuraScript
{
    PrepareAuraScript(aura_ascension_reaper_redshade_transform);

    bool Validate(SpellInfo const*) override
    {
        return ValidateSpellInfo({ SPELL_THRESH, SPELL_BLOODSHATTER });
    }

    void Apply(AuraEffect const*, AuraEffectHandleModes)
    {
        if (Player* player = GetTarget()->ToPlayer())
            ReplaceReap(player);
    }

    void Remove(AuraEffect const*, AuraEffectHandleModes)
    {
        if (Player* player = GetTarget()->ToPlayer())
            ReplaceReap(player, GetId());
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(aura_ascension_reaper_redshade_transform::Apply,
            EFFECT_0, SPELL_AURA_ANY, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(aura_ascension_reaper_redshade_transform::Remove,
            EFFECT_0, SPELL_AURA_ANY, AURA_EFFECT_HANDLE_REAL);
    }
};

class spell_ascension_reaper_redshade_reap : public SpellScript
{
    PrepareSpellScript(spell_ascension_reaper_redshade_reap);

    SpellCastResult CheckCast()
    {
        Unit* caster = GetCaster();
        if (!caster || !caster->IsPlayer())
            return SPELL_CAST_OK;

        uint32 const replacement = caster->HasAura(SPELL_BLOODSHATTER_DUMMY) ? SPELL_BLOODSHATTER
            : caster->HasAura(SPELL_THRESH_DUMMY) ? SPELL_THRESH : 0;
        if (!replacement)
            return SPELL_CAST_OK;

        Unit* target = GetExplTargetUnit();
        caster->CastSpell(target ? target : caster, replacement, false);

        return SPELL_FAILED_DONT_REPORT;
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_ascension_reaper_redshade_reap::CheckCast);
    }
};
}

void AddSC_AscensionReaperRedshade()
{
    new reaper_decimation_casts();
    new reaper_decimate_damage();
    new reaper_redshade_casts();
    new reaper_decimation_events();
    RegisterSpellScript(aura_ascension_reaper_decimation_counter);
    RegisterSpellScript(aura_ascension_reaper_redshade_spells);
    RegisterSpellScript(aura_ascension_reaper_redshade_transform);
    RegisterSpellScript(spell_ascension_reaper_redshade_reap);
}
