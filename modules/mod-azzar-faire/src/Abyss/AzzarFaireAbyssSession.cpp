#include "AzzarFaireAbyssSession.h"
#include "AscensionClientLua.h"
#include "Chat.h"
#include "Creature.h"
#include "DBCStores.h"
#include "GameObject.h"
#include "GameTime.h"
#include "Group.h"
#include "Log.h"
#include "Map.h"
#include "MotionMaster.h"
#include "MoveSpline.h"
#include "MoveSplineInit.h"
#include "MovementTypedefs.h"
#include "ObjectAccessor.h"
#include "ObjectDefines.h"
#include "Player.h"
#include "Random.h"
#include "ScriptedGossip.h"
#include "ScriptMgr.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "TemporarySummon.h"
#include "Util.h"
#include "WorldSession.h"
#include <algorithm>
#include <atomic>
#include <cmath>
#include <list>
#include <mutex>
#include <set>
#include <utility>

namespace AzzarFaire::Abyss
{
    namespace
    {
        constexpr uint32 ActionExit = 20;

        bool SendCountdown(Player* player, uint32 seconds)
        {
            WorldSession* session = player->GetSession();
            if (!session)
                return false;

            uint32 const account = session->GetAccountId();
            AscensionClientLuaChunk chunk;
            chunk.Token = "AZZAR_ABYSS_COUNTDOWN";
            if (GetAscensionClientLuaRoute(account) != AscensionClientLuaRoute::HotPatch ||
                IsAscensionClientLuaTokenRefused(account, chunk.Token))
                return false;

            chunk.Lua = "local t=CountdownTimer if not t or not t.StartTimer then return end ";
            if (seconds)
            {
                char const* faction = player->GetTeamId() == TEAM_HORDE ? "Horde" : "Alliance";
                chunk.Lua += "t:StartTimer(" + std::to_string(seconds) + ",'" + faction + "') t.abyssEnd=t.endTime";
            }
            else
                chunk.Lua += "if t.abyssEnd and t.abyssEnd==t.endTime then t:StopTimer() end t.abyssEnd=nil";
            RunAscensionClientLua(player, chunk);
            return true;
        }

        struct Traveller
        {
            ObjectGuid guid;
            std::string name;
            uint8 slot = 0;
            WorldLocation home;
        };

        struct Party
        {
            ObjectGuid starter;
            std::vector<Traveller> travellers;
            uint32 createdMs = 0;
        };

        struct FollowOrder
        {
            Traveller traveller;
            uint32 instanceId = 0;
            ObjectGuid owner;
            std::set<ObjectGuid> members;
            uint32 createdMs = 0;
        };

        std::mutex RegistryLock;
        std::vector<Party> Parties;
        std::vector<FollowOrder> Orders;
        std::atomic<uint32> OrderCount = 0;
        std::atomic<uint32> FieldStyle = 0;
        std::atomic<uint32> FieldPattern = 0;

        uint32 Now()
        {
            return uint32(GameTime::GetGameTimeMS().count());
        }

        void DropExpired(uint32 now)
        {
            std::erase_if(Parties, [now](Party const& party) { return now - party.createdMs > PendingTimeoutMs; });
            std::erase_if(Orders, [now](FollowOrder const& order) { return now - order.createdMs > ArrivalTimeoutMs; });
            OrderCount = uint32(Orders.size());
        }

        bool IsTravelling(ObjectGuid player)
        {
            std::lock_guard<std::mutex> guard(RegistryLock);
            DropExpired(Now());
            bool const inParty = std::ranges::any_of(Parties, [player](Party const& party)
            {
                return std::ranges::any_of(party.travellers, [player](Traveller const& each)
                {
                    return each.guid == player;
                });
            });
            return inParty || std::ranges::any_of(Orders, [player](FollowOrder const& order)
            {
                return order.traveller.guid == player;
            });
        }

        void AddParty(Party party)
        {
            std::lock_guard<std::mutex> guard(RegistryLock);
            DropExpired(party.createdMs);
            Parties.push_back(std::move(party));
        }

        void DropParty(ObjectGuid starter)
        {
            std::lock_guard<std::mutex> guard(RegistryLock);
            std::erase_if(Parties, [starter](Party const& party) { return party.starter == starter; });
        }

        std::vector<Traveller> ClaimParty(ObjectGuid starter)
        {
            std::lock_guard<std::mutex> guard(RegistryLock);
            DropExpired(Now());
            auto const found = std::ranges::find(Parties, starter, &Party::starter);
            if (found == Parties.end())
                return {};

            std::vector<Traveller> travellers = std::move(found->travellers);
            Parties.erase(found);
            return travellers;
        }

        void PlaceOrders(std::vector<Traveller> const& followers, uint32 instanceId, ObjectGuid owner,
            std::set<ObjectGuid> const& members)
        {
            std::lock_guard<std::mutex> guard(RegistryLock);
            uint32 const now = Now();
            DropExpired(now);
            for (Traveller const& follower : followers)
                Orders.push_back({ follower, instanceId, owner, members, now });
            OrderCount = uint32(Orders.size());
        }

        void CancelOrders(std::vector<ObjectGuid> const& players)
        {
            std::lock_guard<std::mutex> guard(RegistryLock);
            std::erase_if(Orders, [&players](FollowOrder const& order)
            {
                return std::ranges::find(players, order.traveller.guid) != players.end();
            });
            OrderCount = uint32(Orders.size());
        }

        std::optional<FollowOrder> TakeOrder(ObjectGuid player)
        {
            std::lock_guard<std::mutex> guard(RegistryLock);
            DropExpired(Now());
            auto const found = std::ranges::find_if(Orders, [player](FollowOrder const& order)
            {
                return order.traveller.guid == player;
            });
            if (found == Orders.end())
                return std::nullopt;

            FollowOrder order = std::move(*found);
            Orders.erase(found);
            OrderCount = uint32(Orders.size());
            return order;
        }

        WorldLocation FaireLocation()
        {
            return WorldLocation(FaireMap, FaireSpot.x, FaireSpot.y, FaireSpot.z, FaireSpot.o);
        }

        WorldLocation HomeOf(Player const* player)
        {
            if (player->GetMapId() == AbyssMapId)
                return FaireLocation();
            return WorldLocation(player->GetMapId(), player->GetPositionX(), player->GetPositionY(),
                player->GetPositionZ(), player->GetOrientation());
        }

        std::vector<Player*> CollectPlayers(Player* starter)
        {
            std::vector<Player*> players = { starter };
            Group* group = starter->GetGroup();
            if (!group)
                return players;

            for (GroupReference* reference = group->GetFirstMember(); reference; reference = reference->next())
            {
                Player* member = reference->GetSource();
                if (players.size() >= MaxPlayers)
                    break;
                if (!member || member == starter || !member->IsInWorld() || !member->IsAlive())
                    continue;
                if (member->GetMapId() != starter->GetMapId() || !member->IsWithinDistInMap(starter, JoinRange))
                    continue;
                if (HasPendingStart(member->GetGUID()) || IsTravelling(member->GetGUID()))
                    continue;
                players.push_back(member);
            }
            return players;
        }

        uint32 Choose(uint32 configured, uint32 count)
        {
            return configured >= 1 && configured <= count ? configured : urand(1, count);
        }

        void RemoveMount(Player* player)
        {
            if (player->HasAuraType(SPELL_AURA_MOUNTED))
                player->RemoveAurasByType(SPELL_AURA_MOUNTED);
            if (player->IsMounted())
                player->Dismount();
        }

