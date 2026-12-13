#include "AzzarFaireBulletRomperSession.h"
#include "Chat.h"
#include "Creature.h"
#include "Group.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "Random.h"
#include "ScriptedGossip.h"
#include "StringFormat.h"
#include "TemporarySummon.h"
#include "Vehicle.h"
#include "WorldSession.h"
#include <algorithm>
#include <cmath>
#include <numbers>
#include <utility>

namespace AzzarFaire::BulletRomper
{
    namespace
    {
        std::string const RomperTag = "|cff7fff00[BULLET ROMPER]|r ";
        std::string const EventTag = "|cffff8000Azzar Event:|r ";
        constexpr float Pi = std::numbers::pi_v<float>;
        constexpr uint32 RoundEvents = 1;
        constexpr uint8 RocketAnimTier = UNIT_BYTE1_FLAG_ALWAYS_STAND | UNIT_BYTE1_FLAG_HOVER;

        Point PointOf(WorldObject const* object)
        {
            return { object->GetPositionX(), object->GetPositionY(), object->GetPositionZ() };
        }

        float Bearing(Point from, Point to)
        {
            return std::atan2(to.y - from.y, to.x - from.x);
        }

        Point Polar(Point from, float radius, float angle, float z)
        {
            return { from.x + radius * std::cos(angle), from.y + radius * std::sin(angle), z };
        }

        Point RandomSpot(float minRadius, float maxRadius, float z)
        {
            return Polar(Centre, frand(minRadius, maxRadius), frand(0.0f, 2.0f * Pi), z);
        }

        void MoveStraight(Creature* creature, Point to)
        {
            creature->GetMotionMaster()->MovePoint(0, to.x, to.y, to.z, FORCED_MOVEMENT_NONE, 0.0f, 0.0f, false);
        }

        std::vector<Player*> Joining(Player* starter)
        {
            std::vector<Player*> members = { starter };
            Group* group = starter->GetGroup();
            if (!group)
                return members;

            for (GroupReference* reference = group->GetFirstMember(); reference; reference = reference->next())
            {
                Player* member = reference->GetSource();
                if (members.size() >= MaxSeats)
                    break;
                if (!member || member == starter || !member->IsInWorld() || !member->IsAlive())
                    continue;
                if (member->GetMapId() != starter->GetMapId() || !member->IsWithinDistInMap(starter, JoinRange))
                    continue;
                members.push_back(member);
            }
            return members;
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

    Session::Member* Session::MemberOf(Unit* caster)
    {
        if (!caster || _phase != Phase::Playing)
            return nullptr;

        if (Member* member = FindMember(caster->GetGUID()))
            return member;

        auto const owner = _mechaOwner.find(caster->GetGUID());
        return owner == _mechaOwner.end() ? nullptr : FindMember(owner->second);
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

    Creature* Session::Boss() const
    {
        return GetCreature(_boss);
    }

    Creature* Session::MechaOf(Member const& member) const
    {
        return GetCreature(member.mecha);
    }

    bool Session::IsMember(ObjectGuid player) const
    {
        return FindMember(player) != nullptr;
    }

    uint32 Session::Count() const
    {
        return uint32(_members.size());
    }

    uint32 Session::PresentCount() const
    {
        return uint32(std::ranges::count_if(_members, [this](Member const& member)
        {
            return GetPlayer(member) != nullptr;
        }));
    }

    uint32 Session::BossPercentNow() const
    {
        Creature* boss = Boss();
        return boss ? BossPercent(boss->GetHealth(), _bossMax) : 0;
    }

    std::vector<ObjectGuid> Session::Standing() const
    {
        std::vector<ObjectGuid> standing;
        for (Member const& member : _members)
            if (!member.out && GetPlayer(member))
                standing.push_back(member.guid);
        return standing;
    }

    std::optional<Point> Session::RandomMechaSpot() const
    {
        std::vector<ObjectGuid> const standing = Standing();
        if (standing.empty())
            return std::nullopt;

        Member const* member = FindMember(standing[urand(0, uint32(standing.size() - 1))]);
        Player* player = member ? GetPlayer(*member) : nullptr;
        return player ? std::optional<Point>(PointOf(player)) : std::nullopt;
    }

    void Session::Tell(std::string const& text) const
    {
        for (Member const& member : _members)
            if (Player* player = GetPlayer(member))
                ChatHandler(player->GetSession()).SendSysMessage(text);
    }

    void Session::Tell(std::string const& text, std::string const& center) const
    {
        for (Member const& member : _members)
            if (Player* player = GetPlayer(member))
            {
                ChatHandler(player->GetSession()).SendSysMessage(text);
                player->GetSession()->SendAreaTriggerMessage(center);
            }
    }

    void Session::PlayMusic(uint32 music) const
    {
        for (Member const& member : _members)
            if (Player* player = GetPlayer(member))
                player->PlayDirectMusic(music, player);
    }

    Creature* Session::Summon(uint32 entry, Point at, float orientation, uint32 lifeMs)
    {
        Position const where(at.x, at.y, at.z, orientation);
        TempSummon* summon = InSessionPhase(_map->SummonCreature(entry, where, nullptr, lifeMs));
        if (summon)
            summon->SetTempSummonType(TEMPSUMMON_TIMED_DESPAWN);
        return summon;
    }

    Creature* Session::Helper(uint32 entry, Point at, uint32 lifeMs, uint32 aura)
    {
        Creature* helper = Summon(entry, at, 0.0f, lifeMs);
        if (!helper)
            return nullptr;

        helper->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        helper->SetWalk(false);
        if (aura)
            helper->AddAura(aura, helper);
        return helper;
    }

    void Session::Despawn(ObjectGuid guid, Milliseconds delay)
    {
        if (Creature* creature = GetCreature(guid))
            creature->DespawnOrUnsummon(delay);
    }

    void Session::DespawnAll(std::vector<ObjectGuid>& guids)
    {
        for (ObjectGuid const& guid : guids)
            Despawn(guid);
        guids.clear();
    }

    void Session::OnPlayerEnter(Player* player)
    {
        Member* member = FindMember(player->GetGUID());
        if (!member)
            return;

        member->present = true;
        if (!_lobbyOpen)
        {
            _lobbyOpen = true;
            OpenLobby();
        }
    }

    void Session::OnPlayerLeave(Player* player)
    {
        RemoveMember(player->GetGUID());
    }

    void Session::RemoveMember(ObjectGuid player)
    {
        Member* member = FindMember(player);
        if (!member)
            return;

        DropMecha(*member, nullptr, false);
        std::erase_if(_members, [player](Member const& each) { return each.guid == player; });
        RescaleBoss();
    }

    void Session::RescaleBoss()
    {
        if ((_phase != Phase::Countdown && _phase != Phase::Playing) || _members.empty())
            return;

        Creature* boss = Boss();
        if (!boss || !boss->IsAlive())
            return;

        uint64 damage = 0;
        for (Member const& member : _members)
            damage += member.bossDamage;

        BossHealth const health = RescaledBoss(Count(), damage);
        _bossMax = health.max;
        _bossGuard = health.current;
        boss->SetMaxHealth(health.max);
        boss->SetHealth(health.current);
    }

    void Session::OnBossDamage(Unit* attacker, uint32& damage)
    {
        if (!attacker)
            return;

        ObjectGuid pilot;
        if (attacker->IsPlayer())
        {
            Member const* member = FindMember(attacker->GetGUID());
            if (!member)
                return;
            if (member->out)
            {
                damage = 0;
                return;
            }
            pilot = member->guid;
        }
        else if (auto const owner = _mechaOwner.find(attacker->GetGUID()); owner != _mechaOwner.end())
            pilot = owner->second;

        Member* member = FindMember(pilot);
        Creature* boss = Boss();
        if (member && boss)
            member->bossDamage += std::min(damage, boss->GetHealth());
    }

    bool Session::BoostRecharging(Unit* caster)
    {
        Member* member = MemberOf(caster);
        Player* player = member ? GetPlayer(*member) : nullptr;
        if (!player || member->out || _now >= member->flyReady)
            return false;

        player->GetSession()->SendAreaTriggerMessage(Acore::StringFormat("Boost recharging: {} s",
            BoostSecondsLeft(member->flyReady - _now)));
        return true;
    }

    void Session::OnBoost(Unit* caster)
    {
        Member* member = MemberOf(caster);
        Player* player = member ? GetPlayer(*member) : nullptr;
        if (!player || member->out || _now < member->flyReady)
            return;

        member->flyUntil = _now + FlyMs;
        member->flyReady = _now + FlyCooldownMs;
        if (Creature* mecha = MechaOf(*member))
            mecha->AddAura(SpellFlyAura, mecha);
        player->GetSession()->SendAreaTriggerMessage(Acore::StringFormat("BOOST! Hold JUMP to climb ({} s)",
            FlyMs / 1000));
    }

    void Session::SetReady(Player* player)
    {
        Member* member = FindMember(player->GetGUID());
        if (!member || _phase != Phase::Ready || member->ready)
            return;

        member->ready = true;
        player->CastSpell(player, SpellReady, true);
        if (!player->HasAura(SpellReady))
            player->AddAura(SpellReady, player);
        Tell(RomperTag + member->name + " is ready.");
        if (std::ranges::any_of(_members, [](Member const& each) { return !each.ready; }))
            Tell(EventTag + "Every player must be ready before the round can start.",
                "Every player must be ready before the round can start.");
    }

    void Session::SendHome(Player* player) const
    {
        player->TeleportTo(FaireMap, FaireSpot[0], FaireSpot[1], FaireSpot[2], FaireSpot[3]);
    }

    void Session::Leave(Player* player)
    {
        if (Member* member = FindMember(player->GetGUID()))
        {
            player->RemoveAurasDueToSpell(SpellReady);
            player->PlayDirectMusic(0, player);
            DropMecha(*member, player, false);
            RemoveMember(player->GetGUID());
        }
        SendHome(player);
        ChatHandler(player->GetSession()).SendSysMessage(RomperTag + "Back to the Faire you go!");
    }

    bool Session::OnPortalHello(Player* player, Creature* portal)
    {
        ClearGossipMenuFor(player);
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Exit!", GOSSIP_SENDER_MAIN, PortalActionExit,
            "Are you sure you want to exit?", 0, false);
        SendGossipMenuFor(player, TextExit, portal->GetGUID());
        return true;
    }

    bool Session::OnPortalSelect(Player* player, Creature* /*portal*/, uint32 action)
    {
        if (action != PortalActionExit)
            return false;

        CloseGossipMenuFor(player);
        Leave(player);
        return true;
    }

    void Session::OpenLobby()
    {
        if (Creature* rikky = Summon(RikkyEntry, { Centre.x, Centre.y, Centre.z + 0.1f }, 0.0f, SummonLifeMs))
        {
            _rikky = rikky->GetGUID();
            rikky->ReplaceAllNpcFlags(UNIT_NPC_FLAG_GOSSIP);
            rikky->Mount(HeadDisplay);
            rikky->SetWalk(false);
            rikky->SetSpeed(MOVE_RUN, RikkySpeed, true);
            MoveStraight(rikky, RikkyRideEnd);
        }

        _lobbyAt = _now;
        _bossOut = false;
        _felPortal = false;
        _portalAt = 0;
        if (GetCreature(_exit))
            return;

        if (Creature* exit = Summon(ExitEntry, ExitSpot, Pi, SummonLifeMs))
        {
            _exit = exit->GetGUID();
            exit->SetDisplayId(ExitDisplay);
            exit->SetObjectScale(ExitScale);
            exit->ReplaceAllNpcFlags(UNIT_NPC_FLAG_GOSSIP);
            exit->SetControlled(true, UNIT_STATE_ROOT);
        }
    }

    void Session::DrawFelPortal()
    {
        Despawn(_felPortalGuid);
        Despawn(_beamOrigin);
        DespawnAll(_beamTargets);
        for (std::vector<ObjectGuid>& spot : _strikeSpots)
            DespawnAll(spot);
        _felPortalGuid.Clear();
        _beamOrigin.Clear();
        _strikeSpots.clear();
        _strikeBusy.clear();

        Creature* portal = Summon(ZoneEntry, PortalSpot, 0.0f, PortalTimeMs);
        if (!portal)
            return;

        _felPortalGuid = portal->GetGUID();
        portal->SetDisableGravity(true);
        portal->SetDisplayId(PortalDisplay);
        portal->SetObjectScale(PortalScale);
        portal->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);

        _nextBeam = _now + FirstBeamMs;
        if (Creature* origin = Summon(ZoneEntry, BeamOrigin, 0.0f, PortalTimeMs))
        {
            origin->SetDisableGravity(true);
            origin->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
            _beamOrigin = origin->GetGUID();
        }
        for (std::size_t index = 0; index < BeamPoints.size(); ++index)
            if (Creature* target = Summon(ZoneEntry, BeamPoint(index), 0.0f, PortalTimeMs))
            {
                target->SetDisableGravity(true);
                target->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
                _beamTargets.push_back(target->GetGUID());
            }

        _nextStrike = _now + FirstStrikeMs;
        for (std::size_t spot = 0; spot < StrikeLaterals.size(); ++spot)
        {
            std::vector<ObjectGuid> twins;
            for (uint32 twin = 0; twin < BoltTwin; ++twin)
                if (Creature* strike = Summon(ZoneEntry, StrikePoint(spot, twin), 0.0f, PortalTimeMs))
                {
                    strike->SetObjectScale(StrikeScale(twin));
                    strike->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
                    twins.push_back(strike->GetGUID());
                }
            _strikeSpots.push_back(twins);
            _strikeBusy.push_back(0);
        }
    }

