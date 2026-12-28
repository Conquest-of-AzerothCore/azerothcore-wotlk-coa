#include "AzzarFaireShadowEyeSession.h"
#include "Chat.h"
#include "Creature.h"
#include "DBCStores.h"
#include "Group.h"
#include "Log.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "Random.h"
#include "ScriptedGossip.h"
#include "TemporarySummon.h"
#include "WorldSession.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <list>
#include <mutex>
#include <utility>

namespace AzzarFaire::ShadowEye
{
    namespace
    {
        std::string const VoidTag = "|cffb070ff[VOID]|r ";
        std::string const EventTag = "|cffff8000Azzar Event:|r ";
        std::string const Red = "|cffff2020";
        std::string const ArchaeologistFailed = VoidTag +
            "Could not make you an archaeologist: click the dwarf to take over.";
        constexpr uint32 ActionExit = 20;

        std::mutex HomesLock;
        std::unordered_map<ObjectGuid, WorldLocation> Homes;

        void RememberHome(Player* player)
        {
            if (player->GetMapId() == MapId)
                return;

            std::lock_guard<std::mutex> guard(HomesLock);
            Homes[player->GetGUID()] = WorldLocation(player->GetMapId(), player->GetPosition());
        }

        void ForgetHome(ObjectGuid guid)
        {
            std::lock_guard<std::mutex> guard(HomesLock);
            Homes.erase(guid);
        }

        std::optional<WorldLocation> TakeHome(ObjectGuid guid)
        {
            std::lock_guard<std::mutex> guard(HomesLock);
            auto const found = Homes.find(guid);
            if (found == Homes.end())
                return std::nullopt;

            WorldLocation const home = found->second;
            Homes.erase(found);
            return home;
        }

        Point PointOf(WorldObject const* object)
        {
            return { object->GetPositionX(), object->GetPositionY(), object->GetPositionZ() };
        }

        float RandomUnit()
        {
            return float(rand_norm());
        }

        float RandomAngle()
        {
            return RandomUnit() * TwoPi;
        }

        Point RandomSpot(float radiusMin, float radiusMax, float z)
        {
            return Polar(radiusMin + RandomUnit() * (radiusMax - radiusMin), RandomAngle(), z);
        }

        std::vector<Player*> Joiners(Player* starter)
        {
            std::vector<Player*> joiners = { starter };
            Group* group = starter->GetGroup();
            if (!group)
                return joiners;

            for (GroupReference* reference = group->GetFirstMember(); reference; reference = reference->next())
            {
                Player* member = reference->GetSource();
                if (joiners.size() >= MaxPlayers)
                    break;
                if (!member || member == starter || !member->IsInWorld() || !member->IsAlive())
                    continue;
                if (member->GetMapId() != starter->GetMapId() || !member->IsWithinDistInMap(starter, JoinRange))
                    continue;
                joiners.push_back(member);
            }
            return joiners;
        }

        void TeleportHome(Player* player, std::optional<WorldLocation> const& home)
        {
            if (home && player->TeleportTo(home->GetMapId(), home->GetPositionX(), home->GetPositionY(),
                home->GetPositionZ(), home->GetOrientation()))
                return;
            SendHome(player);
        }
    }

    Session::Session(InstanceMap* map, PendingStart start) : _map(map), _start(std::move(start))
    {
        uint8 slot = 0;
        for (auto const& [guid, name] : _start.members)
        {
            Member member;
            member.guid = guid;
            member.name = name;
            member.slot = ++slot;
            member.home = TakeHome(guid);
            _members.push_back(std::move(member));
        }
    }

    Session::Member* Session::FindMember(ObjectGuid player)
    {
        auto const found = std::ranges::find(_members, player, &Member::guid);
        return found == _members.end() ? nullptr : &*found;
    }

    Session::Member const* Session::FindMember(ObjectGuid player) const
    {
        auto const found = std::ranges::find(_members, player, &Member::guid);
        return found == _members.end() ? nullptr : &*found;
    }

    Player* Session::GetPlayer(Member const& member) const
    {
        Player* player = ObjectAccessor::GetPlayer(_map, member.guid);
        return player && player->IsInWorld() && player->GetMap() == _map ? player : nullptr;
    }

    Creature* Session::GetCreature(ObjectGuid guid) const
    {
        return guid ? _map->GetCreature(guid) : nullptr;
    }

    Player* Session::Anchor() const
    {
        for (Member const& member : _members)
            if (Player* player = GetPlayer(member))
                return player;
        return nullptr;
    }

    bool Session::IsMember(ObjectGuid player) const
    {
        return FindMember(player) != nullptr;
    }

    bool Session::IsReady(ObjectGuid player) const
    {
        Member const* member = FindMember(player);
        return member && member->ready;
    }

    uint32 Session::PresentCount() const
    {
        return uint32(std::ranges::count(_members, true, &Member::present));
    }

    uint32 Session::Total() const
    {
        std::vector<uint32> scores;
        for (Member const& member : _members)
            scores.push_back(member.score);
        return TeamTotal(scores);
    }

    std::vector<Session::Runner> Session::Runners()
    {
        std::vector<Runner> runners;
        for (Member& member : _members)
        {
            if (member.down || member.out)
                continue;
            if (Player* player = GetPlayer(member))
                runners.push_back({ &member, player, PointOf(player), player->GetOrientation() });
        }
        return runners;
    }

    std::optional<Session::Runner> Session::RandomRunner()
    {
        std::vector<Runner> const runners = Runners();
        if (runners.empty())
            return std::nullopt;
        return runners[urand(0, uint32(runners.size()) - 1)];
    }

    void Session::Tell(std::string const& text, std::optional<std::string> center) const
    {
        for (Member const& member : _members)
            if (Player* player = GetPlayer(member))
            {
                ChatHandler(player->GetSession()).SendSysMessage(text);
                if (center)
                    player->GetSession()->SendAreaTriggerMessage(*center);
            }
    }

    void Session::TellCentered(std::string const& text) const
    {
        Tell(text, text);
    }

    void Session::Count(Player* player, uint32 credit, uint32 amount) const
    {
        if (player)
            player->UpdateAchievementCriteria(ACHIEVEMENT_CRITERIA_TYPE_KILL_CREATURE, credit, amount);
    }

    void Session::Award(Player* player, uint32 achievement) const
    {
        if (!player || player->HasAchieved(achievement))
            return;
        if (AchievementEntry const* entry = sAchievementStore.LookupEntry(achievement))
            player->CompletedAchievement(entry);
    }

    void Session::Music(Player* player, uint32 musicId) const
    {
        if (player)
            player->PlayDirectMusic(musicId, player);
    }

    Creature* Session::Summon(uint32 entry, Point at, float orientation, uint32 lifeMs)
    {
        return InSessionPhase(_map->SummonCreature(entry, Position(at.x, at.y, at.z, orientation), nullptr, lifeMs));
    }

    Creature* Session::SummonHelper(uint32 entry, Point at, uint32 lifeMs, uint32 aura)
    {
        Creature* helper = Summon(entry, at, 0.0f, lifeMs);
        if (helper && aura)
            helper->AddAura(aura, helper);
        return helper;
    }

    void Session::Despawn(ObjectGuid& guid)
    {
        if (Creature* creature = GetCreature(guid))
            creature->DespawnOrUnsummon();
        guid.Clear();
    }

    void Session::SetMoverSpeed(Creature* creature, float yardsPerSecond)
    {
        creature->SetControlled(false, UNIT_STATE_ROOT);
        creature->SetSpeed(MOVE_WALK, yardsPerSecond / WalkSpeedBase, true);
        creature->SetSpeed(MOVE_RUN, yardsPerSecond / RunSpeedBase, true);
        creature->SetSpeed(MOVE_FLIGHT, yardsPerSecond / RunSpeedBase, true);
    }

