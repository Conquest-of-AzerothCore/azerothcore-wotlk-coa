/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "AscensionPooledVitality.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "Random.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellMgr.h"
#include "SpellScript.h"

#include <algorithm>
#include <array>
#include <limits>

namespace
{
enum BloodShardSpells : uint32
{
    SPELL_BLOOD_SHARDS = 804849,
    SPELL_BLOOD_SHARDS_BLOODMOON = 807787,
    SPELL_BATTLEWEAVER = 801963,
    SPELL_INHUMANE = 807488,
    SPELL_BLOODCHASER = 523721,
    SPELL_EVERLASTING_HUNT = 804686,
    SPELL_EVERLASTING_HUNT_COOLDOWN = 802497,
    SPELL_SHARD_COUNTER = 505366,
    SPELL_SHARD_VISUAL_FIRST = 505349,
    SPELL_SHARD_DAMAGE = 504115,
    SPELL_SHARD_MISSILE_FIRST = 505357,
    SPELL_VEINBURST = 504260,
    SPELL_AORTIC_ASSAULT_HIT = 806502,
    SPELL_CURSED_FORM_REQUIREMENT = 525031,
    SPELL_CURSED_FORM_REQUIREMENT_2 = 524861
};

constexpr uint8 MAX_SHARDS = 8;
constexpr uint32 SHARD_LAUNCH_INTERVAL_MS = 100;

constexpr std::array<uint32, 10> BLOODMOON_BLAST_RANKS = {
    500125, 501607, 501608, 501609, 501610, 501611, 501612, 501613, 501614, 572332 };
constexpr std::array<uint32, 10> BLOODFANG_BITE_RANKS = {
    800156, 501695, 501696, 501697, 503613, 503614, 503615, 572549, 572550, 572551 };

struct ShardCoefficients
{
    float AttackPower;
    float SpellPower;
};
constexpr ShardCoefficients BASIC_SHARD = { 0.05f, 0.1f };
constexpr ShardCoefficients EMPOWERED_SHARD = { 0.15f, 0.35f };

template <std::size_t N>
bool IsRank(std::array<uint32, N> const& ranks, uint32 id)
{
    return std::find(ranks.begin(), ranks.end(), id) != ranks.end();
}

Player* Bloodmage(Unit* unit)
{
    Player* player = unit ? unit->ToPlayer() : nullptr;
    return player && player->getClass() == CLASS_SON_OF_ARUGAL && player->IsAlive() && player->IsInWorld()
        ? player : nullptr;
}

uint8 Shards(Player* player)
{
    Aura const* counter = player->GetAura(SPELL_SHARD_COUNTER, player->GetGUID());
    return counter ? counter->GetStackAmount() : 0;
}

void RemoveVisuals(Unit* unit, uint8 from)
{
    for (uint8 i = from; i < MAX_SHARDS; ++i)
        unit->RemoveAurasDueToSpell(SPELL_SHARD_VISUAL_FIRST + i, unit->GetGUID());
}

void ClearShards(Player* player)
{
    player->RemoveAurasDueToSpell(SPELL_SHARD_COUNTER, player->GetGUID());
    RemoveVisuals(player, 0);
}

void GenerateShards(Player* player, uint8 count)
{
    uint8 total = std::min<uint8>(MAX_SHARDS, Shards(player) + count);
    if (!total)
        return;
    Aura* counter = player->GetAura(SPELL_SHARD_COUNTER, player->GetGUID());
    if (!counter)
        counter = player->AddAura(SPELL_SHARD_COUNTER, player);
    if (!counter)
        return;
    counter->SetStackAmount(total);
    Aura* first = nullptr;
    for (uint8 i = 0; i < total; ++i)
    {
        Aura* visual = player->GetAura(SPELL_SHARD_VISUAL_FIRST + i, player->GetGUID());
        if (!visual)
            visual = player->AddAura(SPELL_SHARD_VISUAL_FIRST + i, player);
        if (visual)
            visual->RefreshDuration();
        if (!i)
            first = visual;
    }
    if (first)
    {
        counter->SetMaxDuration(first->GetMaxDuration());
        counter->SetDuration(first->GetDuration());
    }
}

bool ConsumeShard(Player* player)
{
    uint8 const shards = Shards(player);
    if (!shards)
        return false;
    if (shards == 1)
    {
        ClearShards(player);
        return true;
    }
    player->GetAura(SPELL_SHARD_COUNTER, player->GetGUID())->SetStackAmount(shards - 1);
    RemoveVisuals(player, shards - 1);
    return true;
}

void LaunchShard(Player* player, Unit* target, ShardCoefficients coefficients, uint8 slot)
{
    SpellInfo const* shard = sSpellMgr->GetSpellInfo(SPELL_SHARD_DAMAGE);
    if (!shard || !target || !target->IsAlive())
        return;
    uint32 const missile = SPELL_SHARD_MISSILE_FIRST + std::min<uint8>(slot, MAX_SHARDS - 1);
    player->CastSpell(target, missile, TRIGGERED_FULL_MASK);
    float amount = float(shard->Effects[EFFECT_0].CalcValue(player)) +
        player->GetTotalAttackPowerValue(BASE_ATTACK) * coefficients.AttackPower +
        float(player->SpellBaseDamageBonusDone(SPELL_SCHOOL_MASK_SHADOW)) * coefficients.SpellPower;
    int32 const damage = int32(std::clamp(amount, 1.0f, float(std::numeric_limits<int32>::max() / 2)));
    SpellInfo const* flight = sSpellMgr->GetSpellInfo(missile);
    uint32 const travel = flight && flight->Speed > 0.0f ?
        uint32(player->GetExactDist(target) / flight->Speed * IN_MILLISECONDS) : 0;
    if (!travel)
    {
        player->CastCustomSpell(SPELL_SHARD_DAMAGE, SPELLVALUE_BASE_POINT0, damage, target, TRIGGERED_FULL_MASK);
        return;
    }
    player->m_Events.AddEventAtOffset([guid = player->GetGUID(), victim = target->GetGUID(), damage]()
    {
        if (Player* owner = ObjectAccessor::FindPlayer(guid))
            if (Unit* hit = ObjectAccessor::GetUnit(*owner, victim); hit && hit->IsAlive())
                owner->CastCustomSpell(SPELL_SHARD_DAMAGE, SPELLVALUE_BASE_POINT0, damage, hit, TRIGGERED_FULL_MASK);
    }, Milliseconds(travel));
}

bool IsEnemy(Player* player, Unit* target)
{
    return target->IsAlive() ? player->IsValidAttackTarget(target) : !player->IsFriendlyTo(target);
}

bool IsCursedFormAbility(SpellInfo const* info)
{
    return info->CasterAuraSpell == SPELL_CURSED_FORM_REQUIREMENT ||
        info->CasterAuraSpell == SPELL_CURSED_FORM_REQUIREMENT_2;
}

bool IsVeinburst(uint32 id)
{
    return id == SPELL_VEINBURST || sSpellMgr->GetFirstSpellInChain(id) == SPELL_VEINBURST;
}

class bloodmage_blood_shards : public AllSpellScript
{
public:
    bloodmage_blood_shards() : AllSpellScript("bloodmage_blood_shards",
        {ALLSPELLHOOK_ON_CAST, ALLSPELLHOOK_ON_HIT_RESULT}) { }