    void Session::TickLobby()
    {
        if (!_lobbyOpen)
            return;

        if (!_felPortal && _now >= _lobbyAt + PortalAfterMs)
        {
            _felPortal = true;
            _portalAt = _now;
            PlayMusic(MusicIntro);
            DrawFelPortal();
        }

        if (_felPortalGuid && !_beamTargets.empty() && _now >= _nextBeam)
        {
            _nextBeam = _now + urand(BeamMinMs, BeamMaxMs);
            Creature* portal = GetCreature(_felPortalGuid);
            Creature* target = GetCreature(_beamTargets[urand(0, uint32(_beamTargets.size() - 1))]);
            if (portal && target)
            {
                Creature* origin = GetCreature(_beamOrigin);
                (origin ? origin : portal)->CastSpell(target, SpellBolt, true);
            }
            else
                _felPortalGuid.Clear();
        }

        if (_felPortalGuid && !_strikeSpots.empty() && _now >= _nextStrike)
        {
            _nextStrike = _now + urand(BoltMinMs, BoltMaxMs);
            if (GetCreature(_felPortalGuid))
            {
                std::size_t const count = _strikeSpots.size();
                std::size_t spot = urand(0, uint32(count - 1));
                uint32 const shots = roll_chance_i(BoltDoublePercent) ? 2 : 1;
                for (uint32 shot = 0; shot < shots; ++shot)
                {
                    if (_strikeBusy[spot] > _now)
                        spot = (spot + 1) % count;
                    if (_strikeBusy[spot] <= _now)
                    {
                        _strikeBusy[spot] = _now + BoltBusyMs;
                        for (ObjectGuid const& guid : _strikeSpots[spot])
                            if (Creature* strike = GetCreature(guid))
                            {
                                strike->SetDisplayId(BoltDisplay);
                                _scheduler.Schedule(Milliseconds(BoltLifeMs), [this, guid](TaskContext)
                                {
                                    if (Creature* hidden = GetCreature(guid))
                                        hidden->SetDisplayId(BoltHideDisplay);
                                });
                            }
                    }
                    spot = OppositeStrikeSpot(spot);
                }
            }
        }

        if (_bossOut || Boss() || !_portalAt || _now < _portalAt + BossOutAfterMs)
            return;

        _bossOut = true;
        Creature* boss = SpawnBoss(WaitSpot);
        if (!boss)
            return;

        Rockets(boss, true);
        boss->NearTeleportTo(LandStart.x, LandStart.y, LandStart.z, Bearing(PortalSpot, Centre));
        float const rate = LandRate();
        boss->SetSpeed(MOVE_FLIGHT, rate, true);
        boss->SetSpeed(MOVE_RUN, rate, true);
        MoveStraight(boss, { WaitSpot.x, WaitSpot.y, Centre.z + 0.3f });
        _landingFrom = _now;
    }

    Creature* Session::SpawnBoss(Point at)
    {
        Creature* boss = Summon(BossEntry, { at.x, at.y, Centre.z + 0.1f }, Bearing(at, Centre), SummonLifeMs);
        if (!boss)
            return nullptr;

        _boss = boss->GetGUID();
        boss->SetObjectScale(BossScale);
        boss->SetReactState(REACT_PASSIVE);
        boss->SetImmuneToPC(true);
        boss->SetControlled(true, UNIT_STATE_ROOT);
        boss->SetLevel(BossLevel);
        return boss;
    }

    void Session::Rockets(Creature* boss, bool on)
    {
        if (on)
        {
            boss->SetControlled(false, UNIT_STATE_ROOT);
            boss->SetDisableGravity(true);
            boss->SetHover(true);
            boss->SetByteValue(UNIT_FIELD_BYTES_1, UNIT_BYTES_1_OFFSET_ANIM_TIER, RocketAnimTier);
            boss->AddAura(SpellHover, boss);
            boss->SetWalk(false);
            return;
        }

        boss->RemoveAurasDueToSpell(SpellHover);
        boss->SetByteValue(UNIT_FIELD_BYTES_1, UNIT_BYTES_1_OFFSET_ANIM_TIER, 0);
        boss->SetHover(false);
        boss->SetDisableGravity(false);
    }

