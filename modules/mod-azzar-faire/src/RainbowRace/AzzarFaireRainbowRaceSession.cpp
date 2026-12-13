#include "AzzarFaireRainbowRaceSession.h"
#include "Chat.h"
#include "Creature.h"
#include "DBCStores.h"
#include "GameObject.h"
#include "GameTime.h"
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
#include <cmath>
#include <numbers>
#include <set>

namespace AzzarFaire::RainbowRace
{
    namespace
    {
        std::string const RaceTag = "|cffffd200[RACE]|r ";
        std::string const EventTag = "|cffff8000Azzar Event:|r ";
        constexpr uint32 ActionExit = 20;
        constexpr float Pi = std::numbers::pi_v<float>;

        Point PointOf(WorldObject const* object)
        {
            return { object->GetPositionX(), object->GetPositionY(), object->GetPositionZ() };
        }

        float PlanarSquared(Point first, Point second)
        {
            return (first.x - second.x) * (first.x - second.x) + (first.y - second.y) * (first.y - second.y);
        }

        bool Within(Point first, Point second, float radius, float maxDz)
        {
            return PlanarSquared(first, second) < radius * radius && std::abs(first.z - second.z) < maxDz;
        }

        std::string CrimsonLine(std::string const& from, std::string const& to)
        {
            switch (urand(0, 3))
            {
                case 0:
                    return from + " tags [Crimson Rocket] as the unlucky target of " + to + ".";
                case 1:
                    return from + " whispers to [Crimson Rocket]: \"" + to + " is coming for you.\"";
                case 2:
                    return from + " locks [Crimson Rocket] onto " + to + ". Homing chaos incoming!";
                default:
                    return from + " fires [Crimson Rocket] straight at " + to + ". Duck, weave, pray.";
            }
        }

        std::string StormLine(std::string const& from)
        {
            return urand(0, 1)
                ? "Track gossip: " + from + " fired [Lightning Storm] and turned the race into a kart daycare."
                : from + " slams the red button for [Lightning Storm]. We are tiny and out of gadgets.";
        }

        std::string FuryLine(std::string const& from)
        {
            return urand(0, 1) ? from + " strapped into [Obsidian Fury]--blink and you will miss them."
                : from + " ignites [Obsidian Fury] and blasts down the lane at ludicrous speed.";
        }

