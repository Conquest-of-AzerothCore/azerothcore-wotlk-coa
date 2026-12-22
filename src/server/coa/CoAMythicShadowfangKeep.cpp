#include "CoADungeonTuning.h"
#include "AllCreatureScript.h"
#include "AllSpellScript.h"
#include "CellImpl.h"
#include "CoAMythicExtras.h"
#include "CoAShareDamage.h"
#include "Creature.h"
#include "DungeonModePolicy.h"
#include "GameTime.h"
#include "GridNotifiers.h"
#include "GridNotifiersImpl.h"
#include "LFGMgr.h"
#include "Map.h"
#include "Player.h"
#include "PlayerScript.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "TemporarySummon.h"
#include "UnitScript.h"
#include "WorldPacket.h"
#include <algorithm>
#include <functional>
#include <map>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>


namespace
{
    constexpr uint32 MapShadowfangKeep = 33;
    constexpr uint32 CastTime = 1000;
    constexpr uint32 VoidLinkStart = 30000;
    constexpr uint32 VoidLinkCastTime = 3000;

    enum Npc : uint32
    {
        NpcRethilgore = 3914,
        NpcSilverlaine = 3887,
        NpcSpringvale = 4278,
        NpcOdo = 4279,
        NpcFenrus = 4274,
        NpcNandos = 3927,
        NpcArugal = 4275,
        NpcServant = 9980001,
        NpcPup = 9980002,
    };

    enum SpellId : uint32
    {
        SpellStrangulate = 9985457,
        SpellHiddenStun = 31248,
        SpellWailOfSouls = 9985458,
        SpellArcaneExplosion = 8437,
        SpellJudgement = 54158,
        SpellPiercingScreech = 16576,
        SpellLocated = 64328,
        SpellSonicShock = 38797,
        SpellBite = 17253,
        SpellShadowBite = 9985459,
        SpellShadowBiteMark = 256474,
        SpellNecroticAbsorb = 71951,
        SpellScentOfBlood = 49004,
        SpellScentMark = 24210,
        SpellRavage = 8391,
        SpellVoidLink = 9985462,
        SpellShadowNova = 9985460,
        SpellLinkTether = 257301,
    };

    enum Kit : uint32
    {
        KitWhirlwindCast = 369,
        KitWhirlwindImpact = 437,
        KitArcaneExplosionCast = 1004,
        KitArcaneExplosionImpact = 1005,
        KitJudgementImpact = 10944,
        KitScreechImpact = 550,
        KitRavageImpact = 348,
        KitShadowNovaCast = 6803,
        KitShadowNovaBigCast = 6817,
        KitShadowNovaImpact = 8593,
        KitShadowImpact = 2350,
    };

    using Key = std::pair<uint32, ObjectGuid>;

    Key KeyOf(WorldObject const* object)
    {
        return { object->GetInstanceId(), object->GetGUID() };
    }

    uint32 Now()
    {
        return uint32(GameTime::GetGameTimeMS().count());
    }

    bool IsMythicShadowfang(WorldObject const* object)
    {
        Map const* map = object ? object->GetMap() : nullptr;
        return CoAMythicExtrasEnabled() && map && map->GetId() == MapShadowfangKeep && map->IsDungeon() &&
            map->GetSpawnMode() == DungeonMode::SpawnModeMythic;
    }

    std::vector<Player*> PlayersNear(Creature* source, float range = 100.0f)
    {
        std::vector<Player*> result;
        for (auto const& ref : source->GetMap()->GetPlayers())
        {
            Player* player = ref.GetSource();
            if (player && player->IsAlive() && !player->IsGameMaster() && source->IsWithinDistInMap(player, range))
                result.push_back(player);
        }
        return result;
    }

    bool IsTank(Creature* boss, Player* player)
    {
        return player == boss->GetVictim() || (sLFGMgr->GetRoles(player->GetGUID()) & lfg::PLAYER_ROLE_TANK);
    }

    bool IsHealer(Player* player)
    {
        return (sLFGMgr->GetRoles(player->GetGUID()) & lfg::PLAYER_ROLE_HEALER) || player->HasHealSpec();
    }

    Player* RandomOf(std::vector<Player*> const& players)
    {
        return players.empty() ? nullptr : players[urand(0, players.size() - 1)];
    }

    Player* RandomNonTank(Creature* boss, bool skipHealers)
    {
        std::vector<Player*> all = PlayersNear(boss);
        std::vector<Player*> picks;
        for (Player* player : all)
            if (!IsTank(boss, player) && (!skipHealers || !IsHealer(player)))
                picks.push_back(player);
        if (picks.empty() && skipHealers)
            return RandomNonTank(boss, false);
        if (picks.empty())
            return RandomOf(all);
        return RandomOf(picks);
    }