    void Session::WatchLanding()
    {
        if (!_landingFrom)
            return;

        Creature* boss = Boss();
        if (!boss || _phase == Phase::Countdown || _phase == Phase::Playing)
        {
            _landingFrom.reset();
            return;
        }

        uint32 const elapsed = _now - *_landingFrom;
        if (elapsed < LandWatchFromMs)
            return;

        if (Landed(Planar(PointOf(boss), WaitSpot), boss->GetPositionZ() - Centre.z, elapsed))
        {
            _landingFrom.reset();
            TouchDown(boss);
        }
    }

    void Session::TouchDown(Creature* boss)
    {
        boss->StopMoving();
        Rockets(boss, false);
        boss->NearTeleportTo(WaitSpot.x, WaitSpot.y, WaitSpot.z, boss->GetOrientation());
        boss->SetControlled(true, UNIT_STATE_ROOT);
        boss->SetSpeed(MOVE_RUN, 1.0f, true);
        boss->SendPlaySpellVisual(KitSlam);
    }

    void Session::StartSlide(Point target, uint32 ms)
    {
        Creature* boss = Boss();
        if (!boss)
            return;

        boss->SetControlled(false, UNIT_STATE_ROOT);
        boss->SetEmoteState(Emote(SlideEmote));
        boss->SetFacingTo(Bearing(PointOf(boss), target));
        boss->AddAura(SpellSlidePose, boss);
        _slide = {};
        _slide.active = true;
        _slide.target = target;
        _slide.distance = Planar(PointOf(boss), target);
        _slide.ms = ms;
        _slide.startedAt = _now;
    }

    void Session::WatchSlide()
    {
        if (!_slide.active)
            return;

        Creature* boss = Boss();
        if (!boss)
        {
            _slide.active = false;
            return;
        }

        uint32 const elapsed = _now - _slide.startedAt;
        if (!_slide.moved && elapsed >= SlideLeadMs)
        {
            _slide.moved = true;
            if (boss->HasAura(SpellSlidePose))
            {
                boss->SetWalk(false);
                boss->SetSpeed(MOVE_RUN, MoveRate(_slide.distance, SlideMoveMs(_slide.ms)), true);
                MoveStraight(boss, { _slide.target.x, _slide.target.y, Centre.z + 0.1f });
            }
        }

        if (elapsed < SlideWatchAfterMs)
            return;

        if (!boss->HasAura(SpellSlidePose))
        {
            _slide.active = false;
            return;
        }

        if (SlideOver(Planar(PointOf(boss), _slide.target), elapsed, _slide.ms))
        {
            boss->RemoveAurasDueToSpell(SpellSlidePose);
            _slide.active = false;
        }
    }

    bool Session::SetUp()
    {
        Creature* boss = Boss();
        if (!boss)
            boss = SpawnBoss(WaitSpot);
        if (!boss)
            return false;

        _bossMax = BossMaxHealth(Count());
        boss->SetMaxHealth(_bossMax);
        boss->SetHealth(_bossMax);
        Despawn(_rikky, Milliseconds(HelperRemoveMs));
        Despawn(_exit, Milliseconds(HelperRemoveMs));
        _rikky.Clear();
        _exit.Clear();
        for (Member& member : _members)
            if (Player* player = GetPlayer(member))
            {
                player->RemoveAurasDueToSpell(SpellReady);
                member.hp = FullMecha;
                member.out = false;
                member.busyUntil = _now + BusySetUpMs;
            }
        return true;
    }

    void Session::BeginCountdown()
    {
        if (!SetUp())
        {
            Cleanup();
            return;
        }

        _phase = Phase::Countdown;
        _countAt = _now;
        _lastCount = -1;
        _mechaIndex = 0;
        _introRush = false;
        _introLand = false;
        _introSeat = false;
        PlayMusic(0);
        Tell(EventTag + "Round " + std::to_string(_round) + " is starting!");
        Tell(RomperTag + "1 = basic shot, 2 = super shot, 3 = boost (a few seconds in the air). Target the Fel "
            "Reaver. Dodge the orbs and the fel marks, run over the red fire to snuff it out, shoot the Fel Pillars "
            "down, boost (3, then hold jump) if the floor turns green.");
    }

    void Session::TickIntro()
    {
        uint32 const elapsed = _now - _countAt;
        if (!_introRush)
        {
            _introRush = true;
            StartSlide(StandSpot, BossRushMs);
        }

        if (_mechaIndex < _members.size() && elapsed >= MechDropDueMs(_mechaIndex))
        {
            Member& member = _members[_mechaIndex];
            if (GetPlayer(member) && !member.mecha)
                FlyInMecha(member);
            ++_mechaIndex;
        }

        if (!_introLand && elapsed >= StompAtMs)
            Stomp();

        if (!_introSeat && elapsed >= SeatAtMs)
        {
            _introSeat = true;
            for (Member& member : _members)
                if (Player* player = GetPlayer(member); player && !Seat(member, player))
                    ChatHandler(player->GetSession()).SendSysMessage(RomperTag +
                        "Could not seat you in your mecha: click it to get in.");
        }

        int32 const number = CountdownNumber(elapsed);
        if (number == _lastCount)
            return;

        _lastCount = number;
        if (number > 0)
            Tell(RomperTag + std::to_string(number) + "...", std::to_string(number));
        else
            StartPlay();
    }

    void Session::Stomp()
    {
        _introLand = true;
        _slide.active = false;
        Creature* boss = Boss();
        if (!boss)
            return;

        if (Planar(PointOf(boss), StandSpot) > StompSnapDistance)
        {
            boss->StopMoving();
            boss->NearTeleportTo(StandSpot.x, StandSpot.y, StandSpot.z, Bearing(StandSpot, Centre));
        }
        Rockets(boss, false);
        boss->NearTeleportTo(boss->GetPositionX(), boss->GetPositionY(), Centre.z + 0.1f,
            Bearing(PointOf(boss), Centre));
        boss->RemoveAurasDueToSpell(SpellSlidePose);
        boss->SetControlled(true, UNIT_STATE_ROOT);
        boss->SetSpeed(MOVE_RUN, 1.0f, true);
        boss->SetEmoteState(EMOTE_ONESHOT_NONE);
        boss->SendPlaySpellVisual(KitSlam);
    }

    void Session::FlyInMecha(Member& member)
    {
        Point const start = MechDropStart(member.slot, Count());
        Point const landing = MechLanding(member.slot, Count());
        Creature* mecha = Summon(MechaEntry, start, Pi, SummonLifeMs);
        if (!mecha)
            return;

        member.mecha = mecha->GetGUID();
        member.landAt = landing;
        _mechaOwner[member.mecha] = member.guid;
        mecha->GetMotionMaster()->MoveJump(landing.x, landing.y, landing.z, MechInSpeed, MechJumpUp);
    }

    bool Session::Seat(Member& member, Player* player)
    {
        Creature* mecha = MechaOf(member);
        if (!mecha)
            return Board(member, player);

        if (member.landAt && (Planar(PointOf(mecha), *member.landAt) > MechLandSlack ||
            mecha->GetPositionZ() > Centre.z + MechLandHeight))
        {
            mecha->StopMoving();
            mecha->NearTeleportTo(member.landAt->x, member.landAt->y, member.landAt->z, player->GetOrientation());
        }
        return Enter(member, player, mecha);
    }

    bool Session::Board(Member& member, Player* player)
    {
        Creature* mecha = Summon(MechaEntry, { player->GetPositionX(), player->GetPositionY(), Centre.z + 0.2f },
            player->GetOrientation(), SummonLifeMs);
        if (!mecha)
            return false;

        member.mecha = mecha->GetGUID();
        member.landAt.reset();
        _mechaOwner[member.mecha] = member.guid;
        return Enter(member, player, mecha);
    }

    bool Session::Enter(Member& member, Player* player, Creature* mecha)
    {
        mecha->SetDisableGravity(false);
        mecha->RemoveAurasDueToSpell(SpellFlyAura);
        mecha->SetSpeed(MOVE_RUN, MechSpeed, true);
        mecha->SetSpeed(MOVE_FLIGHT, MechFly, true);
        mecha->setPowerType(POWER_ENERGY);
        if (!mecha->GetMaxPower(POWER_ENERGY))
            mecha->SetMaxPower(POWER_ENERGY, DefaultMaxEnergy);
        mecha->SetPower(POWER_ENERGY, mecha->GetMaxPower(POWER_ENERGY));

        Vehicle* kit = mecha->GetVehicleKit();
        if (!kit)
            return false;

        player->CastSpell(mecha, SpellRide, true);
        if (!kit->GetPassenger(0))
            player->EnterVehicle(mecha, 0);
        if (_phase != Phase::Playing)
            Hold(mecha, true);
        if (member.hp < FullMecha)
            mecha->SetHealth(MechaHealth(mecha->GetMaxHealth(), member.hp));

        Unit* passenger = kit->GetPassenger(0);
        return passenger && passenger->GetGUID() == member.guid;
    }

