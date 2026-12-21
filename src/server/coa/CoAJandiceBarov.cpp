#include "AllCreatureScript.h"
#include "AllSpellScript.h"
#include "Creature.h"
#include "DungeonModePolicy.h"
#include "GameTime.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "TemporarySummon.h"
#include <map>
#include <mutex>
#include <vector>

namespace
{
    constexpr uint32 MapScholomance = 289;
    constexpr uint32 NpcJandice = 10503;
    constexpr uint32 NpcIllusion = 11439;
    constexpr uint32 SpellSummonIllusions = 17773;
    constexpr uint32 SpellCloudedSenses = 340161;
    constexpr uint32 SpellGhostly = 16713;
    constexpr uint32 ItemDecoyStaff = 1607;
    constexpr uint32 ItemTrueStaff = 22394;
    constexpr uint32 PhaseMs = 30000;
    constexpr uint32 MythicIllusionHealth = 32000;
    constexpr float PhaseThresholds[2] = { 80.0f, 40.0f };

    constexpr float IllusionSpots[8][4] =
    {
        { 273.22018f, 100.72460f, 95.823814f, 4.6991324f },
        { 261.22324f, 100.88365f, 95.823814f, 4.6991324f },
        { 249.50017f, 100.67076f, 95.823814f, 4.7305465f },
        { 237.75359f, 100.45699f, 95.823814f, 4.7305465f },
        { 237.99216f, 87.38417f, 95.823814f, 1.5928807f },
        { 250.02222f, 87.64989f, 95.823814f, 1.5928807f },
        { 261.68137f, 87.90742f, 95.823814f, 1.5928807f },
        { 273.41560f, 88.02097f, 95.822620f, 1.5928807f },
    };

    struct JandiceState
    {
        uint8 phasesDone = 0;
        uint32 phaseEnd = 0;
        ObjectGuid trueIllusion;
        std::vector<ObjectGuid> illusions;
    };

    using Key = std::pair<uint32, ObjectGuid>;

    std::mutex& StateLock()
    {
        static std::mutex lock;
        return lock;
    }

    std::map<Key, JandiceState>& States()
    {
        static std::map<Key, JandiceState> states;
        return states;
    }

    Key KeyOf(Creature const* creature)
    {
        return { creature->GetInstanceId(), creature->GetGUID() };
    }

    uint32 Now()
    {
        return uint32(GameTime::GetGameTimeMS().count());
    }

    bool IsJandice(Unit const* unit)
    {
        return unit && unit->GetEntry() == NpcJandice && unit->GetMapId() == MapScholomance
            && unit->ToCreature();
    }

    bool IsMythic(Creature const* creature)
    {
        return creature->GetMap()->GetSpawnMode() == DungeonMode::SpawnModeMythic;
    }

    std::vector<Player*> PlayersNear(Creature* boss)
    {
        std::vector<Player*> result;
        for (auto const& ref : boss->GetMap()->GetPlayers())
        {
            Player* player = ref.GetSource();
            if (player && player->IsAlive() && boss->IsWithinDistInMap(player, 100.0f))
                result.push_back(player);
        }
        return result;
    }

    void HoldMythicHealth(Creature* illusion)
    {
        if (!IsMythic(illusion) || illusion->GetMaxHealth() == MythicIllusionHealth)
            return;
        float const pct = illusion->GetHealthPct();
        illusion->SetCreateHealth(MythicIllusionHealth);
        illusion->SetStatFlatModifier(UNIT_MOD_HEALTH, BASE_VALUE, float(MythicIllusionHealth));
        illusion->SetMaxHealth(MythicIllusionHealth);
        illusion->SetHealth(std::max<uint32>(1, uint32(MythicIllusionHealth * pct / 100.0f)));
    }