    void Hit(Unit* source, Unit* target, uint32 spellId, uint32 amount)
    {
        SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId);
        if (!info || !source || !target || !target->IsAlive())
            return;
        SpellNonMeleeDamage damage(source, target, info, info->GetSchoolMask());
        source->CalculateSpellDamageTaken(&damage, int32(amount), info);
        Unit::DealDamageMods(target, damage.damage, &damage.absorb);
        source->SendSpellNonMeleeDamageLog(&damage);
        source->DealSpellDamage(&damage, true);
    }

    void ShareOrHit(Unit* source, Unit* target, uint32 spellId, uint32 amount, float percent)
    {
        if (DungeonSpellDamage::BossSpellHealthScaling())
            CoADamage::Share(source, target, spellId, percent);
        else
            CoADamage::Fixed(source, target, spellId, amount, SPELL_SCHOOL_MASK_NONE,
                CoADamage::FixedDamage::NoTakenBonus);
    }

    Aura* Apply(Unit* source, Unit* target, uint32 spellId, int32 duration)
    {
        Aura* aura = source->AddAura(spellId, target);
        if (aura && duration > 0)
        {
            aura->SetMaxDuration(duration);
            aura->SetDuration(duration);
        }
        return aura;
    }

    void WriteTarget(WorldPacket& data, Unit* target)
    {
        if (target)
        {
            data << uint32(TARGET_FLAG_UNIT);
            data << target->GetPackGUID();
        }
        else
            data << uint32(TARGET_FLAG_NONE);
    }

    void SendCastStart(Unit* caster, uint32 spellId, Unit* target, uint32 castTime)
    {
        WorldPacket data(SMSG_SPELL_START, 40);
        data << caster->GetPackGUID();
        data << caster->GetPackGUID();
        data << uint8(0);
        data << uint32(spellId);
        data << uint32(CAST_FLAG_HAS_TRAJECTORY);
        data << int32(castTime);
        WriteTarget(data, target);
        caster->SendMessageToSet(&data, true);
    }

    void SendCastGo(Unit* caster, uint32 spellId, Unit* target, std::vector<Unit*> const& hits)
    {
        WorldPacket data(SMSG_SPELL_GO, 50 + hits.size() * 8);
        data << caster->GetPackGUID();
        data << caster->GetPackGUID();
        data << uint8(0);
        data << uint32(spellId);
        data << uint32(CAST_FLAG_HAS_TRAJECTORY | CAST_FLAG_NO_GCD);
        data << uint32(Now());
        uint8 const count = uint8(std::min<std::size_t>(hits.size(), 255));
        data << count;
        for (uint8 i = 0; i < count; ++i)
            data << hits[i]->GetGUID();
        data << uint8(0);
        WriteTarget(data, target);
        caster->SendMessageToSet(&data, true);
    }

    void SendCastFailed(Unit* caster, uint32 spellId)
    {
        for (uint16 opcode : { SMSG_SPELL_FAILURE, SMSG_SPELL_FAILED_OTHER })
        {
            WorldPacket data(opcode, 8 + 1 + 4 + 1);
            data << caster->GetPackGUID();
            data << uint8(0);
            data << uint32(spellId);
            data << uint8(SPELL_FAILED_INTERRUPTED);
            caster->SendMessageToSet(&data, true);
        }
    }

    struct Dot
    {
        ObjectGuid target;
        uint32 spell = 0;
        uint32 amount = 0;
        uint32 next = 0;
        uint8 left = 0;
    };

    struct SlowedWolf
    {
        ObjectGuid guid;
        float rate = 1.0f;
    };

    struct BossState;
    using Finish = std::function<void(Creature*, BossState&, Unit*)>;

    struct BossState
    {
        uint32 start = 0;
        uint32 first = 0;
        uint32 second = 0;
        bool once = false;
        bool twice = false;
        std::vector<Dot> dots;
        ObjectGuid grasp;
        uint32 graspEnd = 0;
        std::vector<ObjectGuid> summons;
        std::vector<SlowedWolf> slowed;
        uint32 slowEnd = 0;
        ObjectGuid chaseTarget;
        uint32 chaseHit = 0;
        uint32 ravageAt = 0;
        uint8 ravageHits = 0;
        uint32 ravageNext = 0;
        ObjectGuid scented;
        ObjectGuid link;
        uint32 linkEnd = 0;
        uint32 linkPool = 0;
        float lastX = 0.0f;
        float lastY = 0.0f;
        bool havePosition = false;
        bool novaPending = false;
        uint32 castEnd = 0;
        uint32 castSpell = 0;
        ObjectGuid castTarget;
        bool castInterruptible = false;
        Finish castFinish;
    };

    struct MinionState
    {
        Key owner;
        ObjectGuid target;
        uint32 nextMove = 0;
        uint32 nextPulse = 0;
        uint32 hitAt = 0;
        bool done = false;
    };

    std::map<Key, BossState> Bosses;
    std::map<Key, MinionState> Minions;
    std::unordered_map<ObjectGuid, std::pair<Key, uint32>> Located;
    std::unordered_set<ObjectGuid> LocatedPops;

    bool Due(uint32 at)
    {
        return at && Now() >= at;
    }

    bool Casting(BossState const& state)
    {
        return state.castEnd != 0;
    }

    bool VoidLinkDue(BossState const& state)
    {
        return !state.once && Now() >= state.start + VoidLinkStart;
    }

    void Begin(Creature* boss, BossState& state, uint32 spellId, Unit* target, bool interruptible, Finish finish,
        uint32 castTime = CastTime)
    {
        SendCastStart(boss, spellId, target, castTime);
        state.castSpell = spellId;
        state.castTarget = target ? target->GetGUID() : ObjectGuid::Empty;
        state.castEnd = Now() + castTime;
        state.castInterruptible = interruptible;
        state.castFinish = std::move(finish);
    }

    void RunCast(Creature* boss, BossState& state)
    {
        if (!Due(state.castEnd))
            return;
        state.castEnd = 0;
        Finish finish = std::move(state.castFinish);
        state.castFinish = nullptr;
        Unit* target = state.castTarget ? ObjectAccessor::GetUnit(*boss, state.castTarget) : nullptr;
        if (finish)
            finish(boss, state, target);
    }

    bool Interrupt(Creature* boss, BossState& state)
    {
        if (!state.castEnd || !state.castInterruptible)
            return false;
        SendCastFailed(boss, state.castSpell);
        state.castEnd = 0;
        state.castFinish = nullptr;
        return true;
    }

    std::vector<Unit*> AsUnits(std::vector<Player*> const& players)
    {
        return std::vector<Unit*>(players.begin(), players.end());
    }

    void RunDots(Creature* boss, BossState& state)
    {
        for (Dot& dot : state.dots)
        {
            if (!dot.left || Now() < dot.next)
                continue;
            if (Unit* target = ObjectAccessor::GetUnit(*boss, dot.target))
                Hit(boss, target, dot.spell, dot.amount);
            --dot.left;
            dot.next += 1000;
        }
        state.dots.erase(std::remove_if(state.dots.begin(), state.dots.end(), [](Dot const& dot) { return !dot.left; }),
            state.dots.end());
    }

    void AddDot(BossState& state, Unit* target, uint32 spell, uint32 amount, uint8 ticks)
    {
        state.dots.push_back({ target->GetGUID(), spell, amount, Now() + 1000, ticks });
    }

    void Cleanup(Creature* boss, BossState& state)
    {
        for (ObjectGuid const& guid : state.summons)
            if (Creature* summon = ObjectAccessor::GetCreature(*boss, guid))
                summon->DespawnOrUnsummon();
        for (SlowedWolf const& wolf : state.slowed)
            if (Creature* creature = ObjectAccessor::GetCreature(*boss, wolf.guid))
                creature->SetSpeed(MOVE_RUN, wolf.rate);
        if (Player* player = ObjectAccessor::GetPlayer(*boss, state.grasp))
        {
            player->RemoveAurasDueToSpell(SpellStrangulate);
            player->RemoveAurasDueToSpell(SpellHiddenStun);
        }
        Key const key = KeyOf(boss);
        for (auto it = Located.begin(); it != Located.end();)
            it = it->second.first == key ? Located.erase(it) : std::next(it);
        for (auto it = Minions.begin(); it != Minions.end();)
            it = it->second.owner == key ? Minions.erase(it) : std::next(it);
    }

    void DropScentThreat(Creature* boss, BossState& state)
    {
        Unit* target = state.scented ? ObjectAccessor::GetUnit(*boss, state.scented) : nullptr;
        state.scented.Clear();
        if (!target)
            return;
        for (SlowedWolf const& entry : state.slowed)
            if (Creature* wolf = ObjectAccessor::GetCreature(*boss, entry.guid); wolf && wolf->IsAlive())
                wolf->AddThreat(target, -1000000.0f);
    }

    void UpdateRethilgore(Creature* boss, BossState& state)
    {
        if (!state.first)
            state.first = state.start + 8000;
        if (Due(state.first) && !Casting(state))
        {
            state.first = Now() + 22000;
            if (Player* target = RandomNonTank(boss, true))
            {
                boss->TextEmote("Rethilgore reaches for " + target->GetName() + "!", target, true);
                Begin(boss, state, SpellStrangulate, target, false, [](Creature* boss, BossState& state, Unit* unit)
                {
                    Player* target = unit ? unit->ToPlayer() : nullptr;
                    if (!target || !target->IsAlive())
                        return;
                    SendCastGo(boss, SpellStrangulate, target, { target });
                    target->SetHealth(std::max<uint32>(1,
                        std::min<uint32>(target->GetHealth(), target->CountPctFromMaxHealth(10))));
                    Apply(boss, target, SpellStrangulate, 10000);
                    Apply(boss, target, SpellHiddenStun, 10000);
                    state.grasp = target->GetGUID();
                    state.graspEnd = Now() + 10000;
                });
            }
        }
        if (!state.grasp)
            return;
        Player* target = ObjectAccessor::GetPlayer(*boss, state.grasp);
        if (!target || !target->IsAlive() || target->GetHealthPct() >= 90.0f || Now() >= state.graspEnd)
        {
            if (target)
            {
                target->RemoveAurasDueToSpell(SpellStrangulate);
                target->RemoveAurasDueToSpell(SpellHiddenStun);
            }
            state.grasp.Clear();
        }
    }

    uint32 LiveServants(Creature* boss)
    {
        std::list<Creature*> found;
        boss->GetCreatureListWithEntryInGrid(found, NpcServant, 200.0f);
        return uint32(std::count_if(found.begin(), found.end(), [](Creature* c) { return c->IsAlive(); }));
    }

    void UpdateSilverlaine(Creature* boss, BossState& state)
    {
        if (state.once || Casting(state) || boss->GetHealthPct() > 30.0f)
            return;
        state.once = true;
        boss->TextEmote("Baron Silverlaine calls upon the wail of his ancestors!", nullptr, true);
        Begin(boss, state, SpellWailOfSouls, nullptr, false, [](Creature* boss, BossState& state, Unit*)
        {
            SendCastGo(boss, SpellWailOfSouls, nullptr, {});
            std::vector<Player*> picks;
            for (Player* player : PlayersNear(boss))
                if (!IsTank(boss, player))
                    picks.push_back(player);
            if (picks.empty())
                picks = PlayersNear(boss);
            uint32 const alive = LiveServants(boss);
            for (uint8 i = 0; i < 2 && alive + i < 2; ++i)
            {
                Position pos = boss->GetFirstCollisionPosition(21.0f, i ? 1.5f : -1.5f);
                TempSummon* servant = boss->SummonCreature(NpcServant, pos.GetPositionX(), pos.GetPositionY(),
                    pos.GetPositionZ(), boss->GetOrientation(), TEMPSUMMON_MANUAL_DESPAWN);
                if (!servant)
                    continue;
                servant->SetMaxHealth(40000);
                servant->SetFullHealth();
                servant->SetReactState(REACT_PASSIVE);
                servant->SetSpeed(MOVE_WALK, 0.2f);
                servant->SetSpeed(MOVE_RUN, 0.2f);
                MinionState minion;
                minion.owner = KeyOf(boss);
                if (!picks.empty())
                    minion.target = picks[i % picks.size()]->GetGUID();
                minion.nextPulse = Now() + 2000;
                Minions[KeyOf(servant)] = minion;
                state.summons.push_back(servant->GetGUID());
            }
        });
    }

    void UpdateSpringvale(Creature* boss, BossState& state)
    {
        if (!state.first)
            state.first = state.start + 6000;
        if (!Due(state.first) || Casting(state) || boss->HasAuraType(SPELL_AURA_SCHOOL_IMMUNITY))
            return;
        state.first = Now() + 18000;
        boss->TextEmote("Commander Springvale raises his hammer for an unending judgement!", nullptr, true);
        Begin(boss, state, SpellJudgement, nullptr, false, [](Creature* boss, BossState&, Unit*)
        {
            std::vector<Player*> players = PlayersNear(boss);
            SendCastGo(boss, SpellJudgement, nullptr, AsUnits(players));
            for (Player* player : players)
            {
                float const distance = std::min(50.0f, boss->GetExactDist(player));
                player->SendPlaySpellVisual(KitJudgementImpact);
                float const amount = 1534.0f + 1497.0f * distance / 50.0f;
                ShareOrHit(boss, player, SpellJudgement, uint32(amount), CoADamage::BaselineShare(amount) - 5.0f);
            }
        });
    }

    void UpdateOdo(Creature* boss, BossState& state)
    {
        if (!state.first)
            state.first = state.start + 6000;
        if (Due(state.first) && !Casting(state))
        {
            state.first = Now() + 20000;
            boss->TextEmote("Odo the Blindwatcher draws breath for a piercing shriek!", nullptr, true);
            Begin(boss, state, SpellPiercingScreech, nullptr, true, [](Creature* boss, BossState&, Unit*)
            {
                std::vector<Player*> players = PlayersNear(boss);
                SendCastGo(boss, SpellPiercingScreech, nullptr, AsUnits(players));
                for (Player* player : players)
                {
                    player->SendPlaySpellVisual(KitScreechImpact);
                    ShareOrHit(boss, player, SpellPiercingScreech, 1534, 25.0f);
                    Apply(boss, player, SpellLocated, 2000);
                    Located[player->GetGUID()] = { KeyOf(boss), Now() + 2000 };
                }
            });
        }
        Key const key = KeyOf(boss);
        for (auto it = LocatedPops.begin(); it != LocatedPops.end();)
        {
            auto located = Located.find(*it);
            if (located == Located.end() || located->second.first != key)
            {
                it = located == Located.end() ? LocatedPops.erase(it) : std::next(it);
                continue;
            }
            if (Player* player = ObjectAccessor::GetPlayer(*boss, *it))
            {
                player->RemoveAurasDueToSpell(SpellLocated);
                player->SendPlaySpellVisual(KitArcaneExplosionImpact);
                Hit(boss, player, SpellSonicShock, 1031);
            }
            Located.erase(located);
            it = LocatedPops.erase(it);
        }
        for (auto it = Located.begin(); it != Located.end();)
            it = it->second.first == key && Now() >= it->second.second ? Located.erase(it) : std::next(it);
    }

    void UpdateFenrus(Creature* boss, BossState& state)
    {
        if (!state.first)
        {
            state.first = state.start + 5000;
            state.second = state.start + 8000;
        }
        if (Due(state.first))
        {
            state.first = Now() + 5000;
            Player* lowest = nullptr;
            for (Player* player : PlayersNear(boss))
                if (!lowest || player->GetHealthPct() < lowest->GetHealthPct())
                    lowest = player;
            if (lowest)
            {
                TempSummon* pup = boss->SummonCreature(NpcPup, boss->GetPositionX(), boss->GetPositionY(),
                    boss->GetPositionZ(), boss->GetOrientation(), TEMPSUMMON_TIMED_DESPAWN, 8000);
                if (pup)
                {
                    pup->SetReactState(REACT_PASSIVE);
                    pup->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
                    pup->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
                    pup->GetMotionMaster()->MoveCharge(lowest->GetPositionX(), lowest->GetPositionY(),
                        lowest->GetPositionZ());
                    MinionState minion;
                    minion.owner = KeyOf(boss);
                    minion.target = lowest->GetGUID();
                    minion.hitAt = Now() + uint32(pup->GetExactDist(lowest) / SPEED_CHARGE * 1000.0f) + 200;
                    Minions[KeyOf(pup)] = minion;
                    state.summons.push_back(pup->GetGUID());
                }
            }
        }
        if (Due(state.second) && !Casting(state))
        {
            state.second = Now() + 15000;
            Player* target = nullptr;
            for (Player* player : PlayersNear(boss))
                if (IsHealer(player))
                    target = player;
            if (!target)
                target = RandomNonTank(boss, false);
            if (target)
            {
                boss->TextEmote("Fenrus fixes his eyes on " + target->GetName() + "!", target, true);
                Begin(boss, state, SpellShadowBite, target, false, [](Creature* boss, BossState& state, Unit* unit)
                {
                    Player* target = unit ? unit->ToPlayer() : nullptr;
                    if (!target || !target->IsAlive())
                        return;
                    SendCastGo(boss, SpellShadowBite, target, { target });
                    boss->GetMotionMaster()->MoveCharge(target->GetPositionX(), target->GetPositionY(),
                        target->GetPositionZ());
                    state.chaseTarget = target->GetGUID();
                    state.chaseHit = Now() + uint32(boss->GetExactDist(target) / SPEED_CHARGE * 1000.0f) + 150;
                });
            }
        }
        if (Due(state.chaseHit))
        {
            state.chaseHit = 0;
            Player* target = ObjectAccessor::GetPlayer(*boss, state.chaseTarget);
            if (target && target->IsAlive())
            {
                target->SendPlaySpellVisual(KitRavageImpact);
                Apply(boss, target, SpellHiddenStun, 1000);
                Apply(boss, target, SpellShadowBiteMark, 3000);
                if (Aura* absorb = Apply(boss, target, SpellNecroticAbsorb, 15000))
                    if (AuraEffect* effect = absorb->GetEffect(EFFECT_1))
                        effect->ChangeAmount(800);
                AddDot(state, target, SpellShadowBite, 591, 3);
            }
        }
        RunDots(boss, state);
    }

    std::vector<Creature*> Wolves(Creature* boss)
    {
        std::vector<Creature*> result;
        for (uint32 entry : { 3861u, 3862u, 3863u })
        {
            std::list<Creature*> found;
            boss->GetCreatureListWithEntryInGrid(found, entry, 60.0f);
            for (Creature* wolf : found)
                if (wolf->IsAlive())
                    result.push_back(wolf);
        }
        return result;
    }

    void UpdateNandos(Creature* boss, BossState& state)
    {
        if (!state.first)
            state.first = state.start + 4000;
        if (Due(state.first) && !Casting(state))
        {
            state.first = Now() + 12000;
            if (Player* target = RandomNonTank(boss, false))
            {
                boss->TextEmote("Wolf Master Nandos sniffs out " + target->GetName() + "!", target, true);
                Begin(boss, state, SpellScentOfBlood, target, false, [](Creature* boss, BossState& state, Unit* unit)
                {
                    Player* target = unit ? unit->ToPlayer() : nullptr;
                    if (!target || !target->IsAlive())
                        return;
                    SendCastGo(boss, SpellScentOfBlood, target, { target });
                    Apply(boss, target, SpellScentMark, 10000);
                    DropScentThreat(boss, state);
                    state.scented = target->GetGUID();
                    for (Creature* wolf : Wolves(boss))
                    {
                        auto known = std::find_if(state.slowed.begin(), state.slowed.end(),
                            [wolf](SlowedWolf const& s) { return s.guid == wolf->GetGUID(); });
                        float rate = wolf->GetSpeedRate(MOVE_RUN);
                        if (known == state.slowed.end())
                            state.slowed.push_back({ wolf->GetGUID(), rate });
                        else
                            rate = known->rate;
                        wolf->SetSpeed(MOVE_RUN, std::max(0.1f, rate) * 0.5f);
                        wolf->SetInCombatWith(target);
                        wolf->AddThreat(target, 1000000.0f);
                        if (wolf->AI())
                            wolf->AI()->AttackStart(target);
                    }
                    state.slowEnd = Now() + 10000;
                    if (!state.ravageAt)
                        state.ravageAt = Now() + 10000;
                });
            }
        }
        if (Due(state.slowEnd))
        {
            state.slowEnd = 0;
            DropScentThreat(boss, state);
            for (SlowedWolf const& entry : state.slowed)
                if (Creature* wolf = ObjectAccessor::GetCreature(*boss, entry.guid))
                    wolf->SetSpeed(MOVE_RUN, entry.rate);
            state.slowed.clear();
        }
        if (Due(state.ravageAt) && !Casting(state))
        {
            state.ravageAt = 0;
            if (Player* target = RandomOf(PlayersNear(boss, 40.0f)))
            {
                boss->TextEmote("Wolf Master Nandos crouches to pounce on " + target->GetName() + "!", target, true);
                Begin(boss, state, SpellRavage, target, false, [](Creature* boss, BossState& state, Unit* unit)
                {
                    Player* target = unit ? unit->ToPlayer() : nullptr;
                    if (!target || !target->IsAlive())
                        return;
                    SendCastGo(boss, SpellRavage, target, { target });
                    boss->GetMotionMaster()->MoveCharge(target->GetPositionX(), target->GetPositionY(),
                        target->GetPositionZ());
                    state.chaseTarget = target->GetGUID();
                    state.ravageNext = Now() + uint32(boss->GetExactDist(target) / SPEED_CHARGE * 1000.0f) + 150;
                    state.ravageHits = 4;
                });
            }
        }
        if (state.ravageHits && Due(state.ravageNext))
        {
            Player* target = ObjectAccessor::GetPlayer(*boss, state.chaseTarget);
            if (!target || !target->IsAlive())
                state.ravageHits = 0;
            else
            {
                if (state.ravageHits == 4)
                    Apply(boss, target, SpellRavage, 3000);
                target->SendPlaySpellVisual(KitRavageImpact);
                Hit(boss, target, SpellRavage, 1031);
                --state.ravageHits;
                state.ravageNext = Now() + 1000;
            }
        }
    }

    void UpdateArugal(Creature* boss, BossState& state)
    {
        if (state.havePosition && boss->GetExactDist2d(state.lastX, state.lastY) > 15.0f)
            state.novaPending = true;
        state.lastX = boss->GetPositionX();
        state.lastY = boss->GetPositionY();
        state.havePosition = true;
        if (state.novaPending && !Casting(state))
        {
            state.novaPending = false;
            boss->TextEmote("Archmage Arugal gathers void energy!", nullptr, true);
            Begin(boss, state, SpellShadowNova, nullptr, false, [](Creature* boss, BossState&, Unit*)
            {
                std::vector<Player*> players = PlayersNear(boss);
                SendCastGo(boss, SpellShadowNova, nullptr, AsUnits(players));
                boss->SendPlaySpellVisual(KitShadowNovaCast);
                boss->SendPlaySpellVisual(KitShadowNovaBigCast);
                for (Player* player : players)
                {
                    player->SendPlaySpellVisual(KitShadowImpact);
                    player->SendPlaySpellVisual(KitShadowNovaImpact);
                    ShareOrHit(boss, player, SpellShadowNova, 2058, 35.0f);
                }
            });
        }
        if (VoidLinkDue(state) && !Casting(state) && !boss->HasUnitState(UNIT_STATE_CASTING))
        {
            if (Player* target = RandomOf(PlayersNear(boss)))
            {
                state.once = true;
                boss->TextEmote("Archmage Arugal begins to bind his essence to " + target->GetName() + "!", target,
                    true);
                Begin(boss, state, SpellVoidLink, target, false, [](Creature* boss, BossState& state, Unit* unit)
                {
                    Player* target = unit ? unit->ToPlayer() : nullptr;
                    if (!target || !target->IsAlive())
                    {
                        state.once = false;
                        return;
                    }
                    SendCastGo(boss, SpellVoidLink, target, { target });
                    Apply(boss, target, SpellVoidLink, 5000);
                    Apply(boss, target, SpellLinkTether, 5000);
                    boss->TextEmote("Arugal's void link binds " + target->GetName()
                        + "! Damage to Arugal now hurts them too.", target, true);
                    state.link = target->GetGUID();
                    state.linkEnd = Now() + 5000;
                }, VoidLinkCastTime);
            }
        }
        if (state.linkEnd)
        {
            Player* target = ObjectAccessor::GetPlayer(*boss, state.link);
            if (state.linkPool && target && target->IsAlive())
                Hit(boss, target, SpellVoidLink, state.linkPool);
            state.linkPool = 0;
            if (Now() >= state.linkEnd)
            {
                state.linkEnd = 0;
                if (target)
                    target->RemoveAurasDueToSpell(SpellLinkTether);
                state.link.Clear();
            }
        }
    }

    Creature* OwnerOf(Creature* minion, MinionState const& state)
    {
        Creature* owner = ObjectAccessor::GetCreature(*minion, state.owner.second);
        return owner && owner->GetInstanceId() == state.owner.first ? owner : nullptr;
    }

    void UpdateServant(Creature* servant, MinionState& minion)
    {
        Creature* owner = OwnerOf(servant, minion);
        if (!owner || !owner->IsAlive() || !owner->IsInCombat() || !servant->IsAlive())
        {
            servant->DespawnOrUnsummon();
            minion.done = true;
            return;
        }
        Player* target = ObjectAccessor::GetPlayer(*servant, minion.target);
        if (!target || !target->IsAlive())
        {
            std::vector<Player*> picks;
            for (Player* player : PlayersNear(owner))
                if (!IsTank(owner, player))
                    picks.push_back(player);
            target = RandomOf(picks);
            minion.target = target ? target->GetGUID() : ObjectGuid::Empty;
        }
        if (target)
        {
            if (servant->GetExactDist(target) <= 1.5f)
            {
                if (DungeonTuning::UseHealChecks(owner->GetMap()))
                    Hit(owner, target, SpellWailOfSouls, target->CountPctFromMaxHealth(120));
                else
                    Unit::DealDamage(servant, target, target->GetHealth());
                servant->KillSelf();
                minion.done = true;
                return;
            }
            if (Now() >= minion.nextMove)
            {
                minion.nextMove = Now() + 500;
                servant->GetMotionMaster()->MovePoint(1, target->GetPositionX(), target->GetPositionY(),
                    target->GetPositionZ());
            }
        }
        if (Due(minion.nextPulse))
        {
            minion.nextPulse = Now() + 2000;
            servant->SendPlaySpellVisual(KitArcaneExplosionCast);
            for (Player* player : PlayersNear(owner))
            {
                player->SendPlaySpellVisual(KitArcaneExplosionImpact);
                Hit(servant, player, SpellArcaneExplosion, 258);
            }
        }
    }

    void UpdatePup(Creature* pup, MinionState& minion)
    {
        if (!Due(minion.hitAt))
            return;
        minion.hitAt = 0;
        if (Player* target = ObjectAccessor::GetPlayer(*pup, minion.target))
        {
            target->SendPlaySpellVisual(KitRavageImpact);
            Hit(pup, target, SpellBite, 1696);
        }
        pup->DespawnOrUnsummon(1000ms);
        minion.done = true;
    }
}