    void Session::Hold(Creature* mecha, bool on)
    {
        if (!mecha)
            return;

        if (on)
            mecha->AddAura(SpellStun, mecha);
        else
            mecha->RemoveAurasDueToSpell(SpellStun);
        mecha->SetControlled(on, UNIT_STATE_ROOT);
    }

    void Session::DropMecha(Member& member, Player* player, bool exploded)
    {
        if (Creature* mecha = MechaOf(member))
        {
            if (player && player->GetVehicleBase() == mecha)
                player->ExitVehicle();
            mecha->DespawnOrUnsummon(Milliseconds(exploded ? ExplodedMechaRemoveMs : HelperRemoveMs));
        }
        _mechaOwner.erase(member.mecha);
        member.mecha.Clear();
    }

    void Session::EndBoost(Creature* mecha)
    {
        mecha->RemoveAurasDueToSpell(SpellFlight);
        mecha->RemoveAurasDueToSpell(SpellFlyAura);
        mecha->SetCanFly(false);
        mecha->SetDisableGravity(false);
        mecha->SetHover(false);
        mecha->NearTeleportTo(mecha->GetPositionX(), mecha->GetPositionY(), Centre.z + BoostEndLift,
            mecha->GetOrientation());
    }

    bool Session::Hurt(ObjectGuid memberGuid, uint32 percent, std::string const& what)
    {
        Member* member = FindMember(memberGuid);
        Player* player = member ? GetPlayer(*member) : nullptr;
        if (!member || member->out || !player)
            return false;
        if (Shielded(member->flyUntil > _now, player->GetPositionZ() - Centre.z))
            return false;

        member->hp = MechaAfterHit(member->hp, percent);
        ++member->hits;
        if (member->hp > 0)
        {
            if (Creature* mecha = MechaOf(*member))
                mecha->SetHealth(MechaHealth(mecha->GetMaxHealth(), member->hp));
            player->GetSession()->SendAreaTriggerMessage(Acore::StringFormat("{}!  Mecha: {}%", what,
                std::max(1, member->hp)));
            return true;
        }

        member->out = true;
        DropMecha(*member, player, true);
        Tell(RomperTag + member->name + "'s mecha was destroyed!", member->name + "'s mecha was destroyed!");
        return true;
    }

    void Session::StartPlay()
    {
        _phase = Phase::Playing;
        _startedAt = _now;
        _endAt = _now + GameSeconds * 1000;
        _musicAt = _now;
        PlayMusic(MusicFight);
        _nextRing = _now + RingFirstMs;
        _nextFan = _now + FanFirstMs;
        _nextPuddle = _now + ZoneFirstMs;
        _nextCarpet = _now + CarpetFirstMs;
        _nextVortex = _now + VortexFirstMs;
        _nextPillar = _now + PillarFirstMs;
        _nextSpiral = _now + SpiralFirstMs;
        _nextHoly = _now + HolyEveryMs;
        _nextEnergy = _now;
        _bossGuard = _bossMax;
        if (Creature* boss = Boss())
        {
            boss->SetImmuneToPC(false);
            boss->SetHealth(_bossMax);
        }

        for (Member& member : _members)
        {
            if (Player* player = GetPlayer(member); player && !MechaOf(member))
                Board(member, player);
            member.busyUntil = _now + BusyFightMs;
            Hold(MechaOf(member), false);
        }
        Tell(RomperTag + "Fight! End of Game: " + FormatClock(GameSeconds), "FIGHT!");
    }

    void Session::TickMember(Member& member, Player* player)
    {
        Point const at = PointOf(player);
        if (member.flyUntil && _now >= member.flyUntil)
        {
            member.flyUntil = 0;
            if (Creature* mecha = MechaOf(member))
                EndBoost(mecha);
            member.landCheck = _now + LandCheckMs;
            player->GetSession()->SendAreaTriggerMessage("Boost over.");
        }
        else if (member.landCheck && _now >= member.landCheck)
        {
            member.landCheck = 0;
            if (at.z > Centre.z + AirSafe)
            {
                DropMecha(member, player, false);
                player->NearTeleportTo(at.x, at.y, Centre.z + 0.5f, player->GetOrientation());
                member.busyUntil = _now + BusyLandMs;
                member.reboardAt = _now + ReboardMs;
            }
        }

        if (!member.flyUntil && !member.landCheck && _now > member.busyUntil && at.z > Centre.z + AirGuard)
        {
            if (!member.upSince)
                member.upSince = _now;
            if (_now - member.upSince >= FlightGuardMs)
            {
                if (Creature* mecha = MechaOf(member))
                    EndBoost(mecha);
                member.upSince = 0;
                member.landCheck = _now + LandCheckMs;
                player->GetSession()->SendAreaTriggerMessage("Boost over.");
            }
        }
        else
            member.upSince = 0;

        if (OutOfTent(Planar(at, Centre), at.z))
        {
            DropMecha(member, player, false);
            player->NearTeleportTo(ReturnSpot.x, ReturnSpot.y, ReturnSpot.z, Pi);
            member.busyUntil = _now + BusyLandMs;
            member.reboardAt = _now + ReboardMs;
        }
        else if (!MechaOf(member) && _now > member.busyUntil)
        {
            member.busyUntil = _now + BusyBoardMs;
            Board(member, player);
        }

        if (member.reboardAt && _now >= member.reboardAt)
        {
            member.reboardAt = 0;
            if (!MechaOf(member))
                Board(member, player);
        }
    }

    void Session::SpawnOrb(Point from, float angle, float speed, float lead)
    {
        float const range = OrbRange - lead;
        Point const start = Polar(from, lead, angle, Centre.z + OrbLift);
        Point const end = Polar(start, range, angle, Centre.z + OrbLift);
        uint32 const life = OrbLifeMs(lead, speed);
        Orb orb;
        orb.start = start;
        orb.end = end;
        orb.born = _now;
        orb.life = std::max<uint32>(life, 1);
        if (Creature* creature = Helper(OrbEntry, start, life + OrbLingerMs, SpellOrbVisual))
        {
            creature->SetSpeed(MOVE_RUN, speed / BaseSpeed, true);
            creature->SetSpeed(MOVE_FLIGHT, speed / BaseSpeed, true);
            MoveStraight(creature, end);
            orb.guid = creature->GetGUID();
        }
        _orbs.push_back(orb);
    }

    void Session::OrbRing(Point from, float offset, uint32 count)
    {
        for (uint32 index = 1; index <= count; ++index)
            SpawnOrb(from, offset + 2.0f * Pi * float(index) / float(count), RingSpeed);
    }

    std::vector<Point> Session::OrbSources() const
    {
        std::vector<Point> sources;
        if (!_airPhase)
            return sources;

        for (ObjectGuid const& guid : _pillars)
            if (Creature* pillar = GetCreature(guid))
                sources.push_back(PointOf(pillar));
        return sources;
    }