    void Session::Hold(Creature* ride, bool held) const
    {
        if (!ride)
            return;

        if (held)
        {
            ride->RemoveAurasDueToSpell(SpellAutomove);
            ride->AddAura(SpellStun, ride);
            ride->SetControlled(true, UNIT_STATE_ROOT);
            return;
        }

        ride->RemoveAurasDueToSpell(SpellStun);
        ride->SetControlled(false, UNIT_STATE_ROOT);
        ride->AddAura(SpellAutomove, ride);
    }

    bool Session::Board(Member& member, Player* player)
    {
        Creature* ride = Summon(DwarfEntry, { player->GetPositionX(), player->GetPositionY(), Centre.z + DwarfLift },
            player->GetOrientation(), LifeMs);
        if (!ride)
            return false;

        member.ride = ride->GetGUID();
        member.seated = false;
        member.collectedAt.reset();
        _rides.insert(member.ride);
        ride->SetSpeed(MOVE_RUN, DwarfSpeedRate, true);
        if (!ride->GetVehicleKit())
            return false;

        player->CastSpell(ride, SpellRide, true);
        if (player->GetVehicleBase() != ride)
            player->EnterVehicle(ride, 0);
        Hold(ride, _state != State::Playing || member.down);
        member.seated = player->GetVehicleBase() == ride;
        return member.seated;
    }

    void Session::DropRide(Member& member, Player* player)
    {
        if (Creature* ride = GetCreature(member.ride))
        {
            if (player && player->GetVehicleBase() == ride)
                player->ExitVehicle();
            ride->DespawnOrUnsummon(300ms);
        }
        member.ride.Clear();
        member.seated = false;
        member.collectedAt.reset();
    }

    void Session::HudShow(uint32 secondsLeft)
    {
        uint32 const total = Total();
        uint32 const charges = ShowCharges(_round, PresentCount()) ? 1 : 0;
        std::string const key = std::to_string(secondsLeft) + ":" + std::to_string(total) + ":" +
            std::to_string(_revives) + ":" + std::to_string(charges);
        if (key == _hudKey)
            return;

        _hudKey = key;
        uint32 const seconds = secondsLeft % 60;
        for (Member const& member : _members)
            if (Player* player = GetPlayer(member))
            {
                player->SendUpdateWorldState(WorldStateChargesShown, charges);
                player->SendUpdateWorldState(WorldStateCharges, _revives);
                player->SendUpdateWorldState(WorldStateTimeShown, 1);
                player->SendUpdateWorldState(WorldStateMinutes, secondsLeft / 60);
                player->SendUpdateWorldState(WorldStateTens, seconds / 10);
                player->SendUpdateWorldState(WorldStateOnes, seconds % 10);
                player->SendUpdateWorldState(WorldStateCrystalsShown, 1);
                player->SendUpdateWorldState(WorldStateCrystals, total);
            }
    }

    void Session::HudOff(Player* player) const
    {
        if (!player)
            return;
        player->SendUpdateWorldState(WorldStateChargesShown, 0);
        player->SendUpdateWorldState(WorldStateTimeShown, 0);
        player->SendUpdateWorldState(WorldStateCrystalsShown, 0);
    }

    void Session::HudAfter(Player* player) const
    {
        if (!player)
            return;
        player->SendUpdateWorldState(WorldStateChargesShown, 0);
        player->SendUpdateWorldState(WorldStateTimeShown, 0);
        player->SendUpdateWorldState(WorldStateCrystalsShown, 1);
        player->SendUpdateWorldState(WorldStateCrystals, Total());
    }

    void Session::SpawnCrystalAt(Point at, bool big)
    {
        for (auto const& [guid, crystal] : _crystals)
            if (Planar(at, crystal.at) < CrystalGap)
                return;

        Creature* creature = Summon(MoverEntry, { at.x, at.y, Centre.z + CrystalLift + FallHeight },
            RandomUnit() * 6.28f, CrystalLifeMs);
        if (!creature)
            return;

        creature->SetDisplayId(CrystalDisplay);
        if (big)
            creature->SetObjectScale(BigCrystalScale);
        creature->SetControlled(false, UNIT_STATE_ROOT);
        creature->SetSpeed(MOVE_FLIGHT, FallSpeed / RunSpeedBase, true);
        creature->SetSpeed(MOVE_RUN, FallSpeed / RunSpeedBase, true);
        creature->AddAura(SpellTrail, creature);
        creature->GetMotionMaster()->MovePoint(0, at.x, at.y, Centre.z + CrystalLift, FORCED_MOVEMENT_NONE, 0.0f, 0.0f,
            false);

        Crystal crystal;
        crystal.at = { at.x, at.y, Centre.z + CrystalLift };
        crystal.worth = CrystalWorth(big);
        crystal.readyAt = _now + CrystalReadyMs();
        crystal.falling = true;
        _crystals[creature->GetGUID()] = crystal;
    }

    void Session::SpawnCrystal(std::optional<bool> big)
    {
        for (uint32 attempt = 0; attempt < CrystalTries; ++attempt)
        {
            Point const at = RandomSpot(CrystalRadiusMin, CrystalRadiusMax, Centre.z);
            if (_state == State::Countdown && !std::ranges::all_of(_members, [at](Member const& member)
                {
                    return ClearOfStart(at, member.startSpot);
                }))
                continue;

            std::size_t const before = _crystals.size();
            SpawnCrystalAt(at, big.value_or(urand(1, BigChance) == 1));
            if (_crystals.size() > before)
                return;
        }
    }

    void Session::LandCrystals()
    {
        std::erase_if(_halos, [this](Halo const& halo)
        {
            if (_now < halo.at)
                return false;
            if (Creature* helper = GetCreature(halo.guid))
                helper->SendPlaySpellVisual(HaloKit);
            return true;
        });

        for (auto& [guid, crystal] : _crystals)
        {
            if (!crystal.falling || _now < crystal.readyAt)
                continue;

            crystal.falling = false;
            if (Creature* creature = GetCreature(guid))
                creature->RemoveAurasDueToSpell(SpellTrail);
            if (crystal.worth < BigWorth)
                continue;

            Point const haloAt = { crystal.at.x, crystal.at.y, Centre.z + HaloLift };
            if (Creature* helper = Summon(StrikeEntry, haloAt, 0.0f, HaloLifeMs))
            {
                _helpers.insert(helper->GetGUID());
                _halos.push_back({ helper->GetGUID(), _now + HaloAfterMs });
            }
        }
    }

    void Session::Collect(Runner const& runner)
    {
        Member& member = *runner.member;
        Point const from = member.collectedAt.value_or(runner.at);
        member.collectedAt = runner.at;
        for (auto found = _crystals.begin(); found != _crystals.end();)
        {
            Crystal const crystal = found->second;
            if (crystal.readyAt > _now || DistanceToPath(crystal.at, from, runner.at) > CrystalReach)
            {
                ++found;
                continue;
            }

            if (Creature* creature = GetCreature(found->first))
            {
                creature->RemoveAurasDueToSpell(SpellTrail);
                creature->SetDisplayId(CrystalHideDisplay);
                creature->SetObjectScale(HiddenCrystalScale);
                creature->DespawnOrUnsummon(Milliseconds(CrystalGoneMs));
            }
            found = _crystals.erase(found);

            Unit* caster = GetCreature(member.ride);
            if (!caster)
                caster = runner.player;
            caster->CastSpell(caster, crystal.worth >= BigWorth ? SpellScoreFive : SpellScoreOne, true);
            caster->CastSpell(caster, SpellBurst, true);

            member.score += crystal.worth;
            member.visit += crystal.worth;
            Count(runner.player, CrystalCreditEntry, crystal.worth);
            if (EarnsSparks(member.visit))
                Award(runner.player, Achievement::Sparks);
            member.pickups.push_back({ _now, crystal.worth });
            if (EarnsAddict(RecentWorth(member.pickups, _now)))
                Award(runner.player, Achievement::Addict);
        }
    }