class CoAMythicShadowfangKeepCreatures final : public AllCreatureScript
{
public:
    CoAMythicShadowfangKeepCreatures() : AllCreatureScript("CoAMythicShadowfangKeepCreatures") { }

    void OnAllCreatureUpdate(Creature* creature, uint32) override
    {
        Map const* map = creature->GetMap();
        if (!map || map->GetId() != MapShadowfangKeep || !map->IsDungeon())
            return;
        std::lock_guard<std::recursive_mutex> guard(CoAMythicExtrasLock());
        uint32 const entry = creature->GetEntry();
        if (entry == NpcServant || entry == NpcPup)
        {
            if (!IsMythicShadowfang(creature))
                return;
            auto it = Minions.find(KeyOf(creature));
            if (it == Minions.end())
            {
                if (entry == NpcServant && creature->IsAlive())
                    creature->DespawnOrUnsummon();
                return;
            }
            if (!it->second.done)
            {
                if (entry == NpcServant)
                    UpdateServant(creature, it->second);
                else
                    UpdatePup(creature, it->second);
            }
            if (it->second.done)
                Minions.erase(it);
            return;
        }
        switch (entry)
        {
            case NpcRethilgore: case NpcSilverlaine: case NpcSpringvale:
            case NpcOdo: case NpcFenrus: case NpcNandos: case NpcArugal:
                break;
            default:
                return;
        }
        auto it = Bosses.find(KeyOf(creature));
        if (!IsMythicShadowfang(creature) || !creature->IsAlive() || !creature->IsInCombat())
        {
            if (it != Bosses.end())
            {
                Cleanup(creature, it->second);
                Bosses.erase(it);
            }
            return;
        }
        if (it == Bosses.end())
        {
            it = Bosses.emplace(KeyOf(creature), BossState()).first;
            it->second.start = Now();
        }
        BossState& state = it->second;
        RunCast(creature, state);
        switch (entry)
        {
            case NpcRethilgore: UpdateRethilgore(creature, state); break;
            case NpcSilverlaine: UpdateSilverlaine(creature, state); break;
            case NpcSpringvale: UpdateSpringvale(creature, state); break;
            case NpcOdo: UpdateOdo(creature, state); break;
            case NpcFenrus: UpdateFenrus(creature, state); break;
            case NpcNandos: UpdateNandos(creature, state); break;
            case NpcArugal: UpdateArugal(creature, state); break;
            default: break;
        }
    }
};