    void Session::TickOrbs()
    {
        Point from = Centre;
        if (Creature* boss = Boss())
            from = PointOf(boss);

        std::vector<Point> const sources = OrbSources();
        if (_airPhase && sources.empty())
            return;
        if (_now < _quietUntil)
            return;

        if (sources.empty())
        {
            if (_now >= _nextSpiral)
            {
                _nextSpiral = _now + SpiralEveryMs;
                _spiralStart = _now;
                _spiralEnd = _now + SpiralTimeMs;
                _spiralNext = _now;
                _spiralAngle = frand(0.0f, 2.0f * Pi);
                _spiralDirection = urand(0, 1) ? 1.0f : -1.0f;
            }
            if (_spiralEnd)
            {
                uint32 spawned = 0;
                while (_spiralNext <= _now && _spiralNext < *_spiralEnd && spawned < SpiralCatchUpOrbs)
                {
                    float const lead = float(_now - _spiralNext) / 1000.0f * SpiralSpeed;
                    uint32 const arms = SpiralArmsAt(_spiralNext - _spiralStart);
                    for (uint32 arm = 0; arm < arms; ++arm)
                        SpawnOrb(from, _spiralAngle + 2.0f * Pi * float(arm) / float(SpiralArms), SpiralSpeed, lead);
                    _spiralAngle += SpiralTurn * _spiralDirection;
                    _spiralNext += SpiralStepMs;
                    ++spawned;
                }
            }
            if (!_edge && _nextPillar && _waveFor != _nextPillar && _now + WaveBeforeAirMs >= _nextPillar)
            {
                _waveFor = _nextPillar;
                _waveLeft = WaveRings;
                _waveNext = _now;
            }
            if (_waveLeft > 0 && _now >= _waveNext)
            {
                --_waveLeft;
                _waveNext = _now + WaveStepMs;
                OrbRing(from, frand(0.0f, 2.0f * Pi), RingOrbs);
            }
        }

        if (_secondRing && _now >= _secondRing->due)
        {
            if (_secondRing->sources.empty())
                OrbRing(from, _secondRing->offset, RingOrbs);
            else
                for (Point const& source : _secondRing->sources)
                    OrbRing(source, _secondRing->offset, PillarRingOrbs);
            _secondRing.reset();
        }

        if (_now >= _nextRing)
        {
            _nextRing = _now + RingEveryMs;
            float const offset = frand(0.0f, 2.0f * Pi);
            if (sources.empty())
                OrbRing(from, offset, RingOrbs);
            else
                for (Point const& source : sources)
                    OrbRing(source, offset, PillarRingOrbs);
            if (urand(1, RingDoubleChance) == 1)
                _secondRing = SecondRing{ _now + RingDoubleDelayMs, offset + Pi / float(RingOrbs), sources };
        }

        if (_now >= _nextFan)
        {
            _nextFan = _now + Aimed(FanEveryMs, Count());
            Point source = from;
            if (!sources.empty())
                source = sources[urand(0, uint32(sources.size() - 1))];
            if (std::optional<Point> const target = RandomMechaSpot())
            {
                float const aim = Bearing(source, *target);
                for (uint32 index = 0; index < FanOrbs; ++index)
                    SpawnOrb(source, FanAngle(aim, index), FanSpeed);
            }
        }

        if (_now >= _nextCarpet)
        {
            _nextCarpet = _now + CarpetEveryMs;
            Point source = from;
            if (!sources.empty())
                source = sources[urand(0, uint32(sources.size() - 1))];
            for (uint32 index = 0; index < CarpetOrbs; ++index)
                SpawnOrb(source, frand(0.0f, 2.0f * Pi), frand(CarpetMinSpeed, CarpetMaxSpeed));
        }

        std::vector<ObjectGuid> const standing = Standing();
        for (auto orb = _orbs.begin(); orb != _orbs.end();)
        {
            float const share = float(_now - orb->born) / float(orb->life);
            Creature* creature = GetCreature(orb->guid);
            if (share >= 1.0f)
            {
                if (creature)
                    creature->DespawnOrUnsummon();
                orb = _orbs.erase(orb);
                continue;
            }

            if (share > OrbLiveShare)
            {
                Point position = { orb->start.x + (orb->end.x - orb->start.x) * share,
                    orb->start.y + (orb->end.y - orb->start.y) * share, orb->start.z };
                if (creature)
                    position = PointOf(creature);
                Point const before = orb->last.value_or(position);
                for (ObjectGuid const& guid : standing)
                {
                    Member const* member = FindMember(guid);
                    Player* player = member ? GetPlayer(*member) : nullptr;
                    if (!player || std::ranges::find(orb->hit, guid) != orb->hit.end())
                        continue;
                    if (OrbHits(PointOf(player), before, position) && Hurt(guid, OrbDamage, "Fel orb"))
                        orb->hit.push_back(guid);
                }
                orb->last = position;
            }
            ++orb;
        }
    }

    void Session::TickPuddles()
    {
        if (_now >= _nextPuddle)
        {
            _nextPuddle = _now + Aimed(ZoneEveryMs, Count());
            if (std::optional<Point> const target = RandomMechaSpot())
            {
                Point const at = { target->x, target->y, Centre.z + 0.1f };
                Creature* zone = Helper(ZoneEntry, at, ZoneWarnMs + ZoneFlashMs + HelperRemoveMs);
                Creature* boss = Boss();
                if (boss && zone)
                    boss->CastSpell(zone, SpellFelCannon, true);
                _puddles.push_back({ zone ? zone->GetGUID() : ObjectGuid::Empty, at, _now + ZoneWarnMs });
            }
        }

        for (auto puddle = _puddles.begin(); puddle != _puddles.end();)
        {
            if (_now < puddle->due)
            {
                ++puddle;
                continue;
            }

            if (Creature* zone = GetCreature(puddle->guid))
            {
                zone->SetObjectScale(ZoneScale);
                zone->AddAura(SpellHitZone, zone);
                zone->DespawnOrUnsummon(Milliseconds(ZoneFlashMs));
            }
            Point const at = puddle->at;
            puddle = _puddles.erase(puddle);
            for (ObjectGuid const& guid : Standing())
                if (Member const* member = FindMember(guid))
                    if (Player* player = GetPlayer(*member); player && Planar(PointOf(player), at) <= ZoneRadius)
                        Hurt(guid, ZoneDamage, "Fel blast");
        }
    }

    void Session::TickVortices()
    {
        if (_now >= _nextVortex)
        {
            uint32 const count = VortexCount(Count());
            _nextVortex = _now + VortexIntervalMs(Count());
            for (uint32 index = 0; index < count; ++index)
            {
                Point const at = RandomSpot(VortexMinRadius, VortexMaxRadius, Centre.z + 0.1f);
                Creature* fire = Helper(SoakEntry, at, VortexTimeMs + VortexLingerMs, SpellFireZone);
                if (fire)
                    fire->SetObjectScale(VortexScale);
                _vortices.push_back({ fire ? fire->GetGUID() : ObjectGuid::Empty, at, _now + VortexTimeMs, 0, _now });
            }
            Tell(RomperTag + (count == 1 ? std::string("Red fire! Run over it to snuff it out before it explodes.") :
                std::to_string(count) + " red fires! Run over them to snuff them out before they explode."),
                "Red fire! Snuff it out!");
        }

        for (auto vortex = _vortices.begin(); vortex != _vortices.end();)
        {
            std::optional<ObjectGuid> soaker;
            for (ObjectGuid const& guid : Standing())
                if (Member const* member = FindMember(guid))
                    if (Player* player = GetPlayer(*member); player &&
                        Planar(PointOf(player), vortex->at) <= VortexRadius &&
                        player->GetPositionZ() <= Centre.z + VortexUp)
                    {
                        soaker = guid;
                        break;
                    }

            if (soaker)
                vortex->soak += _now - vortex->last;
            vortex->last = _now;

            if (vortex->soak >= VortexSoakMs)
            {
                Member* member = soaker ? FindMember(*soaker) : nullptr;
                if (member)
                    ++member->soaked;
                Despawn(vortex->guid, Milliseconds(HelperRemoveMs));
                Tell(RomperTag + (member ? member->name : std::string("Someone")) + " smothered a fiery vortex.");
                vortex = _vortices.erase(vortex);
            }
            else if (_now >= vortex->due)
            {
                if (Creature* fire = GetCreature(vortex->guid))
                {
                    fire->CastSpell(fire, SpellSoakBoom, true);
                    fire->DespawnOrUnsummon(1200ms);
                }
                vortex = _vortices.erase(vortex);
                Tell(RomperTag + "A fiery vortex exploded!", "A fiery vortex exploded!");
                for (ObjectGuid const& guid : Standing())
                    Hurt(guid, VortexDamage, "Vortex blast");
            }
            else
                ++vortex;
        }
    }

    void Session::FloorWarn()
    {
        _floorAt = _now + FloorWarnMs;
        Tell(RomperTag + "The whole floor is turning green! Boost into the air! (button 3, then hold jump)",
            "The floor is turning green! BOOST!");
        _scheduler.Schedule(Milliseconds(FloorWarnMs - FloorZonesBeforeMs), RoundEvents, [this](TaskContext)
        {
            if (!_floorAt)
                return;

            for (std::size_t ring = 0; ring < FloorRings.size(); ++ring)
                for (uint32 index = 0; index < FloorRings[ring].second; ++index)
                {
                    float const angle = 2.0f * Pi * FloorZoneTurn(ring, index);
                    Point const at = Polar(Centre, FloorRings[ring].first, angle, Centre.z + 0.1f);
                    if (Creature* zone = Helper(ZoneEntry, at, FloorZoneLifeMs, SpellHitZone))
                        _effects.push_back(zone->GetGUID());
                }
        });
    }