    void OnSpellCast(Spell* spell, Unit* caster, SpellInfo const* info, bool) override
    {
        Player* player = Bloodmage(caster);
        if (!player || spell->IsTriggered() || info->SpellFamilyName != 26 || !IsCursedFormAbility(info))
            return;
        if (SpellInfo const* talent = sSpellMgr->GetSpellInfo(SPELL_BATTLEWEAVER);
            talent && player->HasAura(SPELL_BATTLEWEAVER) && roll_chance_i(int32(talent->ProcChance)))
            GenerateShards(player, 1);
    }

    void OnSpellHitResult(Spell* spell, Unit* target, uint8 miss, uint32 damage, uint32, bool critical) override
    {
        Player* player = Bloodmage(spell->GetCaster());
        if (!player || !target || target == player || miss != SPELL_MISS_NONE || !damage || !IsEnemy(player, target))
            return;
        SpellInfo const* info = spell->GetSpellInfo();
        if (info->Id == SPELL_SHARD_DAMAGE)
        {
            if (player->HasAura(SPELL_EVERLASTING_HUNT))
                player->CastSpell(player, SPELL_EVERLASTING_HUNT_COOLDOWN, true);
            return;
        }
        if (IsVeinburst(info->Id))
        {
            ShardCoefficients const coefficients =
                player->HasAura(SPELL_BLOOD_SHARDS_BLOODMOON) ? EMPOWERED_SHARD : BASIC_SHARD;
            for (uint8 shards = Shards(player), launched = 0; shards; --shards, ++launched)
            {
                if (!launched)
                {
                    LaunchShard(player, target, coefficients, shards - 1);
                    continue;
                }
                player->m_Events.AddEventAtOffset(
                    [guid = player->GetGUID(), victim = target->GetGUID(), coefficients, slot = uint8(shards - 1)]()
                    {
                        if (Player* owner = ObjectAccessor::FindPlayer(guid))
                            if (Unit* hit = ObjectAccessor::GetUnit(*owner, victim))
                                LaunchShard(owner, hit, coefficients, slot);
                    }, Milliseconds(SHARD_LAUNCH_INTERVAL_MS * launched));
            }
            ClearShards(player);
            return;
        }
        if (info->Id == SPELL_AORTIC_ASSAULT_HIT && player->HasAura(SPELL_INHUMANE) && ConsumeShard(player))
            LaunchShard(player, target, BASIC_SHARD, Shards(player));
        if (IsRank(BLOODFANG_BITE_RANKS, info->Id) && player->HasAura(SPELL_BLOODCHASER) && ConsumeShard(player))
            LaunchShard(player, target, BASIC_SHARD, Shards(player));
        if (player->HasAura(SPELL_BATTLEWEAVER) &&
            AscensionBloodmage::GetEmpowerment(info->Id) == AscensionBloodmage::Bloodbolt && ConsumeShard(player))
            LaunchShard(player, target, BASIC_SHARD, Shards(player));
        bool const shadowShard = player->HasAura(SPELL_BLOOD_SHARDS) &&
            !info->HasAttribute(SPELL_ATTR3_SUPPRESS_CASTER_PROCS) &&
            (info->GetSchoolMask() & SPELL_SCHOOL_MASK_SHADOW);
        bool const bloodmoonShard = player->HasAura(SPELL_BLOOD_SHARDS_BLOODMOON) &&
            IsRank(BLOODMOON_BLAST_RANKS, info->Id);
        if (shadowShard || bloodmoonShard)
            GenerateShards(player, critical ? 2 : 1);
    }
};

class aura_ascension_bloodmage_blood_shards : public AuraScript
{
    PrepareAuraScript(aura_ascension_bloodmage_blood_shards);

