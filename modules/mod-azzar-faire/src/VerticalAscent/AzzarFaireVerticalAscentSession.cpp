#include "AzzarFaireVerticalAscentSession.h"
#include "Chat.h"
#include "Creature.h"
#include "DBCStores.h"
#include "Log.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "Random.h"
#include "ScriptedGossip.h"
#include "TemporarySummon.h"
#include "Vehicle.h"
#include "WorldSession.h"
#include <algorithm>
#include <chrono>
#include <cmath>
#include <limits>

namespace AzzarFaire::VerticalAscent
{
    namespace
    {
        std::string const AscentTag = "|cffffd200Vertical Ascent:|r ";
        std::string const EventTag = "|cffff8000Azzar Event:|r ";
        std::string const ReturnLink = "|cff00ff00Return to Checkpoint|r";

        Point PointOf(WorldObject const* object)
        {
            return { object->GetPositionX(), object->GetPositionY(), object->GetPositionZ() };
        }

        Point PointOf(Spot spot)
        {
            return { spot.x, spot.y, spot.z };
        }

        UnitFlags const LifeFlags = UnitFlags(UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC |
            UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_NOT_SELECTABLE);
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

    Course const& Session::CurrentCourse() const
    {
        return Courses[_pick.value_or(0)];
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

    uint32 Session::RacerCount() const
    {
        return uint32(std::ranges::count_if(_members, [](Member const& member)
        {
            return member.present && member.inCourse;
        }));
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

    void Session::BelleSay(std::string const& text) const
    {
        if (Creature* belle = GetCreature(_belle))
            belle->Say(text, LANG_UNIVERSAL);
    }

    Creature* Session::Summon(uint32 entry, Point at, float orientation, std::vector<ObjectGuid>& store)
    {
        Creature* creature = InSessionPhase(_map->SummonCreature(entry, Position(at.x, at.y, at.z, orientation), nullptr,
            SpawnLifeMs));
        if (creature)
            store.push_back(creature->GetGUID());
        return creature;
    }

    void Session::Despawn(std::vector<ObjectGuid>& guids)
    {
        for (ObjectGuid const& guid : guids)
            if (Creature* creature = GetCreature(guid))
                creature->DespawnOrUnsummon();
        guids.clear();
    }

    void Session::Calm(Creature* creature) const
    {
        creature->SetFaction(LifeFaction);
        creature->ReplaceAllUnitFlags(LifeFlags);
        creature->SetReactState(REACT_PASSIVE);
    }

    void Session::BuildLobby()
    {
        _built = true;
        if (Creature* belle = Summon(LobbyBelleEntry, PointOf(BelleSpot), BelleSpot.o, _fixed))
        {
            _belle = belle->GetGUID();
            belle->Mount(BelleMount);
        }

        for (std::size_t index = 0; index < Courses.size(); ++index)
        {
            Course const& course = Courses[index];
            if (Creature* portal = Summon(course.portalEntry, { course.portalX, course.portalY, PortalZ },
                FacingLobbyCentre(course.portalX, course.portalY), _fixed))
                _portals[index] = portal->GetGUID();
        }

        if (Creature* exit = Summon(PortalEntry, PointOf(ExitPortal), ExitPortal.o, _fixed))
            exit->ReplaceAllNpcFlags(UNIT_NPC_FLAG_GOSSIP);
    }

    void Session::LightPortal(std::size_t index, bool on)
    {
        Creature* portal = GetCreature(_portals[index]);
        if (!portal)
            return;

        if (on)
            portal->AddAura(SpellLight, portal);
        else
            portal->RemoveAurasDueToSpell(SpellLight);
    }

    void Session::SpawnTheme(std::size_t index, std::vector<ObjectGuid>& store)
    {
        Course const& course = Courses[index];
        for (uint8 piece = 0; piece < course.themeCount; ++piece)
        {
            ThemePiece const& theme = course.theme[piece];
            Creature* marker = Summon(CheckpointEntry, theme.hasSpot ? theme.spot : course.themeAt, 0.0f, store);
            if (!marker)
                continue;

            marker->SetDisplayId(theme.display ? theme.display : InvisibleDisplay);
            if (theme.scale > 0.0f)
                marker->SetObjectScale(theme.scale);
            if (theme.freezeAfterMs)
                _freezes.push_back({ marker->GetGUID(), _now + theme.freezeAfterMs });
            if (theme.aura)
                marker->AddAura(theme.aura, marker);
            if (theme.cast)
                marker->CastSpell(marker, theme.cast, true);
        }
    }

    void Session::OpenPortal(std::size_t index)
    {
        Creature* portal = GetCreature(_portals[index]);
        if (!portal)
            return;

        portal->SetDisplayId(Courses[index].litDisplay);
        portal->AddAura(SpellLight, portal);
        portal->CastSpell(portal, SpellOpen, true);
        SpawnTheme(index, _themes);
    }

    void Session::ClosePortal(std::size_t index)
    {
        Creature* portal = GetCreature(_portals[index]);
        if (!portal)
            return;

        portal->RemoveAurasDueToSpell(SpellLight);
        portal->RemoveAurasDueToSpell(SpellDoor);
        Despawn(_themes);
        portal->SetDisplayId(IdlePortalDisplay(index));
    }

    void Session::SetReadyFlag(Member& member, bool on)
    {
        member.ready = on;
        member.readyAuraAt = _now + ReadyAuraEveryMs;
        Player* player = GetPlayer(member);
        if (!player)
            return;

        if (on)
            player->AddAura(SpellReady, player);
        else
            player->RemoveAurasDueToSpell(SpellReady);
    }

    void Session::BuildCourse()
    {
        Course const& course = CurrentCourse();
        _checkpoints = {};
        _checkpointMarkers = {};
        for (uint8 index = 0; index < course.checkpointCount; ++index)
            if (Creature* checkpoint = Summon(CheckpointEntry, course.checkpoints[index].pos, 0.0f, _roundSpawns))
                _checkpoints[index] = checkpoint->GetGUID();

        Summon(GoalEntry, course.goal.pos, 0.0f, _roundSpawns);
        if (course.goalMarker)
            if (Creature* marker = Summon(CheckpointEntry, course.goal.pos, 0.0f, _roundSpawns))
            {
                marker->SetDisplayId(InvisibleDisplay);
                marker->AddAura(course.goalMarker, marker);
            }

        _nextMarker = 0;
        if (course.checkpointMarker)
            for (uint8 index = 0; index < course.checkpointCount; ++index)
                if (Creature* marker = Summon(CheckpointEntry, course.checkpoints[index].pos, 0.0f, _roundSpawns))
                {
                    marker->SetDisplayId(InvisibleDisplay);
                    _checkpointMarkers[index] = marker->GetGUID();
                }

        for (uint8 index = 0; index < course.decorCount; ++index)
        {
            Decor const& decor = course.decor[index];
            std::vector<std::pair<Point, float>> spots;
            if (decor.count)
                for (uint32 step = 1; step <= decor.count; ++step)
                {
                    float const angle = frand(0.0f, 2.0f * Pi);
                    float const radius = DecorRadius(decor, frand(0.0f, 1.0f));
                    Point const at = { decor.pos.x + radius * std::cos(angle), decor.pos.y + radius * std::sin(angle),
                        decor.pos.z + DecorStepZ * float(step) };
                    spots.emplace_back(at, frand(0.0f, 2.0f * Pi));
                }
            else
                spots.emplace_back(decor.pos, 0.0f);

            for (auto const& [at, orientation] : spots)
                if (Creature* piece = Summon(CheckpointEntry, at, orientation, _roundSpawns))
                {
                    piece->SetDisplayId(decor.display ? decor.display : InvisibleDisplay);
                    if (decor.scale > 0.0f)
                        piece->SetObjectScale(decor.scale);
                    if (decor.aura)
                        piece->AddAura(decor.aura, piece);
                }
        }

        if (Creature* back = Summon(PortalEntry, PointOf(course.back), course.back.o, _roundSpawns))
            back->ReplaceAllNpcFlags(UNIT_NPC_FLAG_GOSSIP);

        if (course.hasLife)
            SpawnLife();
    }

    void Session::SpawnLife()
    {
        _parrots.clear();
        _duelists.clear();
        _guns.clear();
        _mage.Clear();
        for (uint32 display : ParrotDisplays)
        {
            float const angle = frand(0.0f, 2.0f * Pi);
            float const radius = frand(ParrotRadiusMin, ParrotRadiusMax);
            float const height = frand(ParrotZMin, ParrotZMax);
            Point const at = { ParrotCentre.x + radius * std::cos(angle), ParrotCentre.y + radius * std::sin(angle),
                height };
            Creature* parrot = Summon(ParrotEntry, at, 0.0f, _roundSpawns);
            if (!parrot)
                continue;

            parrot->SetDisplayId(display);
            Calm(parrot);
            parrot->SetCanFly(true);
            parrot->SetDisableGravity(true);
            float const direction = urand(0, 1) ? 1.0f : -1.0f;
            _parrots.push_back({ parrot->GetGUID(), angle, radius, height,
                direction * (ParrotStepMin + frand(0.0f, ParrotStepRange)) });
        }

        for (Duel const& duel : Duels)
        {
            float const dx = DuelSpacing * std::cos(duel.at.o);
            float const dy = DuelSpacing * std::sin(duel.at.o);
            Creature* first = Summon(duel.a, { duel.at.x + dx, duel.at.y + dy, duel.at.z }, duel.at.o + Pi,
                _roundSpawns);
            Creature* second = Summon(duel.b, { duel.at.x - dx, duel.at.y - dy, duel.at.z }, duel.at.o, _roundSpawns);
            for (Creature* duelist : { first, second })
            {
                if (!duelist)
                    continue;
                Calm(duelist);
                duelist->SetControlled(true, UNIT_STATE_ROOT);
                duelist->SetSheath(SHEATH_STATE_MELEE);
                duelist->SetEmoteState(Emote(DuelEmoteState));
                _duelists.push_back(duelist->GetGUID());
            }

            if (!duel.mage)
                continue;
            float const mageX = duel.at.x + MageDistance * std::cos(duel.at.o + MageAngle);
            float const mageY = duel.at.y + MageDistance * std::sin(duel.at.o + MageAngle);
            float const mageFacing = std::atan2(duel.at.y - mageY, duel.at.x - mageX);
            if (Creature* mage = Summon(duel.mage, { mageX, mageY, duel.at.z }, mageFacing, _roundSpawns))
            {
                Calm(mage);
                mage->SetControlled(true, UNIT_STATE_ROOT);
                _mage = mage->GetGUID();
            }
        }

        for (Spot const& gun : CannonGuns)
            if (Creature* cannon = Summon(CheckpointEntry, PointOf(gun), gun.o, _roundSpawns))
            {
                cannon->SetDisplayId(CannonDisplay);
                cannon->SetFacingTo(gun.o);
                _guns.emplace_back(cannon->GetGUID(), gun);
            }

        _nextParrot = 0;
        _nextDuel = 0;
        _nextShot = 0;
    }

    void Session::TickLife()
    {
        if (_now >= _nextParrot)
        {
            _nextParrot = _now + ParrotEveryMs;
            for (Parrot& parrot : _parrots)
                if (Creature* creature = GetCreature(parrot.guid))
                {
                    parrot.angle += parrot.step;
                    Point const to = ParrotPoint(parrot.angle, parrot.radius, parrot.height);
                    creature->GetMotionMaster()->MovePoint(0, to.x, to.y, to.z, FORCED_MOVEMENT_NONE, 0.0f, 0.0f,
                        false);
                }
        }

        if (_now >= _nextDuel)
        {
            _nextDuel = _now + DuelEveryMs;
            for (ObjectGuid const& guid : _duelists)
                if (Creature* duelist = GetCreature(guid); duelist && roll_chance_f(DuelEmoteChance * 100.0f))
                    duelist->HandleEmoteCommand(DuelEmotes[urand(0, DuelEmotes.size() - 1)]);
            if (Creature* mage = GetCreature(_mage); mage && roll_chance_f(MageEmoteChance * 100.0f))
                mage->HandleEmoteCommand(MageEmote);
        }

        if (_guns.empty() || _now < _nextShot)
            return;

        _nextShot = _now + urand(CannonEveryMinMs, CannonEveryMaxMs);
        auto const& [gunGuid, gun] = _guns[urand(0, _guns.size() - 1)];
        Creature* cannon = GetCreature(gunGuid);
        if (!cannon)
            return;

        float const angle = gun.o + frand(-1.0f, 1.0f) * CannonCone;
        float const distance = frand(CannonDistMin, CannonDistMax);
        float const aimZ = roll_chance_f(CannonFloorChance * 100.0f) ? CannonFloorZ :
            CannonFloorZ + CannonHighMin + frand(0.0f, CannonHighRange);
        CannonShot shot;
        shot.gun = gunGuid;
        shot.dueAt = _now + CannonFuseMs;
        shot.muzzle = { gun.x + CannonMuzzle * std::cos(gun.o), gun.y + CannonMuzzle * std::sin(gun.o),
            gun.z + CannonMuzzleHeight, gun.o };
        shot.aim = { gun.x + distance * std::cos(angle), gun.y + distance * std::sin(angle), aimZ };
        shot.distance = distance;
        cannon->CastSpell(cannon, CannonFuse, true);
        _shots.push_back(shot);
    }

    void Session::TickCannonShots()
    {
        for (CannonShot& shot : _shots)
        {
            if (_now < shot.dueAt)
                continue;

            if (shot.stage == 0)
            {
                Creature* cannon = GetCreature(shot.gun);
                Creature* ball = nullptr;
                if (cannon)
                {
                    cannon->CastSpell(cannon, CannonFire, true);
                    ball = cannon->SummonCreature(CannonBallEntry, shot.muzzle.x, shot.muzzle.y, shot.muzzle.z,
                        shot.muzzle.o, TEMPSUMMON_TIMED_DESPAWN, CannonBallLifeMs);
                }
                if (!ball)
                {
                    shot.stage = 3;
                    continue;
                }

                ball->SetDisplayId(CannonBallDisplay);
                Calm(ball);
                ball->GetMotionMaster()->MoveJump(shot.aim.x, shot.aim.y, shot.aim.z, CannonSpeedXY, CannonSpeedZ);
                shot.ball = ball->GetGUID();
                shot.stage = 1;
                shot.dueAt = _now + CannonFlightMs(shot.distance);
            }
            else if (shot.stage == 1)
            {
                if (Creature* ball = GetCreature(shot.ball))
                    ball->CastSpell(ball, CannonImpact, true);
                shot.stage = 2;
                shot.dueAt = _now + CannonBallDespawnMs;
            }
            else
            {
                if (Creature* ball = GetCreature(shot.ball))
                    ball->DespawnOrUnsummon();
                shot.stage = 3;
            }
        }
        std::erase_if(_shots, [](CannonShot const& shot) { return shot.stage >= 3; });
    }

    void Session::TickCheckpointMarkers()
    {
        Course const& course = CurrentCourse();
        if (!course.checkpointMarker || _now < _nextMarker)
            return;

        _nextMarker = _now + (course.checkpointMarkerLoopMs ? course.checkpointMarkerLoopMs : CheckpointMarkerEveryMs);
        for (ObjectGuid const& guid : _checkpointMarkers)
        {
            Creature* marker = GetCreature(guid);
            if (!marker)
                continue;

            if (course.checkpointMarkerLoopMs)
            {
                marker->RemoveAurasDueToSpell(course.checkpointMarker);
                marker->AddAura(course.checkpointMarker, marker);
            }
            else if (!marker->HasAura(course.checkpointMarker))
                marker->AddAura(course.checkpointMarker, marker);
        }
    }

    bool Session::InSuit(Member const& member, Player const* player) const
    {
        Unit const* base = player ? player->GetVehicleBase() : nullptr;
        return member.suit && base && base->GetGUID() == member.suit;
    }

    uint32 Session::SuitDisplay(Player const* player) const
    {
        for (auto const& [spell, display] : ShopSuits)
            if (player->HasSpell(spell))
                return display;
        return SuitDefaultDisplay;
    }

    void Session::DropSuit(Member& member, Player* player, std::optional<Point> target)
    {
        bool const inside = InSuit(member, player);
        if (inside)
            player->ExitVehicle();
        member.ownMoveUntil = _now + OwnMoveMs;
        if (player && (inside || target))
        {
            Point const to = target.value_or(PointOf(player));
            player->NearTeleportTo(to.x, to.y, to.z + DropLift, player->GetOrientation());
        }

        if (Creature* suit = GetCreature(member.suit))
            suit->DespawnOrUnsummon(std::chrono::milliseconds(SuitDespawnMs));
        _suitOwners.erase(member.suit);
        member.suit.Clear();
    }

    bool Session::Board(Member& member, Player* player)
    {
        if (InSuit(member, player))
            return true;

        if (Creature* old = GetCreature(member.suit))
            old->DespawnOrUnsummon();
        _suitOwners.erase(member.suit);
        member.suit.Clear();

        Creature* suit = _map->SummonCreature(SuitEntry, Position(player->GetPositionX(), player->GetPositionY(),
            player->GetPositionZ() + SuitLift, player->GetOrientation()), nullptr, SpawnLifeMs, player);
        if (!suit)
            return false;

        member.suit = suit->GetGUID();
        _suitOwners[member.suit] = member.guid;
        suit->SetDisplayId(SuitDisplay(player));
        if (uint32 const aura = CurrentCourse().suitAura)
            suit->AddAura(aura, suit);

        Vehicle* kit = suit->GetVehicleKit();
        if (!kit)
        {
            LOG_ERROR("module", "Vertical Ascent: suit {} has no vehicle kit.", SuitEntry);
            return false;
        }

        player->CastSpell(suit, SpellRide, true);
        if (!kit->GetPassenger(0))
            player->EnterVehicle(suit, 0);
        return InSuit(member, player);
    }

    void Session::FallbackSuit(Member& member, Player* player)
    {
        member.vehicle = false;
        member.fallback = true;
        player->SetDisplayId(SuitDisplay(player));
        if (uint32 const aura = CurrentCourse().suitAura)
            player->AddAura(aura, player);
        member.hadReturn = player->HasSpell(SpellReturn);
        if (!member.hadReturn)
            player->learnSpell(SpellReturn, true);
        ChatHandler(player->GetSession()).SendSysMessage(AscentTag + "The suit vehicle didn't take: " + ReturnLink +
            " is in your spellbook (General tab) instead.");
        LOG_INFO("module", "Vertical Ascent: {} could not board the suit, fallback to spell and look.", member.name);
    }

    void Session::Suit(Member& member, Player* player)
    {
        member.suited = true;
        member.checkpoint = 0;
        member.vehicle = true;
        member.boardFails = 0;
        if (Board(member, player))
        {
            member.boarded = true;
            ChatHandler(player->GetSession()).SendSysMessage(AscentTag + "Suited up! " + ReturnLink +
                " is on your suit's bar. Climb!");
        }
        else
            member.boardAt = _now + FirstBoardRetryMs;
        player->GetSession()->SendAreaTriggerMessage("Climb!");
    }

    void Session::Unsuit(Member& member, Player* player)
    {
        if (!member.suited)
            return;

        member.suited = false;
        if (member.vehicle)
            DropSuit(member, player);
        if (player)
        {
            player->DeMorph();
            if (_pick)
                if (uint32 const aura = CurrentCourse().suitAura)
                    player->RemoveAurasDueToSpell(aura);
            if (member.fallback && !member.hadReturn)
                player->removeSpell(SpellReturn, SPEC_MASK_ALL, true);
        }
        member.vehicle = false;
        member.fallback = false;
        member.hadReturn = false;
    }

    void Session::RespawnAt(Member& member, Player* player)
    {
        Course const& course = CurrentCourse();
        Point const target = member.checkpoint > 0 ? member.respawn : course.spring;
        member.ownMoveUntil = _now + OwnMoveMs;
        if (member.vehicle)
        {
            DropSuit(member, player, Point{ target.x, target.y, target.z + DropLift });
            member.boardAt = _now + BoardRetryMs;
            member.respawning = true;
        }
        else
            player->NearTeleportTo(target.x, target.y, target.z + RespawnLift, player->GetOrientation());
    }

    void Session::LavaDeath(Member& member, Player* player)
    {
        member.dying = true;
        member.ownMoveUntil = _now + LavaMoveMs;
        if (member.vehicle)
            DropSuit(member, player);
        player->GetSession()->SendAreaTriggerMessage("You burned in the lava!");
        Tell(AscentTag + member.name + " fell into the lava!");
        player->KillPlayer();
        member.reviveAt = _now + LavaReviveMs;
    }

    void Session::Revive(Member& member, Player* player)
    {
        if (!member.dying)
            return;

        member.dying = false;
        if (player && !player->IsAlive())
            player->ResurrectPlayer(1.0f, false);
    }

    void Session::GiveAchievement(Player* player, uint32 achievementId) const
    {
        if (player->HasAchieved(achievementId))
            return;

        if (AchievementEntry const* entry = sAchievementStore.LookupEntry(achievementId))
            player->CompletedAchievement(entry);
        else
            LOG_ERROR("module", "Vertical Ascent: achievement {} is missing from the DBC.", achievementId);
    }

    void Session::Award(Member const& member, Player* player, uint32 place)
    {
        Course const& course = CurrentCourse();
        GiveItem(player, TicketItem, Tickets);
        GiveAchievement(player, course.achievement);
        GiveAchievement(player, AchievementJumps);
        if (EarnsWinner(place, RacerCount()))
            GiveAchievement(player, AchievementWinner);

        uint32 const done = uint32(std::ranges::count_if(Courses, [player](Course const& each)
        {
            return player->HasAchieved(each.achievement);
        }));
        for (uint32 achievementId : TierAchievements(done))
            GiveAchievement(player, achievementId);

        if (player->GetQuestStatus(QuestBase) == QUEST_STATUS_INCOMPLETE ||
            player->GetQuestStatus(QuestDaily) == QUEST_STATUS_INCOMPLETE)
            player->KilledMonsterCredit(CreditEntry);
        LOG_INFO("module", "Vertical Ascent instance {}: {} reached the goal of {} in place {}.", _map->GetInstanceId(),
            member.name, course.key, place);
    }

    void Session::Finish(Member& member, Player* player)
    {
        member.finished = true;
        member.finishedAt = _now;
        uint32 const place = ++_finishedCount;
        Tell(PlaceText(place) + " place: " + member.name, true);
        Tell(AscentTag + "Goal reached by: " + member.name);
        Unsuit(member, player);
        player->RemoveAurasDueToSpell(SpellCheckpointReached);
        Award(member, player, place);
    }

    void Session::SendToLobby(Member& member)
    {
        Player* player = GetPlayer(member);
        if (!player)
            return;

        bool const wasInside = member.vehicle && member.suited;
        Unsuit(member, player);
        player->RemoveAurasDueToSpell(SpellCheckpointReached);
        Spot const spot = LobbySlot(member.slot);
        member.ownMoveUntil = _now + LobbyMoveMs;
        if (wasInside)
            _moves.push_back({ member.guid, _now + VehicleExitDelayMs, spot });
        else
            player->NearTeleportTo(spot.x, spot.y, spot.z, spot.o);
    }

    void Session::LeaveCourse(Member& member)
    {
        Tell(AscentTag + member.name + " left the course.");
        member.inCourse = false;
        Unsuit(member, GetPlayer(member));
        SendToLobby(member);
    }

    void Session::SendHome(Member& member)
    {
        Player* player = GetPlayer(member);
        if (!player)
            return;

        Revive(member, player);
        Unsuit(member, player);
        SetReadyFlag(member, false);
        AzzarFaire::SendHome(player);
    }

    void Session::GoHome(ObjectGuid player)
    {
        Member* member = FindMember(player);
        if (!member)
            return;

        Tell(AscentTag + member->name + " went back to the Faire.");
        SendHome(*member);
        RemoveMember(player, nullptr);
    }

    void Session::RemoveMember(ObjectGuid player, Player* leaving)
    {
        auto const found = std::ranges::find(_members, player, &Member::guid);
        if (found == _members.end())
            return;

        if (leaving)
        {
            Revive(*found, leaving);
            if (InSuit(*found, leaving))
                leaving->ExitVehicle();
            if (found->suited)
            {
                leaving->DeMorph();
                if (_pick)
                    if (uint32 const aura = CurrentCourse().suitAura)
                        leaving->RemoveAurasDueToSpell(aura);
                if (found->fallback && !found->hadReturn)
                    leaving->removeSpell(SpellReturn, SPEC_MASK_ALL, true);
            }
            leaving->RemoveAurasDueToSpell(SpellReady);
        }

        if (Creature* suit = GetCreature(found->suit))
            suit->DespawnOrUnsummon();
        _suitOwners.erase(found->suit);
        _members.erase(found);
    }

    void Session::EnterCourse(Member& member)
    {
        Player* player = GetPlayer(member);
        if (!player)
            return;

        member.inCourse = true;
        member.checkpoint = 0;
        member.suited = false;
        member.finished = false;
        member.finishedAt = 0;
        member.climbed = false;
        member.falls = 0;
        member.boarded = false;
        member.respawning = false;
        member.boardFails = 0;
        member.ownMoveUntil = _now + OwnMoveMs;
        SetReadyFlag(member, false);
        Spot const spot = CourseArrival(CurrentCourse(), member.slot);
        player->NearTeleportTo(spot.x, spot.y, spot.z, spot.o);
    }

    void Session::StartSelecting()
    {
        Despawn(_preview);
        _phase = Phase::Selecting;
        _pick = urand(0, Courses.size() - 1);
        if (_forcedPick)
            _pick = std::exchange(_forcedPick, std::nullopt);
        _rouletteStart = urand(0, Courses.size() - 1);
        _rouletteSteps = RouletteSteps(_rouletteStart, uint32(*_pick));
        _rouletteStep = 0;
        _rouletteNext = _now;
        _rouletteLit.reset();
        Tell(AscentTag + "A random scenario is being selected...", true);
        LOG_INFO("module", "Vertical Ascent instance {}: selecting (pick {}).", _map->GetInstanceId(),
            CurrentCourse().key);
    }

    void Session::TickRoulette()
    {
        if (_now < _rouletteNext)
            return;

        if (_rouletteLit)
            LightPortal(*_rouletteLit, false);

        if (_rouletteStep > _rouletteSteps)
        {
            OpenPortal(*_pick);
            Tell(AscentTag + "Selected scenario: |cff00ccff" + std::string(CurrentCourse().name) + "|r.", true);
            Tell(AscentTag + "Step into the glowing portal!", true);
            BelleSay("Off you go! Into the portal, and don't look down!");
            _phase = Phase::Portal;
            _portalUntil = _now + PortalWaitSeconds * 1000;
            _rouletteLit.reset();
            return;
        }

        std::size_t const index = RouletteIndex(_rouletteStart, _rouletteStep);
        LightPortal(index, true);
        _rouletteLit = index;
        _rouletteNext = _now + RouletteDelayMs(_rouletteSteps - _rouletteStep);
        ++_rouletteStep;
    }

    void Session::StartRun()
    {
        _phase = Phase::Running;
        _startedAt = _now;
        _endAt = _now + GameSeconds * 1000;
        _finishedCount = 0;
        _timerThree = false;
        _timerTwo = false;
        _nextStatus = _now + StatusEveryMs;
        ClosePortal(*_pick);
        BuildCourse();
        ++_round;
        std::string const spring(SpringName(CurrentCourse()));
        Tell(EventTag + "Round " + std::to_string(_round) + " is starting!", true);
        Tell(AscentTag + "Jump into the " + spring + " to put on the suit. Reach the top before the clock runs out! " +
            "(End of Game: " + FormatClock(GameSeconds) + ")");
        Tell("Jump into the " + spring + " to suit up!", true);
        LOG_INFO("module", "Vertical Ascent instance {}: round {} started on {} with {} player(s).",
            _map->GetInstanceId(), _round, CurrentCourse().key, RacerCount());
    }

    void Session::EndRun(bool timeUp)
    {
        if (_phase != Phase::Running)
            return;

        _phase = Phase::Over;
        _overUntil = _now + AfterGameSeconds * 1000;
        Tell(AscentTag + (timeUp ? "Time's up! End of game." : "Everyone reached the goal! End of game."), true);

        std::vector<Member const*> racers;
        for (Member const& member : _members)
            if (member.inCourse)
                racers.push_back(&member);
        std::ranges::stable_sort(racers, {}, [](Member const* member)
        {
            return member->finished ? member->finishedAt : std::numeric_limits<uint32>::max();
        });

        Course const& course = CurrentCourse();
        for (std::size_t index = 0; index < racers.size(); ++index)
        {
            Member const* member = racers[index];
            if (member->finished)
                Tell("#" + std::to_string(index + 1) + " " + member->name + " - " +
                    FormatClock((int64(member->finishedAt) - int64(_startedAt)) / 1000));
            else
                Tell("-  " + member->name + " - checkpoint " + std::to_string(member->checkpoint) + "/" +
                    std::to_string(course.checkpointCount));
        }
        Tell(AscentTag + "Back to the lobby in " + std::to_string(AfterGameSeconds) + " seconds.");
        LOG_INFO("module", "Vertical Ascent instance {}: round {} over ({}), {} of {} at the goal.",
            _map->GetInstanceId(), _round, timeUp ? "time" : "all finished", _finishedCount, racers.size());
    }

    void Session::BackToLobby()
    {
        Despawn(_roundSpawns);
        _checkpoints = {};
        _checkpointMarkers = {};
        _parrots.clear();
        _duelists.clear();
        _guns.clear();
        _shots.clear();
        _mage.Clear();
        for (Member& member : _members)
        {
            if (member.inCourse)
                SendToLobby(member);
            member.inCourse = false;
            member.finished = false;
            member.finishedAt = 0;
            member.checkpoint = 0;
            SetReadyFlag(member, false);
        }
        _phase = Phase::Lobby;
        _lobbySince = _now;
        _pick.reset();
        Tell(AscentTag +
            "Talk to Belle when you're ready for another round, or take the portal behind you back to the Faire.");
        BelleSay("Legs still shaking? Tell me when you're ready for another one!");
    }

    void Session::FinalCleanup()
    {
        Despawn(_themes);
        Despawn(_preview);
        Despawn(_roundSpawns);
        Despawn(_fixed);
        _shots.clear();
        _moves.clear();
        std::vector<Member> leaving = std::exchange(_members, {});
        _finished = true;
        for (Member& member : leaving)
        {
            Player* player = GetPlayer(member);
            if (player)
            {
                Revive(member, player);
                if (InSuit(member, player))
                    player->ExitVehicle();
                if (member.suited)
                {
                    player->DeMorph();
                    if (_pick)
                        if (uint32 const aura = CurrentCourse().suitAura)
                            player->RemoveAurasDueToSpell(aura);
                    if (member.fallback && !member.hadReturn)
                        player->removeSpell(SpellReturn, SPEC_MASK_ALL, true);
                }
                player->RemoveAurasDueToSpell(SpellReady);
            }
            if (Creature* suit = GetCreature(member.suit))
                suit->DespawnOrUnsummon();
            if (player)
                AzzarFaire::SendHome(player);
        }
        _suitOwners.clear();
        LOG_INFO("module", "Vertical Ascent instance {} cleaned up.", _map->GetInstanceId());
    }

    void Session::TickTimers()
    {
        if (!_moves.empty())
        {
            std::vector<DelayedMove> due;
            std::erase_if(_moves, [this, &due](DelayedMove const& move)
            {
                if (_now < move.dueAt)
                    return false;
                due.push_back(move);
                return true;
            });
            for (DelayedMove const& move : due)
                if (Member const* member = FindMember(move.player))
                    if (Player* player = GetPlayer(*member))
                        player->NearTeleportTo(move.to.x, move.to.y, move.to.z, move.to.o);
        }

        if (!_freezes.empty())
            std::erase_if(_freezes, [this](Freeze const& freeze)
            {
                if (_now < freeze.dueAt)
                    return false;
                if (Creature* creature = GetCreature(freeze.creature))
                    creature->AddAura(SpellFreezeAnim, creature);
                return true;
            });

        for (Member& member : _members)
        {
            if (!member.dying || _now < member.reviveAt)
                continue;

            Player* player = GetPlayer(member);
            Revive(member, player);
            if (!player)
                continue;
            if (member.inCourse && _phase == Phase::Running)
                RespawnAt(member, player);
            if (member.fallback && member.suited)
                player->SetDisplayId(SuitDisplay(player));
        }

        if (!_shots.empty())
            TickCannonShots();
    }

    void Session::TickMember(Member& member)
    {
        Player* player = GetPlayer(member);
        if (!player || !member.inCourse)
            return;

        Course const& course = CurrentCourse();
        Point const at = PointOf(player);
        if (AtPortal(course.back, at))
        {
            LeaveCourse(member);
            return;
        }
        if (member.finished || member.dying)
            return;

        bool const testMode = !member.suited && _testMode.contains(member.guid);
        if (!member.suited && !testMode)
        {
            if (InSpring(course, at))
                Suit(member, player);
            return;
        }

        bool const safe = OnSafeGround(course, at);
        if (member.suited && IsFall(course, at.z, safe, _now > member.ownMoveUntil, member.checkpoint, member.climbed))
        {
            ++member.falls;
            if (course.deathFalls)
            {
                LavaDeath(member, player);
                return;
            }
            RespawnAt(member, player);
            player->GetSession()->SendAreaTriggerMessage(member.checkpoint > 0 ?
                "Back to checkpoint " + std::to_string(member.checkpoint) :
                "Back to the " + std::string(SpringName(course)));
            return;
        }
        if (HasClimbed(course, at.z))
            member.climbed = true;

        if (member.vehicle && _now >= member.boardAt && !InSuit(member, player))
        {
            if (safe && !member.respawning && member.boarded)
            {
                Unsuit(member, player);
                member.boarded = false;
                ChatHandler(player->GetSession()).SendSysMessage(AscentTag + "Suit off. Jump into the " +
                    std::string(SpringName(course)) + " to put it back on, or take the portal.");
                return;
            }
            if (Board(member, player))
            {
                member.respawning = false;
                if (member.boardFails > 0 || !member.boarded)
                    ChatHandler(player->GetSession()).SendSysMessage(AscentTag + "Suited up! " + ReturnLink +
                        " is on your suit's bar.");
                member.boarded = true;
                member.boardFails = 0;
            }
            else
            {
                ++member.boardFails;
                member.boardAt = _now + BoardRetryMs;
                if (member.boardFails >= BoardFailLimit)
                {
                    DropSuit(member, player);
                    FallbackSuit(member, player);
                }
            }
        }

        uint32 const next = member.checkpoint + 1;
        if (next <= course.checkpointCount)
        {
            Target const& checkpoint = course.checkpoints[next - 1];
            std::optional<float> const touched = TouchedHeight(checkpoint, at);
            if (!touched)
                return;

            member.checkpoint = next;
            member.respawn = RespawnPoint(checkpoint, *touched);
            Tell(AscentTag + "Checkpoint reached by: " + member.name);
            if (course.checkpointExplosion)
                player->CastSpell(player, SpellCheckpointReached, true);
            if (course.checkpointSplash)
                player->CastSpell(player, course.checkpointSplash, true);
            player->GetSession()->SendAreaTriggerMessage("Checkpoint " + std::to_string(next) + "/" +
                std::to_string(course.checkpointCount));

            Creature* reached = GetCreature(_checkpoints[next - 1]);
            if (reached && !reached->HasAura(SpellCheckpointAura))
            {
                if (Creature* marker = GetCreature(_checkpointMarkers[next - 1]))
                    marker->DespawnOrUnsummon();
                _checkpointMarkers[next - 1].Clear();
                reached->AddAura(SpellCheckpointAura, reached);
            }
            return;
        }

        if (TouchedHeight(course.goal, at))
            Finish(member, player);
    }

    void Session::Update(uint32 diff)
    {
        _now += diff;
        if (_finished)
            return;

        if (_built && _members.empty())
        {
            FinalCleanup();
            return;
        }

        TickTimers();
        if (_built && _phase == Phase::Selecting)
            TickRoulette();

        _tickAccumulator += diff;
        if (_tickAccumulator < TickMs)
            return;

        _tickAccumulator = 0;
        Tick();
    }

    void Session::Tick()
    {
        if (_now > PendingTimeoutMs)
        {
            std::vector<ObjectGuid> absent;
            for (Member const& member : _members)
                if (!member.present)
                    absent.push_back(member.guid);
            for (ObjectGuid const& guid : absent)
                RemoveMember(guid, nullptr);
        }

        if (!_built)
        {
            if (_now > PendingTimeoutMs)
                _finished = true;
            return;
        }

        if (!PresentCount())
        {
            if (_now > NoPlayersGraceMs)
                FinalCleanup();
            return;
        }

        if (_phase == Phase::Lobby || _phase == Phase::Selecting || _phase == Phase::Portal)
        {
            std::vector<ObjectGuid> leaving;
            for (Member const& member : _members)
                if (Player* player = GetPlayer(member);
                    player && !member.inCourse && AtPortal(ExitPortal, PointOf(player)))
                    leaving.push_back(member.guid);
            for (ObjectGuid const& guid : leaving)
                GoHome(guid);
            if (!PresentCount())
                return;
        }

        switch (_phase)
        {
            case Phase::Lobby:
            {
                for (Member& member : _members)
                    if (member.ready && _now >= member.readyAuraAt)
                        SetReadyFlag(member, true);

                uint32 const ready = uint32(std::ranges::count_if(_members, [](Member const& member)
                {
                    return member.present && member.ready;
                }));
                if (AllPresentReady(PresentCount(), ready))
                    StartSelecting();
                else if (_now >= _lobbySince + LobbyIdleSeconds * 1000)
                    FinalCleanup();
                break;
            }
            case Phase::Portal:
            {
                Course const& course = CurrentCourse();
                for (Member& member : _members)
                    if (Player* player = GetPlayer(member);
                        player && !member.inCourse && AtCoursePortal(course, PointOf(player)))
                        EnterCourse(member);

                bool const anyIn = std::ranges::any_of(_members, &Member::inCourse);
                bool const waiting = std::ranges::any_of(_members, [this](Member const& member)
                {
                    return !member.inCourse && GetPlayer(member);
                });
                if (!waiting && anyIn)
                    StartRun();
                else if (_now >= _portalUntil)
                {
                    for (Member& member : _members)
                        if (!member.inCourse)
                            EnterCourse(member);
                    StartRun();
                }
                break;
            }
            case Phase::Running:
            {
                if (CurrentCourse().hasLife)
                    TickLife();
                TickCheckpointMarkers();
                for (std::size_t index = 0; index < _members.size(); ++index)
                    TickMember(_members[index]);

                int64 const leftMs = int64(_endAt) - int64(_now);
                if (!_timerThree && leftMs <= ThreeMinutesMs)
                {
                    _timerThree = true;
                    Tell("|cffff8000[TIMER]|r 3 minutes remaining!");
                }
                if (!_timerTwo && leftMs <= TwoMinutesMs)
                {
                    _timerTwo = true;
                    Tell("|cffff8000[TIMER]|r 2 minutes remaining!");
                }
                if (_now >= _nextStatus)
                {
                    _nextStatus = _now + StatusEveryMs;
                    Tell("End of Game: " + FormatClock(leftMs / 1000), true);
                }

                uint32 const finished = uint32(std::ranges::count_if(_members, [](Member const& member)
                {
                    return member.inCourse && member.finished;
                }));
                if (_now >= _endAt)
                    EndRun(true);
                else if (RunComplete(RacerCount(), finished))
                    EndRun(false);
                break;
            }
            case Phase::Over:
                if (_now >= _overUntil)
                    BackToLobby();
                break;
            default:
                break;
        }
    }

    void Session::OnPlayerEnter(Player* player)
    {
        Member* member = FindMember(player->GetGUID());
        if (!member)
            return;

        if (!member->present)
        {
            member->present = true;
            ChatHandler(player->GetSession()).SendSysMessage(EventTag + "You have been invited to Parkour.");
        }
        if (_built)
            return;

        BuildLobby();
        _phase = Phase::Lobby;
        _lobbySince = _now;
        LOG_INFO("module", "Vertical Ascent lobby built in instance {} for {} player(s).", _map->GetInstanceId(),
            _members.size());
        Tell(AscentTag + "Talk to Belle when you're ready to start.");
        BelleSay("Welcome to Vertical Ascent! Tell me when you're ready, and I'll pick your challenge!");
    }

    void Session::OnPlayerLeave(Player* player)
    {
        RemoveMember(player->GetGUID(), player);
    }

    bool Session::OnPortalHello(Player* player, Creature* portal)
    {
        CloseGossipMenuFor(player);
        Member* member = FindMember(player->GetGUID());
        if (Planar(PointOf(portal), ExitPortal.x, ExitPortal.y) < ExitPortalClickRadius)
        {
            if (member)
                GoHome(member->guid);
            else
            {
                player->DeMorph();
                AzzarFaire::SendHome(player);
            }
        }
        else if (member && member->inCourse)
            LeaveCourse(*member);
        else
        {
            player->DeMorph();
            player->NearTeleportTo(LobbyArrive.x, LobbyArrive.y, LobbyArrive.z + ArrivalLift, LobbyArrive.o);
        }
        return true;
    }

    bool Session::OnPortalSelect(Player* player, Creature* /*portal*/, uint32 /*action*/)
    {
        CloseGossipMenuFor(player);
        return true;
    }

    void Session::SetReady(Player* player)
    {
        Member* member = FindMember(player->GetGUID());
        if (_phase != Phase::Lobby || !member || member->ready)
            return;

        SetReadyFlag(*member, true);
        uint32 const of = PresentCount();
        uint32 const ready = uint32(std::ranges::count_if(_members, [](Member const& each)
        {
            return each.present && each.ready;
        }));
        if (ready < of)
            Tell(AscentTag + member->name + " is ready (" + std::to_string(ready) + "/" + std::to_string(of) +
                "). Every player must be ready before the round can start.");
    }

    void Session::OnReturnSpell(Unit* caster)
    {
        if (!caster)
            return;

        ObjectGuid owner = caster->GetGUID();
        if (caster->IsCreature() && caster->GetEntry() == SuitEntry)
        {
            auto const found = _suitOwners.find(owner);
            if (found == _suitOwners.end())
                return;
            owner = found->second;
        }

        Member* member = FindMember(owner);
        if (!member || !member->suited || _phase != Phase::Running)
            return;

        if (Player* player = GetPlayer(*member))
            RespawnAt(*member, player);
    }

    bool Session::PickCourse(std::size_t courseIndex)
    {
        if (courseIndex >= Courses.size())
            return false;

        _forcedPick = courseIndex;
        return true;
    }

    bool Session::StartRound()
    {
        if (!_built || _phase != Phase::Lobby)
            return false;

        StartSelecting();
        return true;
    }

    bool Session::SetTimeLeft(uint32 seconds)
    {
        if (_phase != Phase::Running)
            return false;

        _endAt = _now + seconds * 1000;
        return true;
    }

    bool Session::EndRound()
    {
        if (_phase != Phase::Running)
            return false;

        EndRun(true);
        return true;
    }

    bool Session::ToggleTestMode(ObjectGuid player)
    {
        if (_testMode.erase(player))
            return false;

        _testMode.insert(player);
        return true;
    }

    std::optional<uint32> Session::ToggleThemePreview()
    {
        if (!_built || _phase != Phase::Lobby)
            return std::nullopt;

        if (!_preview.empty())
        {
            Despawn(_preview);
            return 0;
        }

        for (std::size_t index = 0; index < Courses.size(); ++index)
            SpawnTheme(index, _preview);
        return uint32(_preview.size());
    }

    std::string Session::Describe() const
    {
        static constexpr std::array<char const*, 5> PhaseNames = { "lobby", "selecting", "portal", "running", "over" };
        std::string text = "Vertical Ascent: " + std::string(PhaseNames[uint8(_phase)]) + ", round " +
            std::to_string(_round);
        if (_pick)
            text += ", course " + std::string(CurrentCourse().name);
        if (_forcedPick)
            text += ", next pick " + std::string(Courses[*_forcedPick].name);
        if (_phase == Phase::Running)
            text += ", time left " + FormatClock((int64(_endAt) - int64(_now)) / 1000);
        text += ".";
        for (Member const& member : _members)
        {
            text += " " + member.name;
            if (member.inCourse)
                text += " in course, checkpoint " + std::to_string(member.checkpoint) + "/" +
                    std::to_string(_pick ? CurrentCourse().checkpointCount : 0);
            text += std::string(member.finished ? " finished" : "") + (member.suited ? " suited" : "") +
                (member.ready ? " ready" : "") + (member.present ? "" : " (not arrived)") +
                (_testMode.contains(member.guid) ? " test" : "") + ";";
        }
        return text;
    }

    void Session::Stop()
    {
        FinalCleanup();
    }

    Session* FindSession(Map* map)
    {
        return AzzarFaire::FindSession<Session>(map);
    }

    bool StartGame(Player* starter)
    {
        StartOptions options;
        options.game = Game::VerticalAscent;
        options.mapId = MapId;
        options.maxPlayers = MaxPlayers;
        options.joinRange = JoinRange;
        options.timeoutMs = PendingTimeoutMs;
        options.arrival = [](uint8 slot)
        {
            Spot const spot = LobbySlot(slot);
            return Position(spot.x, spot.y, spot.z, spot.o);
        };
        return !HasPendingStart(starter->GetGUID()) && RegisterStart(starter, options);
    }
}