class CoAMythicShadowfangKeepSpells final : public AllSpellScript
{
public:
    CoAMythicShadowfangKeepSpells() : AllSpellScript("CoAMythicShadowfangKeepSpells",
        { ALLSPELLHOOK_CAN_PREPARE, ALLSPELLHOOK_ON_HIT_RESULT }) { }

    bool CanPrepare(Spell* spell, SpellCastTargets const*, AuraEffect const*) override
    {
        Unit* caster = spell ? spell->GetCaster() : nullptr;
        if (!caster || spell->IsTriggered() || caster->GetEntry() != NpcArugal || !IsMythicShadowfang(caster))
            return true;
        std::lock_guard<std::recursive_mutex> guard(CoAMythicExtrasLock());
        auto it = Bosses.find(KeyOf(caster));
        if (it == Bosses.end())
            return true;
        BossState const& state = it->second;
        return !VoidLinkDue(state) && !(Casting(state) && state.castSpell == SpellVoidLink);
    }

    void OnSpellHitResult(Spell* spell, Unit* target, uint8 missInfo, uint32, uint32, bool) override
    {
        if (!spell || !target || target->GetEntry() != NpcOdo || !IsMythicShadowfang(target)
            || !spell->GetSpellInfo()->HasEffect(SPELL_EFFECT_INTERRUPT_CAST)
            || (missInfo != SPELL_MISS_NONE && missInfo != SPELL_MISS_IMMUNE && missInfo != SPELL_MISS_IMMUNE2))
            return;
        Creature* boss = target->ToCreature();
        Unit* caster = spell->GetCaster();
        Unit* credit = caster ? caster->GetCharmerOrOwnerOrSelf() : nullptr;
        if (!boss || !credit || !credit->IsPlayer())
            return;
        {
            std::lock_guard<std::recursive_mutex> guard(CoAMythicExtrasLock());
            auto it = Bosses.find(KeyOf(boss));
            if (it == Bosses.end() || !Interrupt(boss, it->second))
                return;
        }

        boss->TextEmote(credit->GetName() + " interrupts " + boss->GetName() + "!", credit, false);
        auto const& targets = *spell->GetUniqueTargetInfo();
        auto const hit = std::ranges::find(targets, boss->GetGUID(), &TargetInfo::targetGUID);
        if (hit == targets.end() || !hit->interruptedNativeCast)
            sScriptMgr->OnSpellSuccessfulInterrupt(spell, boss);
    }
};