    void Session::Eliminate(Member& member)
    {
        if (member.down || member.out || member.aegisUntil > _now)
            return;

        member.down = true;
        member.downAt = _now;
        member.lateSaid = false;
        ++member.hits;
        if (Creature* ride = GetCreature(member.ride))
        {
            ride->RemoveAurasDueToSpell(SpellAutomove);
            ride->SetControlled(true, UNIT_STATE_ROOT);
            ride->AddAura(SpellHit, ride);
            ride->AddAura(SpellVehicleStun, ride);
            ride->SetEmoteState(Emote(StunEmote));
            if (ride->CastSpell(ride, SpellConsume, false) != SPELL_CAST_OK)
                ride->CastSpell(ride, SpellConsume, true);
        }
        TellCentered(VoidTag + Red + member.name + "|r was eliminated! Revive them before they are lost.");
        if (_state == State::Playing && EarnsPurpose(_now - _startedAt))
            Award(GetPlayer(member), Achievement::Purpose);
    }

    void Session::Revive(Member& member, Member* by)
    {
        member.down = false;
        member.aegisUntil = _now + AegisMs;
        Creature* ride = GetCreature(member.ride);
        if (ride)
        {
            ride->SetEmoteState(EMOTE_ONESHOT_NONE);
            ride->InterruptNonMeleeSpells(false, SpellConsume);
            ride->RemoveAurasDueToSpell(SpellHit);
            ride->RemoveAurasDueToSpell(SpellVehicleStun);
            ride->AddAura(SpellAegis, ride);
        }
        Hold(ride, false);

        if (!by)
            return;

        by->aegisUntil = _now + AegisMs;
        if (Creature* byRide = GetCreature(by->ride))
            byRide->AddAura(SpellAegis, byRide);
        ++by->revived;
        by->reviveTimes.push_back(_now);
        Player* reviver = GetPlayer(*by);
        Award(reviver, Achievement::Hand);
        Count(reviver, ReviveCreditEntry, 1);
        if (EarnsCrew(by->revived))
            Award(reviver, Achievement::Crew);
        if (EarnsPassing(by->reviveTimes))
            Award(reviver, Achievement::Passing);
    }

    void Session::TickRevives()
    {
        bool const solo = IsSolo(PresentCount());
        for (Member& member : _members)
        {
            if (!member.down)
                continue;

            Member* by = nullptr;
            bool light = false;
            if (Player* player = GetPlayer(member))
            {
                if (solo)
                    light = SoloReviveDue(_now, member.downAt, _revives);
                else
                    for (Member& other : _members)
                    {
                        if (&other == &member || other.down || other.out)
                            continue;
                        Player* helper = GetPlayer(other);
                        if (helper && Planar(PointOf(player), PointOf(helper)) <= ReviveReach)
                        {
                            by = &other;
                            break;
                        }
                    }
            }

            if (by || light)
            {
                if (light)
                {
                    --_revives;
                    Tell(VoidTag + "The Light frees you. Combat Resurrection Charges Remaining: " +
                        std::to_string(_revives));
                }
                Revive(member, by);
            }
            else if (ReviveWindowOver(_now, member.downAt))
            {
                member.down = false;
                member.out = true;
                if (Creature* ride = GetCreature(member.ride))
                {
                    Hold(ride, true);
                    ride->AddAura(SpellVehicleStun, ride);
                }
            }
            else if (!member.lateSaid && LateLineDue(_now, member.downAt))
            {
                member.lateSaid = true;
                TellCentered(VoidTag + Red + member.name + "|r was not revived in time and remains eliminated!");
            }
        }
    }

    void Session::StartMark()
    {
        _nextMark = _now + MarkEveryMs;
        _markUntil = _now + MarkMs;
        _coneAt = _now + ConeAfterMs;
        for (Member const& member : _members)
            if (!member.down && !member.out)
                if (Creature* ride = GetCreature(member.ride))
                    ride->AddAura(SpellMark, ride);
    }

    void Session::SpawnChaser(Runner const& runner)
    {
        Point const behind = ClampToRing({ runner.at.x - std::cos(runner.orientation) * ChaserBehind,
            runner.at.y - std::sin(runner.orientation) * ChaserBehind, Centre.z + FloorLift },
            ChaserRadiusMin, ChaserRadiusMax);
        Creature* zone = SummonHelper(MoverEntry, behind, ChaserLifeMs, SpellZone);
        if (zone)
            SetMoverSpeed(zone, ChaserSpeed);

        Chaser chaser;
        chaser.guid = zone ? zone->GetGUID() : ObjectGuid::Empty;
        chaser.owner = runner.member->guid;
        chaser.at = behind;
        chaser.chaseUntil = _now + ChaserChaseMs;
        chaser.throwAt = _now + ChaserChaseMs - ChaserThrowLeadMs;
        chaser.armAt = _now + ChaserChaseMs + ChaserArmAfterMs;
        chaser.until = _now + ChaserChaseMs + ChaserPoolMs;
        _chasers.push_back(chaser);
    }

    void Session::TickChasers()
    {
        if (_now < _markUntil)
            for (Runner const& runner : Runners())
                if (_now >= runner.member->nextChaser)
                {
                    runner.member->nextChaser = _now + ChaserEveryMs + urand(0, ChaserJitterMs);
                    SpawnChaser(runner);
                }

        std::vector<Runner> const runners = Runners();
        std::erase_if(_chasers, [this, &runners](Chaser& chaser)
        {
            if (chaser.chasing)
            {
                if (Creature* zone = GetCreature(chaser.guid))
                {
                    chaser.at = PointOf(zone);
                    Member const* owner = FindMember(chaser.owner);
                    Player* target = owner && !owner->down && !owner->out ? GetPlayer(*owner) : nullptr;
                    if (_now >= chaser.chaseUntil || !target)
                    {
                        chaser.chasing = false;
                        zone->StopMovingOnCurrentPos();
                    }
                    else if (_now >= chaser.nextMove)
                    {
                        chaser.nextMove = _now + ChaserMoveMs;
                        zone->GetMotionMaster()->MovePoint(0, target->GetPositionX(), target->GetPositionY(),
                            Centre.z + FloorLift);
                    }
                }
                else
                    chaser.chasing = false;
            }

            if (!chaser.thrown && _now >= chaser.throwAt)
            {
                chaser.thrown = true;
                Point from = { Centre.x, Centre.y, Centre.z + ThrowHeight };
                if (Creature* eye = GetCreature(_eye))
                    from = PointOf(eye);
                if (Creature* thrower = Summon(StrikeEntry, from, 0.0f, ThrowHelperLifeMs))
                {
                    _helpers.insert(thrower->GetGUID());
                    if (Creature* zone = GetCreature(chaser.guid))
                        thrower->CastSpell(zone, SpellMeteor, true);
                }
            }

            if (_now >= chaser.until)
                return true;

            if (_now >= chaser.armAt)
                for (Runner const& runner : runners)
                {
                    Member& member = *runner.member;
                    if (Planar(runner.at, chaser.at) > ChaserReach || _now < member.launchAt)
                        continue;
                    member.launchAt = _now + LaunchCooldownMs;
                    Unit* caster = GetCreature(member.ride);
                    if (!caster)
                        caster = runner.player;
                    caster->CastSpell(caster, SpellLaunch, true);
                }
            return false;
        });
    }