        void ClearAuras(Player* player)
        {
            player->RemoveAurasDueToSpell(SpellVortex);
            player->RemoveAurasDueToSpell(SpellPreGame);
        }

        void Award(Player* player, uint32 achievement)
        {
            if (player->HasAchieved(achievement))
                return;
            if (AchievementEntry const* entry = sAchievementStore.LookupEntry(achievement))
                player->CompletedAchievement(entry);
        }

        bool Airborne(Player const* player)
        {
            return player->Unit::IsFalling() || player->IsFlying() || player->IsInFlight() ||
                !player->movespline->Finalized();
        }

        void NearTeleport(Player* player, Point at, float lift, float orientation)
        {
            player->NearTeleportTo(at.x, at.y, at.z + lift, orientation);
        }
    }

    Session::Session(InstanceMap* map, PendingStart start) : _map(map)
    {
        std::vector<Traveller> travellers = ClaimParty(start.starter);
        if (travellers.empty())
        {
            uint8 slot = 0;
            for (auto const& [guid, name] : start.members)
                travellers.push_back({ guid, name, ++slot, FaireLocation() });
        }

        std::set<ObjectGuid> everyone;
        std::vector<Traveller> followers;
        for (Traveller const& traveller : travellers)
        {
            Member member;
            member.guid = traveller.guid;
            member.name = traveller.name;
            member.slot = traveller.slot;
            member.home = traveller.home;
            _members.push_back(member);
            _invited.push_back(traveller.guid);
            everyone.insert(traveller.guid);
            if (traveller.guid != start.starter)
                followers.push_back(traveller);
        }
        if (!followers.empty())
            PlaceOrders(followers, map->GetInstanceId(), start.starter, everyone);
    }

