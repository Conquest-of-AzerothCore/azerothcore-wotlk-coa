/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "AscensionStormbringer.h"
#include "Creature.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellMgr.h"
#include "Spell.h"
#include "SpellScript.h"
#include <mutex>
#include <unordered_map>

namespace
{
enum ElectrifiedWatersSpells : uint32
{
    SPELL_STATIC_ELECTRICITY = 524954,
    SPELL_ELECTRIFIED_WATERS = 573436,
    SPELL_ELECTRIFIED_REFUND = 573442
};

enum ElectrifiedWatersEntries : uint32
{
    NPC_ELECTRIFIED_WATER_ELEMENTAL = 310603
};

constexpr uint32 DrownRanks[] = {806407, 572760, 572761, 572762, 572763, 572764};
constexpr uint32 SPELL_DROWNING = 806406;

std::unordered_map<ObjectGuid, ObjectGuid> drownTargets;
std::mutex drownTargetsMutex;

bool IsDrown(uint32 spellId)
{
    for (uint32 rank : DrownRanks)
        if (rank == spellId)
            return true;
    return false;
}

bool DrowningByCaster(Unit* victim, ObjectGuid caster)
{
    for (uint32 rank : DrownRanks)
        if (victim->GetAura(rank, caster))
            return true;
    return false;
}

void RememberDrownTarget(Player* player, Unit* target)
{
    std::lock_guard<std::mutex> lock(drownTargetsMutex);
    drownTargets[player->GetGUID()] = target->GetGUID();
}

ObjectGuid DrownTarget(Player* player)
{
    std::lock_guard<std::mutex> lock(drownTargetsMutex);
    auto itr = drownTargets.find(player->GetGUID());
    return itr == drownTargets.end() ? ObjectGuid::Empty : itr->second;
}

void ForgetDrownTarget(Player* player)
{
    std::lock_guard<std::mutex> lock(drownTargetsMutex);
    drownTargets.erase(player->GetGUID());
}

bool SummonsElectrifiedWater(Player* owner)
{
    return owner->getClass() == CLASS_STORMBRINGER &&
        (owner->HasAura(SPELL_ELECTRIFIED_WATERS) || owner->HasAura(SPELL_STATIC_ELECTRICITY));
}

class aura_ascension_electrified_waters : public AuraScript
{
    PrepareAuraScript(aura_ascension_electrified_waters);

    bool Validate(SpellInfo const*) override
    {
        return ValidateSpellInfo({SPELL_ELECTRIFIED_REFUND});
    }

    bool CheckProc(ProcEventInfo& event)
    {
        DamageInfo* damage = event.GetDamageInfo();
        Unit* victim = event.GetActionTarget();
        return (event.GetHitMask() & PROC_HIT_CRITICAL) && damage && damage->GetDamage() &&
            damage->GetDamageType() != DOT && victim && victim != GetTarget() &&
            DrowningByCaster(victim, GetTarget()->GetGUID());
    }

    void Register() override
    {
        DoCheckProc += AuraCheckProcFn(aura_ascension_electrified_waters::CheckProc);
    }
};

struct npc_ascension_electrified_water_elemental : ScriptedAI
{
    explicit npc_ascension_electrified_water_elemental(Creature* creature) : ScriptedAI(creature) { }

    bool dissipated = false;

    void AttackStart(Unit*) override { }
    void MoveInLineOfSight(Unit*) override { }
    void EnterEvadeMode(EvadeReason) override { }

    void IsSummonedBy(WorldObject* summoner) override
    {
        Player* owner = summoner ? summoner->ToPlayer() : nullptr;
        if (!owner || !SummonsElectrifiedWater(owner))
        {
            me->DespawnOrUnsummon();
            return;
        }

        me->SetOwnerGUID(owner->GetGUID());
        me->SetFaction(owner->GetFaction());
        me->SetLevel(owner->GetLevel());
        me->SetReactState(REACT_PASSIVE);
        me->GetMotionMaster()->Clear();
        me->GetMotionMaster()->MoveIdle();
    }

    void OnDespawn() override
    {
        if (dissipated || me->GetEntry() != NPC_ELECTRIFIED_WATER_ELEMENTAL)
            return;

        dissipated = true;
        Player* owner = ObjectAccessor::GetPlayer(*me, me->GetOwnerGUID());
        if (owner && owner->IsInWorld() && owner->IsAlive() && SummonsElectrifiedWater(owner))
            owner->CastSpell(owner, SPELL_ELECTRIFIED_REFUND, true);
    }
};

class stormbringer_drown_target : public AllSpellScript
{
public:
    stormbringer_drown_target() : AllSpellScript("stormbringer_drown_target", {ALLSPELLHOOK_ON_HIT_RESULT}) { }

    void OnSpellHitResult(Spell* spell, Unit* target, uint8 miss, uint32, uint32, bool) override
    {
        Player* player = spell->GetCaster() ? spell->GetCaster()->ToPlayer() : nullptr;
        if (player && target && target != player && miss == SPELL_MISS_NONE && IsDrown(spell->GetSpellInfo()->Id))
            RememberDrownTarget(player, target);
    }
};
}

namespace AscensionStormbringer
{
void AddDrowningStack(Player* player)
{
    ObjectGuid targetGuid = DrownTarget(player);
    if (targetGuid.IsEmpty())
        return;

    Unit* target = ObjectAccessor::GetUnit(*player, targetGuid);
    if (!target || !DrowningByCaster(target, player->GetGUID()))
    {
        ForgetDrownTarget(player);
        return;
    }

    player->CastSpell(target, SPELL_DROWNING, true);
}
}

void AddSC_AscensionStormbringerDrown()
{
    new stormbringer_drown_target();
    RegisterSpellScript(aura_ascension_electrified_waters);
    RegisterCreatureAI(npc_ascension_electrified_water_elemental);
}