class CoAMythicShadowfangKeepUnits final : public UnitScript
{
public:
    CoAMythicShadowfangKeepUnits() : UnitScript("CoAMythicShadowfangKeepUnits", true, { UNITHOOK_ON_DAMAGE }) { }

    void OnDamage(Unit*, Unit* victim, uint32& damage) override
    {
        if (!victim || !damage || victim->GetEntry() != NpcArugal || !victim->ToCreature()
            || !IsMythicShadowfang(victim))
            return;
        std::lock_guard<std::recursive_mutex> guard(CoAMythicExtrasLock());
        auto it = Bosses.find(KeyOf(victim));
        if (it != Bosses.end() && it->second.linkEnd && Now() < it->second.linkEnd && it->second.link)
            it->second.linkPool += damage * 3 / 10;
    }
};

class CoAMythicShadowfangKeepPlayers final : public PlayerScript
{
public:
    CoAMythicShadowfangKeepPlayers() : PlayerScript("CoAMythicShadowfangKeepPlayers", { PLAYERHOOK_ON_SPELL_CAST }) { }

    void OnPlayerSpellCast(Player* player, Spell* spell, bool) override
    {
        if (!player || !spell || spell->IsTriggered() || player->GetMapId() != MapShadowfangKeep)
            return;
        std::lock_guard<std::recursive_mutex> guard(CoAMythicExtrasLock());
        if (Located.empty())
            return;
        auto it = Located.find(player->GetGUID());
        if (it != Located.end() && Now() < it->second.second)
            LocatedPops.insert(player->GetGUID());
    }
};

class spell_coa_sfk_wrath_of_arugal : public SpellScript
{
    PrepareSpellScript(spell_coa_sfk_wrath_of_arugal);

    void RememberRoll(SpellEffIndex)
    {
        _roll = uint32(std::max(0, GetEffectValue()));
    }

    void SpreadDamage()
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (!caster || !target || GetHitDamage() <= 0 || !DungeonSpellDamage::BossSpellHealthScaling()
            || caster->GetMap()->GetSpawnMode() != DungeonMode::SpawnModeMythic)
            return;
        SetHitDamage(0);
        CoADamage::Spread(caster, target, GetSpellInfo()->Id, _roll);
    }

    uint32 _roll = 0;

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(
            spell_coa_sfk_wrath_of_arugal::RememberRoll, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
        OnHit += SpellHitFn(spell_coa_sfk_wrath_of_arugal::SpreadDamage);
    }
};

void AddCoAMythicShadowfangKeepScripts()
{
    RegisterSpellScript(spell_coa_sfk_wrath_of_arugal);
    new CoAMythicShadowfangKeepCreatures();
    new CoAMythicShadowfangKeepSpells();
    new CoAMythicShadowfangKeepUnits();
    new CoAMythicShadowfangKeepPlayers();
}