    void Session::TickEye()
    {
        if (_state == State::Playing)
            if (Creature* rim = GetCreature(_rim))
            {
                float const scale = RimScale(_now - _startedAt);
                if (std::abs(scale - _rimScale) > RimScaleStep)
                {
                    _rimScale = scale;
                    rim->SetObjectScale(scale);
                }
            }

        if (_skirt && _now >= _skirtAt)
        {
            _skirtAt = _now + SkirtCheckMs;
            if (Creature* skirt = GetCreature(_skirt); skirt && !skirt->HasAura(SpellSkirt))
                skirt->AddAura(SpellSkirt, skirt);
        }

        if (_now < _eyeMoveAt)
            return;
        Creature* eye = GetCreature(_eye);
        if (!eye)
            return;

        _eyeMoveAt = _now + EyeEveryMs + urand(0, EyeJitterMs);
        float angle = RandomAngle();
        float radius = RandomUnit() * EyeRoam;
        if (urand(1, 2) == 1)
            if (std::optional<Runner> const runner = RandomRunner())
            {
                angle = BearingOf(runner->at);
                radius = EyeRoam * (0.5f + RandomUnit() * 0.5f);
            }
        Point const to = Polar(radius, angle, Centre.z + EyeHeightLow + RandomUnit() * (EyeHeightHigh - EyeHeightLow));
        eye->GetMotionMaster()->MovePoint(0, to.x, to.y, to.z, FORCED_MOVEMENT_NONE, 0.0f, 0.0f, false);
    }

    void Session::SpawnTentacles()
    {
        std::optional<Runner> const runner = RandomRunner();
        if (!runner)
            return;

        float const ahead = TentacleAheadMin + RandomUnit() * TentacleAheadSpan;
        Point target = { runner->at.x + std::cos(runner->orientation) * ahead,
            runner->at.y + std::sin(runner->orientation) * ahead, runner->at.z };
        float const targetRadius = RadiusOf(target);
        if (targetRadius < CentreFree + 1.0f || targetRadius > FloorRadius + 4.0f)
            target = runner->at;

        uint32 const count = urand(1, TentacleMax);
        for (uint32 index = 0; index < count; ++index)
        {
            Point at = target;
            if (index > 0)
            {
                float const angle = RandomAngle();
                float const distance = TentacleSpread * (0.6f + RandomUnit() * 0.6f);
                at = { target.x + std::cos(angle) * distance, target.y + std::sin(angle) * distance, target.z };
                float const radius = RadiusOf(at);
                if (radius < CentreFree + 1.0f || radius > FloorRadius)
                    continue;
            }

            Tentacle tentacle;
            if (Creature* creature = Summon(TentacleEntry, { at.x, at.y, Centre.z + FloorLift }, RandomAngle(),
                TentacleLifeMs + 500))
            {
                creature->AddAura(SpellTentacle, creature);
                tentacle.guid = creature->GetGUID();
            }
            tentacle.at = at;
            tentacle.armAt = _now + TentacleArmMs;
            tentacle.until = _now + TentacleLifeMs;
            _tentacles.push_back(tentacle);
        }
    }

    void Session::TickTentacles()
    {
        if (_now >= _nextTentacle)
        {
            _nextTentacle = _now + TentacleIntervalMs(_round);
            SpawnTentacles();
        }

        std::erase_if(_tentacles, [this](Tentacle& tentacle)
        {
            if (_now >= tentacle.until)
                return true;
            if (_now < tentacle.armAt)
                return false;

            for (Runner const& runner : Runners())
            {
                if (Planar(runner.at, tentacle.at) > TentacleReach)
                    continue;
                if (!tentacle.struck)
                {
                    tentacle.struck = true;
                    if (Creature* creature = GetCreature(tentacle.guid))
                        creature->CastSpell(creature, SpellTentacleHit, true);
                }
                Eliminate(*runner.member);
            }
            return false;
        });
    }

    void Session::SpawnCones()
    {
        std::vector<float> used;
        for (uint32 index = 0; index < ConeCount; ++index)
        {
            std::optional<float> angle;
            if (index == 0)
                if (std::optional<Runner> const runner = RandomRunner())
                    angle = BearingOf(runner->at) + (RandomUnit() - 0.5f) * ConeAim;
            for (uint32 attempt = 0; attempt < ConeTries; ++attempt)
            {
                if (angle && FarFromAll(*angle, used, ConeApart))
                    break;
                angle = RandomAngle();
            }
            used.push_back(*angle);

            Cone cone;
            if (Creature* creature = Summon(StrikeEntry, { Centre.x, Centre.y, Centre.z + ConeLift },
                NormalizeAngle(*angle), ConeWarnMs + 4000))
            {
                creature->AddAura(SpellCone, creature);
                cone.guid = creature->GetGUID();
            }
            cone.angle = *angle;
            cone.hitAt = _now + ConeWarnMs;
            cone.until = _now + ConeWarnMs + ConeHitMs;
            _cones.push_back(cone);
        }
    }

    void Session::TickCones()
    {
        if (_coneAt && _now >= _coneAt)
        {
            _coneAt = 0;
            SpawnCones();
        }

        std::erase_if(_cones, [this](Cone& cone)
        {
            if (_now < cone.hitAt)
                return false;

            if (!cone.struck)
            {
                cone.struck = true;
                if (Creature* creature = GetCreature(cone.guid))
                {
                    creature->RemoveAurasDueToSpell(SpellCone);
                    creature->CastSpell(creature, SpellTentacleHit, true);
                }
            }
            for (Runner const& runner : Runners())
                if (InCone(runner.at, cone.angle))
                    Eliminate(*runner.member);
            return _now >= cone.until;
        });
    }

    void Session::SpawnVoidWave()
    {
        float angle = 0.0f;
        for (uint32 attempt = 0; attempt < VoidWaveTries; ++attempt)
        {
            angle = RandomAngle();
            if (FarFromAll(angle, _lastWaveAngles, VoidWaveApart))
                break;
        }
        _lastWaveAngles.insert(_lastWaveAngles.begin(), angle);
        if (_lastWaveAngles.size() > 2)
            _lastWaveAngles.resize(2);

        float const dx = std::cos(angle);
        float const dy = std::sin(angle);
        Creature* creature = SummonHelper(MoverEntry, { Centre.x + dx * VoidWaveFrom, Centre.y + dy * VoidWaveFrom,
            Centre.z + FloorLift }, VoidWaveLifeMs(), SpellVoidWave);
        if (!creature)
            return;

        creature->SetFacingTo(NormalizeAngle(angle));
        SetMoverSpeed(creature, VoidWaveSpeed);
        _voidWaves.push_back({ creature->GetGUID(), dx, dy, _now + VoidWaveHoldMs, false });
    }

    void Session::TickVoidWaves()
    {
        if (_now >= _nextVoidWave)
        {
            _nextVoidWave = _now + VoidWaveIntervalMs(_round) + urand(0, VoidWaveJitterMs);
            SpawnVoidWave();
        }

        std::erase_if(_voidWaves, [this](VoidWave& wave)
        {
            float const radius = VoidWaveRadius(_now > wave.movesAt ? _now - wave.movesAt : 0);
            if (radius >= VoidWaveTo)
            {
                if (Creature* creature = GetCreature(wave.guid))
                    creature->DespawnOrUnsummon();
                return true;
            }

            if (!wave.moving && _now >= wave.movesAt)
            {
                wave.moving = true;
                if (Creature* creature = GetCreature(wave.guid))
                    creature->GetMotionMaster()->MovePoint(0, Centre.x + wave.dx * VoidWaveTo,
                        Centre.y + wave.dy * VoidWaveTo, Centre.z + FloorLift);
            }

            Point const front = { Centre.x + wave.dx * radius, Centre.y + wave.dy * radius, Centre.z };
            for (Runner const& runner : Runners())
                if (Planar(runner.at, front) <= VoidWaveReach)
                    Eliminate(*runner.member);
            return false;
        });
    }