        void TeleportHome(Player* player)
        {
            player->TeleportTo(FaireMap, FaireSpot.x, FaireSpot.y, FaireSpot.z, FaireSpot.o);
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
        for (std::size_t index = 0; index < Pads.size(); ++index)
            _padPoints[index] = NearestTrackPoint(Pads[index].x, Pads[index].y, Pads[index].z);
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

    Session::Member* Session::FindMemberByKart(ObjectGuid kart)
    {
        if (!kart)
            return nullptr;
        auto const found = std::ranges::find(_members, kart, &Member::kart);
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

    Creature* Session::GetKart(Member const& member) const
    {
        return GetCreature(member.kart);
    }

    Player* Session::Anchor() const
    {
        for (Member const& member : _members)
            if (Player* player = GetPlayer(member))
                return player;
        return nullptr;
    }

    Creature* Session::Summon(uint32 entry, float x, float y, float z, float o, uint32 lifeMs)
    {
        Player* anchor = Anchor();
        return anchor ? anchor->SummonCreature(entry, x, y, z, o, TEMPSUMMON_TIMED_DESPAWN, lifeMs) : nullptr;
    }

    void Session::After(uint32 delayMs, std::function<void()> run)
    {
        _timers.push_back({ _now + delayMs, std::move(run) });
    }

    void Session::RunTimers()
    {
        if (_timers.empty())
            return;

        std::vector<Timer> due;
        std::vector<Timer> waiting;
        for (Timer& timer : _timers)
            (_now < timer.at ? waiting : due).push_back(std::move(timer));
        _timers = std::move(waiting);
        for (Timer const& timer : due)
        {
            if (_finished)
                return;
            timer.run();
        }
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

    void Session::Race(std::string const& text) const
    {
        Tell(RaceTag + text, RaceTag + text);
    }

    void Session::Sound(Player* player, uint32 sound) const
    {
        if (player)
            player->PlayDirectSound(sound, player);
    }

    void Session::Music(Player* player, uint32 music) const
    {
        if (player)
            player->PlayDirectMusic(music, player);
    }

    void Session::GiveAchievement(Player* player, uint32 achievement) const
    {
        if (!player || player->HasAchieved(achievement))
            return;
        if (AchievementEntry const* entry = sAchievementStore.LookupEntry(achievement))
            player->CompletedAchievement(entry);
    }

    std::vector<Standing> Session::Standings() const
    {
        std::vector<Standing> standings;
        standings.reserve(_members.size());
        for (Member const& member : _members)
            standings.push_back({ member.finished, member.place, member.progress, member.slot });
        return standings;
    }

    std::vector<Session::Member*> Session::Ranking()
    {
        std::vector<Standing> const standings = Standings();
        std::vector<Member*> order;
        for (std::size_t index : RankOrder(standings))
            order.push_back(&_members[index]);
        return order;
    }

    uint32 Session::RankOf(Member const& member)
    {
        std::vector<Member*> const order = Ranking();
        for (std::size_t index = 0; index < order.size(); ++index)
            if (order[index] == &member)
                return uint32(index + 1);
        return 1;
    }

    void Session::Hold(Creature* kart, bool on, bool grid)
    {
        if (!kart)
            return;

        if (on)
        {
            kart->AddAura(grid ? SpellGridStun : SpellStun, kart);
            kart->SetControlled(true, UNIT_STATE_ROOT);
            return;
        }
        kart->RemoveAurasDueToSpell(SpellStun);
        kart->RemoveAurasDueToSpell(SpellGridStun);
        kart->SetControlled(false, UNIT_STATE_ROOT);
    }

    void Session::ApplySpeed(Member& member, Creature* kart)
    {
        if (!kart)
            return;

        SpeedState state;
        state.fury = _now < member.furyUntil;
        state.pad = _now < member.padUntil;
        state.nitro = _now < member.nitroUntil ? member.nitroBonus : 0.0f;
        state.coinSpeed = _now < member.coinSpeedUntil;
        state.slip = _now < member.slipUntil;
        state.sticky = _now < member.stickyUntil;
        state.shrunk = _now < member.shrinkUntil;
        float const rate = KartRate(state);
        if (!SpeedNeedsResend(member.sentRate, rate, _now - member.sentRateAt))
            return;

        kart->SetSpeed(MOVE_RUN, rate, true);
        member.sentRate = rate;
        member.sentRateAt = _now;
    }

    void Session::SendBar(Member& member)
    {
        Creature* kart = GetKart(member);
        if (!kart)
            return;

        std::fill(std::begin(kart->m_spells), std::end(kart->m_spells), 0);
        for (uint8 slot = 0; slot < BarItemSlots && slot < member.items.size(); ++slot)
            kart->m_spells[slot] = Info(member.items[slot]).bar;
        bool const klaxon = (_phase == Phase::Racing || _phase == Phase::Grid) && !member.finished;
        kart->m_spells[BarKlaxonSlot] = klaxon ? SpellKlaxon : 0;

        kart->m_CreatureSpellCooldowns.clear();
        uint32 const gameNow = uint32(GameTime::GetGameTimeMS().count());
        if (!member.items.empty() && _now < member.itemReadyAt)
            kart->_AddCreatureSpellCooldown(Info(member.items.front()).bar, 0, gameNow + member.itemReadyAt - _now);
        if (klaxon && _now < member.hornAt)
            kart->_AddCreatureSpellCooldown(SpellKlaxon, 0, gameNow + member.hornAt - _now);

        if (Player* player = GetPlayer(member); player && player->GetVehicleBase() == kart)
            player->VehicleSpellInitialize();
    }

    void Session::DressKart(ObjectGuid player)
    {
        Member* member = FindMember(player);
        if (!member || !GetPlayer(*member))
            return;

        Creature* kart = GetKart(*member);
        if (!kart)
            return;

        member->coinIcon = 0;
        if ((_phase == Phase::Racing || _phase == Phase::Grid) && !member->finished)
            RefreshCoinIcon(*member, kart);
        SendBar(*member);
    }

    void Session::HoldIcon(Creature* kart, ItemKind kind, bool on)
    {
        if (!kart)
            return;
        if (on)
            kart->AddAura(Info(kind).icon, kart);
        else
            kart->RemoveAurasDueToSpell(Info(kind).icon);
    }

    void Session::AddItem(Member& member, ItemKind kind)
    {
        member.items.push_back(kind);
        HoldIcon(GetKart(member), kind, true);
        SendBar(member);
    }

    void Session::ClearItems(Member& member)
    {
        Creature* kart = GetKart(member);
        for (ItemKind kind : member.items)
            HoldIcon(kart, kind, false);
        member.items.clear();
        member.roll.reset();
        member.itemReadyAt = 0;
        SendBar(member);
    }

    void Session::RefreshCoinIcon(Member& member, Creature* kart)
    {
        if (!kart)
            return;

        uint32 const want = CoinIcon(member.coins, _now < member.coinSpeedUntil);
        if (member.coinIcon == want)
            return;

        if (member.coinIcon)
            kart->RemoveAurasDueToSpell(member.coinIcon);
        kart->AddAura(want, kart);
        member.coinIcon = want;
    }

    void Session::GainCoin(Member& member, Creature* kart)
    {
        CoinGain const gain = AddCoin(member.coins);
        if (gain.speed)
            member.coinSpeedUntil = _now + CoinSpeedMs;
        else
            member.coins = gain.coins;
        if (kart)
            kart->CastSpell(kart, SpellCoinPlus, true);
        RefreshCoinIcon(member, kart);
    }

    void Session::LoseCoins(Member& member, Creature* kart)
    {
        member.coinSpeedUntil = 0;
        uint32 const lost = CoinsLost(member.coins);
        if (lost)
        {
            member.coins -= lost;
            if (kart)
            {
                kart->CastSpell(kart, SpellCoinMinus, true);
                for (uint32 index = 0; index < lost; ++index)
                {
                    float const angle = frand(0.0f, 2.0f * Pi);
                    if (Creature* coin = Summon(CoinEntry, kart->GetPositionX() + std::cos(angle) * LostCoinRadius,
                        kart->GetPositionY() + std::sin(angle) * LostCoinRadius, kart->GetPositionZ() + LostCoinHeight,
                        0.0f, LostCoinLifeMs))
                        coin->AddAura(SpellCoinVisual, coin);
                }
            }
        }
        RefreshCoinIcon(member, kart);
    }

    bool Session::Board(Member& member, Player* player, Spot spot, bool park, bool fall)
    {
        Creature* kart = player->SummonCreature(KartEntry, spot.x, spot.y, spot.z + KartHeight, spot.o,
            TEMPSUMMON_TIMED_DESPAWN, KartLifeMs);
        if (!kart)
        {
            LOG_ERROR("module", "Rainbow Race instance {}: could not summon kart {}.", _map->GetInstanceId(),
                KartEntry);
            return false;
        }

        member.kart = kart->GetGUID();
        member.coinIcon = 0;
        member.sentRate.reset();
        kart->SetDisplayId(KartLooks[std::size_t((member.slot - 1) % KartLooks.size())]);
        kart->SetSpeed(MOVE_RUN, KartSpeed, true);
        if (!kart->GetVehicleKit())
        {
            LOG_ERROR("module", "Rainbow Race: kart {} has no vehicle kit.", KartEntry);
            return false;
        }

        if (park)
            Hold(kart, true);
        else if (_phase != Phase::Racing)
            Hold(kart, true, true);
        else if (fall)
        {
            ObjectGuid const guid = member.guid;
            After(AutomoveBackMs, [this, guid]()
            {
                Member* racer = FindMember(guid);
                if (racer && !racer->finished)
                    if (Creature* current = GetKart(*racer))
                        current->AddAura(SpellAutomove, current);
            });
        }
        else
            kart->AddAura(SpellAutomove, kart);

        SendBar(member);
        player->CastSpell(kart, SpellRide, true);
        if (player->GetVehicleBase() != kart)
            player->EnterVehicle(kart, 0);

        ObjectGuid const guid = member.guid;
        for (uint32 delay : DressKartMs)
            After(delay, [this, guid]() { DressKart(guid); });
        return player->GetVehicleBase() == kart;
    }

    void Session::DropKart(Member& member, Player* player)
    {
        if (Creature* kart = GetKart(member))
        {
            if (player && player->GetVehicleBase() == kart)
                player->ExitVehicle();
            kart->DespawnOrUnsummon(Milliseconds(KartDespawnMs));
        }
        member.kart.Clear();
        member.coinIcon = 0;
        member.sentRate.reset();
    }

    void Session::PutBack(Member& member, Player* player, int32 point)
    {
        if (++member.putBacks > MaxPutBacks)
        {
            LOG_WARN("module", "Rainbow Race instance {}: {} needed {} new karts, race stopped for them.",
                _map->GetInstanceId(), member.name, member.putBacks);
            ChatHandler(player->GetSession()).SendSysMessage(RaceTag + "Kart trouble! The race is stopped for you.");
            SendHome(member, player);
            return;
        }

        Point const at = TrackPoint(point);
        float const heading = Heading(point);
        member.furyUntil = 0;
        member.fury = false;
        member.nitroUntil = 0;
        member.stunUntil.reset();
        member.shrinkUntil = 0;
        member.shrunk = false;
        member.previous.reset();
        DropKart(member, player);
        member.busyUntil = _now + BusyMs;
        player->NearTeleportTo(at.x, at.y, at.z + TeleportHeight, heading);

        ObjectGuid const guid = member.guid;
        After(ReboardMs, [this, guid, at, heading]()
        {
            Member* racer = FindMember(guid);
            Player* current = racer ? GetPlayer(*racer) : nullptr;
            if (racer && current && !racer->finished)
                Board(*racer, current, { at.x, at.y, at.z, heading }, false, true);
        });
    }

    void Session::SendHome(Member& member, Player* player)
    {
        ObjectGuid const guid = member.guid;
        DropKart(member, player);
        Music(player, 0);
        player->RemoveAurasDueToSpell(SpellReady);
        RemoveMember(guid);
        TeleportHome(player);
    }

    void Session::RemoveMember(ObjectGuid player)
    {
        Member* member = FindMember(player);
        if (!member)
            return;

        if (Creature* kart = GetKart(*member))
            kart->DespawnOrUnsummon();
        for (Hazard& hazard : _hazards)
            if (hazard.owner == player && !hazard.dead)
            {
                hazard.dead = true;
                if (Creature* creature = GetCreature(hazard.guid))
                    creature->DespawnOrUnsummon();
            }
        std::erase_if(_hazards, [](Hazard const& hazard) { return hazard.dead; });
        std::erase(_order, player);
        LOG_INFO("module", "Rainbow Race instance {}: {} left the race.", _map->GetInstanceId(), member->name);
        std::erase_if(_members, [player](Member const& each) { return each.guid == player; });
    }

    void Session::OnPlayerEnter(Player* player)
    {
        Member* member = FindMember(player->GetGUID());
        if (!member)
            return;

        member->present = true;
        ChatHandler(player->GetSession()).SendSysMessage(EventTag + "You have joined the Race.");
        if (_arrivedAt)
            return;

        _arrivedAt = _now;
        Tell(RaceTag + "Welcome to the Rainbow Race!");
        SpawnHost(player);
        LOG_INFO("module", "Rainbow Race instance {}: {} racer(s) on the way.", _map->GetInstanceId(), _members.size());
    }

    void Session::OnPlayerLeave(Player* player)
    {
        Member* member = FindMember(player->GetGUID());
        if (!member)
            return;

        Music(player, 0);
        player->RemoveAurasDueToSpell(SpellReady);
        RemoveMember(player->GetGUID());
    }

    void Session::Leave(Player* player)
    {
        if (Member* member = FindMember(player->GetGUID()))
            SendHome(*member, player);
    }

    void Session::OnCreatureRemove(Creature* creature)
    {
        ObjectGuid const guid = creature->GetGUID();
        if (Member* member = FindMemberByKart(guid))
        {
            member->kart.Clear();
            member->coinIcon = 0;
            member->sentRate.reset();
        }
        if (_host == guid)
            _host.Clear();
        if (_portal == guid)
            _portal.Clear();
    }

    bool Session::OnPortalHello(Player* player, Creature* portal)
    {
        if (!IsMember(player->GetGUID()) || portal->GetPositionX() >= -1000.0f)
            return false;

        ClearGossipMenuFor(player);
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "Exit!", GOSSIP_SENDER_MAIN, ActionExit,
            "Are you sure you want to exit?", 0, false);
        SendGossipMenuFor(player, TextPortal, portal->GetGUID());
        return true;
    }

    bool Session::OnPortalSelect(Player* player, Creature* portal, uint32 action)
    {
        if (!IsMember(player->GetGUID()) || portal->GetPositionX() >= -1000.0f)
            return false;

        CloseGossipMenuFor(player);
        if (action == ActionExit)
            Leave(player);
        return true;
    }

    void Session::SetReady(Player* player, Creature* host)
    {
        Member* member = FindMember(player->GetGUID());
        if (_phase != Phase::Lobby || !member || member->ready)
            return;

        member->ready = true;
        player->CastSpell(player, SpellReady, true);
        if (!player->HasAura(SpellReady))
            player->AddAura(SpellReady, player);

        std::size_t const ready = std::ranges::count(_members, true, &Member::ready);
        std::size_t const total = _members.size();
        Tell(RaceTag + member->name + " is ready! (" + std::to_string(ready) + "/" + std::to_string(total) + ")");
        if (host)
            host->Say(ready < total ? "Good. Waiting on the rest of you slowpokes!"
                : "Everyone's ready? Gentlemen, start your engines!", LANG_UNIVERSAL);
    }

    bool Session::Hit(Member& member)
    {
        if (member.finished || _phase != Phase::Racing)
            return false;
        if (_now < member.furyUntil || _now < member.immuneUntil)
            return false;

        Creature* kart = GetKart(member);
        if (kart)
        {
            kart->CastSpell(kart, SpellBoom, true);
            Hold(kart, true);
        }
        member.stunUntil = _now + StunMs;
        member.immuneUntil = _now + StunMs + ImmuneAfterStunMs;
        member.nitroUntil = 0;
        member.padUntil = 0;
        member.slipUntil = 0;
        LoseCoins(member, kart);
        return true;
    }

    void Session::DropHazard(Member& member, Creature* kart, HazardKind kind)
    {
        float const o = kart->GetOrientation();
        Point const at = { kart->GetPositionX() - std::cos(o) * HazardBehind,
            kart->GetPositionY() - std::sin(o) * HazardBehind, kart->GetPositionZ() };
        bool const tar = kind == HazardKind::Tar;
        uint32 const life = tar ? OilLifeMs : GrenadeLifeMs;
        Creature* creature = Summon(tar ? TarEntry : BombEntry, at.x, at.y, at.z + HazardHeight, 0.0f,
            life + HazardExtraLifeMs);
        if (!creature)
            return;

        creature->AddAura(tar ? SpellOil : SpellGrenadeVisual, creature);
        Hazard hazard;
        hazard.kind = kind;
        hazard.guid = creature->GetGUID();
        hazard.owner = member.guid;
        hazard.at = at;
        hazard.armAt = _now + (tar ? OilArmMs : GrenadeFuseMs);
        hazard.until = _now + life;
        _hazards.push_back(hazard);
    }

    void Session::Explode(Hazard& hazard)
    {
        if (Creature* creature = GetCreature(hazard.guid))
        {
            creature->RemoveAurasDueToSpell(SpellGrenadeVisual);
            creature->CastSpell(creature, SpellBoom, true);
            creature->DespawnOrUnsummon(Milliseconds(GrenadeDespawnMs));
        }
        for (Member& member : _members)
            if (member.position && Within(*member.position, hazard.at, GrenadeRadius, GrenadeMaxDz))
                Hit(member);
        hazard.dead = true;
    }

    void Session::Rocket(Member& from, ObjectGuid target, uint32 missile, std::function<void()> onHit)
    {
        Member* to = FindMember(target);
        Creature* source = GetKart(from);
        Creature* victim = to ? GetKart(*to) : nullptr;
        if (!source || !victim)
            return;

        source->CastSpell(victim, missile, true);
        float const distance = from.position && to->position ? std::sqrt(PlanarSquared(*from.position, *to->position))
            : source->GetExactDist2d(victim);
        After(FlightMs(distance, RocketSpeed), std::move(onHit));
    }

    bool Session::UseItem(Member& member, std::optional<Point> aim)
    {
        if (member.finished || _phase != Phase::Racing || member.items.empty())
            return false;

        Player* player = GetPlayer(member);
        Creature* kart = GetKart(member);
        if (!player || !kart || _now < member.itemReadyAt || _now < member.stunUntil.value_or(0) ||
            _now < member.furyUntil)
            return false;

        ItemKind const kind = member.items.front();
        std::vector<Member*> const order = Ranking();
        uint32 const rank = RankOf(member);
        Member* target = nullptr;
        if (kind == ItemKind::CrimsonRocket)
        {
            target = rank > 1 ? order[rank - 2] : nullptr;
            if (!target || target->finished)
            {
                player->GetSession()->SendAreaTriggerMessage("|cffff2020No kart ahead of you.|r");
                return false;
            }
        }
        else if (kind == ItemKind::SapphireRocket)
        {
            target = order.front();
            if (target == &member || target->finished)
            {
                player->GetSession()->SendAreaTriggerMessage("|cffff2020You are in the lead.|r");
                return false;
            }
        }

        member.items.erase(member.items.begin());
        HoldIcon(kart, kind, false);
        if (std::optional<NitroUse> const nitro = NitroFor(kind))
        {
            kart->AddAura(nitro->aura, kart);
            member.nitroUntil = _now + NitroMs;
            member.nitroBonus = nitro->bonus;
            if (nitro->next)
            {
                member.items.insert(member.items.begin(), *nitro->next);
                HoldIcon(kart, *nitro->next, true);
                member.itemReadyAt = _now + StageCooldownMs;
            }
        }
        else
        {
            switch (kind)
            {
                case ItemKind::Oil:
                    DropHazard(member, kart, HazardKind::Tar);
                    break;
                case ItemKind::RearGrenade:
                    DropHazard(member, kart, HazardKind::Grenade);
                    break;
                case ItemKind::SonicHorn:
                    kart->CastSpell(kart, SpellSonicHorn, true);
                    for (Member& other : _members)
                        if (&other != &member && other.position && member.position && !other.finished &&
                            Within(*other.position, *member.position, SonicHornRadius, SonicHornMaxDz) &&
                            _now >= other.furyUntil)
                        {
                            other.stickyUntil = _now + SonicHornStickyMs;
                            other.nitroUntil = 0;
                            other.padUntil = 0;
                            other.slipUntil = 0;
                        }
                    break;
                case ItemKind::CrimsonRocket:
                {
                    ObjectGuid const victim = target->guid;
                    Race(CrimsonLine(member.name, target->name));
                    Rocket(member, victim, SpellCrimsonMissile, [this, victim]()
                    {
                        if (Member* hit = FindMember(victim))
                            Hit(*hit);
                    });
                    break;
                }
                case ItemKind::SapphireRocket:
                {
                    ObjectGuid const victim = target->guid;
                    Race(member.name + " launches [Sapphire Seeker Rocket] at the leader, " + target->name + ".");
                    if (Creature* marked = GetKart(*target))
                        marked->AddAura(SpellSapphireMark, marked);
                    Rocket(member, victim, SpellSapphireMissile, [this, victim]()
                    {
                        if (Member* hit = FindMember(victim); hit && Hit(*hit))
                            hit->stickyUntil = _now + SapphireStickyMs;
                    });
                    break;
                }
                case ItemKind::GreenRocket:
                {
                    Point const landing = aim.value_or(TrackPoint(member.point + GreenAimPoints * Direction));
                    kart->CastSpell(landing.x, landing.y, landing.z, SpellGreenRocket, true);
                    float const distance = std::sqrt(PlanarSquared(PointOf(kart), landing));
                    ObjectGuid const shooter = member.guid;
                    After(FlightMs(distance, GreenRocketSpeed), [this, shooter, landing]()
                    {
                        uint32 hits = 0;
                        for (Member& other : _members)
                            if (other.guid != shooter && other.position &&
                                Within(*other.position, landing, GreenRadius, GreenMaxDz) && Hit(other))
                                ++hits;
                        if (hits >= GreenAchievementHits)
                            if (Member const* owner = FindMember(shooter))
                                GiveAchievement(GetPlayer(*owner), AchievementAim);
                    });
                    break;
                }
                case ItemKind::LightningStorm:
                    kart->CastSpell(kart, SpellLightningStorm, true);
                    Race(StormLine(member.name));
                    for (uint32 index = 0; index + 1 < rank; ++index)
                    {
                        Member& ahead = *order[index];
                        if (ahead.finished || _now < ahead.furyUntil)
                            continue;
                        Creature* aheadKart = GetKart(ahead);
                        if (aheadKart)
                        {
                            aheadKart->AddAura(SpellSpark, aheadKart);
                            aheadKart->SetObjectScale(ShrinkScale);
                        }
                        ahead.shrinkUntil = _now + ShrinkMs;
                        ahead.shrunk = true;
                        LoseCoins(ahead, aheadKart);
                        ClearItems(ahead);
                    }
                    break;
                case ItemKind::ObsidianFury:
                    kart->CastSpell(kart, SpellObsidianFury, true);
                    kart->SetDisplayId(FuryDisplay);
                    kart->SetObjectScale(FuryScale);
                    if (member.shrunk)
                    {
                        kart->RemoveAurasDueToSpell(SpellSpark);
                        member.shrunk = false;
                        member.shrinkUntil = 0;
                    }
                    member.furyUntil = _now + FuryMs;
                    member.fury = true;
                    Race(FuryLine(member.name));
                    break;
                default:
                    break;
            }
        }
        SendBar(member);
        return true;
    }

    bool Session::Horn(Member& member)
    {
        if (member.finished || _phase != Phase::Racing || _now < member.hornAt)
            return false;

        Creature* kart = GetKart(member);
        if (!kart)
            return false;

        kart->CastSpell(kart, SpellKlaxon, true);
        member.hornAt = _now + HornCooldownMs;
        for (Member const& other : _members)
            if (&other == &member || (other.position && member.position &&
                PlanarSquared(*other.position, *member.position) < KlaxonHearRange * KlaxonHearRange))
                Sound(GetPlayer(other), SoundKlaxon);
        SendBar(member);
        return true;
    }

    void Session::SpawnHost(Player* anchor)
    {
        if (GetCreature(_host))
            return;

        Creature* host = anchor->SummonCreature(BrummEntry, HostSpot.x, HostSpot.y, HostSpot.z, HostSpot.o,
            TEMPSUMMON_TIMED_DESPAWN, HostLifeMs);
        if (!host)
            return;

        _host = host->GetGUID();
        host->Mount(HostMountDisplay);
    }

    void Session::DropHost()
    {
        if (Creature* host = GetCreature(_host))
            host->DespawnOrUnsummon();
        _host.Clear();
    }

    void Session::MakeBox(BoxState& box)
    {
        Creature* creature = Summon(BoxEntry, box.box.x, box.box.y, box.box.z + BoxUp, 0.0f, KartLifeMs);
        box.guid = creature ? creature->GetGUID() : ObjectGuid::Empty;
        if (creature)
            creature->AddAura(SpellBoxVisual, creature);
    }

    void Session::SpawnPickups()
    {
        _boxes.clear();
        _coins.clear();
        for (Box const& box : Boxes)
        {
            BoxState state;
            state.box = box;
            if (box.row == FallingRow)
            {
                uint32 const duration = FallDurationMs(float(rand_norm()));
                state.falling = true;
                state.landAt = _now + LandAfterMs(float(rand_norm()));
                state.dropAt = state.landAt - duration;
            }
            else
                MakeBox(state);
            _boxes.push_back(state);
        }

        for (Coin const& coin : Coins)
        {
            CoinState state;
            state.coin = coin;
            if (Creature* creature = Summon(CoinEntry, coin.x, coin.y, coin.z + CoinUp, 0.0f, KartLifeMs))
            {
                creature->AddAura(SpellCoinVisual, creature);
                state.guid = creature->GetGUID();
            }
            _coins.push_back(state);
        }
    }

    void Session::DropProps()
    {
        auto despawn = [this](ObjectGuid guid)
        {
            if (Creature* creature = GetCreature(guid))
                creature->DespawnOrUnsummon();
        };
        for (BoxState const& box : _boxes)
        {
            despawn(box.guid);
            despawn(box.faller);
        }
        for (CoinState const& coin : _coins)
            despawn(coin.guid);
        for (Hazard const& hazard : _hazards)
            despawn(hazard.guid);
        for (ObjectGuid const& launcher : _launchers)
            despawn(launcher);
        despawn(_portal);
        if (GameObject* podium = _podium ? _map->GetGameObject(_podium) : nullptr)
            podium->DespawnOrUnsummon();
        _boxes.clear();
        _coins.clear();
        _hazards.clear();
        _launchers.clear();
        _portal.Clear();
        _podium.Clear();
    }

    void Session::TickProps()
    {
        for (BoxState& box : _boxes)
        {
            if (box.falling)
            {
                if (box.dropAt && _now >= *box.dropAt)
                {
                    Point const at = { box.box.x, box.box.y, box.box.z + BoxUp };
                    if (Creature* faller = Summon(FallerEntry, at.x, at.y, at.z + BoxDrop, 0.0f, FallerLifeMs))
                    {
                        faller->RemoveAurasDueToSpell(SpellFallerTemplateAura);
                        faller->SetFaction(FallerFaction);
                        faller->ReplaceAllUnitFlags(UnitFlags(FallerUnitFlags));
                        faller->AddAura(SpellBoxVisual, faller);
                        float const rate = FallerRate(box.landAt > _now ? box.landAt - _now : 0);
                        faller->SetDisableGravity(true);
                        faller->SetSpeed(MOVE_FLIGHT, rate, true);
                        faller->SetSpeed(MOVE_RUN, rate, true);
                        faller->SetSpeed(MOVE_WALK, rate * FallerWalkFactor, true);
                        faller->GetMotionMaster()->MovePoint(1, at.x, at.y, at.z, FORCED_MOVEMENT_NONE, 0.0f, 0.0f,
                            false);
                        box.faller = faller->GetGUID();
                    }
                    box.dropAt.reset();
                }
                else if (!box.dropAt && _now >= box.landAt)
                {
                    box.falling = false;
                    if (Creature* faller = GetCreature(box.faller))
                        faller->DespawnOrUnsummon();
                    box.faller.Clear();
                    MakeBox(box);
                }
            }
            else if (box.upAt && _now >= box.upAt)
            {
                box.upAt = 0;
                MakeBox(box);
            }
        }

        for (CoinState& coin : _coins)
            if (coin.upAt && _now >= coin.upAt)
            {
                coin.upAt = 0;
                if (Creature* creature = Summon(CoinEntry, coin.coin.x, coin.coin.y, coin.coin.z + CoinUp, 0.0f,
                    KartLifeMs))
                {
                    creature->AddAura(SpellCoinVisual, creature);
                    coin.guid = creature->GetGUID();
                }
            }

        for (Hazard& hazard : _hazards)
        {
            if (!hazard.dead && hazard.kind == HazardKind::Grenade && _now >= hazard.armAt)
                Explode(hazard);
            if (!hazard.dead && _now >= hazard.until)
            {
                hazard.dead = true;
                if (Creature* creature = GetCreature(hazard.guid))
                    creature->DespawnOrUnsummon();
            }
        }
        std::erase_if(_hazards, [](Hazard const& hazard) { return hazard.dead; });
    }

    void Session::TickPickups(Member& member, Creature* kart, int32 point, Point at)
    {
        Point previous = member.previous.value_or(at);
        if (PlanarSquared(previous, at) > TeleportedDistance * TeleportedDistance)
            previous = at;

        Point ahead = at;
        if (_now >= member.stunUntil.value_or(0))
        {
            float const o = kart->GetOrientation();
            float const reach = member.sentRate.value_or(KartSpeed) * LookAheadTicks;
            ahead.x += std::cos(o) * reach;
            ahead.y += std::sin(o) * reach;
        }

        auto crossed = [&previous, &ahead](float x, float y, float reach)
        {
            return SegmentDistanceSquared(x, y, previous.x, previous.y, ahead.x, ahead.y) < reach * reach;
        };

        if (!member.roll && member.items.size() < BarItemSlots)
            for (BoxState& box : _boxes)
            {
                if (box.upAt || box.falling || !Near(box.box.point, point, PickupNear) ||
                    std::abs(box.box.z - at.z) >= PickupMaxDz || !crossed(box.box.x, box.box.y, BoxReach))
                    continue;

                box.upAt = _now + BoxRespawnMs;
                if (Creature* creature = GetCreature(box.guid))
                    creature->DespawnOrUnsummon();
                box.guid.Clear();

                std::vector<Standing> const standings = Standings();
                std::size_t const self = std::size_t(&member - _members.data());
                uint32 const rank = RollRank(self, standings);
                Roll roll;
                roll.until = _now + RollMs;
                roll.item = PickItem(OddsFor(uint32(_members.size()), rank), float(rand_norm()));
                member.roll = roll;
                Player* player = GetPlayer(member);
                Sound(player, SoundPickup);
                Sound(player, SoundRoll);
                break;
            }

        for (CoinState& coin : _coins)
        {
            if (coin.upAt || !Near(coin.coin.point, point, PickupNear) || std::abs(coin.coin.z - at.z) >= PickupMaxDz ||
                !crossed(coin.coin.x, coin.coin.y, CoinReach))
                continue;

            coin.upAt = _now + CoinRespawnMs;
            if (Creature* creature = GetCreature(coin.guid))
                creature->DespawnOrUnsummon();
            coin.guid.Clear();
            GainCoin(member, kart);
        }

        for (Hazard const& hazard : _hazards)
        {
            if (hazard.dead || hazard.kind != HazardKind::Tar || (hazard.owner == member.guid && _now < hazard.armAt) ||
                std::abs(hazard.at.z - at.z) >= OilMaxDz || !crossed(hazard.at.x, hazard.at.y, OilReach))
                continue;
            if (_now >= member.stickyUntil && _now >= member.furyUntil)
            {
                member.stickyUntil = _now + StickyMs;
                member.nitroUntil = 0;
                kart->AddAura(SpellSticky, kart);
            }
        }

        if (!member.roll)
            return;

        Roll& roll = *member.roll;
        if (_now >= roll.until)
        {
            if (roll.step)
                kart->RemoveAurasDueToSpell(RollIcons[roll.step - 1]);
            ItemKind const item = roll.item;
            member.roll.reset();
            if (member.items.size() < BarItemSlots)
                AddItem(member, item);
            return;
        }

        if (++roll.ticks % 2 == 1)
        {
            if (roll.step)
                kart->RemoveAurasDueToSpell(RollIcons[roll.step - 1]);
            roll.step = roll.step % RollIcons.size() + 1;
            kart->AddAura(RollIcons[roll.step - 1], kart);
        }
    }

    void Session::TickEffects(Member& member, Player* player, Creature* kart, int32 point, Point at)
    {
        if (member.stunUntil && _now >= *member.stunUntil)
        {
            member.stunUntil.reset();
            Hold(kart, false);
        }
        if (member.shrunk && _now >= member.shrinkUntil)
        {
            member.shrunk = false;
            kart->RemoveAurasDueToSpell(SpellSpark);
            kart->SetObjectScale(1.0f);
        }
        if (member.coinIcon == SpellCoinSpeed && _now >= member.coinSpeedUntil)
            RefreshCoinIcon(member, kart);

        if (_now >= member.padUntil)
            for (std::size_t index = 0; index < Pads.size(); ++index)
            {
                Pad const& pad = Pads[index];
                if (Near(_padPoints[index], point, PadNear) && Within({ pad.x, pad.y, pad.z }, at, PadRadius, PadMaxDz))
                {
                    kart->AddAura(SpellAccelerationZone, kart);
                    member.padUntil = _now + PadBoostMs;
                    break;
                }
            }

        float const heading = Heading(point);
        float const hx = std::cos(heading);
        float const hy = std::sin(heading);
        bool drafting = false;
        for (Member const& other : _members)
        {
            if (&other == &member || !other.position || other.finished)
                continue;
            float const dx = other.position->x - at.x;
            float const dy = other.position->y - at.y;
            float const distance = std::sqrt(dx * dx + dy * dy);
            if (distance > SlipMinDistance && distance < SlipDistance &&
                std::abs(other.position->z - at.z) < SlipMaxDz &&
                (dx * hx + dy * hy) / distance > SlipCosine)
            {
                drafting = true;
                break;
            }
        }
        if (drafting)
        {
            uint32 const since = member.slipSince.value_or(_now);
            member.slipSince = since;
            if (_now - since >= SlipAfterMs)
            {
                if (_now >= member.slipUntil)
                {
                    kart->AddAura(SpellSlipstream, kart);
                    if (++member.drafts == DraftAchievementCount)
                        GiveAchievement(player, AchievementDraft);
                }
                member.slipUntil = _now + SlipHoldMs;
            }
        }
        else
            member.slipSince.reset();

        if (member.fury)
        {
            if (_now >= member.furyUntil)
            {
                member.fury = false;
                kart->SetDisplayId(KartLooks[std::size_t((member.slot - 1) % KartLooks.size())]);
                kart->SetObjectScale(1.0f);
            }
            else
                for (Member& other : _members)
                    if (&other != &member && other.position && Within(*other.position, at, FuryReach, FuryMaxDz))
                        Hit(other);
        }

        ApplySpeed(member, kart);
    }

    void Session::TickRacer(Member& member)
    {
        Player* player = GetPlayer(member);
        if (!player || member.finished || _phase != Phase::Racing || _now < member.busyUntil)
            return;

        Point const at = PointOf(player);
        Nearest const nearest = NearestInWindow(member.point, at.x, at.y, at.z);
        if (IsOffTrack(nearest.planar, at.z, TrackPoint(nearest.point).z))
        {
            ++member.falls;
            player->GetSession()->SendAreaTriggerMessage("Back on the track!");
            LoseCoins(member, nullptr);
            PutBack(member, player, member.point);
            return;
        }

        Creature* kart = GetKart(member);
        if (!kart)
        {
            PutBack(member, player, nearest.point);
            if (Member* racer = FindMember(player->GetGUID()))
                racer->point = nearest.point;
            return;
        }

        TickPickups(member, kart, nearest.point, at);
        TickEffects(member, player, kart, nearest.point, at);
        member.previous = at;
        member.position = at;
        member.total += CircularDelta(nearest.point, member.point) * Direction;
        member.point = nearest.point;
        member.progress = float(member.total) + SegmentFraction(nearest.point, at.x, at.y);

        int32 const laps = LapsDone(member.total);
        if (laps <= member.laps)
            return;

        member.laps = laps;
        uint32 const lapMs = _now - member.lapStart;
        member.lapStart = _now;
        Race(member.name + " completed lap " + std::to_string(laps) + "/" + std::to_string(Laps) + " in " +
            FormatClock(lapMs));
        if (!_bestLap || lapMs < *_bestLap)
        {
            _bestLap = lapMs;
            Race(member.name + " set the best lap: " + FormatClock(lapMs));
        }
        if (laps >= int32(Laps))
            FinishRacer(member, player);
        else if (laps == int32(Laps) - 1)
            Race(member.name + " is on the final lap!");
    }

    void Session::Standings(std::vector<Member*> const& order) const
    {
        Race("===== Race Standings =====");
        for (std::size_t index = 0; index < order.size(); ++index)
        {
            Member const& member = *order[index];
            std::string line = PlaceName(index + 1) + " " + member.name + " (Lap " +
                std::to_string(std::min<int32>(int32(Laps), member.laps + 1)) + "/" + std::to_string(Laps) + ")";
            if (index > 0 && !member.finished)
            {
                Member const& ahead = *order[index - 1];
                int32 const gap = GapMetres(ahead.progress, member.progress);
                if (ShowsGap(gap, ahead.finished))
                    line += " (-" + std::to_string(gap) + "m vs " + PlaceName(index) + ")";
            }
            Race(line);
        }
        Race("---------------");
    }

    void Session::TickOrder()
    {
        if (!_orderStarted)
        {
            _orderStarted = true;
            _order.clear();
            for (Member const* member : Ranking())
                _order.push_back(member->guid);
            return;
        }

        if (_firstBlockAt && _now >= *_firstBlockAt)
        {
            _firstBlockAt.reset();
            _blockAt = _now;
            Standings(Ranking());
        }

        std::erase_if(_order, [this](ObjectGuid guid) { return !IsMember(guid); });
        for (std::size_t index = 1; index < _order.size(); ++index)
        {
            Member const* behind = FindMember(_order[index]);
            Member const* ahead = FindMember(_order[index - 1]);
            if (behind->finished || ahead->finished || !Passes(behind->progress, ahead->progress))
                continue;

            std::swap(_order[index], _order[index - 1]);
            if (_now >= _blockAt + PassThrottleMs)
            {
                _blockAt = _now;
                Race(behind->name + " passed |cffff2020" + ahead->name + "|r!");
                Standings(Ranking());
            }
            break;
        }
    }

    void Session::TickFireworks()
    {
        if (!_firstAt || _now < _fireAt)
            return;

        _fireAt = _now + FireworkMs;
        if (_launchers.empty())
            for (Point const& spot : FireworkSpots)
                if (Creature* launcher = Summon(LauncherEntry, spot.x, spot.y, spot.z + LauncherHeight, 0.0f,
                    LauncherLifeMs))
                    _launchers.push_back(launcher->GetGUID());
        if (_launchers.empty())
            return;

        if (Creature* launcher = GetCreature(_launchers[urand(0, uint32(_launchers.size() - 1))]))
            launcher->CastSpell(launcher, SpellFireworks[urand(0, uint32(SpellFireworks.size() - 1))], true);
    }

    void Session::EnsurePodium()
    {
        if (_podiumTried)
            return;

        _podiumTried = true;
        if (GameObject* podium = InSessionPhase(_map->SummonGameObject(PodiumGoEntry, PodiumGoSpot.x, PodiumGoSpot.y,
            PodiumGoSpot.z, PodiumGoSpot.o, 0.0f, 0.0f, 0.0f, 0.0f, PodiumGoRespawnSeconds)))
            _podium = podium->GetGUID();
    }

    void Session::FinishRacer(Member& member, Player* player)
    {
        member.finished = true;
        member.place = ++_finishedCount;
        if (member.place == 1)
            _firstAt = _now;
        if (member.place == 1)
            Race("Winner: " + member.name);
        else if (member.place == 2)
            Race("Second place: " + member.name);
        else if (member.place == 3)
            Race("Third place: " + member.name);
        LOG_INFO("module", "Rainbow Race instance {}: {} finished {} in {}, falls {}.", _map->GetInstanceId(),
            member.name, PlaceName(member.place), FormatClock(_now - _startedAt), member.falls);
        ClearItems(member);

        std::set<std::string> addresses;
        for (Member const& racer : _members)
            if (Player* present = GetPlayer(racer))
                addresses.insert(present->GetSession()->GetRemoteAddress());
        FinishReward const reward = FinishRewards(member.place, member.falls, uint32(addresses.size()));
        AzzarFaire::GiveItem(player, ItemTicket, reward.tickets);
        if (reward.runes)
            AzzarFaire::GiveItem(player, ItemRune, reward.runes);
        if (reward.firstMatch)
            GiveAchievement(player, AchievementFirstMatch);
        if (reward.safeRoad)
            GiveAchievement(player, AchievementSafeRoad);
        if (reward.winner)
            GiveAchievement(player, AchievementWinner);
        if (player->GetQuestStatus(QuestBase) == QUEST_STATUS_INCOMPLETE ||
            player->GetQuestStatus(QuestDaily) == QUEST_STATUS_INCOMPLETE)
            player->KilledMonsterCredit(CreditEntry);

        EnsurePodium();
        Spot const spot = PodiumSpot(member.place, !_podium.IsEmpty());
        DropKart(member, player);
        member.busyUntil = _now + BusyMs;
        player->NearTeleportTo(spot.x, spot.y, spot.z + TeleportHeight, spot.o);

        ObjectGuid const guid = member.guid;
        After(ReboardMs, [this, guid, spot]()
        {
            Member* racer = FindMember(guid);
            Player* current = racer ? GetPlayer(*racer) : nullptr;
            if (racer && current && (_phase == Phase::Racing || _phase == Phase::Podium))
                Board(*racer, current, spot, true, false);
        });
    }

    void Session::EndRace(uint32 waitMs)
    {
        _phase = Phase::Podium;
        _podiumEnd = _now + waitMs;
        for (Member& member : _members)
        {
            if (member.finished)
                continue;
            member.finished = true;
            if (Creature* kart = GetKart(member))
            {
                kart->RemoveAurasDueToSpell(SpellAutomove);
                Hold(kart, true);
            }
            ClearItems(member);
        }
        LOG_INFO("module", "Rainbow Race instance {}: race over, podium for {} s.", _map->GetInstanceId(),
            waitMs / 1000);
    }

    void Session::ToPodiumEnd()
    {
        for (Member& member : _members)
        {
            Player* player = GetPlayer(member);
            if (!player)
                continue;
            DropKart(member, player);
            Spot const spot = GridSpot(member.slot);
            ObjectGuid const guid = member.guid;
            After(PodiumTeleportMs, [this, guid, spot]()
            {
                Member const* racer = FindMember(guid);
                if (Player* current = racer ? GetPlayer(*racer) : nullptr)
                    current->NearTeleportTo(spot.x, spot.y, spot.z + TeleportHeight, spot.o);
            });
        }

        auto despawn = [this](ObjectGuid guid)
        {
            if (Creature* creature = GetCreature(guid))
                creature->DespawnOrUnsummon();
        };
        for (ObjectGuid const& launcher : _launchers)
            despawn(launcher);
        for (CoinState const& coin : _coins)
            despawn(coin.guid);
        for (Hazard const& hazard : _hazards)
            despawn(hazard.guid);
        _launchers.clear();
        _coins.clear();
        _hazards.clear();
        if (GameObject* podium = _podium ? _map->GetGameObject(_podium) : nullptr)
            podium->DespawnOrUnsummon();
        _podium.Clear();

        if (Creature* portal = Summon(PortalEntry, PortalSpot.x, PortalSpot.y, PortalSpot.z, PortalSpot.o,
            PortalLifeMs))
        {
            portal->SetDisplayId(PortalDisplay);
            portal->ReplaceAllUnitFlags(UNIT_FLAG_NON_ATTACKABLE);
            portal->ReplaceAllNpcFlags(UNIT_NPC_FLAG_GOSSIP);
            _portal = portal->GetGUID();
        }
        _phase = Phase::After;
        _afterAt = _now;
    }

    void Session::SeatRacers()
    {
        _phase = Phase::Grid;
        _gridAt = _now;
        _lastCount.reset();
        _beamOff = false;
        for (Member& member : _members)
        {
            Player* player = GetPlayer(member);
            if (!player)
                continue;
            player->RemoveAurasDueToSpell(SpellReady);
            member.hornAt = _now + CountdownSeconds * 1000;
            if (!Board(member, player, GridSpot(member.slot), false, false))
                ChatHandler(player->GetSession()).SendSysMessage(RaceTag +
                    "Could not seat you in a kart: click it to get in.");
        }
        LOG_INFO("module", "Rainbow Race instance {}: {} racer(s) ready, karts out, countdown.", _map->GetInstanceId(),
            _members.size());
        Tell(EventTag + "Round 1 is starting!", EventTag + "Round 1 is starting!");
        SpawnPickups();
    }

    void Session::StartRacing()
    {
        _phase = Phase::Racing;
        _startedAt = _now;
        _firstBlockAt = _now + FirstStandingsMs;
        _orderStarted = false;
        _countdownSkipped = false;
        DropHost();
        for (Member& member : _members)
        {
            member.lapStart = _now;
            if (Creature* kart = GetKart(member))
            {
                Hold(kart, false);
                kart->AddAura(SpellAutomove, kart);
                RefreshCoinIcon(member, kart);
                SendBar(member);
            }
            Player* player = GetPlayer(member);
            Sound(player, SoundStart);
            Music(player, SoundTheme);
        }
        Race("Countdown finished!");
        LOG_INFO("module", "Rainbow Race instance {}: race started with {} racer(s).", _map->GetInstanceId(),
            _members.size());
    }

    void Session::CloseLobby()
    {
        for (Member& member : _members)
            if (Player* player = GetPlayer(member))
            {
                player->RemoveAurasDueToSpell(SpellReady);
                player->CastSpell(player, SpellReadyGo, true);
            }
        _phase = Phase::Seating;
        _seatAt = _now + SeatDelayMs;
    }

    void Session::Cleanup()
    {
        DropHost();
        DropProps();
        std::vector<Player*> leaving;
        for (Member& member : _members)
        {
            Player* player = GetPlayer(member);
            DropKart(member, player);
            if (!player)
                continue;
            Music(player, 0);
            player->RemoveAurasDueToSpell(SpellReady);
            leaving.push_back(player);
        }
        _members.clear();
        _timers.clear();
        _finished = true;
        for (Player* player : leaving)
            TeleportHome(player);
        LOG_INFO("module", "Rainbow Race instance {}: race closed.", _map->GetInstanceId());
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

        RunTimers();
        if (_finished)
            return;

        switch (_phase)
        {
            case Phase::Arriving:
            {
                if (!_arrivedAt)
                {
                    if (_now > PendingTimeoutMs)
                        _finished = true;
                    return;
                }

                bool const allIn = std::ranges::all_of(_members, &Member::present);
                if (!(allIn && _now >= *_arrivedAt + ArriveWaitMs) && _now < *_arrivedAt + ArriveMaxMs)
                    break;

                std::vector<ObjectGuid> absent;
                for (Member& member : _members)
                {
                    Player* player = member.present ? GetPlayer(member) : nullptr;
                    if (!player)
                    {
                        absent.push_back(member.guid);
                        continue;
                    }
                    Spot const spot = GridSpot(member.slot);
                    member.point = GridPoint();
                    member.total = -GridBack;
                    member.progress = float(member.total);
                    member.laps = 0;
                    member.falls = 0;
                    member.coins = 0;
                    member.items.clear();
                    member.ready = false;
                    player->NearTeleportTo(spot.x, spot.y, spot.z + TeleportHeight, spot.o);
                }
                for (ObjectGuid const& guid : absent)
                    RemoveMember(guid);
                if (Player* anchor = Anchor())
                    SpawnHost(anchor);
                _phase = Phase::Lobby;
                _lobbyAt = _now;
                _nagAt = _now;
                Tell(RaceTag +
                    "Talk to Brumm when you are ready. Every player must be ready before the round can start.",
                    "Talk to Brumm when you are ready!");
                break;
            }
            case Phase::Lobby:
            {
                bool const allReady = !_members.empty() && std::ranges::all_of(_members, &Member::ready);
                if (allReady)
                    CloseLobby();
                else if (_now >= _lobbyAt + LobbyMaxMs)
                {
                    std::string const text = RaceTag + "Not everyone got ready in time. The race is called off.";
                    Tell(text, text);
                    Cleanup();
                    return;
                }
                else if (_now >= _nagAt + NagMs)
                {
                    _nagAt = _now;
                    std::string const text = "|cffffff00Every player must be ready before the round can start.|r";
                    Tell(text, text);
                }
                break;
            }
            case Phase::Seating:
                if (_now >= _seatAt)
                    SeatRacers();
                break;
            case Phase::Grid:
            {
                if (!_beamOff && _now >= _gridAt + BeamOffMs)
                {
                    _beamOff = true;
                    for (Member const& member : _members)
                        if (Creature* kart = GetKart(member))
                        {
                            kart->AddAura(SpellStun, kart);
                            kart->RemoveAurasDueToSpell(SpellGridStun);
                        }
                }
                int32 const left = _countdownSkipped ? 0 : CountdownLeft(_now - _gridAt);
                if (_lastCount && *_lastCount == left)
                    break;
                _lastCount = left;
                if (left > 0)
                {
                    for (Member const& member : _members)
                        if (Player* player = GetPlayer(member))
                            player->GetSession()->SendAreaTriggerMessage("|cffffd200" + std::to_string(left) + "|r");
                }
                else
                    StartRacing();
                break;
            }
            default:
                break;
        }

        std::vector<ObjectGuid> racers;
        for (Member const& member : _members)
            racers.push_back(member.guid);
        for (ObjectGuid const& guid : racers)
            if (Member* member = FindMember(guid))
                TickRacer(*member);

        if (_members.empty())
        {
            Cleanup();
            return;
        }

        if (_phase == Phase::Grid || _phase == Phase::Racing || _phase == Phase::Podium)
            TickProps();

        switch (_phase)
        {
            case Phase::Racing:
            {
                TickOrder();
                TickFireworks();
                bool const anyRacing = std::ranges::any_of(_members,
                    [](Member const& member) { return !member.finished; });
                if (!anyRacing)
                    EndRace(PodiumMs);
                else if (_firstAt && _now > *_firstAt + EndAfterFirstMs)
                {
                    Race("The race is over!");
                    EndRace(ClosingPodiumMs);
                }
                else if (_now > _startedAt + MaxRaceMs)
                {
                    Race("Time's up!");
                    EndRace(ClosingPodiumMs);
                }
                break;
            }
            case Phase::Podium:
                TickFireworks();
                if (_now >= _podiumEnd)
                    ToPodiumEnd();
                break;
            case Phase::After:
                if (_now >= _afterAt + AfterMaxMs)
                    Cleanup();
                break;
            default:
                break;
        }
    }

    void Session::OnBarSpell(Unit* kart, uint32 spell, std::optional<Position> dest)
    {
        Member* member = kart ? FindMemberByKart(kart->GetGUID()) : nullptr;
        if (!member || member->finished || _phase != Phase::Racing)
            return;

        if (spell == SpellKlaxon)
            Horn(*member);
        else if (!member->items.empty() && Info(member->items.front()).bar == spell)
        {
            std::optional<Point> aim;
            if (dest)
                aim = Point{ dest->GetPositionX(), dest->GetPositionY(), dest->GetPositionZ() };
            UseItem(*member, aim);
        }
    }

    void Session::OnReturnSpell(Unit* caster)
    {
        if (!caster)
            return;

        Member* member = caster->IsPlayer() ? FindMember(caster->GetGUID()) : FindMemberByKart(caster->GetGUID());
        if (Player* player = member ? GetPlayer(*member) : nullptr)
            Return(player);
    }

    bool Session::ReadyAll()
    {
        if (_phase != Phase::Lobby || _members.empty())
            return false;

        for (Member& member : _members)
        {
            member.ready = true;
            if (Player* player = GetPlayer(member))
                player->AddAura(SpellReady, player);
        }
        return true;
    }

    bool Session::SkipCountdown()
    {
        if (_phase == Phase::Seating)
            _seatAt = _now;
        else if (_phase != Phase::Grid)
            return false;

        _countdownSkipped = true;
        return true;
    }

    bool Session::ForceEnd()
    {
        if (_phase != Phase::Racing)
            return false;

        Race("Time's up!");
        EndRace(ClosingPodiumMs);
        return true;
    }

    bool Session::SkipPodium()
    {
        if (_phase != Phase::Podium)
            return false;

        ToPodiumEnd();
        return true;
    }

    bool Session::GiveItem(Player* player, ItemKind kind)
    {
        Member* member = FindMember(player->GetGUID());
        if (!member || member->items.size() >= BarItemSlots)
            return false;

        AddItem(*member, kind);
        return true;
    }

    bool Session::SetCoins(Player* player, uint32 coins)
    {
        Member* member = FindMember(player->GetGUID());
        if (!member)
            return false;

        member->coins = std::min(coins, CoinMax);
        RefreshCoinIcon(*member, GetKart(*member));
        return true;
    }

    bool Session::UseItem(Player* player)
    {
        Member* member = FindMember(player->GetGUID());
        return member && UseItem(*member, std::nullopt);
    }

    bool Session::Horn(Player* player)
    {
        Member* member = FindMember(player->GetGUID());
        return member && Horn(*member);
    }

    bool Session::Return(Player* player)
    {
        Member* member = FindMember(player->GetGUID());
        if (!member || member->finished || _phase != Phase::Racing || _now < member->busyUntil)
            return false;

        PutBack(*member, player, member->point);
        return true;
    }

    bool Session::Finish(Player* player)
    {
        Member* member = FindMember(player->GetGUID());
        if (!member || member->finished || _phase != Phase::Racing)
            return false;

        FinishRacer(*member, player);
        return true;
    }

    std::string Session::Describe() const
    {
        static constexpr std::array<char const*, 7> PhaseNames = { "arriving", "lobby", "seating", "grid", "racing",
            "podium", "after" };
        std::string text = "Rainbow Race: " + std::string(PhaseNames[uint8(_phase)]);
        if (_phase == Phase::Racing)
            text += ", race time " + FormatClock(_now - _startedAt);
        text += ", finished " + std::to_string(_finishedCount) + ", boxes " + std::to_string(_boxes.size()) +
            ", coins " + std::to_string(_coins.size()) + ", hazards " + std::to_string(_hazards.size()) + ".";
        for (Member const& member : _members)
        {
            text += " #" + std::to_string(member.slot) + " " + member.name + " lap " + std::to_string(member.laps) +
                " point " + std::to_string(member.point) + " progress " + std::to_string(member.progress) + " place " +
                std::to_string(member.place) + " coins " + std::to_string(member.coins) + " items";
            for (ItemKind kind : member.items)
                text += " " + std::string(Info(kind).key);
            text += " falls " + std::to_string(member.falls) + (member.ready ? " ready" : "") +
                (member.present ? "" : " (not arrived)") + ";";
        }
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
        if (Session* session = FindSession(starter->GetMap()); session && session->IsMember(starter->GetGUID()))
            return false;

        StartOptions options;
        options.game = Game::RainbowRace;
        options.mapId = MapId;
        options.maxPlayers = MaxPlayers;
        options.joinRange = JoinRange;
        options.timeoutMs = PendingTimeoutMs;
        options.arrival = [](uint8 slot)
        {
            Spot const spot = GridSpot(slot);
            return Position(spot.x, spot.y, spot.z + TeleportHeight, spot.o);
        };
        return !HasPendingStart(starter->GetGUID()) && RegisterStart(starter, options);
    }
}