    bool Validate(SpellInfo const*) override { return ValidateSpellInfo({SPELL_SHARD_DAMAGE}); }

    bool Check(ProcEventInfo& event)
    {
        Player* player = Bloodmage(GetTarget());
        Unit* victim = event.GetActionTarget();
        SpellInfo const* info = event.GetSpellInfo();
        DamageInfo const* damage = event.GetDamageInfo();
        return player && victim && victim != player && IsEnemy(player, victim) &&
            event.GetActor() == player &&
            (event.GetTypeMask() & PROC_FLAG_DONE_PERIODIC) &&
            info && info->Id != SPELL_SHARD_DAMAGE &&
            !info->HasAttribute(SPELL_ATTR3_SUPPRESS_CASTER_PROCS) &&
            (info->GetSchoolMask() & SPELL_SCHOOL_MASK_SHADOW) &&
            damage && damage->GetDamage() > 0;
    }

    void Proc(AuraEffect const*, ProcEventInfo& event)
    {
        PreventDefaultAction();
        if (Player* player = Bloodmage(GetTarget()))
            GenerateShards(player, (event.GetHitMask() & PROC_HIT_CRITICAL) ? 2 : 1);
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_ascension_bloodmage_blood_shards::Check);
        OnEffectProc += AuraEffectProcFn(aura_ascension_bloodmage_blood_shards::Proc, EFFECT_0,
            SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};

class aura_ascension_bloodmage_blood_shard_expiry : public AuraScript
{
    PrepareAuraScript(aura_ascension_bloodmage_blood_shard_expiry);

    void Expire(AuraEffect const*, AuraEffectHandleModes)
    {
        if (GetTargetApplication()->GetRemoveMode() != AURA_REMOVE_BY_EXPIRE)
            return;
        if (Player* player = GetTarget()->ToPlayer())
            ClearShards(player);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(aura_ascension_bloodmage_blood_shard_expiry::Expire, EFFECT_0,
            SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

class aura_ascension_bloodmage_blood_shard_counter : public AuraScript
{
    PrepareAuraScript(aura_ascension_bloodmage_blood_shard_counter);

    void Removed(AuraEffect const*, AuraEffectHandleModes)
    {
        RemoveVisuals(GetTarget(), 0);
    }

    void Register() override
    {
        AfterEffectRemove += AuraEffectRemoveFn(aura_ascension_bloodmage_blood_shard_counter::Removed, EFFECT_0,
            SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

class bloodmage_blood_shard_missiles : public GlobalScript
{
public:
    bloodmage_blood_shard_missiles() : GlobalScript("bloodmage_blood_shard_missiles",
        {GLOBALHOOK_ON_LOAD_SPELL_CUSTOM_ATTR}) { }

    void OnLoadSpellCustomAttr(SpellInfo* info) override
    {
        if (!info || info->Id < SPELL_SHARD_MISSILE_FIRST || info->Id >= SPELL_SHARD_MISSILE_FIRST + MAX_SHARDS ||
            info->Effects[EFFECT_0].Effect != SPELL_EFFECT_TRIGGER_MISSILE)
            return;
        info->Effects[EFFECT_0].Effect = SPELL_EFFECT_DUMMY;
        info->Effects[EFFECT_0].TriggerSpell = 0;
    }
};
}

void AddSC_AscensionBloodmageBloodShards()
{
    new bloodmage_blood_shards();
    new bloodmage_blood_shard_missiles();
    RegisterSpellScript(aura_ascension_bloodmage_blood_shards);
    RegisterSpellScript(aura_ascension_bloodmage_blood_shard_expiry);
    RegisterSpellScript(aura_ascension_bloodmage_blood_shard_counter);
}