    void Session::SpawnOrbs()
    {
        uint32 const perSpoke = OrbsPerSpoke(_round);
        float firstAngle = RandomAngle();
        for (uint32 attempt = 1; attempt <= SpokeTries; ++attempt)
        {
            float const need = attempt <= SpokeStrictTries ? SpokeClear : SpokeClearLoose;
            bool clear = true;
            for (Member const& member : _members)
                if (Player* player = GetPlayer(member))
                {
                    float const bearing = BearingOf(PointOf(player));
                    for (uint32 spoke = 0; spoke < Spokes; ++spoke)
                        if (AngleGap(firstAngle + float(spoke) * TwoPi / float(Spokes), bearing) < need)
                            clear = false;
                }
            if (clear)
                break;
            firstAngle = RandomAngle();
        }

        for (uint32 spoke = 0; spoke < Spokes; ++spoke)
        {
            float const angle = firstAngle + float(spoke) * TwoPi / float(Spokes);
            for (uint32 index = 0; index < perSpoke; ++index)
            {
                float const speed = OrbSpeedMin + RandomUnit() * (OrbSpeedMax - OrbSpeedMin);
                Point const at = Polar(SpokeFirstRadius + float(index) * SpokeGap, angle, Centre.z + FloorLift);
                Creature* creature = SummonHelper(MoverEntry, at, OrbLifeMs, SpellOrb);
                if (!creature)
                    continue;

                SetMoverSpeed(creature, speed);
                _orbs.push_back({ creature->GetGUID(), speed, RandomAngle(),
                    _now + urand(OrbFirstMoveMinMs, OrbFirstMoveMaxMs), _now + OrbArmMs });
            }
        }
    }

    void Session::WanderOrb(Orb& orb, Creature* creature)
    {
        Point const from = PointOf(creature);
        float leg = float(OrbLegMinMs) + RandomUnit() * float(OrbLegMaxMs - OrbLegMinMs);
        float const distance = orb.speed * leg / 1000.0f;
        std::optional<Point> to;
        for (uint32 attempt = 0; attempt < OrbLegTries; ++attempt)
        {
            float const heading = orb.heading + (RandomUnit() - 0.5f) * 2.0f * OrbTurn;
            Point const target = { from.x + std::cos(heading) * distance, from.y + std::sin(heading) * distance,
                from.z };
            float const radius = RadiusOf(target);
            if (radius >= OrbRadiusIn && radius <= OrbRadiusOut)
            {
                orb.heading = heading;
                to = target;
                break;
            }
            orb.heading = RandomAngle();
        }

        if (!to)
        {
            float const angle = BearingOf(from) + (RandomUnit() - 0.5f) * 2.0f;
            to = Polar((OrbRadiusIn + OrbRadiusOut) / 2.0f, angle, from.z);
            orb.heading = std::atan2(to->y - from.y, to->x - from.x);
            leg = Planar(from, *to) / orb.speed * 1000.0f;
        }

        orb.nextMove = _now + std::max(OrbMinNextMs, uint32(leg * 0.85f));
        creature->GetMotionMaster()->MovePoint(0, to->x, to->y, Centre.z + FloorLift);
    }

    void Session::TickOrbs()
    {
        for (Orb& orb : _orbs)
        {
            Creature* creature = GetCreature(orb.guid);
            if (!creature)
                continue;

            if (_now >= orb.nextMove)
                WanderOrb(orb, creature);
            if (_now < orb.armAt)
                continue;

            Point const at = PointOf(creature);
            for (Runner const& runner : Runners())
                if (Planar(runner.at, at) <= OrbReach)
                    Eliminate(*runner.member);
        }
    }

    void Session::TickAmbience()
    {
        if (_now < _nextAmbience)
            return;

        _nextAmbience = _now + AmbienceEveryMs;
        Creature* source = Summon(StrikeEntry, Polar(FloorRadius, RandomAngle(), Centre.z + AmbienceSourceLift), 0.0f,
            AmbienceLifeMs);
        Creature* target = Summon(StrikeEntry, RandomSpot(CentreFree, FloorRadius, Centre.z + AmbienceTargetLift), 0.0f,
            AmbienceLifeMs);
        if (source && target)
            source->CastSpell(target, SpellAmbience, true);
        if (source)
            _helpers.insert(source->GetGUID());
        if (target)
            _helpers.insert(target->GetGUID());
    }

    void Session::SpawnSnagg()
    {
        if (GetCreature(_snagg))
            return;
        Spot const spot = SnaggSpot();
        if (Creature* snagg = Summon(SnaggEntry, { spot.x, spot.y, spot.z }, spot.o, LifeMs))
            _snagg = snagg->GetGUID();
    }

    void Session::SpawnPortal()
    {
        if (GetCreature(_portal))
            return;
        Spot const spot = PortalSpot();
        if (Creature* portal = Summon(PortalEntry, { spot.x, spot.y, spot.z }, spot.o, LifeMs))
            _portal = portal->GetGUID();
    }

    void Session::SkyOn()
    {
        if (_skyUp && GetCreature(_sky))
            return;

        for (ObjectGuid& guid : _wall)
            Despawn(guid);
        _wall.clear();
        for (uint32 index = 0; index < WallTentacles; ++index)
        {
            float const angle = float(index) * TwoPi / float(WallTentacles);
            Point const at = Polar(WallRadius, angle, Centre.z);
            if (Creature* tentacle = Summon(TentacleEntry, at, NormalizeAngle(angle + Pi), LifeMs))
            {
                tentacle->SetObjectScale(WallScale);
                tentacle->AddAura(SpellTentacle, tentacle);
                _wall.push_back(tentacle->GetGUID());
            }
        }

        Despawn(_sky);
        Point const skyAt = { Centre.x, Centre.y, Centre.z + SkyLift };
        if (Creature* sky = Summon(SkyEntry, skyAt, 0.0f, LifeMs))
        {
            _sky = sky->GetGUID();
            sky->SetObjectScale(SkyScale);
            sky->AddAura(SpellSky, sky);
            Despawn(_rim);
            if (Creature* rim = Summon(SkyEntry, skyAt, 0.0f, LifeMs))
            {
                _rim = rim->GetGUID();
                _rimScale = SkyScale;
                rim->SetObjectScale(SkyScale);
                rim->AddAura(SpellRim, rim);
            }
        }
        _skyUp = true;
    }

    void Session::VoidOn()
    {
        SkyOn();

        Despawn(_eye);
        Point const eyeAt = { Centre.x, Centre.y, Centre.z + EyeHeight };
        if (Creature* eye = Summon(MoverEntry, eyeAt, NormalizeAngle(ArriveAngle), LifeMs))
        {
            _eye = eye->GetGUID();
            eye->SetObjectScale(EyeScale);
            SetMoverSpeed(eye, EyeSpeed);
            eye->SetDisableGravity(true);
            eye->SetHover(true);
            _eyeMoveAt = _now + EyeFirstMoveMs;
            eye->AddAura(SpellEye, eye);
        }

        Despawn(_pit);
        Despawn(_skirt);
        if (Creature* pit = Summon(PitEntry, { Centre.x, Centre.y, Centre.z + PitHeight }, NormalizeAngle(ArriveAngle),
            LifeMs))
        {
            _pit = pit->GetGUID();
            pit->AddAura(SpellPit, pit);
        }
        if (Creature* skirt = Summon(PitEntry, { Centre.x, Centre.y, Centre.z + SkirtLift }, 0.0f, LifeMs))
        {
            _skirt = skirt->GetGUID();
            skirt->SetObjectScale(SkirtScale);
            skirt->AddAura(SpellSkirt, skirt);
        }
        _voidUp = true;
    }

