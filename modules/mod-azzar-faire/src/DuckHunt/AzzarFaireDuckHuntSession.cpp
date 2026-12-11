#include "AzzarFaireDuckHuntSession.h"
#include "Chat.h"
#include "Creature.h"
#include "InstanceScript.h"
#include "Log.h"
#include "Map.h"
#include "MotionMaster.h"
#include "MoveSplineInit.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "Random.h"
#include "TemporarySummon.h"
#include "Vehicle.h"
#include "WorldSession.h"
#include <algorithm>
#include <cmath>

namespace AzzarFaire::DuckHunt
{
    namespace
    {
        std::string const DuckHuntTag = "|cffffd200[Duck Hunt]|r ";
        std::string const EventTag = "|cffff8000Azzar Event:|r ";
        constexpr float Pi = std::numbers::pi_v<float>;

        Point PointOf(WorldObject const* object)
        {
            return { object->GetPositionX(), object->GetPositionY(), object->GetPositionZ() };
        }

        float Planar(Point from, Point to)
        {
            return std::hypot(to.x - from.x, to.y - from.y);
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
            _members.push_back(member);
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

    Creature* Session::GetTakk() const
    {
        return GetCreature(_takk);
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

    std::vector<Score> Session::Scores() const
    {
        std::vector<Score> scores;
        for (Member const& member : _members)
            if (member.present)
                scores.push_back({ member.name, member.earned, member.lost });
        return scores;
    }

    uint32 Session::PresentCount() const
    {
        return uint32(std::ranges::count(_members, true, &Member::present));
    }

    uint32 Session::CurrentTarget() const
    {
        return RoundTarget(std::max<uint32>(_round, 1), PresentCount());
    }

    int32 Session::CurrentScore() const
    {
        return TeamScore(Scores());
    }

    std::vector<Session::Cannon*> Session::AliveCannons()
    {
        std::vector<Cannon*> alive;
        for (auto& [guid, cannon] : _cannons)
            if (Creature* creature = GetCreature(guid); creature && creature->IsAlive())
                alive.push_back(&cannon);
        return alive;
    }

    void Session::Tell(std::string const& text, bool center) const
    {
        for (Member const& member : _members)
            if (Player* player = GetPlayer(member))
            {
                ChatHandler(player->GetSession()).SendSysMessage(text);
                if (center)
                    player->GetSession()->SendAreaTriggerMessage(text);
            }
    }

    void Session::Yell(std::string const& text) const
    {
        if (Creature* takk = GetTakk())
            takk->Yell(text, LANG_UNIVERSAL);
    }

    void Session::Say(std::string const& text) const
    {
        if (Creature* takk = GetTakk())
            takk->Say(text, LANG_UNIVERSAL);
    }

    Creature* Session::Summon(uint32 entry, Point at, float orientation, uint32 lifeMs)
    {
        Creature* takk = GetTakk();
        if (!takk)
            return nullptr;

        return takk->SummonCreature(entry, Position(at.x, at.y, at.z, orientation), TEMPSUMMON_TIMED_DESPAWN, lifeMs);
    }

    void Session::Build(Player* anchor)
    {
        _built = true;
        Creature* takk = anchor->SummonCreature(ArenaTakkEntry, Position(Centre.x, Centre.y, Centre.z, 0.0f),
            TEMPSUMMON_TIMED_DESPAWN, FixedLifeMs);
        if (!takk)
            return;

        _takk = takk->GetGUID();
        _fixed.push_back(_takk);

        for (uint32 index = 0; index < HedgeCount; ++index)
        {
            float const angle = float(index) * (2.0f * Pi / float(HedgeCount)) + frand(-0.02f, 0.02f);
            float const radius = BushRadius - float(index % HedgeRows) * HedgeRowStep + frand(-1.0f, 1.0f);
            Point const at = Polar(radius, angle, GrassZ);
            if (Creature* bush = Summon(BushEntries[urand(0, BushEntries.size() - 1)], at, frand(0.0f, 2.0f * Pi), FixedLifeMs))
            {
                bush->SetDisplayId(HedgeDisplays[urand(0, HedgeDisplays.size() - 1)]);
                bush->SetObjectScale(frand(HedgeScaleMin, HedgeScaleMax));
                _fixed.push_back(bush->GetGUID());
            }
            _bushes.emplace_back(at, angle);
        }

        for (uint32 index = 0; index < TreeCount; ++index)
        {
            float const angle = float(index) * (2.0f * Pi / float(TreeCount)) + frand(-0.08f, 0.08f);
            Point const at = Polar(BushRadius + TreeBack + frand(-1.0f, 1.0f), angle, GrassZ);
            if (Creature* tree = Summon(BushEntries[urand(0, BushEntries.size() - 1)], at, frand(0.0f, 2.0f * Pi), FixedLifeMs))
            {
                tree->SetDisplayId(TreeDisplays[urand(0, TreeDisplays.size() - 1)]);
                tree->SetObjectScale(frand(TreeScaleMin, TreeScaleMax));
                _fixed.push_back(tree->GetGUID());
            }
        }

        for (Member& member : _members)
            SpawnCannon(member);
    }

    void Session::SpawnCannon(Member& member)
    {
        float const angle = CannonAngle(member.slot);
        Creature* cannon = Summon(CannonEntry, Polar(CannonRadius, angle, Centre.z), angle, FixedLifeMs);
        if (!cannon)
            return;

        cannon->SetPower(POWER_ENERGY, 0);
        member.cannon = cannon->GetGUID();
        Cannon& entry = _cannons[cannon->GetGUID()];
        entry.guid = cannon->GetGUID();
        entry.owner = member.guid;
        entry.slot = member.slot;
    }

    void Session::AddTarget(Creature* creature, Target target)
    {
        creature->SetReactState(REACT_PASSIVE);
        target.born = _now;
        if (target.kind == TargetKind::Duck)
            ++_ducksAlive;
        _targets[creature->GetGUID()] = target;
    }

    void Session::OnCreatureRemove(Creature* creature)
    {
        auto const found = _targets.find(creature->GetGUID());
        if (found == _targets.end())
            return;

        if (found->second.kind == TargetKind::Duck && !found->second.counted && _ducksAlive)
            --_ducksAlive;
        _targets.erase(found);
    }

    void Session::Award(ObjectGuid shooter, int32 points)
    {
        Member* member = FindMember(shooter);
        if (!member)
            return;

        if (points >= 0)
            member->earned += points;
        else
            member->lost -= points;
    }

    ObjectGuid Session::Shooter(Unit* caster) const
    {
        if (!caster)
            return ObjectGuid::Empty;

        if (caster->IsPlayer())
            return IsMember(caster->GetGUID()) ? caster->GetGUID() : ObjectGuid::Empty;

        auto const cannon = _cannons.find(caster->GetGUID());
        if (cannon == _cannons.end())
            return ObjectGuid::Empty;

        if (Vehicle* kit = caster->GetVehicleKit())
            if (Unit* passenger = kit->GetPassenger(0); passenger && IsMember(passenger->GetGUID()))
                return passenger->GetGUID();

        return IsMember(cannon->second.owner) ? cannon->second.owner : ObjectGuid::Empty;
    }

    void Session::Kill(Creature* creature, Unit* /*killer*/)
    {
        creature->SetDisableGravity(false);
        if (creature->IsAlive())
            creature->KillSelf();
        creature->DespawnOrUnsummon(1200ms);
    }

    void Session::OnShotHit(Creature* creature, Unit* caster)
    {
        if (_phase != Phase::Play)
            return;

        auto const found = _targets.find(creature->GetGUID());
        if (found == _targets.end() || found->second.dead)
            return;

        Target& target = found->second;
        bool const ground = target.kind == TargetKind::Frog || target.kind == TargetKind::Bear;
        if (ground && !GroundTargetShootable(target.arrived, _now - target.born))
            return;

        ObjectGuid const shooter = Shooter(caster);
        if (target.kind == TargetKind::Bear)
        {
            creature->CastSpell(creature, SpellScoreOne, true);
            if (--target.hp > 0)
                return;
        }

        target.dead = true;
        if (target.kind == TargetKind::Duck)
        {
            ++_ducksKilled;
            Award(shooter, Points(TargetKind::Duck, target.golden));
            creature->CastSpell(creature, target.golden ? SpellScoreFifty : SpellScoreOne, true);
            if (target.golden)
                if (Member const* member = FindMember(shooter))
                    Tell(DuckHuntTag + member->name + " tagged the Golden Duck and earned |cff00ff00+50 points|r!");
            if (!target.counted && _ducksAlive)
                --_ducksAlive;
            target.counted = true;
        }
        else if (target.kind == TargetKind::Bomb)
        {
            if (Member const* member = FindMember(shooter))
            {
                Award(shooter, Points(TargetKind::Bomb, false));
                Tell(DuckHuntTag + member->name + " hit a |cffff2020Bomb|r and lost |cffff2020-20 points|r!");
            }
            creature->CastSpell(creature, SpellScoreMinusTwenty, true);
            creature->CastSpell(creature, SpellBombBoom, true);
        }

        Kill(creature, caster);
    }

    void Session::OnPlayerShot(Unit* caster, Position const& dest, uint32 flightMs)
    {
        if (_phase != Phase::Play || !caster)
            return;

        Unit* cannon = caster;
        if (caster->IsPlayer())
        {
            Member const* member = FindMember(caster->GetGUID());
            cannon = member ? GetCreature(member->cannon) : nullptr;
        }
        if (!cannon || !_cannons.contains(cannon->GetGUID()))
            return;

        Vehicle* kit = cannon->GetVehicleKit();
        Unit* passenger = kit ? kit->GetPassenger(0) : nullptr;
        if (!passenger || !passenger->IsPlayer() || !IsMember(passenger->GetGUID()))
            return;

        Shot shot;
        shot.cannon = cannon->GetGUID();
        shot.muzzle = { cannon->GetPositionX(), cannon->GetPositionY(), cannon->GetPositionZ() + MuzzleHeight };
        shot.aim = { dest.GetPositionX(), dest.GetPositionY(), dest.GetPositionZ() };
        shot.landsAt = _now + flightMs;
        if (flightMs)
            _shots.push_back(shot);
        else
            ResolveShot(shot);
    }

    void Session::LandShots()
    {
        if (_shots.empty())
            return;

        std::vector<Shot> landed;
        std::erase_if(_shots, [this, &landed](Shot const& shot)
        {
            if (_now < shot.landsAt)
                return false;
            landed.push_back(shot);
            return true;
        });
        for (Shot const& shot : landed)
            ResolveShot(shot);
    }

    void Session::ResolveShot(Shot const& shot)
    {
        Creature* cannon = GetCreature(shot.cannon);
        if (_phase != Phase::Play || !cannon)
            return;

        Creature* best = nullptr;
        float bestAlong = 0.0f;
        for (auto const& [guid, target] : _targets)
        {
            if (target.dead)
                continue;
            Creature* creature = GetCreature(guid);
            if (!creature || !creature->IsAlive())
                continue;
            if (std::optional<float> const along = ShotLineHit(shot.muzzle, shot.aim, PointOf(creature)); along && (!best || *along < bestAlong))
            {
                best = creature;
                bestAlong = *along;
            }
        }
        if (!best)
            return;

        Point const blast = PointOf(best);
        std::vector<ObjectGuid> hits;
        for (auto const& [guid, target] : _targets)
            if (Creature* creature = GetCreature(guid); creature && !target.dead && creature->IsAlive() && InBlast(blast, PointOf(creature)))
                hits.push_back(guid);

        for (ObjectGuid const& guid : hits)
            if (Creature* creature = GetCreature(guid))
                OnShotHit(creature, cannon);
    }

    void Session::OnPlayerEnter(Player* player)
    {
        Member* member = FindMember(player->GetGUID());
        if (!member)
            return;

        member->present = true;
        if (_built)
            return;

        Build(player);
        LOG_INFO("module", "Duck Hunt arena built in instance {} for {} player(s).", _map->GetInstanceId(), _members.size());
        Tell(DuckHuntTag + "Talk to Takk on the platform when you're ready to start.");
        Yell("Welcome, welcome! Grab a cannon... after you tell me you're ready. No duck is innocent!");
    }

    void Session::OnPlayerLeave(Player* player)
    {
        RemoveMember(player->GetGUID(), _phase == Phase::Play || _phase == Phase::Countdown);
    }

    void Session::Leave(Player* player)
    {
        RemoveMember(player->GetGUID(), _phase == Phase::Play || _phase == Phase::Countdown);
        SendHome(player);
    }

    void Session::RemoveMember(ObjectGuid player, bool announce)
    {
        auto const found = std::ranges::find(_members, player, &Member::guid);
        if (found == _members.end())
            return;

        std::string const name = found->name;
        ObjectGuid const cannonGuid = found->cannon;
        _members.erase(found);
        if (Creature* cannon = GetCreature(cannonGuid))
            cannon->DespawnOrUnsummon();
        _cannons.erase(cannonGuid);
        if (announce)
            Tell(DuckHuntTag + name + " left the game.");
    }

    void Session::SetReady(Player* player)
    {
        Member* member = FindMember(player->GetGUID());
        if (_phase != Phase::Lobby || !member || member->ready)
            return;

        member->ready = true;
        uint32 const of = PresentCount();
        uint32 const ready = uint32(std::ranges::count_if(_members, [](Member const& each) { return each.present && each.ready; }));
        if (ready < of)
            Tell(DuckHuntTag + member->name + " is ready (" + std::to_string(ready) + "/" + std::to_string(of) +
                "). Every player must be ready before the round can start.");
    }

    void Session::SendHome(Player* player) const
    {
        player->TeleportTo(FaireMap, TakkSpot[0], TakkSpot[1], TakkSpot[2], TakkSpot[3]);
    }

    void Session::SeatAll()
    {
        for (Member& member : _members)
            Seat(member);
    }

    void Session::Seat(Member& member)
    {
        Player* player = GetPlayer(member);
        if (!player || (_phase != Phase::Countdown && _phase != Phase::Play))
            return;

        Creature* cannon = GetCreature(member.cannon);
        bool const inMine = cannon && player->GetVehicleBase() == cannon;
        if (!member.wantSeat)
        {
            if (inMine || player->GetVehicleBase())
                member.seated = true;
            else if (member.seated)
            {
                member.seated = false;
                if (player->GetPositionZ() < Centre.z - 3.0f && Planar(PointOf(player), Centre) <= 12.0f)
                    player->NearTeleportTo(player->GetPositionX(), player->GetPositionY(), Centre.z + 0.3f, player->GetOrientation());
            }
            return;
        }

        if (!cannon || !cannon->IsAlive())
            return;
        if (inMine)
        {
            member.wantSeat = false;
            member.seated = true;
            return;
        }

        Vehicle* kit = cannon->GetVehicleKit();
        if (!kit || kit->GetPassenger(0))
            return;

        if (player->GetDistance(cannon) > 3.0f)
        {
            float const angle = CannonAngle(member.slot);
            Point const spot = Polar(CannonRadius - 1.5f, angle, Centre.z + 0.3f);
            player->NearTeleportTo(spot.x, spot.y, spot.z, angle);
            _nextSeat = std::min(_nextSeat, _now + 500);
            return;
        }

        player->CastSpell(cannon, SpellRide, true);
        if (player->GetVehicleBase() == cannon)
        {
            member.wantSeat = false;
            member.seated = true;
        }
    }

    void Session::Unseat(Member const& member)
    {
        Player* player = GetPlayer(member);
        Creature* cannon = GetCreature(member.cannon);
        if (!player || !player->GetVehicleBase() || (cannon && player->GetVehicleBase() != cannon))
            return;

        float const angle = CannonAngle(member.slot);
        Point const spot = Polar(CannonRadius - 2.5f, angle, Centre.z + 0.3f);
        Position const exit(spot.x, spot.y, spot.z, angle + Pi);
        player->ExitVehicle(&exit);
    }

    void Session::Fly(Creature* creature, Point from, float bushAngle)
    {
        Movement::PointsArray points = { G3D::Vector3(from.x, from.y, from.z) };
        if (roll_chance_f(DuckCrossShare * 100.0f))
        {
            float const angle = bushAngle + Pi + frand(-0.9f, 0.9f);
            Point const end = Polar(frand(15.0f, BushRadius - 5.0f), angle, Centre.z + frand(FlyZMin, FlyZMax));
            points.emplace_back(end.x, end.y, end.z);
        }
        else
        {
            std::vector<float> jitter;
            jitter.reserve(2 * OrbitLegs);
            for (uint32 leg = 0; leg < OrbitLegs; ++leg)
            {
                jitter.push_back(frand(-OrbitHeightJitter, OrbitHeightJitter));
                jitter.push_back(frand(-OrbitRadiusJitter, OrbitRadiusJitter));
            }
            for (Point const& point : BuildOrbitPath(bushAngle, urand(0, 1) ? 1 : -1, frand(OrbitRMin, OrbitRMax),
                frand(OrbitZMin, OrbitZMax), jitter))
                points.emplace_back(point.x, point.y, point.z);
        }

        creature->SetDisableGravity(true);
        Movement::MoveSplineInit init(creature);
        init.MovebyPath(points);
        init.SetFly();
        init.Launch();
    }

    void Session::SpawnDucks(uint32 count, bool forceBomb)
    {
        if (_bushes.empty())
            return;

        for (uint32 index = 0; index < count; ++index)
        {
            auto const& [bush, angle] = _bushes[urand(0, _bushes.size() - 1)];
            bool const bomb = forceBomb || IsBombSpawn(++_spawnedCount);
            uint32 const entry = bomb ? BombEntry : (urand(0, 1) ? DuckEntry : DuckEntryAlt);
            Point const from = { bush.x + frand(-2.0f, 2.0f), bush.y + frand(-2.0f, 2.0f), bush.z + frand(0.5f, 3.0f) };
            Creature* duck = Summon(entry, from, angle, DuckLifeMs);
            if (!duck)
                continue;

            Target target;
            target.kind = bomb ? TargetKind::Bomb : TargetKind::Duck;
            AddTarget(duck, target);
            if (bomb)
            {
                duck->SetDisplayId(BombDisplay);
                duck->SetObjectScale(BombScale);
            }
            Fly(duck, from, angle);
        }
    }

    void Session::SpawnGolden()
    {
        if (_bushes.empty())
            return;

        auto const& [bush, angle] = _bushes[urand(0, _bushes.size() - 1)];
        Point const from = { bush.x, bush.y, bush.z + 1.0f };
        Creature* duck = Summon(DuckEntry, from, angle, GoldenLifeMs);
        if (!duck)
            return;

        Target target;
        target.golden = true;
        AddTarget(duck, target);
        duck->AddAura(SpellGolden, duck);
        duck->SetObjectScale(GoldenScale);
        duck->SetSpeedRate(MOVE_FLIGHT, GoldenSpeedRate);
        duck->SetSpeedRate(MOVE_RUN, GoldenSpeedRate);
        Fly(duck, from, angle);
    }

    void Session::SpawnFrogs()
    {
        std::vector<Cannon*> const cannons = AliveCannons();
        if (cannons.empty())
            return;

        for (uint32 index = 0; index < FrogGroup(_round); ++index)
        {
            Cannon const* cannon = cannons[urand(0, cannons.size() - 1)];
            float const angle = CannonAngle(cannon->slot);
            Creature* frog = Summon(FrogEntry, Polar(FrogStartRadius, angle + frand(-0.3f, 0.3f), GrassZ), angle + Pi, FrogLifeMs);
            if (!frog)
                continue;

            frog->SetObjectScale(FrogScale);
            Target target;
            target.kind = TargetKind::Frog;
            target.cannon = cannon->guid;
            target.home = Polar(frand(FrogStopRMin, FrogStopRMax), angle + frand(-0.35f, 0.35f), GrassZ);
            target.nextHop = _now + 400;
            AddTarget(frog, target);
        }
        Tell(DuckHuntTag + "Frogs spotted! Watch your cannons!", true);
    }

    void Session::SpawnBears()
    {
        std::vector<Cannon*> const cannons = AliveCannons();
        if (cannons.empty())
            return;

        for (uint32 index = 0; index < BearCount(PresentCount()); ++index)
        {
            Cannon const* cannon = cannons[urand(0, cannons.size() - 1)];
            float const angle = CannonAngle(cannon->slot);
            Creature* bear = Summon(BearEntry, Polar(BushRadius - 2.0f, angle + frand(-0.2f, 0.2f), GrassZ), angle + Pi, BearLifeMs);
            if (!bear)
                continue;

            Target target;
            target.kind = TargetKind::Bear;
            target.cannon = cannon->guid;
            target.hp = BearHp;
            target.home = Polar(CannonRadius + 2.5f, angle, Centre.z);
            target.nextHop = _now + 600;
            AddTarget(bear, target);
        }
        Tell(DuckHuntTag + "Bears incoming! Brace yourselves!", true);
    }

    void Session::TickCannons()
    {
        for (auto& [guid, cannon] : _cannons)
        {
            Creature* creature = GetCreature(guid);
            if (creature && creature->IsAlive())
            {
                uint32 const heat = creature->GetPower(POWER_ENERGY);
                if (cannon.stunUntil && _now >= cannon.stunUntil)
                {
                    creature->RemoveAurasDueToSpell(SpellStun);
                    cannon.stunUntil = 0;
                    creature->SetPower(POWER_ENERGY, HeatAfterStun(heat));
                }
                else if (!cannon.stunUntil && Overheated(heat))
                {
                    creature->AddAura(SpellStun, creature);
                    cannon.stunUntil = _now + OverheatStunMs;
                    if (Vehicle* kit = creature->GetVehicleKit())
                        if (Unit* passenger = kit->GetPassenger(0); passenger && passenger->IsPlayer())
                            passenger->ToPlayer()->GetSession()->SendAreaTriggerMessage("OVERHEATED! Let the cannon cool down!");
                }
                else if (!cannon.stunUntil && heat)
                    creature->SetPower(POWER_ENERGY, HeatAfterTick(heat));
            }
            else if (!cannon.dead)
            {
                cannon.dead = true;
                if (_phase == Phase::Play)
                    Tell(DuckHuntTag + "A cannon has been destroyed!", true);
            }
        }
    }

    void Session::TickGround()
    {
        if (_phase != Phase::Play)
            return;

        for (auto& [guid, target] : _targets)
        {
            if (target.dead || (target.kind != TargetKind::Frog && target.kind != TargetKind::Bear))
                continue;

            Creature* creature = GetCreature(guid);
            if (!creature || !creature->IsAlive())
                continue;

            Creature* cannon = GetCreature(target.cannon);
            if (!cannon || !cannon->IsAlive())
            {
                std::vector<Cannon*> const alive = AliveCannons();
                if (alive.empty())
                    continue;
                Cannon const* next = alive[urand(0, alive.size() - 1)];
                target.cannon = next->guid;
                if (target.kind == TargetKind::Bear)
                    target.home = Polar(CannonRadius + 2.5f, CannonAngle(next->slot), Centre.z);
                continue;
            }

            if (target.kind == TargetKind::Frog)
                TickFrog(creature, target, cannon);
            else
                TickBear(creature, target, cannon);
        }
    }

    void Session::TickFrog(Creature* frog, Target& target, Creature* cannon)
    {
        if (target.hitAt && _now >= target.hitAt)
        {
            target.hitAt = 0;
            if (Creature* hit = GetCreature(target.hitCannon); hit && hit->IsAlive())
                Unit::DealDamage(frog, hit, PercentDamage(hit->GetMaxHealth(), FrogSpitPercent));
        }

        Point const at = PointOf(frog);
        if (Planar(at, target.home) > ArrivedDistance)
        {
            if (_now < target.nextHop)
                return;

            target.nextHop = _now + FrogHopMs;
            HopResult const hop = HopStep(at, target.home, FrogHop);
            float const z = hop.last ? target.home.z : GrassZ;
            if (target.hopped && std::abs(target.lastX - at.x) < 0.5f && std::abs(target.lastY - at.y) < 0.5f)
                frog->NearTeleportTo(hop.at.x, hop.at.y, z, frog->GetOrientation());
            else
                frog->GetMotionMaster()->MoveJump(hop.at.x, hop.at.y, z, 10.0f, 3.0f);
            target.lastX = at.x;
            target.lastY = at.y;
            target.hopped = true;
        }
        else if (!target.arrived)
        {
            target.arrived = true;
            LOG_DEBUG("module", "Duck Hunt instance {}: frog landed at {} {} {}.", _map->GetInstanceId(), at.x, at.y, at.z);
            frog->NearTeleportTo(target.home.x, target.home.y, target.home.z, frog->GetOrientation());
            frog->SetFacingToObject(cannon);
            target.nextSpit = _now + urand(FrogFirstSpitMsMin, FrogFirstSpitMsMax);
        }
        else if (_now >= target.nextSpit)
        {
            target.nextSpit = _now + urand(FrogSpitMsMin, FrogSpitMsMax);
            frog->SetFacingToObject(cannon);
            frog->CastSpell(cannon, SpellFrogSpit, true);
            target.hitAt = _now + uint32(frog->GetDistance(cannon) / FrogSpitSpeed * 1000.0f);
            target.hitCannon = cannon->GetGUID();
        }
    }

    void Session::TickBear(Creature* bear, Target& target, Creature* cannon)
    {
        Point const at = PointOf(bear);
        if (Planar(at, target.home) > ArrivedDistance)
        {
            if (_now < target.nextHop)
                return;

            target.nextHop = _now + BearHopMs;
            HopResult const hop = HopStep(at, target.home, BearHop);
            bear->GetMotionMaster()->MoveJump(hop.at.x, hop.at.y, hop.last ? target.home.z : GrassZ, 14.0f, 4.0f);
            return;
        }

        if (bear->GetDistance(cannon) >= BearReach)
            return;

        target.arrived = true;
        if (_now >= target.nextThrow)
        {
            target.nextThrow = _now + BearThrowMs;
            bear->SetFacingToObject(cannon);
            bear->HandleEmoteCommand(EmoteBearThrow);
            if (Vehicle* kit = cannon->GetVehicleKit())
                if (Unit* passenger = kit->GetPassenger(0); passenger && passenger->IsPlayer())
                    if (Member* member = FindMember(passenger->GetGUID()))
                    {
                        Unseat(*member);
                        member->seated = false;
                        member->wantSeat = false;
                        passenger->ToPlayer()->GetSession()->SendAreaTriggerMessage(
                            "The bear threw you out of your cannon! Click it to climb back in.");
                    }
        }
        if (_now >= target.nextMaul)
        {
            target.nextMaul = _now + BearMaulMs;
            Unit::DealDamage(bear, cannon, PercentDamage(cannon->GetMaxHealth(), BearMaulPercent));
        }
    }

    void Session::ResetCannons()
    {
        std::vector<ObjectGuid> gone;
        for (auto& [guid, cannon] : _cannons)
        {
            Creature* creature = GetCreature(guid);
            if (creature && creature->IsAlive())
            {
                creature->SetFullHealth();
                creature->SetPower(POWER_ENERGY, 0);
                creature->RemoveAurasDueToSpell(SpellStun);
                cannon.stunUntil = 0;
                cannon.dead = false;
                continue;
            }
            if (creature)
                creature->DespawnOrUnsummon();
            gone.push_back(guid);
        }

        for (ObjectGuid const& guid : gone)
            _cannons.erase(guid);

        for (Member& member : _members)
            if (!_cannons.contains(member.cannon))
                SpawnCannon(member);
    }

    void Session::ClearSky()
    {
        std::unordered_map<ObjectGuid, Target> const cleared = std::exchange(_targets, {});
        _shots.clear();
        _ducksAlive = 0;
        for (auto const& [guid, target] : cleared)
            if (Creature* creature = GetCreature(guid))
                creature->DespawnOrUnsummon();
    }

    void Session::StartCountdown()
    {
        ++_round;
        for (Member& member : _members)
        {
            member.earned = 0;
            member.lost = 0;
            member.ready = false;
            member.wantSeat = true;
        }
        _ducksKilled = 0;
        _spawnedCount = 0;
        ResetCannons();
        Tell(DuckHuntTag + "Victory condition: keep at least one cannon operational and score at least " +
            std::to_string(CurrentTarget()) + " points before time expires.");
        Tell(EventTag + "Round " + std::to_string(_round) + " is starting!");
        _phase = Next(_phase, Event::AllReady);
        _phaseEnd = _now + CountdownSeconds * 1000;
        _lastCount = 0;
        _nextSeat = _now;
        _lobbyUntil = 0;
    }

    void Session::StartPlay()
    {
        _phase = Next(_phase, Event::CountdownExpired);
        _phaseEnd = _now + GameSeconds * 1000;
        _goldenAt = _now + urand(GoldenMinSeconds, GoldenMaxSeconds) * 1000;
        _frogAt = _now + FrogFirstSeconds(_round) * 1000;
        _bearAt = BearsInRound(_round) ? _now + BearFirstSeconds * 1000 : 0;
        _nextStatus = _now + StatusEverySeconds * 1000;
        _timerThree = false;
        _timerOne = false;
        LOG_INFO("module", "Duck Hunt instance {}: round {} started, target {}.", _map->GetInstanceId(), _round, CurrentTarget());
        Tell(DuckHuntTag + "Go!", true);
        Yell(_round == 1 ? "Cannons ready? FIRE AT WILL!" : "Round " + std::to_string(_round) + "! They're angrier now!");
    }

    void Session::EndGame(std::string const& /*reason*/, std::optional<bool> forcedWin)
    {
        if (_phase != Phase::Play)
            return;

        uint32 const cannonsLeft = uint32(AliveCannons().size());
        uint32 const target = CurrentTarget();
        int32 const score = CurrentScore();
        bool const win = forcedWin.value_or(IsVictory(cannonsLeft, score, target));
        LOG_INFO("module", "Duck Hunt instance {}: round {} over, {}, score {}/{}, cannons {}.", _map->GetInstanceId(), _round,
            win ? "win" : "loss", score, target, cannonsLeft);
        _phase = Next(_phase, forcedWin ? Event::ForcedEnd : (cannonsLeft ? Event::TimeUp : Event::NoCannons));
        ClearSky();

        Tell(DuckHuntTag + "Game Over.", true);
        std::vector<Score> const ranked = RankForGameOver(Scores());
        for (std::size_t index = ranked.size(); index > 0; --index)
        {
            Score const& entry = ranked[index - 1];
            Tell(DuckHuntTag + "#" + std::to_string(index) + " " + entry.name + " - |cff00ff00Earned:|r " +
                std::to_string(entry.earned) + " pts | |cffff2020Lost:|r " + std::to_string(entry.lost) +
                " pts | |cff00ccffFinal:|r " + std::to_string(entry.earned - entry.lost));
        }
        std::string const tally = " Team score " + std::to_string(score) + " / " + std::to_string(target) + ".";
        Tell(DuckHuntTag + (win ? "|cff00ff00VICTORY!|r" : "|cffff4040Defeat.|r") + tally);
        Tell(EventTag + "Round " + std::to_string(_round) + " is complete. Round " + std::to_string(_round + 1) +
            " is now available!");
        Yell(win ? "Now THAT'S justice! Feathers everywhere!" : "Pathetic! The ducks are laughing at you!");

        for (Member& member : _members)
        {
            member.wantSeat = false;
            Player* player = GetPlayer(member);
            if (!player)
                continue;
            Unseat(member);
            member.seated = false;
            if (player->GetQuestStatus(QuestBase) == QUEST_STATUS_INCOMPLETE ||
                player->GetQuestStatus(QuestDaily) == QUEST_STATUS_INCOMPLETE)
                player->KilledMonsterCredit(CreditEntry);
        }

        _lobbyUntil = _now + LobbySeconds * 1000;
        Tell(DuckHuntTag + "Talk to Takk within " + std::to_string(LobbySeconds) + " seconds to play Round " +
            std::to_string(_round + 1) + ", or you'll be sent back to the Faire.");
        Say("Talk to me when you're ready for the next round. Or go home and cry, your call.");
    }

    void Session::BeginLeaving()
    {
        if (_leavingAt)
            return;

        _phase = Next(_phase, Event::Stop);
        _leavingAt = _now + LeaveDelayMs;
        for (Member const& member : _members)
            Unseat(member);
    }

    void Session::FinalCleanup()
    {
        ClearSky();
        for (auto const& [guid, cannon] : _cannons)
            if (Creature* creature = GetCreature(guid))
                creature->DespawnOrUnsummon();
        for (ObjectGuid const& guid : _fixed)
            if (Creature* creature = GetCreature(guid))
                creature->DespawnOrUnsummon();
        _cannons.clear();
        _fixed.clear();
        std::vector<Member> const leaving = std::exchange(_members, {});
        _finished = true;
        for (Member const& member : leaving)
            if (Player* player = GetPlayer(member))
                SendHome(player);
    }

    void Session::Update(uint32 diff)
    {
        _now += diff;
        LandShots();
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

        if (_leavingAt)
        {
            if (_now >= _leavingAt)
                FinalCleanup();
            return;
        }

        if (_now > PendingTimeoutMs)
        {
            std::vector<ObjectGuid> absent;
            for (Member const& member : _members)
                if (!member.present)
                    absent.push_back(member.guid);
            for (ObjectGuid const& guid : absent)
                RemoveMember(guid, false);
        }

        if (!_built)
        {
            if (_now > PendingTimeoutMs)
                _finished = true;
            return;
        }

        if (!PresentCount() || !GetTakk())
        {
            BeginLeaving();
            return;
        }

        if (_now >= _nextSeat)
        {
            _nextSeat = _now + 1000;
            SeatAll();
        }

        TickCannons();
        TickGround();

        switch (_phase)
        {
            case Phase::Lobby:
            {
                bool const allReady = std::ranges::all_of(_members, [](Member const& member) { return !member.present || member.ready; });
                if (allReady)
                    StartCountdown();
                else if (_lobbyUntil && _now >= _lobbyUntil)
                    BeginLeaving();
                break;
            }
            case Phase::Countdown:
            {
                uint32 const left = CountdownLeft(int64(_phaseEnd) - int64(_now));
                if (left != _lastCount && left > 0)
                {
                    _lastCount = left;
                    Tell(std::to_string(left), true);
                }
                if (_now >= _phaseEnd)
                    StartPlay();
                break;
            }
            case Phase::Play:
            {
                SpawnDucks(DucksToSpawn(_ducksAlive, _round));
                if (_goldenAt && _now >= _goldenAt)
                {
                    _goldenAt = _now + urand(GoldenMinSeconds, GoldenMaxSeconds) * 1000;
                    SpawnGolden();
                }
                if (_now >= _frogAt)
                {
                    _frogAt = _now + urand(FrogEveryMin, FrogEveryMax) * 1000;
                    SpawnFrogs();
                }
                if (_bearAt && _now >= _bearAt)
                {
                    _bearAt = _now + urand(BearEveryMin, BearEveryMax) * 1000;
                    SpawnBears();
                }

                int64 const leftMs = int64(_phaseEnd) - int64(_now);
                if (!_timerThree && leftMs <= 180000)
                {
                    _timerThree = true;
                    Tell("|cffff8000[TIMER]|r 3 minutes remaining!");
                }
                if (!_timerOne && leftMs <= 60000)
                {
                    _timerOne = true;
                    Tell("|cffff8000[TIMER]|r 1 minute remaining!");
                }
                if (_now >= _nextStatus)
                {
                    _nextStatus = _now + StatusEverySeconds * 1000;
                    Tell("End of Game: " + FormatClock(int32(leftMs / 1000)) + "   Ducks Killed: " + std::to_string(_ducksKilled) +
                        "   Team: " + std::to_string(CurrentScore()) + " / " + std::to_string(CurrentTarget()), true);
                }

                if (AliveCannons().empty())
                {
                    Tell(DuckHuntTag + "All the cannons are destroyed!", true);
                    EndGame("cannons");
                }
                else if (_now >= _phaseEnd)
                    EndGame("time");
                break;
            }
            default:
                break;
        }
    }

    bool Session::SkipCountdown()
    {
        if (_phase == Phase::Lobby)
            StartCountdown();
        if (_phase != Phase::Countdown)
            return false;

        _phaseEnd = _now;
        return true;
    }

    bool Session::SetTimeLeft(uint32 seconds)
    {
        if (_phase != Phase::Play)
            return false;

        _phaseEnd = _now + seconds * 1000;
        return true;
    }

    bool Session::SetRound(uint32 round)
    {
        if (_phase != Phase::Lobby || round < 1)
            return false;

        _round = round - 1;
        return true;
    }

    bool Session::ForceEnd(bool win)
    {
        if (_phase != Phase::Play)
            return false;

        EndGame("forced", win);
        return true;
    }

    bool Session::Spawn(SpawnKind kind)
    {
        if (_phase != Phase::Play)
            return false;

        switch (kind)
        {
            case SpawnKind::Golden:
                SpawnGolden();
                break;
            case SpawnKind::Frogs:
                SpawnFrogs();
                break;
            case SpawnKind::Bear:
                SpawnBears();
                break;
            case SpawnKind::Bomb:
                SpawnDucks(1, true);
                break;
        }
        return true;
    }

    std::string Session::Describe() const
    {
        static constexpr std::array<char const*, 4> PhaseNames = { "lobby", "countdown", "play", "leaving" };
        uint32 frogs = 0;
        uint32 bears = 0;
        for (auto const& [guid, target] : _targets)
        {
            frogs += !target.dead && target.kind == TargetKind::Frog;
            bears += !target.dead && target.kind == TargetKind::Bear;
        }
        uint32 alive = 0;
        for (auto const& [guid, cannon] : _cannons)
            if (Creature* creature = GetCreature(guid); creature && creature->IsAlive())
                ++alive;

        std::string text = "Duck Hunt: " + std::string(PhaseNames[uint8(_phase)]) + ", round " + std::to_string(_round) +
            ", score " + std::to_string(CurrentScore()) + " / " + std::to_string(CurrentTarget());
        if (_phase == Phase::Play)
            text += ", time left " + FormatClock(int32((int64(_phaseEnd) - int64(_now)) / 1000));
        text += ", ducks " + std::to_string(_ducksAlive) + ", frogs " + std::to_string(frogs) + ", bears " +
            std::to_string(bears) + ", cannons " + std::to_string(alive) + "/" + std::to_string(_cannons.size()) + ".";
        for (Member const& member : _members)
            text += " " + member.name + " " + std::to_string(member.earned) + "/-" + std::to_string(member.lost) +
                (member.ready ? " ready" : "") + (member.present ? "" : " (not arrived)") + ";";
        return text;
    }

    void Session::Stop()
    {
        BeginLeaving();
    }

    Session* FindSession(Map* map)
    {
        return AzzarFaire::FindSession<Session>(map);
    }

    bool StartGame(Player* starter)
    {
        StartOptions options;
        options.game = Game::DuckHunt;
        options.mapId = MapId;
        options.maxPlayers = MaxPlayers;
        options.joinRange = JoinRange;
        options.timeoutMs = PendingTimeoutMs;
        options.arrival = [](uint8 slot)
        {
            float const angle = CannonAngle(slot);
            Point const spot = Polar(CannonRadius - 2.5f, angle, Centre.z + 0.3f);
            return Position(spot.x, spot.y, spot.z, angle);
        };
        return !HasPendingStart(starter->GetGUID()) && RegisterStart(starter, options);
    }
}