    void Session::TickPillars()
    {
        if (_now >= _nextPillar && !_floorAt && !_airPhase && !_edge)
        {
            _nextPillar = _now + PillarEveryMs;
            _airPhase = true;
            _pillarsDown = 0;
            _airEnd = _now + PillarTimeMs + PillarDelayMs;
            _pillarAt = _now + PillarDelayMs;
            if (Creature* boss = Boss())
            {
                boss->StopMoving();
                boss->SetControlled(false, UNIT_STATE_ROOT);
                boss->SetDisableGravity(true);
                boss->SetHover(true);
                boss->AddAura(SpellHover, boss);
                MoveStraight(boss, { boss->GetPositionX(), boss->GetPositionY(), Centre.z + AirUp });
            }
            Tell(RomperTag + "The Fel Reaver rises!", "The Fel Reaver rises!");
        }

        if (_airPhase && _pillarAt && _now >= *_pillarAt)
        {
            _pillarAt.reset();
            uint32 const count = PillarCount(Count());
            float const offset = frand(0.0f, 2.0f * Pi);
            for (uint32 index = 1; index <= count; ++index)
            {
                float const angle = offset + 2.0f * Pi * float(index) / float(count);
                Point const at = Polar(Centre, frand(PillarMinRadius, PillarMaxRadius), angle, Centre.z + 0.1f);
                Creature* pillar = Summon(PillarEntry, at, 0.0f, PillarTimeMs + FloorWarnMs + PillarDelayMs);
                if (!pillar)
                    continue;

                pillar->SetMaxHealth(PillarHealth);
                pillar->SetHealth(PillarHealth);
                pillar->SetReactState(REACT_PASSIVE);
                pillar->SetControlled(true, UNIT_STATE_ROOT);
                pillar->SetDisplayId(PillarBody);
                pillar->SetObjectScale(PillarScale);
                ObjectGuid const guid = pillar->GetGUID();
                _scheduler.Schedule(Milliseconds(PillarLookMs), RoundEvents, [this, guid](TaskContext)
                {
                    if (Creature* look = GetCreature(guid))
                    {
                        look->AddAura(SpellPillar, look);
                        look->AddAura(SpellPillarGlow, look);
                    }
                });
                _pillars.push_back(guid);
            }

            if (!_pillars.empty())
                Tell(RomperTag + "The Fel Reaver rises! Destroy the Fel Pillars (Tab to target them). When the last "
                    "one falls the floor turns green: boost up!", "Destroy the Fel Pillars!");
            else
            {
                _airEnd = _now + NoPillarAirMs;
                Tell(RomperTag + "The Fel Reaver rises!", "The Fel Reaver rises!");
            }
        }

        for (auto guid = _pillars.begin(); guid != _pillars.end();)
        {
            Creature* pillar = GetCreature(*guid);
            if (pillar && pillar->IsAlive() && pillar->GetHealth() > 0)
            {
                ++guid;
                continue;
            }

            if (pillar)
            {
                Point const at = PointOf(pillar);
                for (uint32 index = 1; index <= PillarFlashOrbs; ++index)
                {
                    float const angle = 2.0f * Pi * float(index) / float(PillarFlashOrbs);
                    Creature* flash = Helper(OrbEntry, { at.x, at.y, Centre.z + PillarFlashLift }, PillarFlashLifeMs,
                        SpellOrbVisual);
                    if (!flash)
                        continue;

                    flash->SetSpeed(MOVE_RUN, PillarFlashSpeed, true);
                    flash->SetSpeed(MOVE_FLIGHT, PillarFlashSpeed, true);
                    MoveStraight(flash, Polar(at, PillarFlashReach, angle, Centre.z + PillarFlashLift));
                    _effects.push_back(flash->GetGUID());
                }
                pillar->DespawnOrUnsummon(Milliseconds(PillarRemoveMs));
            }
            guid = _pillars.erase(guid);
            ++_pillarsDown;
            Tell(RomperTag + "Fel Pillar destroyed! (" + std::to_string(_pillars.size()) + " left)",
                "Fel Pillar destroyed!");
        }

        if (_airPhase && !_floorAt && !_pillarAt && _pillarsDown > 0 && _pillars.empty())
        {
            _floorDamage = FloorDamage;
            _pillarsCleared = true;
            Tell(RomperTag + "The last Fel Pillar is down!");
            FloorWarn();
        }
        else if (_airPhase && !_floorAt && _now >= _airEnd)
        {
            _floorDamage = FloorTimeoutDamage(uint32(_pillars.size()));
            FloorWarn();
        }
    }

    void Session::FelShot(Point at)
    {
        Point const spot = { at.x, at.y, Centre.z + 0.1f };
        Creature* zone = Helper(ZoneEntry, spot, RainWarnMs + RainLingerMs, SpellHitZone);
        Creature* boss = Boss();
        if (boss && zone)
        {
            boss->SetFacingToObject(zone);
            boss->CastSpell(zone, SpellFelCannon, true);
        }
        _rain.push_back({ zone ? zone->GetGUID() : ObjectGuid::Empty, spot, _now + RainWarnMs });
    }

    void Session::TickRain()
    {
        if (_airPhase && !_floorAt && _now >= _nextRain)
        {
            _nextRain = _now + Aimed(RainEveryMs, Count());
            if (std::optional<Point> const target = RandomMechaSpot())
                FelShot(Polar(*target, frand(0.0f, RainNear), frand(0.0f, 2.0f * Pi), target->z));
        }

        for (auto shot = _rain.begin(); shot != _rain.end();)
        {
            if (_now < shot->due)
            {
                ++shot;
                continue;
            }

            Point const at = shot->at;
            shot = _rain.erase(shot);
            for (ObjectGuid const& guid : Standing())
                if (Member const* member = FindMember(guid))
                    if (Player* player = GetPlayer(*member); player && Planar(PointOf(player), at) <= RainRadius)
                        Hurt(guid, RainDamage, "Fel cannon");
        }
    }

    void Session::TickFloor()
    {
        if (!_floorAt || _now < *_floorAt)
            return;

        _floorAt.reset();
        _airPhase = false;
        if (!_crashedAt)
            _crashedAt = _now;
        _quietUntil = _now + QuietAfterCrashMs;
        _spiralEnd.reset();
        _waveLeft = 0;
        bool const lethal = std::exchange(_pillarsCleared, false);
        for (ObjectGuid const& guid : _pillars)
            Despawn(guid, Milliseconds(PillarCrashRemoveMs));
        _pillars.clear();

        if (Creature* boss = Boss())
        {
            boss->RemoveAurasDueToSpell(SpellHover);
            boss->SetHover(false);
            boss->SetDisableGravity(false);
            boss->NearTeleportTo(boss->GetPositionX(), boss->GetPositionY(), Centre.z + 0.1f, boss->GetOrientation());
            boss->SendPlaySpellVisual(KitSlam);
            boss->CastSpell(boss, SpellSlidePose, true);
            Tell(RomperTag + "The Fel Reaver crashes down!", "The Fel Reaver crashes down!");
        }

        for (ObjectGuid const& guid : Standing())
        {
            Member* member = FindMember(guid);
            if (!member)
                continue;
            if (member->flyUntil > _now)
                ++member->dodged;
            else
                Hurt(guid, FloorHit(lethal, _floorDamage), "Fel floor");
        }
    }

    void Session::TickShock()
    {
        if (!_airPhase && !_floorAt && !_edge && Boss() && StartsEdgePhase(BossPercentNow()))
        {
            _edge = true;
            if (Creature* boss = Boss())
            {
                Point const edge = Polar(Centre, EdgeRadius, Bearing(Centre, PointOf(boss)), Centre.z + 0.1f);
                StartSlide(edge, EdgeSlideMs);
                ObjectGuid const guid = _boss;
                _scheduler.Schedule(Milliseconds(EdgeRiseMs), RoundEvents, [this, guid](TaskContext)
                {
                    Creature* hover = _boss == guid ? Boss() : nullptr;
                    if (!hover)
                        return;

                    hover->RemoveAurasDueToSpell(SpellSlidePose);
                    hover->SetEmoteState(EMOTE_ONESHOT_NONE);
                    hover->SetControlled(false, UNIT_STATE_ROOT);
                    hover->SetDisableGravity(true);
                    hover->SetHover(true);
                    hover->AddAura(SpellHover, hover);
                    hover->SetSpeed(MOVE_FLIGHT, EdgeSpeed, true);
                    hover->SetSpeed(MOVE_RUN, EdgeSpeed, true);
                    MoveStraight(hover, { hover->GetPositionX(), hover->GetPositionY(), Centre.z + EdgeUp });
                });
                _scheduler.Schedule(Milliseconds(EdgeRiseMs + EdgeRootMs), RoundEvents, [this, guid](TaskContext)
                {
                    if (Creature* root = _boss == guid ? Boss() : nullptr)
                        root->SetControlled(true, UNIT_STATE_ROOT);
                });
            }
            Tell(RomperTag + "The Fel Reaver falls back to the edge of the arena!", "The Fel Reaver falls back!");
        }

        bool const beams = _edge || (_crashedAt && _now >= *_crashedAt + BeamAfterCrashMs);
        if (beams && !_beamsOn)
        {
            _beamsOn = true;
            Tell(RomperTag + "The Fel Reaver fires its fel cannon! Each blast throws a ring across the floor: "
                "boost over it.", "Fel cannon!");
        }

        if (!_airPhase && !_floorAt && beams && _now >= _nextShock)
        {
            _nextShock = _now + Aimed(ShockEveryMs, Count());
            if (std::optional<Point> const target = RandomMechaSpot())
            {
                Point const at = { target->x, target->y, Centre.z + 0.1f };
                Creature* mark = Helper(ZoneEntry, at, ShockWarnMs + ShockHelperLingerMs);
                Creature* boss = Boss();
                if (boss && mark)
                {
                    boss->SetFacingToObject(mark);
                    boss->CastSpell(mark, SpellFelCannon, true);
                }
                Shock shock;
                shock.guid = mark ? mark->GetGUID() : ObjectGuid::Empty;
                shock.at = at;
                shock.start = _now + ShockWarnMs;
                _shocks.push_back(shock);
            }
        }

        for (auto shock = _shocks.begin(); shock != _shocks.end();)
        {
            if (_now < shock->start)
            {
                ++shock;
                continue;
            }

            if (!shock->shown)
            {
                shock->shown = true;
                if (Creature* mark = GetCreature(shock->guid))
                    mark->AddAura(SpellHitZone, mark);
                else if (Creature* flash = Helper(ZoneEntry, shock->at, ShockFlashLifeMs, SpellHitZone))
                    _effects.push_back(flash->GetGUID());
            }

            float const radius = ShockRingRadius(_now - shock->start);
            if (radius > ShockRadius)
            {
                shock = _shocks.erase(shock);
                continue;
            }

            std::vector<ObjectGuid> hits;
            for (ObjectGuid const& guid : Standing())
                if (Member const* member = FindMember(guid))
                    if (Player* player = GetPlayer(*member); player &&
                        std::ranges::find(shock->hit, guid) == shock->hit.end() &&
                        ShockRingHits(Planar(PointOf(player), shock->at), radius))
                    {
                        shock->hit.push_back(guid);
                        hits.push_back(guid);
                    }
            for (ObjectGuid const& guid : hits)
                Hurt(guid, ShockDamage, "Fel shock ring");
            ++shock;
        }
    }