    void Session::EyeOff()
    {
        Despawn(_eye);
        Despawn(_pit);
        Despawn(_skirt);
        _voidUp = false;
    }

    void Session::VoidOff()
    {
        EyeOff();
        Despawn(_sky);
        Despawn(_rim);
        for (ObjectGuid& guid : _wall)
            Despawn(guid);
        _wall.clear();
        _skyUp = false;
    }

    void Session::ClearRound()
    {
        std::vector<ObjectGuid> gone;
        for (auto const& [guid, crystal] : std::exchange(_crystals, {}))
            gone.push_back(guid);
        for (Chaser const& chaser : std::exchange(_chasers, {}))
            gone.push_back(chaser.guid);
        for (Tentacle const& tentacle : std::exchange(_tentacles, {}))
            gone.push_back(tentacle.guid);
        for (Cone const& cone : std::exchange(_cones, {}))
            gone.push_back(cone.guid);
        for (VoidWave const& wave : std::exchange(_voidWaves, {}))
            gone.push_back(wave.guid);
        for (Orb const& orb : std::exchange(_orbs, {}))
            gone.push_back(orb.guid);
        for (ObjectGuid const& guid : std::exchange(_helpers, {}))
            gone.push_back(guid);
        _halos.clear();
        _lastWaveAngles.clear();
        _coneAt = 0;
        _markUntil = 0;

        for (ObjectGuid const& guid : gone)
            if (Creature* creature = GetCreature(guid))
                creature->DespawnOrUnsummon();
    }

    void Session::RemoveMember(ObjectGuid guid, Player* player)
    {
        auto const found = std::ranges::find(_members, guid, &Member::guid);
        if (found == _members.end())
            return;

        if (player)
        {
            HudOff(player);
            player->RemoveAurasDueToSpell(SpellReady);
            Music(player, MusicStop);
        }
        DropRide(*found, nullptr);
        std::erase_if(_chasers, [this, guid](Chaser const& chaser)
        {
            if (chaser.owner != guid)
                return false;
            if (Creature* zone = GetCreature(chaser.guid))
                zone->DespawnOrUnsummon();
            return true;
        });
        LOG_INFO("module", "Shadow Eye instance {}: {} left the game.", _map->GetInstanceId(), found->name);
        _members.erase(found);
        _hudKey.clear();
    }

    void Session::SendHomeLater(ObjectGuid guid, std::optional<WorldLocation> home)
    {
        _trips.push_back({ guid, std::move(home), _now + SendHomeDelayMs });
    }

    void Session::SendTripsHome()
    {
        std::vector<HomeTrip> due;
        std::erase_if(_trips, [this, &due](HomeTrip const& trip)
        {
            if (_now < trip.at)
                return false;
            due.push_back(trip);
            return true;
        });

        for (HomeTrip const& trip : due)
        {
            Player* player = ObjectAccessor::GetPlayer(_map, trip.guid);
            if (player && player->IsInWorld() && player->GetMap() == _map)
                TeleportHome(player, trip.home);
        }
    }

    void Session::OnPlayerEnter(Player* player)
    {
        if (Member* member = FindMember(player->GetGUID()))
            member->present = true;
    }

    void Session::OnPlayerLeave(Player* player)
    {
        RemoveMember(player->GetGUID(), player);
    }

    void Session::OnCreatureRemove(Creature* creature)
    {
        ObjectGuid const guid = creature->GetGUID();
        _crystals.erase(guid);
        _rides.erase(guid);
        _helpers.erase(guid);
    }