    void ShapeIllusion(Creature* boss, Creature* illusion, uint32 staff)
    {
        illusion->SetFaction(boss->GetFaction());
        illusion->SetLevel(boss->GetLevel());
        illusion->SetReactState(REACT_PASSIVE);
        illusion->AttackStop();
        illusion->SetControlled(true, UNIT_STATE_ROOT);
        illusion->SetVirtualItem(0, staff);
        illusion->SetVirtualItem(1, 0);
        illusion->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_DANCE);
        if (Aura* ghostly = illusion->AddAura(SpellGhostly, illusion))
        {
            ghostly->SetMaxDuration(-1);
            ghostly->SetDuration(-1);
        }
        illusion->SetFullHealth();
        HoldMythicHealth(illusion);
    }

    void StartPhase(Creature* boss, JandiceState& state)
    {
        ++state.phasesDone;
        state.phaseEnd = Now() + PhaseMs;
        state.illusions.clear();
        state.trueIllusion.Clear();

        boss->InterruptNonMeleeSpells(false);
        boss->AttackStop();
        boss->SetReactState(REACT_PASSIVE);
        boss->SetControlled(true, UNIT_STATE_ROOT);
        boss->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        boss->SetVisible(false);

        uint32 const trueSpot = urand(0, 7);
        for (uint32 i = 0; i < 8; ++i)
        {
            Position const pos(IllusionSpots[i][0], IllusionSpots[i][1], IllusionSpots[i][2], IllusionSpots[i][3]);
            TempSummon* illusion = boss->SummonCreature(NpcIllusion, pos, TEMPSUMMON_TIMED_DESPAWN, PhaseMs + 5000);
            if (!illusion)
                continue;
            bool const isTrue = i == trueSpot;
            ShapeIllusion(boss, illusion, isTrue ? ItemTrueStaff : ItemDecoyStaff);
            state.illusions.push_back(illusion->GetGUID());
            if (isTrue)
                state.trueIllusion = illusion->GetGUID();
        }

        for (Player* player : PlayersNear(boss))
            boss->AddAura(SpellCloudedSenses, player);
    }

    void EndPhase(Creature* boss, JandiceState& state)
    {
        state.phaseEnd = 0;
        for (ObjectGuid const& guid : state.illusions)
            if (Creature* illusion = ObjectAccessor::GetCreature(*boss, guid))
                illusion->DespawnOrUnsummon();
        state.illusions.clear();
        state.trueIllusion.Clear();

        for (auto const& ref : boss->GetMap()->GetPlayers())
            if (Player* player = ref.GetSource())
                player->RemoveAurasDueToSpell(SpellCloudedSenses);

        boss->SetVisible(true);
        boss->RemoveUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        boss->SetControlled(false, UNIT_STATE_ROOT);
        boss->SetReactState(REACT_AGGRESSIVE);
    }

    bool TrueIllusionAlive(Creature* boss, JandiceState const& state)
    {
        Creature* illusion = state.trueIllusion ? ObjectAccessor::GetCreature(*boss, state.trueIllusion) : nullptr;
        return illusion && illusion->IsAlive();
    }

    void UpdatePhase(Creature* boss, JandiceState& state)
    {
        if (Now() >= state.phaseEnd || !TrueIllusionAlive(boss, state))
        {
            EndPhase(boss, state);
            return;
        }
        if (boss->IsVisible())
            boss->SetVisible(false);
        for (ObjectGuid const& guid : state.illusions)
            if (Creature* illusion = ObjectAccessor::GetCreature(*boss, guid); illusion && illusion->IsAlive())
                HoldMythicHealth(illusion);
    }
}

class CoAJandiceBarovCreatures final : public AllCreatureScript
{
public:
    CoAJandiceBarovCreatures() : AllCreatureScript("CoAJandiceBarovCreatures") { }

    void OnAllCreatureUpdate(Creature* creature, uint32) override
    {
        if (!IsJandice(creature))
            return;
        if (creature->GetVirtualItemId(0) != ItemTrueStaff)
            creature->SetVirtualItem(0, ItemTrueStaff);

        std::lock_guard<std::mutex> guard(StateLock());
        auto it = States().find(KeyOf(creature));
        if (!creature->IsAlive() || !creature->IsInCombat())
        {
            if (it != States().end())
            {
                if (it->second.phaseEnd)
                    EndPhase(creature, it->second);
                States().erase(it);
            }
            if (!creature->IsVisible())
                creature->SetVisible(true);
            return;
        }
        if (it == States().end())
            it = States().emplace(KeyOf(creature), JandiceState()).first;
        JandiceState& state = it->second;

        if (state.phaseEnd)
        {
            UpdatePhase(creature, state);
            return;
        }
        if (!creature->IsVisible())
            creature->SetVisible(true);
        if (state.phasesDone < 2 && creature->GetHealthPct() <= PhaseThresholds[state.phasesDone])
            StartPhase(creature, state);
    }
};

class CoAJandiceBarovSpells final : public AllSpellScript
{
public:
    CoAJandiceBarovSpells() : AllSpellScript("CoAJandiceBarovSpells") { }

    bool CanPrepare(Spell* spell, SpellCastTargets const*, AuraEffect const*) override
    {
        Unit* caster = spell->GetCaster();
        if (!IsJandice(caster))
            return true;
        if (spell->GetSpellInfo()->Id == SpellSummonIllusions)
            return false;
        if (spell->IsTriggered())
            return true;
        std::lock_guard<std::mutex> guard(StateLock());
        auto it = States().find(KeyOf(caster->ToCreature()));
        return it == States().end() || !it->second.phaseEnd;
    }
};

void AddCoAJandiceBarovScripts()
{
    new CoAJandiceBarovCreatures();
    new CoAJandiceBarovSpells();
}