    void Session::TickHoly()
    {
        std::optional<Point> lowestAt;
        int32 lowest = FullMecha + 1;
        for (ObjectGuid const& guid : Standing())
            if (Member const* member = FindMember(guid); member && member->hp < lowest)
                if (Player* player = GetPlayer(*member))
                {
                    lowest = member->hp;
                    lowestAt = PointOf(player);
                }

        if (lowestAt && WantsLightOrb(lowest, uint32(_lightOrbs.size())) && _now >= _nextHoly)
        {
            _nextHoly = _now + LightOrbDelayMs(lowest, urand(0, HolyJitterMs));
            Point at = Polar(*lowestAt, frand(HolyNearMin, HolyNearMax), frand(0.0f, 2.0f * Pi), Centre.z + OrbLift);
            if (Planar(at, Centre) > FloorRadius - HolyEdgeMargin)
                at = RandomSpot(HolyFallbackMinRadius, HolyFallbackMaxRadius, Centre.z + OrbLift);
            Creature* orb = Helper(OrbEntry, at, HolyLifeMs, SpellHolyOrb);
            _lightOrbs.push_back({ orb ? orb->GetGUID() : ObjectGuid::Empty, at, _now + HolyLifeMs });
        }

        for (auto orb = _lightOrbs.begin(); orb != _lightOrbs.end();)
        {
            Member* picker = nullptr;
            for (ObjectGuid const& guid : Standing())
                if (Member* member = FindMember(guid))
                    if (Player* player = GetPlayer(*member); player &&
                        PicksLightOrb(member->hp, Planar(PointOf(player), orb->at)))
                    {
                        picker = member;
                        break;
                    }

            if (picker)
            {
                picker->hp = LightOrbHeal(picker->hp);
                if (Creature* mecha = MechaOf(*picker))
                    mecha->SetHealth(MechaHealth(mecha->GetMaxHealth(), picker->hp));
                if (Player* player = GetPlayer(*picker))
                {
                    player->GetSession()->SendAreaTriggerMessage(Acore::StringFormat("Light Orb!  Mecha: {}%",
                        picker->hp));
                    player->KilledMonsterCredit(GoodOrbCredit);
                }
                Despawn(orb->guid);
                orb = _lightOrbs.erase(orb);
            }
            else if (_now >= orb->till)
                orb = _lightOrbs.erase(orb);
            else
                ++orb;
        }
    }

    void Session::TickEnergy()
    {
        if (_now < _nextEnergy)
            return;

        _nextEnergy = _now + EnergyEveryMs;
        for (ObjectGuid const& guid : Standing())
        {
            Member const* member = FindMember(guid);
            Creature* mecha = member ? MechaOf(*member) : nullptr;
            if (!mecha)
                continue;

            uint32 maxEnergy = mecha->GetMaxPower(POWER_ENERGY);
            if (!maxEnergy)
                maxEnergy = DefaultMaxEnergy;
            uint32 const energy = mecha->GetPower(POWER_ENERGY);
            if (energy < maxEnergy)
                mecha->SetPower(POWER_ENERGY, EnergyAfterStep(energy, maxEnergy));
        }
    }

    void Session::GuardBossHealth()
    {
        Creature* boss = Boss();
        if (!boss || !boss->IsAlive())
            return;

        uint32 const health = boss->GetHealth();
        if (_bossGuard && health > _bossGuard)
            boss->SetHealth(_bossGuard);
        else
            _bossGuard = health;
    }

    void Session::TickPlaying()
    {
        if (_now - _musicAt >= MusicAgainMs)
        {
            _musicAt = _now;
            PlayMusic(MusicFight);
        }

        for (Member& member : _members)
            if (Player* player = GetPlayer(member); player && !member.out)
                TickMember(member, player);

        TickOrbs();
        TickPuddles();
        TickVortices();
        TickPillars();
        TickRain();
        TickFloor();
        TickShock();
        TickHoly();
        TickEnergy();

        if (_endAt <= _now + LastWarningMs && !_warned)
        {
            _warned = true;
            Tell(RomperTag + "30 seconds left! Fel Reaver: " + std::to_string(BossPercentNow()) + "%",
                "30 seconds left!");
        }

        if (!PresentCount())
        {
            if (!_emptySince)
                _emptySince = _now;
            if (_now > *_emptySince + EmptyCleanupMs)
                Cleanup();
            return;
        }
        _emptySince.reset();

        GuardBossHealth();
        Creature* boss = Boss();
        if (boss && (!boss->IsAlive() || !boss->GetHealth()))
            EndGame(true);
        else if (!boss)
            EndGame(false, "The Fel Reaver is gone.");
        else if (Standing().empty())
            EndGame(false, "Every mecha was destroyed. The Fel Reaver stands.");
        else if (_now >= _endAt)
            EndGame(false, "Time's up! The Fel Reaver stands at " + std::to_string(BossPercentNow()) + "%.");
    }

    void Session::ClearHazards()
    {
        for (Orb const& orb : _orbs)
            Despawn(orb.guid);
        for (Blast const& puddle : _puddles)
            Despawn(puddle.guid);
        for (Vortex const& vortex : _vortices)
            Despawn(vortex.guid);
        for (Blast const& shot : _rain)
            Despawn(shot.guid);
        for (Shock const& shock : _shocks)
            Despawn(shock.guid);
        _orbs.clear();
        _puddles.clear();
        _vortices.clear();
        _rain.clear();
        _shocks.clear();
        DespawnAll(_pillars);
        _secondRing.reset();
        _airPhase = false;
    }

    void Session::EndGame(bool won, std::string const& why)
    {
        PlayMusic(0);
        _phase = Phase::Done;
        _doneAt = _now;
        _scheduler.CancelGroup(RoundEvents);
        _slide.active = false;
        ClearHazards();

        Creature* boss = Boss();
        if (boss)
            boss->SetImmuneToPC(true);
        if (won)
        {
            if (boss)
            {
                boss->RemoveAllAuras();
                if (boss->GetPositionZ() > Centre.z + 2.0f)
                {
                    boss->SetHover(false);
                    boss->SetDisableGravity(false);
                    boss->NearTeleportTo(boss->GetPositionX(), boss->GetPositionY(), Centre.z + 0.1f,
                        boss->GetOrientation());
                }
                boss->DespawnOrUnsummon(Milliseconds(WonBossRemoveMs));
            }
            Tell(RomperTag + "The Fel Reaver has been broken!", "The Fel Reaver has been broken!");
        }
        else
            Tell(RomperTag + why, why);

        for (Member& member : _members)
        {
            Player* player = GetPlayer(member);
            if (!player)
                continue;

            Hold(MechaOf(member), true);
            ChatHandler(player->GetSession()).SendSysMessage(RomperTag + Acore::StringFormat(
                "{}: mecha {}%, hits taken {}, vortices smothered {}, floor blasts dodged {}.", member.name,
                std::max(0, member.hp), member.hits, member.soaked, member.dodged));
            if (!GetsReward(won, member.rewarded))
                continue;

            member.rewarded = true;
            GiveItem(player, TicketItem, TicketsPerWin);
            if (player->GetQuestStatus(QuestBase) == QUEST_STATUS_INCOMPLETE ||
                player->GetQuestStatus(QuestDaily) == QUEST_STATUS_INCOMPLETE)
                player->KilledMonsterCredit(CreditEntry);
        }
    }

    void Session::ClearField()
    {
        ClearHazards();
        for (LightOrb const& orb : _lightOrbs)
            Despawn(orb.guid);
        _lightOrbs.clear();
        DespawnAll(_effects);
        Despawn(_boss);
        Despawn(_rikky);
        Despawn(_exit);
        Despawn(_felPortalGuid);
        Despawn(_beamOrigin);
        DespawnAll(_beamTargets);
        for (std::vector<ObjectGuid>& spot : _strikeSpots)
            DespawnAll(spot);
        _strikeSpots.clear();
        _strikeBusy.clear();
        _boss.Clear();
        _rikky.Clear();
        _exit.Clear();
        _felPortalGuid.Clear();
        _beamOrigin.Clear();
        _landingFrom.reset();
        _slide.active = false;
    }