    bool Session::OnPortalHello(Player* player, Creature* portal)
    {
        ClearGossipMenuFor(player);
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Exit!", GOSSIP_SENDER_MAIN, ActionExit,
            "Are you sure you want to exit?", 0, false);
        SendGossipMenuFor(player, TextPortal, portal->GetGUID());
        return true;
    }

    bool Session::OnPortalSelect(Player* player, Creature* /*portal*/, uint32 action)
    {
        CloseGossipMenuFor(player);
        if (action == ActionExit)
            Leave(player);
        return true;
    }

    void Session::SetReady(Player* player)
    {
        Member* member = FindMember(player->GetGUID());
        if (!member || _state != State::Lobby || member->ready)
            return;

        member->ready = true;
        player->CastSpell(player, SpellReady, true);
        if (!player->HasAura(SpellReady))
            player->AddAura(SpellReady, player);

        bool const waiting = std::ranges::any_of(_members, [this](Member const& each)
        {
            return !each.ready && GetPlayer(each);
        });
        if (waiting)
            Tell("|cffffff00Every player must be ready before the round can start.|r",
                "Every player must be ready before the round can start.");
    }

    void Session::Leave(Player* player)
    {
        Music(player, MusicStop);
        if (Member* member = FindMember(player->GetGUID()))
        {
            std::optional<WorldLocation> const home = member->home;
            DropRide(*member, player);
            RemoveMember(player->GetGUID(), player);
            SendHomeLater(player->GetGUID(), home);
        }
        else
            TeleportHome(player, std::nullopt);
        ChatHandler(player->GetSession()).SendSysMessage(VoidTag + "Back to the Faire you go!");
    }

    void Session::FinishArrival()
    {
        std::erase_if(_members, [](Member const& member) { return !member.present; });
        if (Player* anchor = Anchor())
        {
            std::list<Creature*> leftovers;
            std::vector<uint32> const entries(SweptEntries.begin(), SweptEntries.end());
            anchor->GetCreatureListWithEntryInGrid(leftovers, entries, ArenaSweepRange);
            for (Creature* leftover : leftovers)
                leftover->DespawnOrUnsummon();
        }
        if (_members.empty())
        {
            Close();
            return;
        }

        LOG_INFO("module", "Shadow Eye arena opened in instance {} for {} player(s).", _map->GetInstanceId(),
            _members.size());
        SpawnSnagg();
        SpawnPortal();
        OpenLobby();
    }

    void Session::OpenLobby()
    {
        ClearRound();
        SpawnSnagg();
        SpawnPortal();
        EyeOff();
        SkyOn();
        ++_round;
        _state = State::Lobby;
        _lobbyAt = _now;
        for (Member& member : _members)
        {
            if (Player* player = GetPlayer(member))
            {
                DropRide(member, player);
                HudOff(player);
            }
            member.ready = false;
            member.down = false;
            member.out = false;
            member.lateSaid = false;
            member.aegisUntil = 0;
            member.score = 0;
            member.hits = 0;
            member.revived = 0;
            member.reviveTimes.clear();
            member.pickups.clear();
            member.swirlOffAt = 0;
            member.placeAt = 0;
            member.boardAt = 0;
        }
        _revives = RevivesPerRound;

        if (_round == 1)
            Tell(VoidTag + "Tell Snagg you are ready when you can see the arena. The Azzar Faire Portal takes you "
                "back to the Faire.");
        else
            Tell(VoidTag + "Round " + std::to_string(_round) + " of " + std::to_string(Rounds) +
                ": tell Snagg you are ready (it starts by itself in " + std::to_string(LobbyAutoMs / 1000) +
                " s). The Azzar Faire Portal takes you back to the Faire.");
    }

    void Session::StartCountdown()
    {
        std::vector<Member*> starters;
        for (Member& member : _members)
            if (GetPlayer(member))
                starters.push_back(&member);
        std::ranges::sort(starters, [](Member const* left, Member const* right)
        {
            return left->guid.GetCounter() < right->guid.GetCounter();
        });

        for (std::size_t index = 0; index < starters.size(); ++index)
        {
            Member& member = *starters[index];
            Player* player = GetPlayer(member);
            player->RemoveAurasDueToSpell(SpellReady);
            player->AddAura(SpellVehicleStun, player);
            member.busyUntil = _now + StartBusyMs;
            member.swirlOffAt = _now + StartSwirlMs;
            member.placeAt = _now + StartTeleportMs;
            member.boardAt = _now + StartBoardMs;
            member.startSpot = StartSpot(index, starters.size());
        }

        _state = State::Countdown;
        _countAt = _now;
        _lastCount = int32(CountdownSeconds) + 1;
        _countdownSkipped = false;
        _hudKey.clear();
        HudShow(GameSeconds);
        Tell(EventTag + "Round " + std::to_string(_round) + " is starting!");
        Despawn(_snagg);
        if (_round == 1)
            Tell(VoidTag + "Collect the Light Crystals and keep running. If the Void catches a companion, run to "
                "them to free them.");
        LOG_INFO("module", "Shadow Eye instance {}: round {} countdown with {} player(s).", _map->GetInstanceId(),
            _round, starters.size());
    }

    void Session::StartPlay()
    {
        if (!_voidUp)
            VoidOn();
        Despawn(_portal);
        _state = State::Playing;
        _startedAt = _now;
        _endAt = _now + GameSeconds * 1000;
        for (Member const& member : _members)
            Music(GetPlayer(member), MusicId);

        _nextMark = _now + MarkFirstMs;
        _markUntil = 0;
        _coneAt = 0;
        _nextCrystal = _now;
        _nextTentacle = _now + TentacleEveryMs;
        _nextAmbience = _now + AmbienceFirstMs;
        _nextVoidWave = _now + VoidWaveFirstMs;
        _lastWaveAngles.clear();
        _timerSaid.clear();
        SpawnOrbs();
        for (Member const& member : _members)
            Hold(GetCreature(member.ride), false);
        Tell(VoidTag + "Run! End of Game: " + FormatClock(int32(GameSeconds)), "RUN!");
    }

    void Session::TickStarts()
    {
        for (Member& member : _members)
        {
            Player* player = GetPlayer(member);
            if (!player)
                continue;

            if (member.swirlOffAt && _now >= member.swirlOffAt)
            {
                member.swirlOffAt = 0;
                player->RemoveAurasDueToSpell(SpellVehicleStun);
            }
            if (member.placeAt && _now >= member.placeAt)
            {
                member.placeAt = 0;
                player->RemoveAurasDueToSpell(SpellVehicleStun);
                if (_state == State::Countdown || _state == State::Playing)
                {
                    Spot const& spot = member.startSpot;
                    player->NearTeleportTo(spot.x, spot.y, spot.z, spot.o);
                }
            }
            if (member.boardAt && _now >= member.boardAt)
            {
                member.boardAt = 0;
                bool const announce = member.announceBoard;
                member.announceBoard = true;
                if ((_state == State::Countdown || _state == State::Playing) && !GetCreature(member.ride) &&
                    !Board(member, player) && announce)
                    ChatHandler(player->GetSession()).SendSysMessage(ArchaeologistFailed);
            }
        }
    }

    void Session::TickMembers()
    {
        for (Member& member : _members)
        {
            Player* player = GetPlayer(member);
            if (!player || member.down || member.out)
                continue;

            Runner const runner = { &member, player, PointOf(player), player->GetOrientation() };
            Collect(runner);
            if (OutOfTent(runner.at))
            {
                DropRide(member, player);
                Spot const spot = RecoverySpot();
                player->NearTeleportTo(spot.x, spot.y, spot.z, spot.o);
                member.busyUntil = _now + OutOfTentBusyMs;
                member.boardAt = _now + OutOfTentBoardMs;
                member.announceBoard = false;
            }
            else if (!GetCreature(member.ride) && _now > member.busyUntil)
            {
                member.busyUntil = _now + ReboardBusyMs;
                Board(member, player);
            }
        }
    }

    void Session::TickSeats()
    {
        for (Member& member : _members)
        {
            Player* player = GetPlayer(member);
            Creature* ride = GetCreature(member.ride);
            if (!player || !ride)
                continue;

            if (player->GetVehicleBase() == ride)
            {
                member.seated = true;
                continue;
            }

            if (!member.seated)
                continue;

            DropRide(member, player);
            if (member.out)
                continue;

            member.down = false;
            member.out = true;
            TellCentered(VoidTag + Red + member.name + "|r left their dwarf and is out of this round!");
        }
    }

    void Session::TickPlaying()
    {
        TickSeats();
        TickMembers();
        if (_now >= _nextMark)
            StartMark();
        TickChasers();
        TickEye();
        TickTentacles();
        TickCones();
        TickVoidWaves();
        TickRevives();
        TickOrbs();
        TickAmbience();

        int64 const leftMs = int64(_endAt) - int64(_now);
        HudShow(HudSecondsLeft(leftMs));
        for (uint32 seconds : TimerAt)
            if (!_timerSaid.contains(seconds) && TimerDue(leftMs, seconds))
            {
                _timerSaid.insert(seconds);
                TellCentered(TimerLine(seconds));
            }

        LandCrystals();
        if (_crystals.size() < CrystalCap && _now >= _nextCrystal)
        {
            _nextCrystal = _now + CrystalEveryMs;
            SpawnCrystal();
        }

        std::vector<Fate> fates;
        for (Member const& member : _members)
            fates.push_back({ member.down, member.out });
        if (std::optional<bool> const outcome = RoundOutcome(_now >= _endAt, TallyOf(fates), _revives))
            EndRound(*outcome);
    }

    void Session::EndRound(bool survived)
    {
        for (Member const& member : _members)
            Music(GetPlayer(member), MusicStop);
        if (Creature* rim = GetCreature(_rim))
            rim->SetObjectScale(SkyScale);
        _rimScale = SkyScale;
        _state = State::RoundEnd;
        _doneAt = _now;

        std::vector<Member*> order;
        std::vector<Fate> fates;
        for (Member& member : _members)
        {
            order.push_back(&member);
            fates.push_back({ member.down, member.out });
        }
        std::ranges::stable_sort(order, [](Member const* left, Member const* right)
        {
            return left->score > right->score;
        });
        Tally const tally = TallyOf(fates);
        bool const allAlive = tally.standing == tally.count;

        if (survived)
            for (Member* member : order)
                if (Player* player = GetPlayer(*member))
                {
                    Award(player, Achievement::Friends);
                    Count(player, WinCreditEntry, 1);
                    if (member->rewarded)
                        continue;
                    member->rewarded = true;
                    GiveItem(player, TicketItem, Tickets);
                    if (player->IsActiveQuest(QuestBase) || player->IsActiveQuest(QuestDaily))
                        player->KilledMonsterCredit(CreditEntry);
                }

        _endSteps.clear();
        _endSteps.push_back({ _now + EndOverMs, { VoidTag + (survived ? "Victory!" : "Game Over.") }, false });
        if (survived)
            for (Member* member : order)
                if (Player* player = GetPlayer(*member))
                {
                    Finisher const finisher = { member->hits, member->score, member->down, member->out };
                    for (uint32 achievement : WinAchievements(finisher, tally.count, allAlive, tally.standing))
                        Award(player, achievement);
                }

        _timerSaid.clear();
        std::vector<Score> scores;
        for (Member const* member : order)
            scores.push_back({ member->name, member->score });
        std::vector<std::string> lines = { VoidTag + "Void Event Points: |cff40c0ff" + std::to_string(Total()) + "|r",
            VoidTag + "Final scores:" };
        std::vector<Score> const ranked = RankScores(scores);
        for (std::size_t index = 0; index < ranked.size(); ++index)
            lines.push_back(VoidTag + ScoreLine(index + 1, ranked[index]));
        _endSteps.push_back({ _now + EndScoresMs, lines, false });
        _completeSaid = false;

        ClearRound();
        EyeOff();
        for (Member& member : _members)
            if (Player* player = GetPlayer(member))
            {
                DropRide(member, player);
                HudAfter(player);
            }
        SpawnPortal();
        _last = _round >= Rounds;
        LOG_INFO("module", "Shadow Eye instance {}: round {} over, {}, {} crystals, {} player(s).",
            _map->GetInstanceId(), _round, survived ? "survived" : "lost", Total(), _members.size());
    }

    void Session::Close()
    {
        if (_state == State::Closing)
            return;

        for (Member const& member : _members)
            Music(GetPlayer(member), MusicStop);
        ClearRound();
        VoidOff();
        Despawn(_snagg);
        Despawn(_portal);
        for (Member& member : _members)
        {
            Player* player = GetPlayer(member);
            if (!player)
            {
                Despawn(member.ride);
                continue;
            }
            player->RemoveAurasDueToSpell(SpellReady);
            HudOff(player);
            DropRide(member, player);
            SendHomeLater(member.guid, member.home);
        }
        _members.clear();
        _state = State::Closing;
        LOG_INFO("module", "Shadow Eye instance {}: game closed.", _map->GetInstanceId());
    }

    void Session::TickArriving()
    {
        bool const everyoneIn = std::ranges::all_of(_members, &Member::present);
        if (ArrivalDone(everyoneIn, _now))
            FinishArrival();
    }

    void Session::TickLobby()
    {
        bool const everyoneReady = std::ranges::all_of(_members, [this](Member const& member)
        {
            return member.ready || !GetPlayer(member);
        });
        if (LobbyCanStart(PresentCount(), everyoneReady, _round, _now - _lobbyAt))
            StartCountdown();
        else if (_now > _lobbyAt + LobbyIdleMs)
            Close();
    }

    void Session::TickCountdown()
    {
        TickEye();
        int32 const number = _countdownSkipped ? 0 : CountdownNumber(_now - _countAt);
        if (number == _lastCount)
            return;

        _lastCount = number;
        if (number <= 0)
        {
            StartPlay();
            return;
        }

        if (number <= CrystalCountAt)
            for (uint32 index = 0; index < CrystalStart && _crystals.size() < CrystalCap; ++index)
                SpawnCrystal();
        if (number <= 3)
            Despawn(_portal);
        if (!_voidUp)
            VoidOn();
        Tell(VoidTag + std::to_string(number) + "...", std::to_string(number));
    }

    void Session::TickRoundEnd()
    {
        for (EndStep& step : _endSteps)
            if (!step.done && _now >= step.at)
            {
                step.done = true;
                for (std::string const& line : step.lines)
                    TellCentered(line);
            }

        if (!_completeSaid && _now > _doneAt + RoundGapMs)
        {
            _completeSaid = true;
            _endSteps.clear();
            std::string const complete = "Round " + std::to_string(_round) + " is complete.";
            if (_last)
            {
                Tell(EventTag + complete, complete);
                Tell(VoidTag + "That was the last round. Back to the Faire in a few seconds.");
                return;
            }

            std::string const line = complete + " Round " + std::to_string(_round + 1) + " is now available!";
            Tell(EventTag + line, line);
            for (Member const& member : _members)
                HudOff(GetPlayer(member));
            OpenLobby();
            for (Member const& member : _members)
                if (Player* player = GetPlayer(member))
                {
                    Spot const spot = ArrivalSpot(member.slot);
                    player->NearTeleportTo(spot.x, spot.y, spot.z, spot.o);
                }
        }
        else if (_completeSaid && _last && _now > _doneAt + RoundGapMs + FinalCloseMs)
            Close();
    }

    void Session::Update(uint32 diff)
    {
        _now += diff;
        _tickAccumulator += diff;
        if (_tickAccumulator < TickMs)
            return;

        _tickAccumulator = 0;
        Tick();
    }

    void Session::Tick()
    {
        if (_finished)
            return;

        SendTripsHome();
        TickStarts();
        switch (_state)
        {
            case State::Arriving:
                TickArriving();
                break;
            case State::Lobby:
                TickLobby();
                break;
            case State::Countdown:
                TickCountdown();
                break;
            case State::Playing:
                TickPlaying();
                break;
            case State::RoundEnd:
                TickRoundEnd();
                break;
            case State::Closing:
                break;
        }

        if (_state != State::Closing && _state != State::Arriving && _members.empty())
            Close();
        if (_state == State::Closing && _trips.empty())
            _finished = true;
    }

    bool Session::SetRound(uint32 round)
    {
        if (_state != State::Lobby || round < 1 || round > Rounds)
            return false;

        _round = round;
        return true;
    }

    bool Session::SkipCountdown()
    {
        if (_state == State::Lobby && PresentCount())
        {
            StartCountdown();
            return true;
        }
        if (_state != State::Countdown)
            return false;

        _countdownSkipped = true;
        return true;
    }

    bool Session::SetTimeLeft(uint32 seconds)
    {
        if (_state != State::Playing)
            return false;

        _endAt = _now + seconds * 1000;
        return true;
    }

    bool Session::ForceEnd(bool win)
    {
        if (_state != State::Playing)
            return false;

        EndRound(win);
        return true;
    }

    bool Session::Spawn(SpawnKind kind)
    {
        if (_state != State::Playing)
            return false;

        switch (kind)
        {
            case SpawnKind::Crystal:
                SpawnCrystal(false);
                break;
            case SpawnKind::BigCrystal:
                SpawnCrystal(true);
                break;
            case SpawnKind::Mark:
                StartMark();
                break;
            case SpawnKind::Tentacle:
                SpawnTentacles();
                break;
            case SpawnKind::VoidWave:
                SpawnVoidWave();
                break;
        }
        return true;
    }

    std::string Session::Describe() const
    {
        static constexpr std::array<char const*, 6> StateNames = { "arriving", "lobby", "countdown", "playing",
            "round end", "closing" };
        std::string text = "Shadow Eye: " + std::string(StateNames[uint8(_state)]) + ", round " +
            std::to_string(_round) + "/" + std::to_string(Rounds);
        if (_state == State::Playing)
            text += ", time left " + FormatClock(int32((int64(_endAt) - int64(_now)) / 1000));
        text += ", total " + std::to_string(Total()) + ", revives " + std::to_string(_revives) + ", crystals " +
            std::to_string(_crystals.size()) + ", dwarfs " + std::to_string(_rides.size()) + ", members " +
            std::to_string(_members.size()) + ":";
        for (Member const& member : _members)
            text += " " + member.name + " score " + std::to_string(member.score) + " hits " +
                std::to_string(member.hits) +
                (member.ready ? " ready" : "") + (member.down ? " down" : "") + (member.out ? " out" : "") +
                (member.present ? "" : " (not arrived)") + ";";
        return text;
    }

    void Session::Stop()
    {
        Close();
    }

    Session* FindSession(Map* map)
    {
        return AzzarFaire::FindSession<Session>(map);
    }

    bool StartGame(Player* starter)
    {
        if (HasPendingStart(starter->GetGUID()))
            return false;

        std::vector<Player*> const joiners = Joiners(starter);
        for (Player* joiner : joiners)
            RememberHome(joiner);

        StartOptions options;
        options.game = Game::ShadowEye;
        options.mapId = MapId;
        options.maxPlayers = MaxPlayers;
        options.joinRange = JoinRange;
        options.timeoutMs = PendingTimeoutMs;
        options.arrival = [](uint8 slot)
        {
            Spot const spot = ArrivalSpot(slot);
            return Position(spot.x, spot.y, spot.z, spot.o);
        };
        if (!RegisterStart(starter, options))
        {
            for (Player* joiner : joiners)
                ForgetHome(joiner->GetGUID());
            return false;
        }

        for (Player* joiner : joiners)
            ChatHandler(joiner->GetSession()).SendSysMessage(EventTag + "You have joined the Void queue.");
        return true;
    }
}