    Session::~Session()
    {
        CancelOrders(_invited);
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

    bool Session::IsMember(ObjectGuid player) const
    {
        return FindMember(player) != nullptr;
    }

    bool Session::IsActive(Member const& member) const
    {
        return StillPlaying({ member.present, member.out, member.falls });
    }

    uint32 Session::Remaining() const
    {
        return uint32(std::ranges::count_if(_members, [this](Member const& member) { return IsActive(member); }));
    }

    template <typename Action>
    void Session::ForEachActive(Action action)
    {
        for (Member& member : _members)
            if (!member.out)
                if (Player* player = GetPlayer(member))
                    action(member, player);
    }

    void Session::Tell(std::string const& text, bool center) const
    {
        TellCenter(text, center ? text : std::string());
    }

    void Session::TellCenter(std::string const& text, std::string const& center) const
    {
        for (Member const& member : _members)
            if (Player* player = GetPlayer(member))
            {
                ChatHandler(player->GetSession()).SendSysMessage(text);
                if (!center.empty())
                    player->GetSession()->SendAreaTriggerMessage(center);
            }
    }

    void Session::Announce(std::string const& text) const
    {
        for (Member const& member : _members)
            if (Player* player = GetPlayer(member))
                player->GetSession()->SendAreaTriggerMessage(text);
    }

    Creature* Session::Summon(uint32 entry, Point at, uint32 lifeMs)
    {
        Creature* creature = InSessionPhase(_map->SummonCreature(entry, Position(at.x, at.y, at.z, 0.0f),
            nullptr, lifeMs));
        if (creature && (entry == _style.tile || entry == OrbEntry || entry == MarkEntry))
            creature->SetVisibilityDistanceOverride(VisibilityDistanceType::Large);
        return creature;
    }

    Session::Tile& Session::TileAt(TileRef ref)
    {
        return ref.path ? _pursuit->tiles[ref.index] : _tiles[ref.index];
    }

    void Session::ShowPlatform(Creature* creature)
    {
        for (Member const& member : _members)
            if (Player* player = GetPlayer(member))
                player->UpdateVisibilityOf(creature);
    }

    void Session::Descend(Tile& tile)
    {
        if (tile.state != TileState::Down || tile.settleAt)
            return;

        Point origin = tile.at;
        float const seconds = float(TileDescentMs(tile.path ? Rows : tile.row)) / 1000.0f;
        origin.z += 0.5f * float(Movement::gravity) * seconds * seconds;
        Creature* creature = Summon(_style.tile, origin, LifeMs);
        if (!creature)
        {
            SpawnTile(tile);
            return;
        }

        tile.creature = creature->GetGUID();
        tile.respawnAt = 0;
        creature->setActive(true);
        creature->SetDisableGravity(true);
        ShowPlatform(creature);
        tile.settleAt = _now + 2 * TickMs;
    }

    void Session::SettleTiles(std::vector<Tile>& tiles)
    {
        for (Tile& tile : tiles)
        {
            if (!tile.settleAt || _now < tile.settleAt)
                continue;

            if (!tile.falling)
            {
                if (Creature* visual = GetCreature(tile.creature))
                {
                    Movement::MoveSplineInit descent(visual);
                    descent.MoveTo(tile.at.x, tile.at.y, tile.at.z, false);
                    descent.SetOrientationFixed(true);
                    descent.SetFall();
                    int32 const duration = descent.Launch();
                    if (duration > 0)
                    {
                        tile.falling = true;
                        tile.settleAt = _now + uint32(duration);
                        continue;
                    }
                }
            }
            SpawnTile(tile);
        }
    }

    bool Session::SpawnTile(Tile& tile)
    {
        if (Creature* visual = GetCreature(tile.creature))
            visual->DespawnOrUnsummon();
        tile.settleAt = 0;
        tile.falling = false;
        tile.creature.Clear();
        Creature* creature = Summon(_style.tile, tile.at, LifeMs);
        if (!creature)
        {
            tile.respawnAt = _now + TileBackMs;
            return false;
        }

        GameObject* collision = creature->SummonGameObject(_style.collision, tile.at.x, tile.at.y, tile.at.z, 0.0f,
            0.0f, 0.0f, 0.0f, 0.0f, CollisionSeconds);
        if (!collision)
        {
            creature->DespawnOrUnsummon();
            tile.respawnAt = _now + TileBackMs;
            return false;
        }
        creature->SetDisableGravity(true);
        ShowPlatform(creature);
        collision->SetVisibilityDistanceOverride(VisibilityDistanceType::Large);
        tile.creature = creature->GetGUID();
        tile.state = TileState::Up;
        tile.respawnAt = 0;
        tile.collision = collision->GetGUID();
        return true;
    }

    void Session::Unmark(Tile& tile)
    {
        if (Creature* mark = GetCreature(tile.mark))
            mark->DespawnOrUnsummon();
        tile.mark.Clear();
    }

    void Session::Mark(Tile& tile, uint32 lifeMs)
    {
        if (tile.state == TileState::Down || tile.mark)
            return;

        Point const at = { tile.at.x, tile.at.y, tile.at.z + MarkLift };
        if (Creature* mark = Summon(MarkEntry, at, lifeMs + MarkExtraLifeMs))
        {
            mark->SetObjectScale(MarkScale);
            mark->AddAura(SpellMark, mark);
            tile.mark = mark->GetGUID();
        }
    }

    void Session::DropTile(Tile& tile, bool comesBack)
    {
        if (tile.state == TileState::Down)
        {
            if (tile.settleAt)
                RemoveTile(tile);
            if (!comesBack)
                tile.respawnAt = 0;
            return;
        }

        ForEachActive([&tile](Member& member, Player* player)
        {
            if (OnTile(tile.at, player->GetPositionX(), player->GetPositionY(), player->GetPositionZ()))
                member.support.Watch();
        });

        tile.state = TileState::Down;
        tile.respawnAt = comesBack ? _now + TileBackMs : 0;
        Unmark(tile);
        if (GameObject* collision = tile.collision ? _map->GetGameObject(tile.collision) : nullptr)
        {
            collision->EnableCollision(false);
            collision->Delete();
        }
        tile.collision.Clear();
        if (Creature* creature = GetCreature(tile.creature))
        {
            creature->CastSpell(creature, SpellFall, true);
            creature->DespawnOrUnsummon(Milliseconds(comesBack ? FallMs : PursuitCollapseVisualMs));
        }
        tile.creature.Clear();
    }

    void Session::CrackTile(Tile& tile)
    {
        if (tile.state != TileState::Up)
            return;

        tile.state = TileState::Cracked;
        if (Creature* creature = GetCreature(tile.creature))
            creature->AddAura(SpellCrack, creature);
    }

    void Session::HealTile(Tile& tile)
    {
        if (tile.state == TileState::Cracked)
        {
            if (Creature* creature = GetCreature(tile.creature))
                creature->RemoveAurasDueToSpell(SpellCrack);
            tile.state = TileState::Up;
        }
        else if (tile.state == TileState::Down)
            SpawnTile(tile);
    }

    void Session::RemoveTile(Tile& tile)
    {
        Unmark(tile);
        tile.settleAt = 0;
        tile.falling = false;
        tile.respawnAt = 0;
        if (GameObject* collision = tile.collision ? _map->GetGameObject(tile.collision) : nullptr)
            collision->Delete();
        if (Creature* creature = GetCreature(tile.creature))
            creature->DespawnOrUnsummon();
        tile.collision.Clear();
        tile.creature.Clear();
        tile.state = TileState::Down;
    }

    void Session::Push(Member& member, Player* player, Point origin)
    {
        if (_now < member.pushUntil || player->IsImmuneToForcedMovement() || player->HasUnitState(UNIT_STATE_ROOT))
            return;

        SpellInfo const* push = sSpellMgr->GetSpellInfo(SpellArcanePush);
        float speedXY = 20.0f;
        float speedZ = 10.0f;
        if (push && push->Effects[0].Effect == SPELL_EFFECT_KNOCK_BACK)
        {
            speedXY = float(push->Effects[0].MiscValue) * 0.1f;
            speedZ = float(push->Effects[0].CalcValue()) * 0.1f;
        }
        player->KnockbackFrom(origin.x, origin.y, speedXY, speedZ);
        sScriptMgr->AnticheatSetUnderACKmount(player);
        member.pushUntil = _now + (push && push->RecoveryTime ? push->RecoveryTime : TickMs);
    }

    bool Session::PushOccupants(Tile const& tile)
    {
        bool occupied = false;
        ForEachActive([this, &tile, &occupied](Member& member, Player* player)
        {
            Point const at = { player->GetPositionX(), player->GetPositionY(), player->GetPositionZ() };
            bool const recovering = member.awaitingLanding || player->IsBeingTeleported() || _now <= member.safeUntil;
            if (!ImpactHits(tile.at, at, Airborne(player), recovering))
                return;

            occupied = true;
            Push(member, player, tile.at);
        });
        return occupied;
    }

    void Session::HitTile(std::size_t index)
    {
        Tile& tile = _tiles[index];
        if (tile.state == TileState::Down)
            return;

        HitResult const result = Hit(tile.state, PushOccupants(tile));
        Unmark(tile);
        if (result == HitResult::Drops)
            DropTile(tile, tile.path == 0);
        else
            CrackTile(tile);
    }

    void Session::BuildField()
    {
        _tiles.clear();
        for (int32 row = 1; row <= Rows; ++row)
            for (int32 column = 1; column <= Columns; ++column)
                if (PatternHasTile(_pattern, row, column))
                {
                    Tile tile;
                    tile.row = row;
                    tile.column = column;
                    tile.at = TilePosition(row, column);
                    _tiles.push_back(tile);
                    Descend(_tiles.back());
                }
    }

    void Session::RebuildField()
    {
        for (Tile& tile : _tiles)
            if (tile.state == TileState::Down)
                Descend(tile);
            else
                HealTile(tile);
    }

    void Session::ClearField()
    {
        for (Tile& tile : _tiles)
            RemoveTile(tile);
        if (_pursuit)
        {
            for (Tile& tile : _pursuit->tiles)
                RemoveTile(tile);
            for (Portal const& portal : _pursuit->portals)
                if (Creature* creature = GetCreature(portal.guid))
                    creature->DespawnOrUnsummon();
            _pursuit.reset();
        }
        for (Orb const& orb : _orbs)
            if (Creature* creature = GetCreature(orb.guid))
                creature->DespawnOrUnsummon();
        if (Creature* serpent = GetCreature(_serpent))
            serpent->DespawnOrUnsummon();
        _tiles.clear();
        _orbs.clear();
        _strikes.clear();
        _serpent.Clear();
    }

    std::optional<Session::TileRef> Session::TileUnder(Player const* player) const
    {
        float const x = player->GetPositionX();
        float const y = player->GetPositionY();
        float const z = player->GetPositionZ();
        for (std::size_t index = 0; index < _tiles.size(); ++index)
            if (_tiles[index].state != TileState::Down && OnTile(_tiles[index].at, x, y, z))
                return TileRef{ false, index };
        if (_pursuit)
            for (std::size_t index = 0; index < _pursuit->tiles.size(); ++index)
                if (_pursuit->tiles[index].state != TileState::Down && OnTile(_pursuit->tiles[index].at, x, y, z))
                    return TileRef{ true, index };
        return std::nullopt;
    }

    std::optional<std::size_t> Session::RandomTile(bool wantSafe) const
    {
        std::vector<std::size_t> pool;
        for (std::size_t index = 0; index < _tiles.size(); ++index)
        {
            Tile const& tile = _tiles[index];
            if (!tile.mark && (tile.state == TileState::Up || (!wantSafe && tile.state == TileState::Cracked)))
                pool.push_back(index);
        }
        if (pool.empty() && wantSafe)
            for (std::size_t index = 0; index < _tiles.size(); ++index)
                if (_tiles[index].state != TileState::Down)
                    pool.push_back(index);
        if (pool.empty())
            return std::nullopt;
        return pool[urand(0, uint32(pool.size()) - 1)];
    }

    std::optional<std::size_t> Session::PlayerTile()
    {
        std::vector<std::size_t> pool;
        ForEachActive([this, &pool](Member&, Player* player)
        {
            if (std::optional<TileRef> const under = TileUnder(player); under && !under->path)
                if (!_tiles[under->index].mark)
                    pool.push_back(under->index);
        });
        if (pool.empty())
            return std::nullopt;
        return pool[urand(0, uint32(pool.size()) - 1)];
    }

    std::optional<std::size_t> Session::PickTile(uint32 playerChance, uint32 outOf)
    {
        std::optional<std::size_t> tile;
        if (urand(1, outOf) <= playerChance)
            tile = PlayerTile();
        return tile ? tile : RandomTile(false);
    }

    void Session::MoveSerpent(Point to, uint32 travelMs)
    {
        if (Creature* serpent = GetCreature(_serpent))
        {
            float const distance = serpent->GetDistance(to.x, to.y, to.z);
            float const speed = std::max(SerpentSpeed, distance * 1000.0f / float(travelMs));
            serpent->GetMotionMaster()->MovePoint(0, to.x, to.y, to.z, FORCED_MOVEMENT_NONE, speed, 0.0f, false);
        }
    }

    void Session::TickSerpent()
    {
        if (_pursuit || _now < _nextSerpent)
            return;

        _nextSerpent = _now + SerpentStepMs;

        _serpentAngle += SerpentOrbitStep();
        MoveSerpent({ Center.x + std::cos(_serpentAngle) * SerpentRadius,
            Center.y + std::sin(_serpentAngle) * SerpentRadius, Center.z + SerpentHeight });
    }

    void Session::StrikeLater(std::size_t tile, uint32 delayMs)
    {
        if (_tiles[tile].mark)
            return;
        Mark(_tiles[tile], delayMs);
        if (_tiles[tile].mark)
            _strikes.push_back({ tile, _now + delayMs, false });
    }

    void Session::MeteorCross()
    {
        Tell("Meteor Cross is forming. Move out of the marked platforms!", true);
        std::optional<std::size_t> const middle = PickTile(MeteorPlayerTileChance, ChanceOutOfTen);
        if (!middle)
            return;

        int32 const row = _tiles[*middle].row;
        int32 const column = _tiles[*middle].column;
        for (std::size_t index = 0; index < _tiles.size(); ++index)
            if (_tiles[index].state != TileState::Down && (_tiles[index].row == row || _tiles[index].column == column))
                StrikeLater(index, MarkMs);
    }

    void Session::Starfall(bool announce)
    {
        if (announce)
            Tell("Starfall volley incoming. Watch the new marks!", true);
        uint32 const count = StarCount(_cycle);
        for (uint32 index = 1; index <= count; ++index)
        {
            std::optional<std::size_t> const tile = PickTile(StarPlayerTileChance, StarPlayerTileOutOf);
            if (!tile)
                break;
            StrikeLater(*tile, StarDelayMs(index));
        }
    }

    void Session::StartOrbs()
    {
        Tell("Celestial orbs are charging. Keep moving!", true);
        _spawningOrbs = true;
        _nextOrb = _now + OrbFirstMs;
        _nextVolley = _now + VolleyEveryMs;
    }

    void Session::TickStrikes()
    {
        std::vector<std::size_t> landed;
        for (Strike& strike : _strikes)
        {
            if (!strike.shot && _now + StrikeShotLeadMs >= strike.at)
            {
                strike.shot = true;
                Creature* serpent = GetCreature(_serpent);
                Creature* mark = GetCreature(_tiles[strike.tile].mark);
                if (serpent && mark)
                    serpent->CastSpell(mark, SpellStar, true);
            }
            if (_now >= strike.at)
                landed.push_back(strike.tile);
        }
        std::erase_if(_strikes, [this](Strike const& strike) { return _now >= strike.at; });
        for (std::size_t tile : landed)
            HitTile(tile);
    }

    void Session::SpawnOrbWave()
    {
        std::set<std::size_t> occupied;
        ForEachActive([this, &occupied](Member&, Player* player)
        {
            if (std::optional<TileRef> const under = TileUnder(player); under && !under->path)
                occupied.insert(under->index);
        });

        std::vector<std::size_t> targets;
        std::vector<std::size_t> others;
        for (std::size_t i = 0; i < _tiles.size(); ++i)
        {
            if (_tiles[i].state == TileState::Down || _tiles[i].mark)
                continue;
            if (occupied.contains(i))
                targets.push_back(i);
            else
                others.push_back(i);
        }

        uint32 const count = OrbWaveSize(uint32(occupied.size()), _cycle, uint32(_orbs.size()));
        for (uint32 i = 0; i < count && (!targets.empty() || !others.empty()); ++i)
        {
            bool const aimed = others.empty() || (!targets.empty() && urand(1, ChanceOutOfTen) <= OrbPlayerTileChance);
            std::vector<std::size_t>& pool = aimed ? targets : others;
            uint32 const choice = urand(0, uint32(pool.size()) - 1);
            std::size_t const index = pool[choice];
            pool[choice] = pool.back();
            pool.pop_back();
            Tile& target = _tiles[index];
            Point const origin = OrbOrigin(target.at, urand(0, 1) != 0);
            float const distance = std::hypot(origin.x - target.at.x, origin.y - target.at.y);
            uint32 const travelMs = uint32(distance * 1000.0f / OrbSpeed);
            Creature* creature = Summon(OrbEntry, origin, travelMs + OrbExtraLifeMs);
            if (!creature)
                continue;

            creature->setActive(true);
            creature->SetDisableGravity(true);
            creature->SetObjectScale(OrbScale);
            creature->AddAura(SpellOrb, creature);
            Movement::MoveSplineInit flight(creature);
            flight.MoveTo(target.at.x, target.at.y, target.at.z + OrbHeight, false);
            flight.SetFly();
            flight.SetVelocity(OrbSpeed);
            int32 const duration = flight.Launch();
            if (duration > 0)
                Mark(target, uint32(duration));
            if (!target.mark)
            {
                creature->DespawnOrUnsummon();
                continue;
            }
            _orbs.push_back({ index, creature->GetGUID(), target.mark, origin, origin });
        }
    }

    bool Session::CheckOrbContact(Orb const& orb, Point current)
    {
        bool contact = false;
        ForEachActive([this, &orb, current, &contact](Member& member, Player* player)
        {
            if (member.awaitingLanding || player->IsBeingTeleported() || _now <= member.safeUntil)
                return;

            Point const at = { player->GetPositionX(), player->GetPositionY(), player->GetPositionZ() };
            if (!OrbContact(orb.previous, current, at))
                return;

            contact = true;
            Push(member, player, orb.previous);
        });
        return contact;
    }

    void Session::TickOrbs()
    {
        if (_spawningOrbs && !_pursuit && _now >= _nextOrb)
        {
            _nextOrb = _now + NextOrbDelayMs(_endAt > _now ? _endAt - _now : 0);
            SpawnOrbWave();
        }

        for (Orb& orb : _orbs)
        {
            Creature* creature = GetCreature(orb.guid);
            Tile& target = _tiles[orb.tile];
            Creature* mark = GetCreature(orb.marker);
            if (!creature || !mark || target.mark != orb.marker || target.state == TileState::Down)
            {
                if (creature)
                    creature->DespawnOrUnsummon();
                if (target.mark == orb.marker)
                    Unmark(target);
                orb.guid.Clear();
                continue;
            }

            Point const current = { creature->GetPositionX(), creature->GetPositionY(), creature->GetPositionZ() };
            bool const contact = CheckOrbContact(orb, current);
            if (!contact && !creature->movespline->Finalized())
            {
                orb.previous = current;
                continue;
            }

            if (OnTile(target.at, current.x, current.y, current.z))
            {
                creature->CastSpell(mark, SpellStar, true);
                HitTile(orb.tile);
            }
            else
                Unmark(target);
            creature->DespawnOrUnsummon(Milliseconds(OrbBurstDespawnMs));
            orb.guid.Clear();
        }
        std::erase_if(_orbs, [](Orb const& orb) { return !orb.guid; });
    }

    void Session::AddPathTile()
    {
        Pursuit& pursuit = *_pursuit;
        uint32 const index = uint32(pursuit.tiles.size()) + 1;
        pursuit.head = NextPathPoint(pursuit.head, index);
        Tile tile;
        tile.path = index;
        tile.at = pursuit.head;
        pursuit.tiles.push_back(tile);
        Descend(pursuit.tiles.back());
    }

    void Session::StartPursuit()
    {
        Tell("The serpent begins the pursuit. Run ahead and stay on the path!", true);
        for (Strike const& strike : _strikes)
            Unmark(_tiles[strike.tile]);
        _strikes.clear();
        _spawningOrbs = false;

        Pursuit pursuit;
        pursuit.startedAt = _now;
        pursuit.head = PathStart();
        Point const first = TilePosition(1, (Columns + 1) / 2);
        MoveSerpent({ first.x, first.y, first.z + SerpentChaseHeight }, SweepFirstMs);
        pursuit.nextSweep = _now + SweepFirstMs;
        _pursuit = std::move(pursuit);
        for (Tile& tile : _tiles)
            if (tile.row == Rows)
            {
                Unmark(tile);
                HealTile(tile);
            }
        for (uint32 count = 0; count < PathAhead; ++count)
            AddPathTile();
    }

    uint32 Session::Leading()
    {
        uint32 best = 0;
        ForEachActive([this, &best](Member&, Player* player)
        {
            for (std::size_t index = 0; index < _pursuit->tiles.size(); ++index)
            {
                Tile const& tile = _pursuit->tiles[index];
                if (tile.path > best && tile.state != TileState::Down &&
                    OnTile(tile.at, player->GetPositionX(), player->GetPositionY(), player->GetPositionZ()))
                    best = tile.path;
            }
        });
        return best;
    }

    void Session::OpenPortals()
    {
        if (!_pursuit || _pursuit->portalsOpen)
            return;

        Tell("Exit portals are open! Take a portal before the path collapses!", true);
        _pursuit->portalsOpen = true;
        _serpentAngle = 0.0f;
        MoveSerpent({ Center.x + SerpentRadius, Center.y, Center.z + SerpentHeight }, PortalWindowMs());
        std::size_t const length = _pursuit->tiles.size();
        std::size_t const last = length > 1 ? length - 1 : 1;
        for (std::size_t index = length; index >= last && index > 0; --index)
        {
            Tile& tile = _pursuit->tiles[index - 1];
            if (tile.state == TileState::Down)
                SpawnTile(tile);
            Portal portal;
            portal.at = tile.at;
            if (Creature* creature = Summon(MarkEntry, { tile.at.x, tile.at.y, tile.at.z + PortalMarkLift },
                PortalMarkLifeMs()))
            {
                creature->AddAura(SpellPortalVisual, creature);
                portal.guid = creature->GetGUID();
            }
            _pursuit->portals.push_back(portal);
        }
        if (!_pursuit->rebuilt)
        {
            _pursuit->rebuilt = true;
            RebuildField();
        }
    }

    void Session::EndPursuit()
    {
        if (!_pursuit)
            return;

        for (Tile& tile : _pursuit->tiles)
            DropTile(tile, false);
        for (Portal const& portal : _pursuit->portals)
            if (Creature* creature = GetCreature(portal.guid))
                creature->DespawnOrUnsummon();
        if (!_pursuit->rebuilt)
            RebuildField();
        _pursuit.reset();
    }

    void Session::TickPursuit()
    {
        if (!_pursuit)
            return;

        Pursuit& pursuit = *_pursuit;
        if (pursuit.sweepRow <= Rows && _now >= pursuit.nextSweep)
        {
            pursuit.nextSweep += SweepStepMs;
            ++pursuit.sweepRow;
            if (!pursuit.portalsOpen && pursuit.sweepRow <= Rows)
            {
                Point const at = TilePosition(pursuit.sweepRow, (Columns + 1) / 2);
                MoveSerpent({ at.x, at.y, at.z + SerpentChaseHeight }, SweepStepMs);
            }
            for (Tile& tile : _tiles)
            {
                if (tile.row == pursuit.sweepRow)
                    CrackTile(tile);
                else if (tile.row == pursuit.sweepRow - 1)
                    DropTile(tile, false);
            }
            if (pursuit.sweepRow > Rows)
            {
                pursuit.chaseAt = _now + SweepStepMs;
                pursuit.nextDrop = pursuit.chaseAt;
                pursuit.step = ChaseStepMs;
            }
        }

        if (pursuit.chaseAt && _now >= pursuit.nextDrop)
        {
            uint32 const kept = PathTilesKept(pursuit.portalsOpen);
            if (pursuit.dropped + 1 + kept <= pursuit.tiles.size())
            {
                Tile& tile = pursuit.tiles[pursuit.dropped];
                if (!pursuit.portalsOpen)
                    MoveSerpent({ tile.at.x, tile.at.y, tile.at.z + SerpentChaseHeight }, pursuit.step);
                DropTile(tile, false);
                ++pursuit.dropped;
                pursuit.step = NextChaseStepMs(pursuit.step);
            }
            pursuit.nextDrop = _now + pursuit.step;
        }

        if (!pursuit.portalsOpen)
        {
            uint32 const target = PathLength(uint32(pursuit.tiles.size()), Leading(), pursuit.dropped);
            while (pursuit.tiles.size() < target)
                AddPathTile();
        }
        else
        {
            ForEachActive([this, &pursuit](Member& member, Player* player)
            {
                for (Portal const& portal : pursuit.portals)
                {
                    if (!InPortal(portal.at, player->GetPositionX(), player->GetPositionY(), player->GetPositionZ()))
                        continue;
                    if (std::optional<std::size_t> const tile = RandomTile(true))
                    {
                        NearTeleport(player, _tiles[*tile].at, LandingLift, player->GetOrientation());
                        member.safeUntil = _now + ReturnSafeMs;
                        member.support = {};
                        member.awaitingLanding = false;
                        break;
                    }
                }
            });
        }

        if (!pursuit.rebuilt && _now >= pursuit.startedAt + RebuildAtSeconds * 1000 && pursuit.sweepRow > Rows)
        {
            pursuit.rebuilt = true;
            RebuildField();
        }
    }

    void Session::RunPhase(PhaseKind kind, uint32 scheduledAt)
    {
        if (_pursuit && (kind == PhaseKind::Meteor || kind == PhaseKind::Starfall || kind == PhaseKind::Orbs))
            return;

        switch (kind)
        {
            case PhaseKind::Meteor:
                MeteorCross();
                break;
            case PhaseKind::Starfall:
                Starfall(true);
                break;
            case PhaseKind::Orbs:
                StartOrbs();
                break;
            case PhaseKind::Pursuit:
                if (!_pursuit)
                    StartPursuit();
                break;
            case PhaseKind::Portals:
                OpenPortals();
                break;
            case PhaseKind::Next:
                EndPursuit();
                _spawningOrbs = false;
                ++_cycle;
                _cycleAt = scheduledAt;
                _phase = 0;
                Announce(EntityName);
                break;
        }
    }

    void Session::Land(Player* player, TileRef ref, float orientation)
    {
        NearTeleport(player, TileAt(ref).at, LandingLift, orientation);
    }

    std::optional<Session::TileRef> Session::SafeSpot() const
    {
        if (UsePathForRecovery(_pursuit.has_value(), _pursuit && _pursuit->portalsOpen))
        {
            uint32 const length = uint32(_pursuit->tiles.size());
            for (uint32 index = SafePathStart(length, _pursuit->dropped); index <= length; ++index)
                if (index > 0 && _pursuit->tiles[index - 1].state != TileState::Down)
                    return TileRef{ true, index - 1 };
            for (uint32 index = length; index > _pursuit->dropped; --index)
                if (_pursuit->tiles[index - 1].state != TileState::Down)
                    return TileRef{ true, index - 1 };
            return std::nullopt;
        }
        if (std::optional<std::size_t> const tile = RandomTile(true))
            return TileRef{ false, *tile };
        return std::nullopt;
    }

    void Session::PutOut(Player* player, Member& member)
    {
        member.out = true;
        member.playedMs = _now - _playStartedAt;
        RestoreDiver(member, player);
        Spot const spot = LobbySpot(member.slot);
        player->NearTeleportTo(spot.x, spot.y, spot.z, spot.o);
        Tell(Tag + member.name + " is out of the game.");
        player->GetSession()->SendAreaTriggerMessage(
            "You are out of lives. Watch the rest from the temple, or take the portal back to the Faire.");
        _hudKey.clear();
    }

    void Session::Fell(Player* player, Member& member)
    {
        member.support = {};
        member.lives = member.lives ? member.lives - 1 : 0;
        ++member.falls;
        player->CastSpell(player, SpellHeart, true);
        if (!member.lives)
        {
            PutOut(player, member);
            return;
        }

        member.awaitingLanding = true;
        Recover(player, member);
        std::string const lives = std::to_string(member.lives);
        ChatHandler(player->GetSession()).SendSysMessage(Tag + "You fell into the abyss. Lives left: " + lives + ".");
        player->GetSession()->SendAreaTriggerMessage("Lives left: " + lives);
    }

    void Session::Recover(Player* player, Member& member)
    {
        if (std::optional<TileRef> const spot = SafeSpot())
        {
            member.awaitingLanding = false;
            member.support = {};
            member.safeUntil = _now + ReturnSafeMs;
            Land(player, *spot, player->GetOrientation());
        }
    }

    void Session::CheckFall(Player* player, Member& member)
    {
        if (member.awaitingLanding)
        {
            Recover(player, member);
            return;
        }

        if (player->IsBeingTeleported() || _now <= member.safeUntil)
            return;

        if (BelowAbyss(player->GetPositionZ()))
        {
            Fell(player, member);
            return;
        }

        if (!member.support.watching)
            return;

        bool const airborne = _now < member.pushUntil || Airborne(player);
        SupportAction const action = member.support.Update(_now, TileUnder(player).has_value(), airborne);
        if (action == SupportAction::StartFall)
            player->GetMotionMaster()->MoveFall();
        else if (action == SupportAction::LoseLife)
            Fell(player, member);
    }

    void Session::HideHud(Player* player) const
    {
        player->SendUpdateWorldState(WorldStateRemainingShown, 0);
        player->SendUpdateWorldState(WorldStateTimeShown, 0);
    }

    void Session::ShowHud()
    {
        uint32 const left = SecondsLeft(_endAt > _now ? _endAt - _now : 0);
        uint32 const remaining = Remaining();
        std::string const key = std::to_string(left) + ":" + std::to_string(remaining);
        if (key == _hudKey)
            return;

        _hudKey = key;
        Clock const clock = HudClock(left);
        for (Member const& member : _members)
            if (Player* player = GetPlayer(member))
            {
                player->SendUpdateWorldState(WorldStateRemainingShown, 1);
                player->SendUpdateWorldState(WorldStateRemaining, remaining);
                player->SendUpdateWorldState(WorldStateTimeShown, 1);
                player->SendUpdateWorldState(WorldStateMinutes, clock.minutes);
                player->SendUpdateWorldState(WorldStateTens, clock.tens);
                player->SendUpdateWorldState(WorldStateOnes, clock.ones);
            }
    }

    void Session::SendHome(Player* player, WorldLocation const& home) const
    {
        HideHud(player);
        if (!player->TeleportTo(home.GetMapId(), home.GetPositionX(), home.GetPositionY(), home.GetPositionZ(),
            home.GetOrientation()))
            AzzarFaire::SendHome(player);
    }

    void Session::RemoveMember(ObjectGuid player)
    {
        auto const found = std::ranges::find(_members, player, &Member::guid);
        if (found == _members.end())
            return;

        _members.erase(found);
        CancelOrders({ player });
        _hudKey.clear();
    }

    void Session::Leave(Player* player)
    {
        Member* member = FindMember(player->GetGUID());
        WorldLocation const home = member ? member->home : FaireLocation();
        if (member)
            RestoreDiver(*member, player);
        RemoveMember(player->GetGUID());
        SendHome(player, home);
        ChatHandler(player->GetSession()).SendSysMessage(Tag + "Back to the Faire you go!");
    }

    void Session::OnPlayerEnter(Player* player)
    {
        Member* member = FindMember(player->GetGUID());
        if (!member)
            return;

        RemoveMount(player);
        member->present = true;
        _hudKey.clear();
    }

    void Session::OnPlayerLeave(Player* player)
    {
        if (Member* member = FindMember(player->GetGUID()))
            RestoreDiver(*member, player);
        RemoveMember(player->GetGUID());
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
        if (action != ActionExit)
            return false;

        CloseGossipMenuFor(player);
        Leave(player);
        return true;
    }

    void Session::OnAbility(Player* player, uint32 spell)
    {
        Member* member = FindMember(player->GetGUID());
        if (_state != State::Playing || !member || !IsActive(*member))
            return;

        if (spell == SpellSprint)
        {
            player->KilledMonsterCredit(SprintCreditEntry);
            return;
        }

        player->KilledMonsterCredit(JumpCreditEntry);
        if (++member->jumps == LeapOfFaithJumps)
            Award(player, AchievementLeapOfFaith);
    }

    void Session::FinishArriving()
    {
        std::vector<ObjectGuid> absent;
        for (Member const& member : _members)
            if (!GetPlayer(member))
                absent.push_back(member.guid);
        for (ObjectGuid const& guid : absent)
            RemoveMember(guid);

        auto const anchor = std::ranges::find_if(_members, [this](Member const& member) { return GetPlayer(member); });
        if (anchor != _members.end())
        {
            std::list<Creature*> leftovers;
            GetPlayer(*anchor)->GetCreatureListWithEntryInGrid(leftovers,
                std::vector<uint32>(LeftoverEntries.begin(), LeftoverEntries.end()), LeftoverRadius);
            for (Creature* creature : leftovers)
                creature->DespawnOrUnsummon();
            if (Creature* portal = Summon(PortalEntry, PortalAt, LifeMs))
                _portal = portal->GetGUID();
        }

        _style = Styles[Choose(FieldStyle, uint32(Styles.size())) - 1];
        uint32 const pattern = FieldPattern.load();
        _pattern = pattern ? pattern : urand(FirstGappedPattern, PatternCount);
        BuildField();
        _state = State::Lobby;
        _startAt = _now + LobbyWaitSeconds * 1000;
        ForEachActive([](Member& member, Player* player)
        {
            member.timerStarted = SendCountdown(player, PreGameSeconds);
        });
        Tell(Tag + "Game will start in " + std::to_string(PreGameSeconds) + " seconds with the current players.");
        LOG_INFO("module", "A.B.Y.S.S. instance {}: lobby open with {} player(s).", _map->GetInstanceId(),
            _members.size());
    }

    void Session::StartCountdown()
    {
        _state = State::Countdown;
        _countAt = _skipLobby ? _now : _startAt;
        _strikes.clear();
        _orbs.clear();
        _cycle = 1;
        Point const serpentAt = { Center.x + SerpentRadius, Center.y, Center.z + SerpentHeight };
        if (Creature* serpent = Summon(SerpentEntry, serpentAt, LifeMs))
        {
            _serpent = serpent->GetGUID();
            serpent->SetSpeed(MOVE_FLIGHT, SerpentSpeedRate, true);
            serpent->SetSpeed(MOVE_RUN, SerpentSpeedRate, true);
        }

        for (Member& member : _members)
            if (Player* player = GetPlayer(member))
            {
                member.lives = Lives;
                member.out = false;
                member.playedMs = 0;
                member.falls = 0;
                member.jumps = 0;
                member.originalScale = player->GetObjectScale();
                player->AddAura(SpellVortex, player);
                player->AddAura(SpellPreGame, player);
                player->SetObjectScale(DiverScale);
                if (_skipLobby || !member.timerStarted)
                    member.timerStarted = SendCountdown(player, CountdownSeconds);
                if (!member.timerStarted)
                    ChatHandler(player->GetSession()).SendSysMessage(Tag + "Game starts in " +
                        std::to_string(CountdownSeconds) + " seconds.");
            }
        LaunchPlayers();
        Tell(Tag + "Your opponent: " + EntityName + ". You have " + std::to_string(Lives) +
            " lives: do not fall into the abyss!");
    }

    void Session::LaunchPlayers()
    {
        std::vector<std::size_t> available;
        for (std::size_t i = 0; i < _tiles.size(); ++i)
            if (_tiles[i].state == TileState::Up || _tiles[i].settleAt)
                available.push_back(i);

        ForEachActive([this, &available](Member& member, Player* player)
        {
            if (available.empty())
                return;

            uint32 const choice = urand(0, uint32(available.size()) - 1);
            member.landing = available[choice];
            available[choice] = available.back();
            available.pop_back();
            Point const at = _tiles[*member.landing].at;
            float const speed = LaunchSpeed(at, player->GetPositionX(), player->GetPositionY(), player->GetPositionZ());
            player->GetMotionMaster()->MoveJump(at.x, at.y, at.z + LandingLift, speed, LaunchLiftSpeed, 0, nullptr,
                Lobby.o);
            sScriptMgr->AnticheatSetUnderACKmount(player);
            member.landAt = _now + LaunchMs;
            if (!player->HasUnitFlag(UNIT_FLAG_DISABLE_MOVE))
            {
                member.movementDisabled = true;
                player->SetUnitFlag(UNIT_FLAG_DISABLE_MOVE);
            }
        });
    }

    void Session::ReleaseLaunch(Member& member, Player* player)
    {
        if (std::exchange(member.movementDisabled, false))
            player->RemoveUnitFlag(UNIT_FLAG_DISABLE_MOVE);
        if (std::exchange(member.countdownRoot, false))
            player->SetControlled(false, UNIT_STATE_ROOT);
    }

    void Session::RestoreDiver(Member& member, Player* player)
    {
        ReleaseLaunch(member, player);
        if (std::exchange(member.timerStarted, false))
            SendCountdown(player, 0);
        ClearAuras(player);
        if (member.originalScale)
        {
            player->SetObjectScale(*member.originalScale);
            member.originalScale.reset();
        }
        member.landing.reset();
    }

    void Session::StartPlaying()
    {
        _state = State::Playing;
        _playStartedAt = _now;
        _endAt = _now + GameSeconds * 1000;
        _cycleAt = _now;
        _phase = 0;
        _hudKey.clear();
        for (Member& member : _members)
            if (Player* player = GetPlayer(member))
            {
                ReleaseLaunch(member, player);
                member.timerStarted = false;
                player->RemoveAurasDueToSpell(SpellPreGame);
                member.landing.reset();
            }
        LOG_INFO("module", "A.B.Y.S.S. instance {}: match started with {} player(s), tile {}.", _map->GetInstanceId(),
            _members.size(), _style.tile);
    }

    void Session::TickCountdown()
    {
        int32 const number = CountdownNumber(_now - _countAt);
        ForEachActive([this, number](Member& member, Player* player)
        {
            if (member.landing && (_now < member.landAt || !player->movespline->Finalized()) && number > 0)
                return;

            if (number > 0 && !player->IsBeingTeleported() && !player->HasUnitState(UNIT_STATE_ROOT))
            {
                player->SetControlled(true, UNIT_STATE_ROOT);
                member.countdownRoot = true;
            }

            bool const missed = member.landing && !TileUnder(player);
            if (!missed && !BelowAbyss(player->GetPositionZ()))
            {
                member.landing.reset();
                return;
            }

            std::optional<std::size_t> tile = member.landing;
            if (!tile || _tiles[*tile].state != TileState::Up)
                tile = RandomTile(true);
            if (tile && !player->IsBeingTeleported())
            {
                NearTeleport(player, _tiles[*tile].at, LandingLift, player->GetOrientation());
                member.landing.reset();
            }
        });

        if (number <= 0)
            StartPlaying();
    }

    void Session::TickPlaying()
    {
        ForEachActive([this](Member& member, Player* player)
        {
            CheckFall(player, member);
        });

        if (MatchOver(_now, _endAt, Remaining()))
        {
            Finish();
            return;
        }

        while (_phase < Phases.size())
        {
            PhaseKind const kind = Phases[_phase];
            uint32 const scheduledAt = _cycleAt + PhaseOffsetSeconds(kind, _cycle) * 1000;
            if (_now < scheduledAt)
                break;
            ++_phase;
            RunPhase(kind, scheduledAt);
        }

        if (_spawningOrbs && !_pursuit && _now >= _nextVolley)
        {
            Starfall(false);
            _nextVolley = _now + VolleyEveryMs;
        }
        TickStrikes();
        TickOrbs();
        TickPursuit();
        TickSerpent();
        if (!_pursuit || _pursuit->rebuilt)
            for (Tile& tile : _tiles)
                if (tile.state == TileState::Down && tile.respawnAt && _now >= tile.respawnAt)
                    Descend(tile);
        ShowHud();
    }

    void Session::Finish()
    {
        _state = State::Ending;
        _doneAt = _now;
        std::vector<std::string> names;
        std::vector<ObjectGuid> winners;
        for (Member const& member : _members)
            if (IsActive(member))
            {
                names.push_back(member.name);
                winners.push_back(member.guid);
            }
        std::ranges::sort(names);
        if (names.empty())
            Tell("Nobody survived the A.B.Y.S.S.", true);
        else
        {
            std::string list;
            for (std::string const& name : names)
                list += (list.empty() ? "" : ", ") + name;
            Tell("Survivors win: " + list, true);
        }

        for (Member& member : _members)
        {
            Player* player = GetPlayer(member);
            if (!player)
                continue;

            HideHud(player);
            RestoreDiver(member, player);
            Reward const reward = RewardAtFinish({ true, member.out, member.falls, member.playedMs });
            if (reward.tickets)
                GiveItem(player, ItemTicket, reward.tickets);
            if (reward.win)
            {
                Award(player, AchievementWin);
                player->KilledMonsterCredit(WinCreditEntry);
            }
            if (reward.untouched)
                Award(player, AchievementUntouched);
            if (!reward.completed)
                continue;
            player->KilledMonsterCredit(MatchCreditEntry);
            if (player->GetQuestStatus(QuestTwo) == QUEST_STATUS_INCOMPLETE)
                player->KilledMonsterCredit(CreditTwoEntry);
        }

        ClearField();
        for (ObjectGuid const& guid : winners)
            if (Member const* member = FindMember(guid))
                if (Player* player = GetPlayer(*member))
                {
                    Spot const spot = LobbySpot(member->slot);
                    player->NearTeleportTo(spot.x, spot.y, spot.z, spot.o);
                }
        Tell(Tag + "The match is over. Back to the Faire in a few seconds.");
        LOG_INFO("module", "A.B.Y.S.S. instance {}: match over, {} survivor(s) of {}.", _map->GetInstanceId(),
            names.size(), _members.size());
    }

    void Session::Cleanup()
    {
        ClearField();
        if (Creature* portal = GetCreature(_portal))
            portal->DespawnOrUnsummon();
        _portal.Clear();
        CancelOrders(_invited);
        std::vector<Member> leaving = std::exchange(_members, {});
        _finished = true;
        for (Member& member : leaving)
            if (Player* player = GetPlayer(member))
            {
                RestoreDiver(member, player);
                SendHome(player, member.home);
            }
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

        for (Member const& member : _members)
            if (Player* player = GetPlayer(member))
                RemoveMount(player);

        SettleTiles(_tiles);
        if (_pursuit)
            SettleTiles(_pursuit->tiles);

        if (_state == State::Countdown || _state == State::Playing)
            ForEachActive([](Member& member, Player* player)
            {
                if (member.originalScale && player->GetObjectScale() != DiverScale)
                    player->SetObjectScale(DiverScale);
            });

        switch (_state)
        {
            case State::Arriving:
            {
                bool const allIn = std::ranges::all_of(_members, [](Member const& member) { return member.present; });
                if ((allIn && _now >= _arrivedAt + ArrivalSettleMs) || _now >= _arrivedAt + ArrivalTimeoutMs)
                    FinishArriving();
                break;
            }
            case State::Lobby:
                if (!_members.empty() && (_skipLobby || _now >= _startAt))
                    StartCountdown();
                break;
            case State::Countdown:
                TickCountdown();
                break;
            case State::Playing:
                TickPlaying();
                break;
            case State::Ending:
                if (_now > _doneAt + EndWaitMs)
                {
                    Cleanup();
                    return;
                }
                break;
        }

        if (_members.empty() && _state != State::Arriving)
            Cleanup();
    }

    bool Session::SkipLobby()
    {
        if (_state != State::Lobby)
            return false;

        _skipLobby = true;
        return true;
    }

    bool Session::SetTimeLeft(uint32 seconds)
    {
        if (_state != State::Playing)
            return false;

        _endAt = _now + seconds * 1000;
        return true;
    }

    bool Session::SetLives(std::string const& name, uint32 lives)
    {
        auto const found = std::ranges::find_if(_members, [&name](Member const& member)
        {
            return StringEqualI(member.name, name);
        });
        if (found == _members.end())
            return false;

        found->lives = lives;
        return true;
    }

    bool Session::RunPhaseNow(PhaseKind kind)
    {
        if (_state != State::Playing)
            return false;

        if (_pursuit && kind != PhaseKind::Next && kind != PhaseKind::Portals)
            return false;
        RunPhase(kind, _now);
        return true;
    }

    std::string Session::Describe() const
    {
        static constexpr std::array<char const*, 5> StateNames = { "arriving", "lobby", "countdown", "playing",
            "ending" };
        static constexpr std::array<char const*, 6> PhaseNames = { "meteor", "starfall", "orbs", "pursuit", "portals",
            "next" };
        uint32 up = 0;
        uint32 cracked = 0;
        uint32 down = 0;
        uint32 descending = 0;
        for (Tile const& tile : _tiles)
        {
            up += tile.state == TileState::Up;
            cracked += tile.state == TileState::Cracked;
            down += tile.state == TileState::Down && !tile.settleAt;
            descending += tile.settleAt != 0;
        }

        std::string text = "A.B.Y.S.S.: " + std::string(StateNames[uint8(_state)]) + ", cycle " +
            std::to_string(_cycle);
        if (_state == State::Playing)
        {
            text += ", next phase " + std::string(_phase < Phases.size() ? PhaseNames[uint8(Phases[_phase])] : "none");
            auto const crossing = std::ranges::count_if(_orbs, [](Orb const& orb)
            {
                return std::hypot(orb.previous.x - orb.origin.x, orb.previous.y - orb.origin.y) > OrbContactRadius;
            });
            text += ", orbs " + std::to_string(_orbs.size()) + " (" + std::to_string(crossing) + " crossing)";
            text += ", time left " + std::to_string(SecondsLeft(_endAt > _now ? _endAt - _now : 0)) + " s";
        }
        text += ", style " + std::to_string(_style.tile) + ", pattern " + std::to_string(_pattern) + ", tiles " +
            std::to_string(up) + " up / " + std::to_string(cracked) + " cracked / " + std::to_string(down) + " down";
        text += ", " + std::to_string(descending) + " descending, " +
            std::to_string(Rows * Columns - _tiles.size()) + " layout gaps";
        if (_pursuit)
        {
            text += ", path " + std::to_string(_pursuit->tiles.size()) + " (" + std::to_string(_pursuit->dropped) +
                " dropped)";
            uint32 ready = 0;
            for (Tile const& tile : _pursuit->tiles)
                if (tile.state != TileState::Down && GetCreature(tile.creature) && tile.collision &&
                    _map->GetGameObject(tile.collision))
                    ++ready;
            text += ", path platforms ready " + std::to_string(ready);
        }
        text += ".";
        for (Member const& member : _members)
            text += " " + member.name + " lives " + std::to_string(member.lives) + ", falls " +
                std::to_string(member.falls) + (member.out ? ", out" : "") +
                (member.present ? "" : " (not arrived)") + ";";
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
        ObjectGuid const starterGuid = starter->GetGUID();
        if (starter->GetMapId() == AbyssMapId || HasPendingStart(starterGuid) || IsTravelling(starterGuid))
            return false;

        std::vector<Player*> const players = CollectPlayers(starter);
        Party party;
        party.starter = starterGuid;
        party.createdMs = Now();
        std::set<ObjectGuid> everyone;
        uint8 slot = 0;
        for (Player* player : players)
        {
            party.travellers.push_back({ player->GetGUID(), player->GetName(), ++slot, HomeOf(player) });
            everyone.insert(player->GetGUID());
        }
        WorldLocation const home = party.travellers.front().home;
        AddParty(std::move(party));

        starter->PrepareScriptedPrivateInstance(AbyssMapId, home, starterGuid, everyone, true);
        StartOptions options;
        options.game = Game::Abyss;
        options.mapId = AbyssMapId;
        options.maxPlayers = 1;
        options.joinRange = JoinRange;
        options.timeoutMs = PendingTimeoutMs;
        options.arrival = [](uint8 arrivalSlot)
        {
            Spot const spot = LobbySpot(arrivalSlot);
            return Position(spot.x, spot.y, spot.z, spot.o);
        };
        if (!RegisterStart(starter, options))
        {
            starter->ClearScriptedPrivateInstance();
            DropParty(starterGuid);
            return false;
        }

        for (Player* player : players)
            ChatHandler(player->GetSession()).SendSysMessage(Tag + "You have joined the A.B.Y.S.S. queue.");
        LOG_INFO("module", "{} starts A.B.Y.S.S. with {} player(s).", starter->GetName(), players.size());
        return true;
    }

    void SetField(uint32 style, uint32 pattern)
    {
        FieldStyle = style;
        FieldPattern = pattern;
    }

    void FollowStarter(Player* player)
    {
        if (!OrderCount.load(std::memory_order_relaxed) || !player->IsInWorld() || player->IsBeingTeleported())
            return;

        std::optional<FollowOrder> const order = TakeOrder(player->GetGUID());
        if (!order)
            return;

        player->PrepareScriptedPrivateInstance(AbyssMapId, order->traveller.home, order->owner, order->members, true);
        player->SetScriptedPrivateInstanceId(order->instanceId);
        Spot const spot = LobbySpot(order->traveller.slot);
        if (!player->TeleportTo(AbyssMapId, spot.x, spot.y, spot.z, spot.o))
            player->ClearScriptedPrivateInstance();
    }

    void StripOutsideAbyss(Player* player)
    {
        if (player->GetMapId() == AbyssMapId)
            return;

        ClearAuras(player);
        if (player->GetScriptedPrivateMapId() == AbyssMapId && !player->IsScriptedPrivateObserver())
            player->ClearScriptedPrivateInstance();
    }
}