    void Session::TickDone()
    {
        if (_now <= _doneAt + DoneToLobbyMs)
            return;

        if (!PresentCount())
        {
            Cleanup();
            return;
        }

        for (Member& member : _members)
        {
            DropMecha(member, GetPlayer(member), false);
            member.ready = false;
            member.out = false;
            member.hp = FullMecha;
            member.flyUntil = 0;
            member.flyReady = 0;
            member.landCheck = 0;
            member.upSince = 0;
            member.reboardAt = 0;
            member.hits = 0;
            member.soaked = 0;
            member.dodged = 0;
            member.bossDamage = 0;
        }
        ClearField();
        _floorAt.reset();
        _warned = false;
        _bossGuard = 0;
        _pillarsDown = 0;
        _airPhase = false;
        _nextShock = 0;
        _floorDamage = FloorDamage;
        _edge = false;
        _nextHoly = 0;
        _pillarsCleared = false;
        _pillarAt.reset();
        _crashedAt.reset();
        _beamsOn = false;
        _quietUntil = 0;
        _nextSpiral = 0;
        _spiralEnd.reset();
        _spiralNext = 0;
        _waveFor = 0;
        _waveLeft = 0;
        _waveNext = 0;
        ++_round;
        _phase = Phase::Ready;
        _readyAt = _now;
        OpenLobby();
        std::string const line = "Round " + std::to_string(_round - 1) + " is complete. Round " +
            std::to_string(_round) + " is now available!";
        Tell(EventTag + line, line);
        Tell(RomperTag + "Talk to Rikky in the middle to go again, or ask him to go back to the Faire.");
    }

    void Session::Cleanup()
    {
        _scheduler.CancelAll();
        ClearField();
        std::vector<Member> leaving = std::exchange(_members, {});
        _finished = true;
        for (Member& member : leaving)
        {
            Player* player = GetPlayer(member);
            if (player)
            {
                player->RemoveAurasDueToSpell(SpellReady);
                player->PlayDirectMusic(0, player);
            }
            DropMecha(member, player, false);
            if (player)
                SendHome(player);
        }
        _mechaOwner.clear();
    }

    void Session::Update(uint32 diff)
    {
        if (_finished)
            return;

        _now += diff;
        _scheduler.Update(diff);
        WatchLanding();
        WatchSlide();
        _tickAccumulator += diff;
        if (_tickAccumulator < TickMs)
            return;

        _tickAccumulator = 0;
        Tick();
    }

    void Session::Tick()
    {
        switch (_phase)
        {
            case Phase::Arriving:
            {
                if (!_lobbyOpen && PresentCount())
                {
                    _lobbyOpen = true;
                    OpenLobby();
                }
                TickLobby();
                bool const allIn = std::ranges::all_of(_members, [this](Member const& member)
                {
                    return GetPlayer(member) != nullptr;
                });
                if ((allIn && _now >= ArriveWaitMs) || _now >= ArriveMaxMs)
                {
                    std::vector<ObjectGuid> absent;
                    for (Member const& member : _members)
                        if (!GetPlayer(member))
                            absent.push_back(member.guid);
                    for (ObjectGuid const& guid : absent)
                        RemoveMember(guid);
                    _phase = Phase::Ready;
                    _readyAt = _now;
                    Tell(RomperTag + "Talk to Rikky in the middle when you are ready.");
                    if (!_lobbyOpen)
                    {
                        _lobbyOpen = true;
                        OpenLobby();
                    }
                }
                break;
            }
            case Phase::Ready:
            {
                TickLobby();
                uint32 const present = PresentCount();
                bool const allReady = std::ranges::all_of(_members, [this](Member const& member)
                {
                    return !GetPlayer(member) || member.ready;
                });
                if (present > 0 && allReady)
                    BeginCountdown();
                else if (_now > _readyAt + ReadyMaxMs)
                    Cleanup();
                break;
            }
            case Phase::Countdown:
                TickIntro();
                break;
            case Phase::Playing:
                TickPlaying();
                break;
            case Phase::Done:
                TickDone();
                break;
        }

        if (!_finished && _members.empty() && _phase != Phase::Arriving)
            Cleanup();
    }

    bool Session::SkipCountdown()
    {
        if (_phase == Phase::Ready && PresentCount())
        {
            BeginCountdown();
            return !_finished;
        }
        if (_phase != Phase::Countdown)
            return false;

        if (!_introLand)
            Stomp();
        StartPlay();
        return true;
    }

    bool Session::SetTimeLeft(uint32 seconds)
    {
        if (_phase != Phase::Playing)
            return false;

        _endAt = _now + seconds * 1000;
        return true;
    }

    bool Session::SetBossPercent(uint32 percent)
    {
        Creature* boss = Boss();
        if (_phase != Phase::Playing || !boss || !boss->IsAlive())
            return false;

        _bossGuard = std::max<uint32>(1, uint32(uint64(_bossMax) * percent / 100));
        boss->SetHealth(_bossGuard);
        return true;
    }

    bool Session::KillBoss(Player* killer)
    {
        Creature* boss = Boss();
        if (_phase != Phase::Playing || !boss || !boss->IsAlive())
            return false;

        Unit::Kill(killer, boss);
        return true;
    }

    bool Session::Spawn(SpawnKind kind, Player* gm)
    {
        if (_phase != Phase::Playing)
            return false;

        Point const at = PointOf(gm);
        switch (kind)
        {
            case SpawnKind::Pillar:
                _nextPillar = _now;
                break;
            case SpawnKind::Vortex:
                _nextVortex = _now;
                break;
            case SpawnKind::Floor:
                if (!_floorAt)
                    FloorWarn();
                break;
            case SpawnKind::Ring:
            {
                Shock shock;
                shock.at = at;
                shock.start = _now + ShockWarnMs;
                _shocks.push_back(shock);
                break;
            }
            case SpawnKind::Rain:
                FelShot(at);
                break;
            case SpawnKind::Smash:
                for (ObjectGuid const& guid : _pillars)
                    if (Creature* pillar = GetCreature(guid); pillar && pillar->IsAlive())
                        Unit::Kill(gm, pillar);
                break;
        }
        return true;
    }

    std::string Session::Describe(Player* viewer) const
    {
        static constexpr std::array<char const*, 5> PhaseNames = { "arriving", "ready", "countdown", "playing",
            "done" };
        Creature* boss = Boss();
        std::string text = "Bullet Romper: " + std::string(PhaseNames[uint8(_phase)]) + ", round " +
            std::to_string(_round) + ", players " + std::to_string(Count());
        if (_phase == Phase::Playing)
            text += ", time left " + FormatClock(int32((int64(_endAt) - int64(_now)) / 1000));
        text += boss ? ", Fel Reaver " + std::to_string(BossPercentNow()) + "% of " + std::to_string(_bossMax) :
            ", no Fel Reaver";
        text += ".";
        for (Member const& member : _members)
            text += " " + member.name + " mecha " + std::to_string(member.hp) + "%" + (member.out ? " out" : "") +
                (member.ready ? " ready" : "") + (GetPlayer(member) ? "" : " (not here)") + ", damage " +
                std::to_string(member.bossDamage) + ";";

        Member const* own = viewer ? FindMember(viewer->GetGUID()) : nullptr;
        Creature* mecha = own ? MechaOf(*own) : nullptr;
        if (mecha && boss)
            text += Acore::StringFormat(" Mecha to Fel Reaver: {:.1f} yd flat, {:.1f} yd in 3D.",
                Planar(PointOf(mecha), PointOf(boss)), mecha->GetExactDist(boss));
        return text;
    }

    void Session::Stop()
    {
        Cleanup();
    }

    Session* FindSession(Map* map)
    {
        return AzzarFaire::FindSession<Session>(map);
    }

    bool StartGame(Player* starter)
    {
        if (HasPendingStart(starter->GetGUID()))
            return false;

        std::vector<Player*> const joining = Joining(starter);
        uint32 const count = uint32(joining.size());
        StartOptions options;
        options.game = Game::BulletRomper;
        options.mapId = MapId;
        options.maxPlayers = MaxSeats;
        options.joinRange = JoinRange;
        options.timeoutMs = PendingTimeoutMs;
        options.arrival = [count](uint8 slot)
        {
            Point const spot = ArriveSpot(slot, 0.0f, count);
            return Position(spot.x, spot.y, spot.z, Pi);
        };
        if (!RegisterStart(starter, options))
            return false;

        for (Player* member : joining)
            ChatHandler(member->GetSession()).SendSysMessage(EventTag + "You have joined the Bullet Romper queue.");
        return true;
    }
}
