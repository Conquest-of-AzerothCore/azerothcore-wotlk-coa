#include "AzzarFaireWonkaWonkaSession.h"
#include "Chat.h"
#include "Creature.h"
#include "DBCStores.h"
#include "GridTerrainData.h"
#include "Group.h"
#include "Log.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "Random.h"
#include "ScriptedGossip.h"
#include "SpellAuras.h"
#include "TemporarySummon.h"
#include "Vehicle.h"
#include "WorldSession.h"
#include <algorithm>
#include <cmath>

namespace AzzarFaire::WonkaWonka
{
    namespace
    {
        std::string const WonkaTag = "|cffffd200[WONKA]|r ";
        std::string const EventTag = "|cffff8000Azzar Event:|r ";
        std::string const TimerTag = "|cffffd200[TIMER]|r ";
        constexpr uint32 ActionExit = 20;
        constexpr std::array<uint32, 3> AvoidedAuras = { SpellAvoidedHydra, SpellAvoidedBolt, SpellAvoidedBomb };
        constexpr std::array<uint32, 2> FireAuras = { SpellOnFire, SpellOnFireChest };

        float DistanceTo(WorldObject const* object, float x, float y)
        {
            return Planar(object->GetPositionX(), object->GetPositionY(), x, y);
        }

        std::vector<Player*> GroupNearby(Player* starter)
        {
            std::vector<Player*> members = { starter };
            Group* group = starter->GetGroup();
            if (!group)
                return members;

            for (GroupReference* reference = group->GetFirstMember(); reference; reference = reference->next())
            {
                Player* member = reference->GetSource();
                if (members.size() >= MaxPlayers)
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

    Session::Session(InstanceMap* map, PendingStart start) : _map(map), _start(std::move(start)), _routes(BuildRoutes())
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
        if (_members.size() == 1)
            _members.front().slot = uint8(urand(1, Colours.size()));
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

    Session::Member* Session::MemberForCaster(Unit* caster)
    {
        if (!caster)
            return nullptr;
        if (caster->IsPlayer())
            return FindMember(caster->GetGUID());
        auto const owner = _mountOwners.find(caster->GetGUID());
        return owner == _mountOwners.end() ? nullptr : FindMember(owner->second);
    }

    Player* Session::GetPlayer(Member const& member) const
    {
        return GetPlayer(member.guid);
    }

    Player* Session::GetPlayer(ObjectGuid guid) const
    {
        Player* player = ObjectAccessor::GetPlayer(_map, guid);
        return player && player->IsInWorld() && player->GetMap() == _map ? player : nullptr;
    }

    Creature* Session::GetCreature(ObjectGuid guid) const
    {
        return guid ? _map->GetCreature(guid) : nullptr;
    }

    Creature* Session::GetMount(Member const& member) const
    {
        return GetCreature(member.mount);
    }

    bool Session::IsMember(ObjectGuid player) const
    {
        return FindMember(player) != nullptr;
    }

    uint32 Session::PresentCount() const
    {
        return uint32(std::ranges::count(_members, true, &Member::present));
    }

    std::vector<ObjectGuid> Session::Followers(ObjectGuid owner) const
    {
        std::vector<ObjectGuid> followers;
        for (auto const& [guid, wonka] : _wonkas)
            if (owner && wonka.owner == owner)
                followers.push_back(guid);
        return followers;
    }

    void Session::Tell(std::string const& text, std::string const& center) const
    {
        for (Member const& member : _members)
            if (Player* player = GetPlayer(member))
            {
                ChatHandler(player->GetSession()).SendSysMessage(text);
                if (!center.empty())
                    player->GetSession()->SendAreaTriggerMessage(center);
            }
    }

    void Session::SoundAll(uint32 sound) const
    {
        for (Member const& member : _members)
            if (Player* player = GetPlayer(member))
                player->PlayDirectSound(sound, player);
    }

    void Session::MusicAll(uint32 music) const
    {
        for (Member const& member : _members)
            if (Player* player = GetPlayer(member))
                player->PlayDirectMusic(music, player);
    }

    void Session::HudScores() const
    {
        for (Member const& viewer : _members)
        {
            Player* player = GetPlayer(viewer);
            if (!player)
                continue;
            player->SendUpdateWorldState(WorldStateScores, 1);
            for (uint8 slot = 1; slot <= WorldStateColours.size(); ++slot)
            {
                auto const owner = std::ranges::find(_members, slot, &Member::slot);
                player->SendUpdateWorldState(WorldStateColours[slot - 1], owner == _members.end() ? 0 : owner->score);
            }
        }
    }

    void Session::HudTime(uint32 secondsLeft) const
    {
        ClockDigits const digits = Digits(secondsLeft);
        for (Member const& member : _members)
            if (Player* player = GetPlayer(member))
            {
                player->SendUpdateWorldState(WorldStateTime, 1);
                player->SendUpdateWorldState(WorldStateMinutes, digits.minutes);
                player->SendUpdateWorldState(WorldStateTens, digits.tens);
                player->SendUpdateWorldState(WorldStateOnes, digits.ones);
            }
    }

    void Session::HudOff(Player* player) const
    {
        player->SendUpdateWorldState(WorldStateTime, 0);
        player->SendUpdateWorldState(WorldStateScores, 0);
    }

    void Session::Later(uint32 delayMs, std::function<void()> action)
    {
        _delayed.push_back({ _now + delayMs, std::move(action) });
    }

    void Session::GiveAchievement(Player* player, uint32 achievement) const
    {
        if (player->HasAchieved(achievement))
            return;
        if (AchievementEntry const* entry = sAchievementStore.LookupEntry(achievement))
            player->CompletedAchievement(entry);
    }

    void Session::Credit(Player* player, uint32 entry, uint32 count) const
    {
        for (uint32 index = 0; index < count; ++index)
            player->KilledMonsterCredit(entry);
    }

    float Session::GroundZ(float x, float y, float fallback) const
    {
        float const z = _map->GetHeight(x, y, MAX_HEIGHT, false);
        return IsValidGround(z) ? z : fallback;
    }

    Point Session::SpotNear(float x, float y, float rMin, float rMax) const
    {
        float const angle = frand(0.0f, 2.0f * Pi);
        float const radius = frand(rMin, rMax);
        float const sx = x + radius * std::cos(angle);
        float const sy = y + radius * std::sin(angle);
        return { sx, sy, GroundZ(sx, sy, FallbackZ) };
    }

    Point Session::RingSpot(float rMin, float rMax) const
    {
        for (uint32 attempt = 0; attempt < SpawnTries; ++attempt)
        {
            Point const spot = SpotNear(Centre.x, Centre.y, rMin, rMax);
            if (spot.z <= SpawnZMax)
                return spot;
        }
        Point spot = SpotNear(Centre.x, Centre.y, FallbackRingMin, FallbackRingMax);
        spot.z = FallbackZ;
        return spot;
    }

    Creature* Session::Summon(uint32 entry, Point at, float orientation, uint32 lifeMs, uint32 aura)
    {
        WorldObject* anchor = GetCreature(_controller);
        if (!anchor)
            for (Member const& member : _members)
                if (Player* player = GetPlayer(member))
                {
                    anchor = player;
                    break;
                }
        if (!anchor)
            return nullptr;

        Creature* creature = anchor->SummonCreature(entry, at.x, at.y, at.z, orientation, TEMPSUMMON_TIMED_DESPAWN,
            lifeMs);
        if (creature && aura)
            creature->AddAura(aura, creature);
        return creature;
    }

    void Session::SetStage()
    {
        if (!GetCreature(_controller))
            if (Creature* controller = Summon(ControllerEntry, Centre, 0.0f, LifeMs, SpellZone))
                _controller = controller->GetGUID();

        if (!GetCreature(_otto))
            if (Creature* otto = Summon(OttoEntry, { Centre.x, Centre.y, Centre.z + OttoLift }, 0.0f, LifeMs))
            {
                otto->ReplaceAllNpcFlags(UNIT_NPC_FLAG_GOSSIP);
                _otto = otto->GetGUID();
            }

        if (!GetCreature(_portal))
        {
            Point const at = AtOffset(PortalSpot);
            Point const spot = { at.x, at.y, GroundZ(at.x, at.y, RoadZ) + PortalLift };
            if (Creature* portal = Summon(PortalEntry, spot, Pi, LifeMs))
                _portal = portal->GetGUID();
        }
    }

    void Session::SpawnWonka()
    {
        std::optional<Point> spot;
        for (uint32 attempt = 0; attempt < SpawnTries && !spot; ++attempt)
        {
            Point const candidate = SpotNear(Centre.x, Centre.y, SpawnRMin, SpawnRMax);
            float const z = _map->GetHeight(candidate.x, candidate.y, MAX_HEIGHT, false);
            if (IsValidGround(z) && z <= SpawnZMax)
                spot = Point{ candidate.x, candidate.y, z };
        }
        if (!spot)
            spot = Polar(FallbackSpawnRadius, frand(0.0f, 2.0f * Pi), FallbackZ);

        Creature* wonka = Summon(WonkaEntry, { spot->x, spot->y, spot->z + WonkaLift }, frand(0.0f, 2.0f * Pi), LifeMs);
        if (!wonka)
            return;

        wonka->SetDisplayId(WonkaLooks[urand(0, WonkaLooks.size() - 1)]);
        wonka->SetObjectScale(WonkaScale);
        wonka->SetSpeed(MOVE_RUN, WonkaSpeed, true);
        wonka->GetMotionMaster()->MoveRandom(WanderRadius);
        _wonkas[wonka->GetGUID()].need = WonkaNeed(urand(1, 4));
    }

    void Session::Follow(ObjectGuid wonkaGuid, ObjectGuid owner)
    {
        auto const found = _wonkas.find(wonkaGuid);
        Member* member = FindMember(owner);
        Creature* wonka = GetCreature(wonkaGuid);
        if (found == _wonkas.end() || !member || !wonka)
            return;

        Unit* lead = GetMount(*member);
        if (!lead)
            lead = GetPlayer(*member);
        if (!lead)
            return;

        found->second.owner = owner;
        found->second.trust.clear();
        uint32 const following = uint32(Followers(owner).size());
        wonka->GetMotionMaster()->Clear();
        wonka->GetMotionMaster()->MoveFollow(lead, FollowDistance(following), FollowAngle(following));
        wonka->AddAura(SpellHappy, wonka);
        wonka->AddAura(ColourOf(member->slot).aura, wonka);
        SetFollowAura(owner);
        Pace(*member);
    }

    void Session::Release(ObjectGuid wonkaGuid, bool scared)
    {
        auto const found = _wonkas.find(wonkaGuid);
        if (found == _wonkas.end())
            return;

        ObjectGuid const old = found->second.owner;
        found->second.owner.Clear();
        found->second.trust.clear();
        if (Creature* wonka = GetCreature(wonkaGuid))
        {
            if (Member const* member = FindMember(old))
                wonka->RemoveAurasDueToSpell(ColourOf(member->slot).aura);
            wonka->SetSpeed(MOVE_RUN, WonkaSpeed, true);
            wonka->RemoveAurasDueToSpell(SpellHappy);
            wonka->GetMotionMaster()->Clear();
            wonka->GetMotionMaster()->MoveRandom(scared ? ScaredRadius : WanderRadius);
        }
        if (old)
            SetFollowAura(old);
    }

    void Session::RemoveWonka(ObjectGuid wonkaGuid, uint32 delayMs)
    {
        if (!_wonkas.erase(wonkaGuid))
            return;
        if (Creature* wonka = GetCreature(wonkaGuid))
            wonka->DespawnOrUnsummon(Milliseconds(delayMs));
    }

    void Session::SetFollowAura(ObjectGuid owner)
    {
        Member* member = FindMember(owner);
        Player* player = member ? GetPlayer(*member) : nullptr;
        if (!player)
            return;

        uint32 const following = uint32(Followers(owner).size());
        if (following > 0 && !member->followAura)
        {
            player->AddAura(SpellFollowing, player);
            member->followAura = true;
        }
        else if (following == 0 && member->followAura)
        {
            player->RemoveAurasDueToSpell(SpellFollowing);
            member->followAura = false;
        }
        if (following > 0)
            if (Aura* aura = player->GetAura(SpellFollowing))
                aura->SetStackAmount(uint8(std::min<uint32>(following, 255)));
    }

    void Session::Pace(Member const& member)
    {
        float const rate = FollowerRate(member.sprinting);
        for (ObjectGuid const& guid : Followers(member.guid))
            if (Creature* wonka = GetCreature(guid))
                wonka->SetSpeed(MOVE_RUN, rate, true);
    }

    Creature* Session::SpawnMount(Member& member, Point at, float orientation)
    {
        Colour const& colour = ColourOf(member.slot);
        Creature* mount = Summon(colour.mount, { at.x, at.y, at.z + MountLift }, orientation, LifeMs);
        if (!mount)
            return nullptr;

        member.mount = mount->GetGUID();
        _mountOwners[mount->GetGUID()] = member.guid;
        mount->SetSpeed(MOVE_RUN, MountSpeed, true);
        mount->setPowerType(POWER_ENERGY);
        mount->SetMaxPower(POWER_ENERGY, 100);
        mount->SetPower(POWER_ENERGY, 100);
        mount->AddAura(colour.aura, mount);
        Hold(mount, true);
        return mount;
    }

    void Session::Hold(Creature* mount, bool on) const
    {
        if (!mount)
            return;
        if (on)
        {
            mount->AddAura(SpellStun, mount);
            mount->SetControlled(true, UNIT_STATE_ROOT);
        }
        else
        {
            mount->RemoveAurasDueToSpell(SpellStun);
            mount->SetControlled(false, UNIT_STATE_ROOT);
        }
    }

    bool Session::Seat(Member& member, Player* player)
    {
        Creature* mount = GetMount(member);
        if (!mount || !mount->GetVehicleKit())
            return false;

        player->CastSpell(mount, SpellRide, true);
        Hold(mount, _phase != Phase::Playing);
        return player->GetVehicleBase() == mount;
    }

    void Session::DropMount(Member& member, Player* player)
    {
        if (Creature* mount = GetMount(member))
        {
            if (player && player->GetVehicleBase() == mount)
                player->ExitVehicle();
            _mountOwners.erase(mount->GetGUID());
            mount->DespawnOrUnsummon(Milliseconds(MountDespawnMs));
        }
        member.mount.Clear();
    }

    void Session::Launch(Creature* creature, float fromX, float fromY, float back, float up) const
    {
        if (!creature)
            return;

        float const x = creature->GetPositionX();
        float const y = creature->GetPositionY();
        float const distance = Planar(x, y, fromX, fromY);
        float ux = -std::cos(creature->GetOrientation());
        float uy = -std::sin(creature->GetOrientation());
        if (distance > 0.3f)
        {
            ux = (x - fromX) / distance;
            uy = (y - fromY) / distance;
        }
        float const lx = x + ux * back;
        float const ly = y + uy * back;
        Jump const jump = JumpFor(back, up);
        float const lz = GroundZ(lx, ly, creature->GetPositionZ());
        creature->GetMotionMaster()->MoveJump(lx, ly, lz, jump.speedXY, jump.speedZ);
    }

    uint32 Session::Shock(Member& member, uint32 ms, bool scatter, uint32 delayMs)
    {
        member.shockUntil = _now + delayMs + ms;
        if (delayMs)
            Later(delayMs, [this, guid = member.guid]()
            {
                if (Member const* held = FindMember(guid); held && held->shockUntil)
                    Hold(GetMount(*held), true);
            });
        else
            Hold(GetMount(member), true);

        std::vector<ObjectGuid> const followers = Followers(member.guid);
        if (scatter)
            for (ObjectGuid const& guid : followers)
                Release(guid, true);
        return uint32(followers.size());
    }

    template <typename Function>
    void Session::EachRider(Function function)
    {
        for (Member& member : _members)
            if (Player* player = GetPlayer(member); player && !member.onFoot)
                function(member, player);
    }

    void Session::OnCreatureRemove(Creature* creature)
    {
        ObjectGuid const guid = creature->GetGUID();
        _wonkas.erase(guid);
        _mountOwners.erase(guid);
        _eggs.erase(guid);
    }

    void Session::OnPlayerEnter(Player* player)
    {
        if (Member* member = FindMember(player->GetGUID()))
            member->present = true;
    }

    void Session::OnPlayerLeave(Player* player)
    {
        if (Member* member = FindMember(player->GetGUID()))
        {
            Strip(*member, player);
            RemoveMember(player->GetGUID());
        }
    }

    void Session::Strip(Member& member, Player* player)
    {
        HudOff(player);
        player->PlayDirectMusic(0, player);
        for (uint32 aura : AvoidedAuras)
            player->RemoveAurasDueToSpell(aura);
        player->RemoveAurasDueToSpell(SpellApplause);
        player->RemoveAurasDueToSpell(SpellReady);
        player->RemoveAurasDueToSpell(SpellFollowing);
        player->RemoveAurasDueToSpell(ColourOf(member.slot).aura);
        member.followAura = false;
    }

    void Session::RemoveMember(ObjectGuid player)
    {
        Member* member = FindMember(player);
        if (!member)
            return;

        for (ObjectGuid const& guid : Followers(player))
            Release(guid, false);
        DropMount(*member, GetPlayer(player));
        for (Bomb& bomb : _bombs)
            if (bomb.pushedBy == player)
                bomb.pushedBy.Clear();
        std::erase_if(_partyOrder, [slot = member->slot](Standing const& standing) { return standing.slot == slot; });
        std::erase_if(_members, [player](Member const& each) { return each.guid == player; });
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
        if (action != ActionExit)
            return true;

        if (Member* member = FindMember(player->GetGUID()))
            Strip(*member, player);
        RemoveMember(player->GetGUID());
        AzzarFaire::SendHome(player);
        return true;
    }

    bool Session::CanReady(ObjectGuid player) const
    {
        Member const* member = FindMember(player);
        return _phase == Phase::Ready && member && !member->ready;
    }

    void Session::SetReady(Player* player)
    {
        Member* member = FindMember(player->GetGUID());
        if (!CanReady(player->GetGUID()) || !member)
            return;

        member->ready = true;
        player->CastSpell(player, SpellReady, true);
        if (!player->HasAura(SpellReady))
            player->AddAura(SpellReady, player);
        Tell(WonkaTag + member->name + " is ready.");
        bool const waiting = std::ranges::any_of(_members, [](Member const& each)
        {
            return each.present && !each.ready;
        });
        if (waiting)
            Tell(EventTag + "Every player must be ready before the round can start.",
                "Every player must be ready before the round can start.");
    }

    void Session::Score(Member& member, Player* player)
    {
        std::vector<ObjectGuid> const delivered = Followers(member.guid);
        if (delivered.empty())
            return;

        for (ObjectGuid const& guid : delivered)
        {
            if (Creature* wonka = GetCreature(guid))
                wonka->CastSpell(wonka, SpellScore, true);
            RemoveWonka(guid, ScoreDespawnMs);
        }
        uint32 const count = uint32(delivered.size());
        member.score += count;
        SetFollowAura(member.guid);
        Credit(player, CreditScored, count);
        HudScores();
        player->GetSession()->SendAreaTriggerMessage("+" + std::to_string(count) + "   (" + ColourOf(member.slot).name +
            " Wonka: " + std::to_string(member.score) + ")");
        if (EarnsSingle(count))
            GiveAchievement(player, AchievementSingle);
        if (EarnsMama(count))
            GiveAchievement(player, AchievementMama);
    }

    void Session::OnBananaLanded(Unit* caster, Position const& dest)
    {
        Member* thrower = MemberForCaster(caster);
        if (_phase != Phase::Playing || !thrower)
            return;

        ObjectGuid const owner = thrower->guid;
        uint32 fed = 0;
        std::vector<ObjectGuid> won;
        for (auto& [guid, wonka] : _wonkas)
        {
            if (wonka.owner || fed >= FeedMax)
                continue;
            Creature* creature = GetCreature(guid);
            if (!creature || DistanceTo(creature, dest.GetPositionX(), dest.GetPositionY()) > FeedRadius)
                continue;

            ++fed;
            uint32& trust = wonka.trust[owner];
            ++trust;
            if (Follows(trust, wonka.need))
                won.push_back(guid);
            else
                creature->HandleEmoteCommand(EmoteStubborn);
        }
        for (ObjectGuid const& guid : won)
            Follow(guid, owner);
    }

    void Session::OnAirBlast(Unit* caster)
    {
        Member* blaster = MemberForCaster(caster);
        Player* me = blaster ? GetPlayer(*blaster) : nullptr;
        if (_phase != Phase::Playing || !me)
            return;

        float const x = me->GetPositionX();
        float const y = me->GetPositionY();
        ObjectGuid const self = blaster->guid;
        for (Member& rival : _members)
        {
            Player* other = GetPlayer(rival);
            if (rival.guid == self || !other || rival.onFoot || DistanceTo(other, x, y) > BlastRadius)
                continue;
            Launch(GetMount(rival), x, y, BlastBack, BlastUp);
            for (ObjectGuid const& guid : Followers(rival.guid))
                Release(guid, true);
        }

        for (Bomb& bomb : _bombs)
        {
            if (Planar(bomb.x, bomb.y, x, y) > BlastRadius)
                continue;
            bomb.pushedBy = self;
            bomb.pushedAt = _now;
            if (Creature* creature = GetCreature(bomb.guid))
            {
                creature->GetMotionMaster()->Clear();
                Launch(creature, x, y, BlastBack, BlastUp);
            }
            bomb.goal.reset();
            bomb.leg.reset();
        }
    }

    bool Session::HasGrenade(Unit* caster) const
    {
        if (!caster)
            return false;
        ObjectGuid owner = caster->GetGUID();
        if (!caster->IsPlayer())
        {
            auto const found = _mountOwners.find(owner);
            if (found == _mountOwners.end())
                return false;
            owner = found->second;
        }
        Member const* member = FindMember(owner);
        return member && member->grenades > 0;
    }

    void Session::OnGrenadeThrown(Unit* caster)
    {
        Member* thrower = MemberForCaster(caster);
        Player* player = thrower ? GetPlayer(*thrower) : nullptr;
        if (_phase != Phase::Playing || !player || !thrower->grenades)
            return;

        --thrower->grenades;
        Credit(player, CreditThrown);
    }

    void Session::OnGrenadeLanded(Unit* caster, Position const& dest)
    {
        Member* thrower = MemberForCaster(caster);
        Player* me = thrower ? GetPlayer(*thrower) : nullptr;
        if (_phase != Phase::Playing || !me)
            return;

        float const dx = dest.GetPositionX();
        float const dy = dest.GetPositionY();
        ObjectGuid const self = thrower->guid;
        std::vector<ObjectGuid> victims;
        EachRider([&](Member& rival, Player* other)
        {
            if (rival.guid != self && DistanceTo(other, dx, dy) <= GrenadeBlast)
                victims.push_back(rival.guid);
        });

        Point const landing = { dx, dy, GroundZ(dx, dy, me->GetPositionZ()) };
        if (Creature* marker = Summon(StormZoneEntry, landing, 0.0f, GrenadeMarkerMs))
            marker->SendPlaySpellVisual(KitBoom);

        if (victims.empty())
        {
            ChatHandler(me->GetSession()).SendSysMessage(WonkaTag + "Nobody in reach of the blast. (" +
                std::to_string(thrower->grenades) + " left)");
            return;
        }

        std::string const throwerName = thrower->name;
        for (ObjectGuid const& victimGuid : victims)
        {
            uint32 stolen = 0;
            for (ObjectGuid const& guid : Followers(victimGuid))
            {
                if (GrenadeSteals(urand(1, 100)))
                {
                    Release(guid, false);
                    Follow(guid, self);
                    ++stolen;
                }
                else
                    Release(guid, true);
            }

            Member* victim = FindMember(victimGuid);
            if (!victim)
                continue;
            if (Creature* mount = GetMount(*victim))
            {
                mount->SendPlaySpellVisual(KitBoom);
                Launch(mount, dx, dy, LiftBack, LiftUp);
            }
            Shock(*victim, GrenadeHoldMs, false, LiftMs);
            victim->bombed = true;
            if (Player* victimPlayer = GetPlayer(*victim))
                victimPlayer->RemoveAurasDueToSpell(SpellAvoidedBomb);
            if (stolen)
                Credit(me, CreditStolen, stolen);
            std::string const line = throwerName + " delivered an explosive reminder to " + victim->name + ".";
            Tell(WonkaTag + line, line);
        }
    }

    void Session::StartStageTwo()
    {
        _bolts.clear();
        _hydras.clear();
        _bombs.clear();
        _eggs.clear();
        _plants.clear();
        _nextStorm = _now + StormFirstMs;
        _nextHydra = _now + HydraFirstMs;
        _nextBomb = _now;
        _nextEgg = 0;
        _stormOn = false;
        _hydrasOut = false;
        for (uint32 index = 0; index < Plants; ++index)
            _plants.push_back({ RingSpot(PlantRMin, PlantRMax), 0, 0 });
    }

    void Session::ClearStageTwo()
    {
        for (Bolt const& bolt : _bolts)
            if (Creature* creature = GetCreature(bolt.marker))
                creature->DespawnOrUnsummon();
        for (Hydra const& hydra : _hydras)
            if (Creature* creature = GetCreature(hydra.guid))
                creature->DespawnOrUnsummon();
        for (Bomb const& bomb : _bombs)
            if (Creature* creature = GetCreature(bomb.guid))
                creature->DespawnOrUnsummon();
        for (auto const& [guid, at] : std::exchange(_eggs, {}))
            if (Creature* creature = GetCreature(guid))
                creature->DespawnOrUnsummon();
        if (Creature* storm = GetCreature(_storm))
            storm->DespawnOrUnsummon();
        _storm.Clear();
        _bolts.clear();
        _hydras.clear();
        _bombs.clear();
        _plants.clear();
    }

    void Session::TickStorm()
    {
        if (!_stormOn && _now >= _nextStorm)
        {
            _stormOn = true;
            _nextBolt = _now + FirstBoltMs;
            _nextThunder = _now + ThunderEveryMs;
            std::string const line = "Storm incoming! Watch the lightning strikes.";
            Tell(WonkaTag + line, line);
            uint32 const life = std::max<uint32>(1000, _endAt > _now ? _endAt - _now : 0);
            Point const above = { Centre.x, Centre.y, Centre.z + StormHeight };
            if (Creature* storm = Summon(StormEntry, above, frand(0.0f, 2.0f * Pi), life))
                _storm = storm->GetGUID();
        }

        if (_stormOn)
        {
            if (_now >= _nextThunder)
            {
                _nextThunder += ThunderEveryMs;
                SoundAll(SoundThunder);
            }
            if (_now >= _nextBolt)
            {
                _nextBolt = _now + BoltEveryMs;
                std::vector<Player*> riders;
                EachRider([&riders](Member&, Player* player) { riders.push_back(player); });
                if (!riders.empty())
                {
                    Player* target = riders[urand(0, riders.size() - 1)];
                    Point const spot = SpotNear(target->GetPositionX(), target->GetPositionY(), BoltNear, BoltFar);
                    Creature* marker = Summon(StormZoneEntry, spot, frand(0.0f, 2.0f * Pi),
                        BoltWarnMs + BoltMarkerExtraMs, SpellBoltZone);
                    ObjectGuid const markerGuid = marker ? marker->GetGUID() : ObjectGuid::Empty;
                    _bolts.push_back({ markerGuid, spot.x, spot.y, _now + BoltWarnMs });
                }
            }
        }

        std::vector<Bolt> struck;
        std::erase_if(_bolts, [this, &struck](Bolt const& bolt)
        {
            if (_now < bolt.at)
                return false;
            struck.push_back(bolt);
            return true;
        });
        for (Bolt const& bolt : struck)
        {
            if (Creature* marker = GetCreature(bolt.marker))
                marker->SendPlaySpellVisual(KitBolt);
            EachRider([&](Member& member, Player* player)
            {
                if (member.shockUntil || DistanceTo(player, bolt.x, bolt.y) > BoltRadius)
                    return;
                if (Creature* mount = GetMount(member))
                    mount->AddAura(SpellShock, mount);
                Shock(member, ShockMs, true);
                member.struck = true;
                player->RemoveAurasDueToSpell(SpellAvoidedBolt);
                player->GetSession()->SendAreaTriggerMessage("Electrocuted!");
            });
        }
    }

    void Session::SpawnHydras()
    {
        for (uint32 hydra = 1; hydra <= Hydras; ++hydra)
        {
            std::size_t const routeIndex = HydraRouteFor(hydra - 1, _routes.size());
            std::vector<Point> const& route = _routes[routeIndex];
            uint32 const first = uint32(HydraStartMin(route.size()));
            std::size_t const index = urand(first, uint32(HydraStartMax(route.size()))) - 1;
            Point const at = route[index];
            Point const ground = { at.x, at.y, GroundZ(at.x, at.y, FallbackZ) };
            Creature* creature = Summon(HydraEntry, ground, frand(0.0f, 2.0f * Pi), LifeMs);
            if (!creature)
                continue;

            creature->SetObjectScale(HydraScale);
            creature->SetWalk(false);
            creature->SetSpeed(MOVE_RUN, HydraSpeed, true);
            _hydras.push_back({ creature->GetGUID(), routeIndex, index, HydraDirection(hydra), _now + HydraWarnMs, 0 });
        }
        SoundAll(SoundHydra);
    }

    void Session::TickHydras()
    {
        if (!_hydrasOut && _now >= _nextHydra)
        {
            _hydrasOut = true;
            Tell(WonkaTag + "Hydras emerging! Keep moving!", "Hydras emerging! Keep moving!");
            SpawnHydras();
        }

        std::erase_if(_hydras, [this](Hydra const& hydra) { return !GetCreature(hydra.guid); });
        for (Hydra& hydra : _hydras)
        {
            Creature* creature = GetCreature(hydra.guid);
            std::vector<Point> const& route = _routes[hydra.route];
            float const x = creature->GetPositionX();
            float const y = creature->GetPositionY();
            bool const there = Planar(x, y, route[hydra.index].x, route[hydra.index].y) < HydraThere(HydraSpeed);
            if (there || _now >= hydra.moveBy)
            {
                if (there)
                {
                    int64 const next = int64(hydra.index) + hydra.direction;
                    if (next < 0 || next >= int64(route.size()))
                        hydra.direction = -hydra.direction;
                    hydra.index = std::size_t(int64(hydra.index) + hydra.direction);
                }
                Point const waypoint = route[hydra.index];
                creature->GetMotionMaster()->MovePoint(0, waypoint.x, waypoint.y,
                    GroundZ(waypoint.x, waypoint.y, creature->GetPositionZ()));
                hydra.moveBy = _now + HydraResendMs;
            }

            if (_now < hydra.armAt)
                continue;

            std::vector<std::pair<ObjectGuid, ObjectGuid>> eaten;
            for (auto const& [guid, wonka] : _wonkas)
            {
                Creature* prey = wonka.owner ? GetCreature(guid) : nullptr;
                if (prey && DistanceTo(prey, x, y) <= HydraReach)
                    eaten.emplace_back(guid, wonka.owner);
            }
            for (auto const& [guid, owner] : eaten)
            {
                RemoveWonka(guid, EatenDespawnMs);
                SetFollowAura(owner);
                Member* member = FindMember(owner);
                if (!member)
                    continue;
                member->hydraHit = true;
                if (Player* player = GetPlayer(*member))
                {
                    player->RemoveAurasDueToSpell(SpellAvoidedHydra);
                    player->GetSession()->SendAreaTriggerMessage("A hydra ate one of your wonkas!");
                }
            }
        }
    }

    void Session::TickPlants()
    {
        for (Plant& plant : _plants)
        {
            if (plant.upUntil && _now >= plant.upUntil)
            {
                plant.upUntil = 0;
                plant.readyAt = _now + PlantRearmMs;
            }
            if (plant.upUntil || _now < plant.readyAt)
                continue;

            EachRider([&](Member& member, Player* player)
            {
                if (plant.upUntil || DistanceTo(player, plant.at.x, plant.at.y) > PlantRadius)
                    return;

                plant.upUntil = _now + PlantUpMs;
                Summon(PlantEntry, plant.at, frand(0.0f, 2.0f * Pi), PlantUpMs, SpellEmerge);
                std::vector<ObjectGuid> const followers = Followers(member.guid);
                uint32 const ate = std::min<uint32>(PlantEats, uint32(followers.size()));
                for (uint32 index = 0; index < ate; ++index)
                    RemoveWonka(followers[index], EatenDespawnMs);
                SetFollowAura(member.guid);
                Shock(member, PlantHoldMs, false);
                player->GetSession()->SendAreaTriggerMessage(ate > 0 ?
                    "A carnivorous plant ate " + std::to_string(ate) + " of your wonkas!" :
                    std::string("A carnivorous plant! Your Wonka is stuck for a moment."));
            });
        }
    }

    void Session::SpawnBomb(Point at)
    {
        Creature* creature = Summon(BombEntry, at, frand(0.0f, 2.0f * Pi), LifeMs, SpellBombRing);
        if (!creature)
            return;

        Bomb bomb;
        bomb.guid = creature->GetGUID();
        bomb.x = at.x;
        bomb.y = at.y;
        bomb.born = _now;
        _bombs.push_back(bomb);
    }

    void Session::PickBombGoal(Bomb& bomb)
    {
        std::optional<std::pair<float, float>> goal;
        for (uint32 attempt = 0; attempt < HopTries && !goal; ++attempt)
        {
            Point const spot = SpotNear(bomb.x, bomb.y, BombHopMin, BombHopMax);
            float const radius = Planar(spot.x, spot.y, Centre.x, Centre.y);
            if (spot.z <= SpawnZMax && radius >= BombHopRMin && radius <= BombHopRMax)
                goal = std::make_pair(spot.x, spot.y);
        }
        if (!goal)
        {
            Point const spot = RingSpot(BombRMin, BombRMax);
            goal = std::make_pair(spot.x, spot.y);
        }
        bomb.goal = goal;
        bomb.leg.reset();
    }

    void Session::StepBomb(Bomb& bomb, Creature* creature)
    {
        if (!bomb.started)
        {
            bomb.started = true;
            creature->SetWalk(false);
            creature->SetSpeed(MOVE_RUN, BombSpeed, true);
            creature->AddAura(SpellFuse, creature);
        }

        float const ahead = BombAhead(BombSpeed);
        if (bomb.leg && Planar(bomb.x, bomb.y, bomb.leg->first, bomb.leg->second) > ahead)
        {
            if (_now < bomb.legBy)
                return;
            bomb.goal.reset();
        }

        for (uint32 attempt = 0; attempt < LegTries; ++attempt)
        {
            if (!bomb.goal || Planar(bomb.x, bomb.y, bomb.goal->first, bomb.goal->second) < BombArrived)
                PickBombGoal(bomb);
            float const distance = Planar(bomb.x, bomb.y, bomb.goal->first, bomb.goal->second);
            float const share = std::min(1.0f, BombLeg(BombSpeed) / std::max(distance, 0.1f));
            bomb.leg = std::make_pair(bomb.x + (bomb.goal->first - bomb.x) * share,
                bomb.y + (bomb.goal->second - bomb.y) * share);
            if (Planar(bomb.leg->first, bomb.leg->second, Centre.x, Centre.y) >= BombKeepOut)
                break;
            bomb.goal.reset();
        }

        bomb.legBy = _now + BombLegMs;
        creature->GetMotionMaster()->MovePoint(0, bomb.leg->first, bomb.leg->second,
            GroundZ(bomb.leg->first, bomb.leg->second, creature->GetPositionZ()));
    }

    void Session::TickBombs()
    {
        if (_bombs.size() < Bombs && _now >= _nextBomb)
        {
            _nextBomb = _now + BombEveryMs;
            SpawnBomb(RingSpot(BombRMin, BombRMax));
        }

        for (std::size_t index = _bombs.size(); index > 0; --index)
        {
            Bomb& bomb = _bombs[index - 1];
            Creature* creature = GetCreature(bomb.guid);
            if (!creature)
            {
                _bombs.erase(_bombs.begin() + (index - 1));
                _nextBomb = _now + BombBackMs;
                continue;
            }

            bomb.x = creature->GetPositionX();
            bomb.y = creature->GetPositionY();
            if (bomb.pushedAt && _now >= bomb.pushedAt + BombPushMs)
            {
                bomb.pushedBy.Clear();
                bomb.pushedAt = 0;
                creature->SetSpeed(MOVE_RUN, BombSpeed, true);
                bomb.goal.reset();
                bomb.leg.reset();
            }
            if (!bomb.pushedAt)
                StepBomb(bomb, creature);

            bool boom = false;
            if (_now >= bomb.born + BombArmMs)
                EachRider([&](Member&, Player* player)
                {
                    boom = boom || DistanceTo(player, bomb.x, bomb.y) <= BombTouch;
                });
            if (!boom)
                continue;

            Bomb const blown = bomb;
            creature->GetMotionMaster()->Clear();
            creature->GetMotionMaster()->MoveIdle();
            creature->SendPlaySpellVisual(KitBoom);
            EachRider([&](Member& member, Player* player)
            {
                if (DistanceTo(player, blown.x, blown.y) > BombBlast)
                    return;

                if (Creature* mount = GetMount(member))
                {
                    mount->SendPlaySpellVisual(KitBoom);
                    Launch(mount, blown.x, blown.y, LiftBack, LiftUp);
                    for (uint32 fire : FireAuras)
                        if (Aura* aura = mount->AddAura(fire, mount))
                            aura->SetDuration(int32(FireMs()));
                }
                Shock(member, ShockMs, true, LiftMs);
                member.bombed = true;
                player->RemoveAurasDueToSpell(SpellAvoidedBomb);
                Member const* pusher = blown.pushedBy != member.guid ? FindMember(blown.pushedBy) : nullptr;
                if (!pusher)
                    return;
                std::string const line = member.name + " just ate a bomb from " + pusher->name + ".";
                Tell(WonkaTag + line, line);
                if (Player* pushingPlayer = GetPlayer(*pusher))
                    GiveAchievement(pushingPlayer, AchievementTakeThat);
            });
            creature->DespawnOrUnsummon(Milliseconds(BombDespawnMs));
            _bombs.erase(_bombs.begin() + (index - 1));
            _nextBomb = _now + BombBackMs;
        }
    }

    void Session::TickEggs()
    {
        if (_eggs.size() < Eggs && _now >= _nextEgg)
        {
            _nextEgg = _now + EggEveryMs;
            Point const spot = RingSpot(EggRMin, EggRMax);
            if (Creature* egg = Summon(EggEntry, { spot.x, spot.y, spot.z + EggLift }, frand(0.0f, 2.0f * Pi), LifeMs))
                _eggs[egg->GetGUID()] = { spot.x, spot.y };
        }

        std::vector<std::pair<ObjectGuid, std::pair<float, float>>> const eggs(_eggs.begin(), _eggs.end());
        for (auto const& egg : eggs)
        {
            ObjectGuid const guid = egg.first;
            std::pair<float, float> const at = egg.second;
            EachRider([&](Member& member, Player* player)
            {
                if (!_eggs.contains(guid) || DistanceTo(player, at.first, at.second) > EggRadius)
                    return;

                _eggs.erase(guid);
                if (Creature* egg = GetCreature(guid))
                    egg->DespawnOrUnsummon();
                ++member.grenades;
                Credit(player, CreditEggOpened);
                player->GetSession()->SendAreaTriggerMessage("Hand grenade! (" + std::to_string(member.grenades) +
                    ")  Button 4: aim it at a rival.");
            });
        }
    }

    void Session::Arrive()
    {
        std::vector<ObjectGuid> absent;
        for (Member const& member : _members)
            if (!member.present)
                absent.push_back(member.guid);
        for (ObjectGuid const& guid : absent)
            RemoveMember(guid);

        SetStage();
        for (uint32 index = 0; index < Wonkas; ++index)
            SpawnWonka();
        _phase = Phase::Ready;
        _readyAt = _now;
        _round = 1;
        LOG_INFO("module", "Wonka Wonka! tent built in instance {} for {} player(s).", _map->GetInstanceId(),
            _members.size());
        Tell(WonkaTag + "Run up to Otto Wonka on the platform and tell him when you are ready. The Azzar Faire Portal "
            "behind you goes back to the Faire.");
    }

    void Session::StartCountdown()
    {
        for (Member& member : _members)
        {
            Player* player = GetPlayer(member);
            if (!player)
                continue;
            player->RemoveAurasDueToSpell(SpellReady);
            member.busyUntil = _now + CountdownSeconds * 1000 + BusyCountdownExtraMs;
            member.score = 0;
            member.grenades = 0;
            member.shockUntil = 0;
            member.struck = false;
            member.bombed = false;
            member.hydraHit = false;
            if (!GetMount(member))
            {
                float const angle = SlotAngle(member.slot);
                SpawnMount(member, Polar(MountWaitRadius, angle, Centre.z), angle + Pi);
            }
        }

        _phase = Phase::Countdown;
        _countAt = _now;
        _lastCount = CountdownSeconds + 1;
        std::string const line = "Round " + std::to_string(_round) + " is starting!";
        Tell(EventTag + line, line);
        if (_round == 1)
            Tell(WonkaTag + "Throw bananas at the little Wonkas until they follow you, then lead them to the centre "
                "platform.");
        HudTime(GameSeconds);
        HudScores();
        _musicAt = _now;
        MusicAll(Music);
    }

    void Session::StartPlay()
    {
        _phase = Phase::Playing;
        _endAt = _now + GameSeconds * 1000;
        _lastLeft.reset();
        StartStageTwo();
        for (Member& member : _members)
        {
            Player* player = GetPlayer(member);
            if (!player)
                continue;
            member.busyUntil = _now + BusyAfterGoMs;
            if (!GetMount(member))
                SpawnMount(member, { player->GetPositionX(), player->GetPositionY(), player->GetPositionZ() },
                    player->GetOrientation());
            if (!Seat(member, player))
                ChatHandler(player->GetSession()).SendSysMessage(WonkaTag +
                    "Could not seat you on your Wonka: click it to get on.");
            ChatHandler(player->GetSession()).SendSysMessage("You have selected the " +
                std::string(ColourOf(member.slot).name) + " Wonka. It will be your mount during this event.");
            player->AddAura(ColourOf(member.slot).aura, player);
            for (uint32 aura : AvoidedAuras)
                player->AddAura(aura, player);
        }
        for (Member const& member : _members)
            Hold(GetMount(member), false);
        LOG_INFO("module", "Wonka Wonka! instance {}: round {} started with {} player(s), {} wonkas.",
            _map->GetInstanceId(), _round, _members.size(), _wonkas.size());
    }

    void Session::TickMembers()
    {
        for (Member& member : _members)
        {
            Player* player = GetPlayer(member);
            if (!player)
                continue;

            float const x = player->GetPositionX();
            float const y = player->GetPositionY();
            for (ObjectGuid const& guid : Followers(member.guid))
            {
                Creature* wonka = GetCreature(guid);
                if (!wonka)
                    RemoveWonka(guid, 0);
                else if (DistanceTo(wonka, x, y) > Leash)
                    Release(guid, false);
            }

            Creature* mount = GetMount(member);
            if (member.shockUntil && _now >= member.shockUntil)
            {
                member.shockUntil = 0;
                if (mount)
                {
                    for (uint32 fire : FireAuras)
                        mount->RemoveAurasDueToSpell(fire);
                    mount->RemoveAurasDueToSpell(SpellShock);
                    Hold(mount, false);
                }
            }

            if (!member.onFoot && Planar(x, y, Centre.x, Centre.y) <= CentreRadius)
                Score(member, player);

            if (_now > member.busyUntil)
            {
                Vehicle* kit = mount ? mount->GetVehicleKit() : nullptr;
                if (!mount)
                {
                    member.busyUntil = _now + BusyAfterGoMs;
                    member.onFoot = false;
                    if (SpawnMount(member, { x, y, player->GetPositionZ() }, player->GetOrientation()))
                        Seat(member, player);
                    mount = GetMount(member);
                }
                else if (kit && !kit->GetPassenger(0))
                {
                    if (!member.onFoot)
                    {
                        member.onFoot = true;
                        Hold(mount, true);
                        ChatHandler(player->GetSession()).SendSysMessage(WonkaTag +
                            "You are off your Wonka. Click it to ride again, or take the Azzar Faire Portal to "
                            "leave the game.");
                    }
                }
                else if (member.onFoot)
                {
                    member.onFoot = false;
                    if (!member.shockUntil)
                        Hold(mount, false);
                }
            }

            if (!mount)
                continue;
            bool const sprinting = mount->HasAura(SpellSprint);
            if (sprinting != member.sprinting)
            {
                member.sprinting = sprinting;
                Pace(member);
            }
            float const want = MountRate(sprinting);
            if (NeedsSpeedFix(mount->GetSpeedRate(MOVE_RUN), want))
                mount->SetSpeed(MOVE_RUN, want, true);
        }
    }

    void Session::TickClock()
    {
        uint32 const left = SecondsLeft(int64(_endAt) - int64(_now));
        if (_lastLeft && *_lastLeft == left)
            return;

        bool const first = !_lastLeft;
        _lastLeft = left;
        HudTime(left);
        if (left % HudScoresEverySeconds == 0)
            HudScores();
        if (first)
            return;

        if (left == LowAtSeconds)
            SoundAll(SoundLow);
        if (std::optional<std::string> const line = TimerLine(left))
            Tell(TimerTag + *line, *line);
    }

    void Session::EndGame()
    {
        _phase = Phase::Done;
        _doneAt = _now;
        ClearStageTwo();

        std::vector<Standing> standings;
        for (Member const& member : _members)
            standings.push_back({ member.slot, member.score, GetPlayer(member) != nullptr });
        std::vector<Standing> const order = RankForRoundEnd(standings);
        uint32 const podium = PodiumSize(uint32(order.size()));
        HudTime(0);
        HudScores();

        for (std::size_t rank = 0; rank < order.size(); ++rank)
        {
            auto const found = std::ranges::find(_members, order[rank].slot, &Member::slot);
            if (found == _members.end())
                continue;
            Member& member = *found;
            Player* player = GetPlayer(member);
            if (!player)
                continue;

            for (ObjectGuid const& guid : Followers(member.guid))
                Release(guid, false);

            float const angle = PodiumAngle(rank);
            Point const spot = Polar(PodiumRadius, angle, Centre.z);
            Creature* mount = GetMount(member);
            if (mount && !member.onFoot && DistanceTo(player, Centre.x, Centre.y) <= PlatformRadius)
            {
                Hold(mount, true);
                for (uint32 fire : FireAuras)
                    mount->RemoveAurasDueToSpell(fire);
                mount->AddAura(SpellApplause, mount);
            }
            else
            {
                DropMount(member, player);
                ObjectGuid const guid = member.guid;
                Later(PodiumTeleportMs, [this, guid, spot, angle]()
                {
                    if (Player* moved = GetPlayer(guid))
                        moved->NearTeleportTo(spot.x, spot.y, Centre.z + ArriveLift, angle + Pi);
                });
                Later(PodiumRemountMs, [this, guid, spot, angle]()
                {
                    Member* again = FindMember(guid);
                    Player* rider = GetPlayer(guid);
                    if (_phase != Phase::Done || !_footAt || !again || !rider || GetMount(*again))
                        return;
                    if (Creature* fresh = SpawnMount(*again, spot, angle + Pi))
                    {
                        Seat(*again, rider);
                        fresh->AddAura(SpellApplause, fresh);
                    }
                });
            }

            GiveItem(player, TicketItem, Tickets);
            GiveAchievement(player, AchievementFirstMatch);
            Credit(player, CreditMatch);
            if (IsWinner(rank, podium, member.score))
            {
                GiveAchievement(player, AchievementWinner);
                GiveAchievement(player, ColourOf(member.slot).achievement);
                Credit(player, CreditWin);
            }
            if (IsDominator(rank, podium, member.score))
                GiveAchievement(player, AchievementDominator);
            if (!member.hydraHit)
                GiveAchievement(player, AchievementNoHydra);
            if (!member.struck)
                GiveAchievement(player, AchievementNoBolt);
            if (!member.bombed)
                GiveAchievement(player, AchievementNoBomb);
            for (uint32 aura : AvoidedAuras)
                player->RemoveAurasDueToSpell(aura);
        }

        LOG_INFO("module", "Wonka Wonka! instance {}: round {} over with {} player(s).", _map->GetInstanceId(), _round,
            order.size());
        _partyOrder = order;
        _partyAt = _now + PartyAfterMs;
        _footAt = _now + FootAfterMs;
        SoundAll(SoundEnd);
    }

    void Session::Party()
    {
        for (std::size_t rank = 0; rank < _partyOrder.size(); ++rank)
        {
            char const* place = PlaceName(rank);
            auto const found = std::ranges::find(_members, _partyOrder[rank].slot, &Member::slot);
            if (place && found != _members.end())
                Tell(WonkaTag + "|cff40ff40" + place + " place:|r " + found->name);
        }

        for (Member const& member : _members)
        {
            Player* player = GetPlayer(member);
            if (!player)
                continue;
            Unit* target = GetMount(member);
            if (!target)
                target = player;
            target->CastSpell(target, SpellConfetti, true);
            player->AddAura(SpellApplause, player);
            target->SendPlaySpellVisual(KitConfetti);
            Later(ConfettiAgainMs, [this, guid = member.guid]()
            {
                Member const* again = FindMember(guid);
                Player* viewer = GetPlayer(guid);
                if (_phase != Phase::Done || !again || !viewer)
                    return;
                Unit* show = GetMount(*again);
                (show ? show : viewer)->SendPlaySpellVisual(KitConfetti);
            });
        }
    }

    void Session::OfferNextRound()
    {
        for (Member& member : _members)
        {
            member.ready = false;
            if (Player* player = GetPlayer(member))
            {
                player->RemoveAurasDueToSpell(SpellApplause);
                player->RemoveAurasDueToSpell(ColourOf(member.slot).aura);
            }
        }

        std::string const line = "Round " + std::to_string(_round) + " is complete. Round " +
            std::to_string(_round + 1) + " is now available!";
        Tell(EventTag + line, line);
        Tell(WonkaTag + "Talk to Otto Wonka for another round, or take the Azzar Faire Portal down the road.");
        ++_round;
        _phase = Phase::Ready;
        _readyAt = _now;
        SetStage();
    }

    void Session::Cleanup()
    {
        if (_finished)
            return;

        ClearStageTwo();
        for (auto const& [guid, wonka] : std::exchange(_wonkas, {}))
            if (Creature* creature = GetCreature(guid))
                creature->DespawnOrUnsummon();
        for (ObjectGuid const& guid : { _controller, _otto, _portal })
            if (Creature* creature = GetCreature(guid))
                creature->DespawnOrUnsummon();

        std::vector<Member> leaving = std::exchange(_members, {});
        _finished = true;
        _delayed.clear();
        for (Member& member : leaving)
        {
            Player* player = GetPlayer(member);
            if (Creature* mount = GetMount(member))
            {
                if (player && player->GetVehicleBase() == mount)
                    player->ExitVehicle();
                mount->DespawnOrUnsummon();
            }
            if (!player)
                continue;
            Strip(member, player);
            AzzarFaire::SendHome(player);
        }
        _mountOwners.clear();
        LOG_INFO("module", "Wonka Wonka! instance {}: game closed.", _map->GetInstanceId());
    }

    void Session::Update(uint32 diff)
    {
        _now += diff;
        if (!_delayed.empty())
        {
            std::vector<Delayed> due;
            std::erase_if(_delayed, [this, &due](Delayed& delayed)
            {
                if (_now < delayed.at)
                    return false;
                due.push_back(std::move(delayed));
                return true;
            });
            for (Delayed& delayed : due)
                if (!_finished)
                    delayed.action();
        }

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

        if (_musicAt && _now - _musicAt >= MusicAgainMs)
        {
            _musicAt += MusicAgainMs;
            MusicAll(Music);
        }
        if (_partyAt && _now >= _partyAt)
        {
            _partyAt = 0;
            Party();
        }
        if (_footAt && _now >= _footAt)
        {
            _footAt = 0;
            for (Member& member : _members)
                if (member.mount)
                    DropMount(member, GetPlayer(member));
        }

        switch (_phase)
        {
            case Phase::Arriving:
            {
                if (_members.empty())
                {
                    Cleanup();
                    return;
                }
                bool const allIn = std::ranges::all_of(_members, [](Member const& member) { return member.present; });
                if ((allIn && _now >= ArriveWaitMs) || _now >= ArriveMaxMs)
                    Arrive();
                break;
            }
            case Phase::Ready:
            {
                bool const allReady = std::ranges::all_of(_members, [](Member const& member) { return member.ready; });
                if (!_members.empty() && allReady)
                    StartCountdown();
                else if (_now > _readyAt + ReadyTimeoutMs(_round))
                {
                    Cleanup();
                    return;
                }
                break;
            }
            case Phase::Countdown:
            {
                uint32 const number = CountdownNumber(_now - _countAt);
                if (number != _lastCount)
                {
                    _lastCount = number;
                    if (ShowsCountdown(number))
                        Tell(WonkaTag + std::to_string(number) + "...", std::to_string(number));
                    else if (!number)
                        StartPlay();
                }
                break;
            }
            case Phase::Playing:
            {
                TickMembers();
                TickStorm();
                TickHydras();
                TickPlants();
                TickBombs();
                TickEggs();
                uint32 const missing = _wonkas.size() < Wonkas ? Wonkas - uint32(_wonkas.size()) : 0;
                for (uint32 index = 0; index < std::min(missing, WonkaRestock); ++index)
                    SpawnWonka();
                TickClock();
                if (_now >= _endAt)
                    EndGame();
                break;
            }
            case Phase::Done:
                if (_now > _doneAt + ResultMs)
                {
                    if (_members.empty())
                    {
                        Cleanup();
                        return;
                    }
                    OfferNextRound();
                }
                break;
        }

        if (_members.empty() && _phase != Phase::Arriving)
            Cleanup();
    }

    bool Session::SetTimeLeft(uint32 seconds)
    {
        if (_phase != Phase::Playing)
            return false;
        _endAt = _now + seconds * 1000;
        return true;
    }

    bool Session::SkipCountdown()
    {
        if (_phase == Phase::Ready && !_members.empty())
            StartCountdown();
        if (_phase != Phase::Countdown)
            return false;
        _countAt = _now > CountdownSeconds * 1000 ? _now - CountdownSeconds * 1000 : 0;
        if (CountdownNumber(_now - _countAt) == 0 && _lastCount != 0)
        {
            _lastCount = 0;
            StartPlay();
        }
        return true;
    }

    bool Session::ForceEnd()
    {
        if (_phase != Phase::Playing)
            return false;
        EndGame();
        return true;
    }

    bool Session::Spawn(SpawnKind kind, Player* gm)
    {
        if (_phase != Phase::Playing)
            return false;

        switch (kind)
        {
            case SpawnKind::Storm:
                _nextStorm = _now;
                break;
            case SpawnKind::Hydras:
                _nextHydra = _now;
                break;
            case SpawnKind::Bomb:
            {
                float const x = gm->GetPositionX() + GmBombOffset;
                float const y = gm->GetPositionY();
                SpawnBomb({ x, y, GroundZ(x, y, gm->GetPositionZ()) });
                break;
            }
        }
        return true;
    }

    bool Session::GiveGrenades(Player* gm)
    {
        Member* member = FindMember(gm->GetGUID());
        if (!member)
            return false;
        member->grenades += GmGrenades;
        return true;
    }

    std::string Session::Describe() const
    {
        static constexpr std::array<char const*, 5> PhaseNames =
            { "arriving", "ready", "countdown", "playing", "done" };
        std::string text = "Wonka Wonka!: " + std::string(PhaseNames[uint8(_phase)]) + ", round " +
            std::to_string(_round);
        if (_phase == Phase::Playing)
            text += ", time left " + FormatClock(SecondsLeft(int64(_endAt) - int64(_now)));
        text += ", wonkas " + std::to_string(_wonkas.size()) + ", bombs " + std::to_string(_bombs.size()) +
            ", hydras " +
            std::to_string(_hydras.size()) + ", eggs " + std::to_string(_eggs.size()) + ", storm " +
            (_stormOn ? "on" : "off") + ".";
        for (Member const& member : _members)
            text += " " + member.name + " (" + ColourOf(member.slot).name + ") " + std::to_string(member.score) +
                ", grenades " + std::to_string(member.grenades) + ", followers " +
                std::to_string(Followers(member.guid).size()) + (member.ready ? ", ready" : "") +
                (member.present ? "" : ", not arrived") + (member.onFoot ? ", on foot" : "") + ";";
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

        std::vector<Player*> const members = GroupNearby(starter);
        uint32 const count = uint32(members.size());
        StartOptions options;
        options.game = Game::WonkaWonka;
        options.mapId = MapId;
        options.maxPlayers = MaxPlayers;
        options.joinRange = JoinRange;
        options.timeoutMs = PendingTimeoutMs;
        options.arrival = [count](uint8 slot)
        {
            Point const spot = ArrivalSpot(slot - 1, count, RoadZ);
            return Position(spot.x, spot.y, spot.z, Pi);
        };
        if (!RegisterStart(starter, options))
            return false;

        for (Player* member : members)
            ChatHandler(member->GetSession()).SendSysMessage(EventTag + "You have joined the Wonkas queue.");
        return true;
    }
}
