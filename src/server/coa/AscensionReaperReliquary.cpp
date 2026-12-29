/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "CellImpl.h"
#include "GameTime.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include <algorithm>
#include <iterator>
#include <list>

namespace
{
constexpr uint32 SPELL_ORBS[] = {500621, 500622, 500623};
constexpr uint32 SPELL_PROJECTILES[] = {500635, 500636, 500637};
constexpr uint32 SPELL_REAPED_SOUL = 500363;
constexpr uint32 SPELL_BEYOND_DEATH = 301193;
constexpr uint32 SPELL_SOUL_BOLT = 500627;
constexpr uint32 SPELL_SHATTERED_BLOOD = 525304;
constexpr uint32 SPELL_RELIQUARY_OF_THE_LOST = 500631;
constexpr uint32 SOUL_BOLT_RUNIC_POWER = 100;
constexpr Milliseconds STORED_BOLT_DURATION = 6s;
constexpr Milliseconds BOLT_INTERVAL = 500ms;
constexpr float SOUL_BOLT_CONE_DEGREES = 60.0f;
constexpr float SOUL_BOLT_CONE_RANGE = 15.0f;

std::list<WorldObject*> SoulBoltTargets(Player* reaper, Unit* struck)
{
    std::list<WorldObject*> targets;
    Acore::WorldObjectSpellConeTargetCheck check(G3D::toRadians(SOUL_BOLT_CONE_DEGREES), SOUL_BOLT_CONE_RANGE, reaper,
        sSpellMgr->AssertSpellInfo(SPELL_SOUL_BOLT), TARGET_CHECK_ENEMY, nullptr);
    Acore::WorldObjectListSearcher<Acore::WorldObjectSpellConeTargetCheck> searcher(reaper, targets, check,
        GRID_MAP_TYPE_MASK_CREATURE | GRID_MAP_TYPE_MASK_PLAYER);
    Cell::VisitObjects(reaper, searcher, SOUL_BOLT_CONE_RANGE);
    targets.remove_if([reaper, struck](WorldObject* target)
    {
        return target == struck || !reaper->IsWithinLOSInMap(target);
    });
    if (struck)
        targets.push_front(struck);
    return targets;
}

void LaunchBolt(Player* reaper, uint32 index, Unit* struck)
{
    if (!reaper->IsAlive() || !reaper->IsInWorld())
        return;

    for (uint32 later = index + 1; later < std::size(SPELL_ORBS); ++later)
        if (Aura* orb = reaper->GetAura(SPELL_ORBS[later], reaper->GetGUID()))
        {
            Milliseconds const earliest = BOLT_INTERVAL * (later - index);
            orb->AddProcCooldown(GameTime::SteadyNow() + earliest);
            if (orb->GetDuration() < int32(earliest.count()))
                orb->SetDuration(int32(earliest.count()));
        }

    if (reaper->CanReceivePowerFromSpell(POWER_RUNIC_POWER))
        reaper->EnergizeBySpell(reaper, SPELL_RELIQUARY_OF_THE_LOST, SOUL_BOLT_RUNIC_POWER, POWER_RUNIC_POWER);
    reaper->CastSpell(reaper, SPELL_PROJECTILES[index], true);
    for (WorldObject* target : SoulBoltTargets(reaper, struck))
        reaper->CastSpell(target->ToUnit(), SPELL_SOUL_BOLT, true);
}

void LaunchBoltFromMeleeAbility(Unit* attacker, Unit* victim)
{
    Player* reaper = attacker ? attacker->ToPlayer() : nullptr;
    if (!reaper || reaper->getClass() != CLASS_REAPER || !victim || reaper->IsFriendlyTo(victim))
        return;

    for (uint32 index = 0; index < std::size(SPELL_ORBS); ++index)
        if (Aura* orb = reaper->GetAura(SPELL_ORBS[index], reaper->GetGUID()))
        {
            if (orb->IsProcOnCooldown(GameTime::SteadyNow()))
                return;
            reaper->RemoveAurasDueToSpell(SPELL_ORBS[index], reaper->GetGUID());
            LaunchBolt(reaper, index, victim);
            return;
        }
}

class spell_reaper_reliquary_of_the_lost : public SpellScript
{
    PrepareSpellScript(spell_reaper_reliquary_of_the_lost);

    uint8 _souls = 0;

    void RememberSouls()
    {
        Unit* caster = GetCaster();
        Aura const* souls = caster->GetAura(SPELL_REAPED_SOUL, caster->GetGUID());
        _souls = souls ? souls->GetStackAmount() : 0;
    }

    void StoreBolts()
    {
        Unit* caster = GetCaster();
        uint32 const bolts = std::min<uint32>(_souls, std::size(SPELL_ORBS));
        for (uint32 index = 0; index < bolts; ++index)
        {
            caster->CastSpell(caster, SPELL_ORBS[index], true);
            if (Aura* orb = caster->GetAura(SPELL_ORBS[index], caster->GetGUID()))
            {
                Milliseconds const duration = STORED_BOLT_DURATION - BOLT_INTERVAL * (bolts - 1 - index);
                orb->SetMaxDuration(int32(duration.count()));
                orb->SetDuration(int32(duration.count()));
            }
        }
    }

    void ConsumeShatteredBlood()
    {
        Unit* caster = GetCaster();
        caster->RemoveAurasDueToSpell(SPELL_SHATTERED_BLOOD, caster->GetGUID());
    }

    void Register() override
    {
        BeforeCast += SpellCastFn(spell_reaper_reliquary_of_the_lost::RememberSouls);
        AfterCast += SpellCastFn(spell_reaper_reliquary_of_the_lost::StoreBolts);
        AfterCast += SpellCastFn(spell_reaper_reliquary_of_the_lost::ConsumeShatteredBlood);
    }
};

class reaper_reliquary_expiry : public UnitScript
{
public:
    reaper_reliquary_expiry() : UnitScript("reaper_reliquary_expiry", true,
        {UNITHOOK_ON_AURA_REMOVE}) { }

    void OnAuraRemove(Unit* unit, AuraApplication* application, AuraRemoveMode mode) override
    {
        Player* reaper = mode == AURA_REMOVE_BY_EXPIRE && unit ? unit->ToPlayer() : nullptr;
        if (!reaper || !application || application->GetBase()->GetCasterGUID() != reaper->GetGUID())
            return;

        auto const orb = std::find(std::begin(SPELL_ORBS), std::end(SPELL_ORBS), application->GetBase()->GetId());
        if (orb != std::end(SPELL_ORBS))
            LaunchBolt(reaper, uint32(std::distance(std::begin(SPELL_ORBS), orb)), nullptr);
    }
};

class reaper_reliquary_abilities : public AllSpellScript
{
public:
    reaper_reliquary_abilities() : AllSpellScript("reaper_reliquary_abilities", {ALLSPELLHOOK_ON_HIT_RESULT}) { }

    void OnSpellHitResult(Spell* spell, Unit* target, uint8 missInfo, uint32, uint32, bool) override
    {
        if (spell && !spell->IsTriggered() && missInfo == SPELL_MISS_NONE &&
            spell->GetSpellInfo()->DmgClass == SPELL_DAMAGE_CLASS_MELEE)
            LaunchBoltFromMeleeAbility(spell->GetCaster(), target);
    }
};

class spell_reaper_beyond_death_bolt : public SpellScript
{
    PrepareSpellScript(spell_reaper_beyond_death_bolt);

    void Launch(SpellEffIndex index)
    {
        SpellInfo const* source = GetSpell()->GetTriggeredByAuraSpellInfo();
        if (!source || source->Id != SPELL_BEYOND_DEATH)
            return;

        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        AuraEffect const* talent = caster->GetAuraEffect(SPELL_BEYOND_DEATH, EFFECT_0, caster->GetGUID());
        if (!target || !talent)
            return;

        PreventHitDefaultEffect(index);
        caster->CastSpell(target, SPELL_SOUL_BOLT, true, nullptr, talent);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_reaper_beyond_death_bolt::Launch, EFFECT_0,
            SPELL_EFFECT_TRIGGER_MISSILE);
    }
};
}

void AddSC_AscensionReaperReliquary()
{
    RegisterSpellScript(spell_reaper_reliquary_of_the_lost);
    RegisterSpellScript(spell_reaper_beyond_death_bolt);
    new reaper_reliquary_expiry();
    new reaper_reliquary_abilities();
}
