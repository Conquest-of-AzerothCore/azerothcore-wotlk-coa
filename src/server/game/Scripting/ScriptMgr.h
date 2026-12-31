/*
 * This file is part of the AzerothCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */

#ifndef SC_SCRIPTMGR_H
#define SC_SCRIPTMGR_H

#include "AchievementMgr.h"
#include "ArenaTeam.h"
#include "AuctionHouseMgr.h"
#include "Battleground.h"
#include "ChatCommand.h"
#include "Common.h"
#include "DBCStores.h"
#include "DynamicObject.h"
#include "GameEventMgr.h"
#include "Group.h"
#include "InstanceScript.h"
#include "LFGMgr.h"
#include "ObjectMgr.h"
#include "PetDefines.h"
#include "SharedDefines.h"
#include "Tuples.h"
#include "Weather.h"
#include "World.h"
#include <atomic>
#include <optional>

// Add support old api modules
#include "AllScriptsObjects.h"

class AuctionHouseObject;
class AuraScript;
class Battlefield;
class Battleground;
class BattlegroundMap;
class BattlegroundQueue;
class Channel;
class ChatHandler;
class Creature;
class CreatureAI;
class DynamicObject;
class GameObject;
class GameObjectAI;
class GridMap;
class Group;
class Guild;
class InstanceMap;
class InstanceScript;
class Item;
class Map;
class MotionTransport;
class Object;
class OutdoorPvP;
class Pet;
class Player;
class Quest;
class ScriptMgr;
class Spell;
class SpellCastTargets;
class SpellInfo;
class SpellScript;
class StaticTransport;
class Transport;
class Unit;
class Vehicle;
class WorldObject;
class WorldPacket;
class WorldSocket;
class CharacterCreateInfo;
class SpellScriptLoader;

struct AchievementCriteriaData;
struct AuctionEntry;
struct Mail;
struct Condition;
struct ConditionSourceInfo;
struct DungeonProgressionRequirements;
struct GroupQueueInfo;
struct ItemTemplate;
struct OutdoorPvPData;
struct TargetInfo;
struct SpellModifier;

namespace Acore::ChatCommands
{
    struct ChatCommandBuilder;
}

// Check out our guide on how to create new hooks in our wiki! https://www.azerothcore.org/wiki/hooks-script
/*
    TODO: Add more script type classes.

    SessionScript
    CollisionScript
    ArenaTeamScript

*/

class PlayerbotScript : public ScriptObject
{
protected:

    PlayerbotScript(char const* name);

public:
    bool IsDatabaseBound() const { return false; }

    [[nodiscard]] virtual bool OnPlayerbotCheckLFGQueue(lfg::Lfg5Guids const& /*guidsList*/) { return true; }
    virtual void OnPlayerbotCheckKillTask(Player* /*player*/, Unit* /*victim*/) { }
    virtual void OnPlayerbotCheckPetitionAccount(Player* /*player*/, bool& /*found*/) { }
    [[nodiscard]] virtual bool OnPlayerbotCheckUpdatesToSend(Player* /*player*/) { return true; }
    virtual void OnPlayerbotPacketSent(Player* /*player*/, WorldPacket const* /*packet*/) { }
    virtual void OnPlayerbotUpdate(uint32 /*diff*/) { }
    virtual void OnPlayerbotUpdateSessions(Player* /*player*/) { }
    virtual void OnPlayerbotLogout(Player* /*player*/) { }
    virtual void OnPlayerbotLogoutBots() { }
};

class ScriptMgr
{
    friend class ScriptObject;

private:
    ScriptMgr();
    virtual ~ScriptMgr();

public: /* Initialization */
    static ScriptMgr* instance();
    void Initialize();
    void LoadDatabase();
    void FillSpellSummary();
    void CheckIfScriptsInDatabaseExist();

    std::string_view ScriptsVersion() const { return "Integrated Azeroth Scripts"; }

    void IncreaseScriptCount() { ++_scriptCount; }
    void DecreaseScriptCount() { --_scriptCount; }
    [[nodiscard]] uint32 GetScriptCount() const { return _scriptCount; }

    typedef void(*ScriptLoaderCallbackType)();
    typedef void(*ModulesLoaderCallbackType)();

    /// Sets the script loader callback which is invoked to load scripts
    /// (Workaround for circular dependency game <-> scripts)
    void SetScriptLoader(ScriptLoaderCallbackType script_loader_callback)
    {
        _script_loader_callback = script_loader_callback;
    }

    /// Sets the modules loader callback which is invoked to load modules
    /// (Workaround for circular dependency game <-> modules)
    void SetModulesLoader(ModulesLoaderCallbackType script_loader_callback)
    {
        _modules_loader_callback = script_loader_callback;
    }

public: /* Unloading */
    void Unload();

public: /* SpellScriptLoader */
    void CreateSpellScripts(uint32 spellId, std::list<SpellScript*>& scriptVector);
    void CreateAuraScripts(uint32 spellId, std::list<AuraScript*>& scriptVector);
    void CreateSpellScriptLoaders(uint32 spellId, std::vector<std::pair<SpellScriptLoader*, std::multimap<uint32, uint32>::iterator>>& scriptVector);

public: /* ServerScript */
    void OnNetworkStart(Acore::Asio::IoContext& ioContext);
    void OnNetworkStop();
    void OnSocketOpen(std::shared_ptr<WorldSocket> const& socket);
    void OnSocketClose(std::shared_ptr<WorldSocket> const& socket);
    bool CanPacketReceiveEarly(WorldSession* session, WorldPacket const& packet);
    bool CanPacketReceive(WorldSession* session, WorldPacket const& packet);
    void OnPacketReceived(WorldSession* session, WorldPacket const& packet);
    bool CanPacketSend(WorldSession* session, WorldPacket const& packet);

public: /* WorldScript */
    void OnLoadCustomDatabaseTable();
    void OnOpenStateChange(bool open);
    void OnBeforeConfigLoad(bool reload);
    void OnAfterConfigLoad(bool reload);
    void OnBeforeFinalizePlayerWorldSession(uint32& cacheVersion);
    void OnMotdChange(std::string& newMotd, LocaleConstant& locale);
    void OnShutdownInitiate(ShutdownExitCode code, ShutdownMask mask);
    void OnShutdownCancel();
    void OnWorldUpdate(uint32 diff);
    void OnStartup();
    void OnShutdown();
    void OnBeforeWorldInitialized();
    void OnAfterUnloadAllMaps();

public: /* FormulaScript */
    void OnHonorCalculation(float& honor, uint8 level, float multiplier);
    void OnGrayLevelCalculation(uint8& grayLevel, uint8 playerLevel);
    void OnColorCodeCalculation(XPColorChar& color, uint8 playerLevel, uint8 mobLevel);
    void OnZeroDifferenceCalculation(uint8& diff, uint8 playerLevel);
    void OnBaseGainCalculation(uint32& gain, uint8 playerLevel, uint8 mobLevel, ContentLevels content);
    void OnGainCalculation(uint32& gain, Player* player, Unit* unit);
    void OnGroupRateCalculation(float& rate, uint32 count, bool isRaid);
    void OnAfterArenaRatingCalculation(Battleground* const bg, int32& winnerMatchmakerChange, int32& loserMatchmakerChange, int32& winnerChange, int32& loserChange);
    void OnBeforeUpdatingPersonalRating(int32& mod, uint32 type);

public: /* MapScript */
    void OnCreateMap(Map* map);
    void OnDestroyMap(Map* map);
    void OnLoadGridMap(Map* map, GridTerrainData* gmap, uint32 gx, uint32 gy);
    void OnUnloadGridMap(Map* map, GridTerrainData* gmap, uint32 gx, uint32 gy);
    void OnPlayerEnterMap(Map* map, Player* player);
    void OnPlayerLeaveMap(Map* map, Player* player);
    void OnMapUpdate(Map* map, uint32 diff);

public: /* InstanceMapScript */
    InstanceScript* CreateInstanceScript(InstanceMap* map);

public: /* ItemScript */
    bool OnQuestAccept(Player* player, Item* item, Quest const* quest);
    bool OnItemUse(Player* player, Item* item, SpellCastTargets const& targets);
    bool OnItemExpire(Player* player, ItemTemplate const* proto);
    bool OnItemRemove(Player* player, Item* item);
    bool OnCastItemCombatSpell(Player* player, Unit* victim, SpellInfo const* spellInfo, Item* item);
    void OnGossipSelect(Player* player, Item* item, uint32 sender, uint32 action);
    void OnGossipSelectCode(Player* player, Item* item, uint32 sender, uint32 action, char const* code);

public: /* CreatureScript */
    bool OnGossipHello(Player* player, Creature* creature);
    bool OnGossipSelect(Player* player, Creature* creature, uint32 sender, uint32 action);
    bool OnGossipSelectCode(Player* player, Creature* creature, uint32 sender, uint32 action, char const* code);
    bool OnQuestAccept(Player* player, Creature* creature, Quest const* quest);
    bool OnQuestSelect(Player* player, Creature* creature, Quest const* quest);
    bool OnQuestComplete(Player* player, Creature* creature, Quest const* quest);
    bool OnQuestReward(Player* player, Creature* creature, Quest const* quest, uint32 opt);
    uint32 GetDialogStatus(Player* player, Creature* creature);
    CreatureAI* GetCreatureAI(Creature* creature);
    void OnCreatureUpdate(Creature* creature, uint32 diff);
    void OnCreatureAddWorld(Creature* creature);
    void OnCreatureRemoveWorld(Creature* creature);
    void OnFfaPvpStateUpdate(Creature* creature, bool InPvp);

public: /* GameObjectScript */
    bool OnGossipHello(Player* player, GameObject* go);
    bool OnGossipSelect(Player* player, GameObject* go, uint32 sender, uint32 action);
    bool OnGossipSelectCode(Player* player, GameObject* go, uint32 sender, uint32 action, char const* code);
    bool OnQuestAccept(Player* player, GameObject* go, Quest const* quest);
    bool OnQuestReward(Player* player, GameObject* go, Quest const* quest, uint32 opt);
    uint32 GetDialogStatus(Player* player, GameObject* go);
    void OnGameObjectDestroyed(GameObject* go, Player* player);
    void OnGameObjectDamaged(GameObject* go, Player* player);
    void OnGameObjectModifyHealth(GameObject* go, Unit* attackerOrHealer, int32& change, SpellInfo const* spellInfo);
    void OnGameObjectLootStateChanged(GameObject* go, uint32 state, Unit* unit);
    void OnGameObjectStateChanged(GameObject* go, uint32 state);
    void OnGameObjectUpdate(GameObject* go, uint32 diff);
    GameObjectAI* GetGameObjectAI(GameObject* go);
    void OnGameObjectAddWorld(GameObject* go);
    void OnGameObjectRemoveWorld(GameObject* go);

public: /* AreaTriggerScript */
    bool OnAreaTrigger(Player* player, AreaTrigger const* trigger);

public: /* BattlegroundScript */
    Battleground* CreateBattleground(BattlegroundTypeId typeId);

public: /* OutdoorPvPScript */
    OutdoorPvP* CreateOutdoorPvP(OutdoorPvPData const* data);

public: /* CommandScript */
    std::vector<Acore::ChatCommands::ChatCommandBuilder> GetChatCommands();

public: /* WeatherScript */
    void OnWeatherChange(Weather* weather, WeatherState state, float grade);
    void OnWeatherUpdate(Weather* weather, uint32 diff);

public: /* AuctionHouseScript */
    void OnAuctionAdd(AuctionHouseObject* ah, AuctionEntry* entry);
    void OnAuctionRemove(AuctionHouseObject* ah, AuctionEntry* entry);
    void OnAuctionSuccessful(AuctionHouseObject* ah, AuctionEntry* entry);
    void OnAuctionExpire(AuctionHouseObject* ah, AuctionEntry* entry);
    void OnBeforeAuctionHouseMgrSendAuctionWonMail(AuctionHouseMgr* auctionHouseMgr, AuctionEntry* auction, Player* bidder, uint32& bidder_accId, bool& sendNotification, bool& updateAchievementCriteria, bool& sendMail);
    void OnBeforeAuctionHouseMgrSendAuctionSalePendingMail(AuctionHouseMgr* auctionHouseMgr, AuctionEntry* auction, Player* owner, uint32& owner_accId, bool& sendMail);
    void OnBeforeAuctionHouseMgrSendAuctionSuccessfulMail(AuctionHouseMgr* auctionHouseMgr, AuctionEntry* auction, Player* owner, uint32& owner_accId, uint32& profit, bool& sendNotification, bool& updateAchievementCriteria, bool& sendMail);
    void OnBeforeAuctionHouseMgrSendAuctionExpiredMail(AuctionHouseMgr* auctionHouseMgr, AuctionEntry* auction, Player* owner, uint32& owner_accId, bool& sendNotification, bool& sendMail);
    void OnBeforeAuctionHouseMgrSendAuctionOutbiddedMail(AuctionHouseMgr* auctionHouseMgr, AuctionEntry* auction, Player* oldBidder, uint32& oldBidder_accId, Player* newBidder, uint32& newPrice, bool& sendNotification, bool& sendMail);
    void OnBeforeAuctionHouseMgrSendAuctionCancelledToBidderMail(AuctionHouseMgr* auctionHouseMgr, AuctionEntry* auction, Player* bidder, uint32& bidder_accId, bool& sendMail);
    void OnBeforeAuctionHouseMgrUpdate();

public: /* ConditionScript */
    bool OnConditionCheck(Condition* condition, ConditionSourceInfo& sourceInfo);

public: /* VehicleScript */
    void OnInstall(Vehicle* veh);
    void OnUninstall(Vehicle* veh);
    void OnReset(Vehicle* veh);
    void OnInstallAccessory(Vehicle* veh, Creature* accessory);
    void OnAddPassenger(Vehicle* veh, Unit* passenger, int8 seatId);
    void OnRemovePassenger(Vehicle* veh, Unit* passenger);

public: /* DynamicObjectScript */
    void OnDynamicObjectUpdate(DynamicObject* dynobj, uint32 diff);

public: /* TransportScript */
    void OnAddPassenger(Transport* transport, Player* player);
    void OnAddCreaturePassenger(Transport* transport, Creature* creature);
    void OnRemovePassenger(Transport* transport, Player* player);
    void OnTransportUpdate(Transport* transport, uint32 diff);
    void OnRelocate(Transport* transport, uint32 waypointId, uint32 mapId, float x, float y, float z);

public: /* AchievementCriteriaScript */
    bool OnCriteriaCheck(uint32 scriptId, Player* source, Unit* target, uint32 criteria_id);

public: /* PlayerScript */
    void OnPlayerJustDied(Player* player);
    void OnPlayerCalculateTalentsPoints(Player const* player, uint32& talentPointsForLevel);
    void OnPlayerReleasedGhost(Player* player);
    void OnPlayerSendInitialPacketsBeforeAddToMap(Player* player, WorldPacket& data);
    void OnPlayerBeforeUpdate(Player* player, uint32 p_time);
    void OnPlayerAfterUpdate(Player* player, uint32 diff);
    void OnPlayerUpdate(Player* player, uint32 p_time);
    void OnPlayerPVPKill(Player* killer, Player* killed);
    void OnPlayerPVPFlagChange(Player* player, bool state);
    bool OnPlayerCanBePvPFlagged(Player* player);
    void OnPlayerCreatureKill(Player* killer, Creature* killed);
    void OnPlayerCreatureKilledByPet(Player* petOwner, Creature* killed);
    void OnPlayerKilledByCreature(Creature* killer, Player* killed);
    void OnPlayerLevelChanged(Player* player, uint8 oldLevel);
    void OnPlayerFreeTalentPointsChanged(Player* player, uint32 newPoints);
    void OnPlayerTalentsReset(Player* player, bool noCost);
    bool OnPlayerCanLearnTalent(Player* player, TalentEntry const* talent, uint32 rank);
    void OnPlayerAfterSpecSlotChanged(Player* player, uint8 newSlot);
    void OnPlayerMoneyChanged(Player* player, int32& amount);
    void OnPlayerBeforeLootMoney(Player* player, Loot* loot);
    void OnPlayerBeforeSendLoot(Player* player, ObjectGuid lootGuid, Loot* loot);
    void OnPlayerGiveXP(Player* player, uint32& amount, Unit* victim, uint8 xpSource,
        double groupAverageLevel = 0.0);
    uint8 GetMaxAllowedLevel(Player* player);
    bool OnPlayerHasNoBonusExperience(Player* player);
    bool OnPlayerHoldsTankOrHealerRole(Player const* player);
    void OnPlayerHonorableKillingBlow(Player* killer, Player* victim, bool directPlayerKill);
    bool OnPlayerReputationChange(Player* player, uint32 factionID, int32& standing, bool incremental);
    void OnPlayerReputationRankChange(Player* player, uint32 factionID, ReputationRank newRank, ReputationRank oldRank, bool increased);
    void OnPlayerGiveReputation(Player* player, int32 factionID, float& amount, ReputationSource repSource);
    void OnPlayerLearnSpell(Player* player, uint32 spellID);
    void OnPlayerForgotSpell(Player* player, uint32 spellID);
    void OnPlayerDuelRequest(Player* target, Player* challenger);
    void OnPlayerDuelStart(Player* player1, Player* player2);
    void OnPlayerDuelEnd(Player* winner, Player* loser, DuelCompleteType type);
    void OnPlayerBeforeSendChatMessage(Player* player, uint32& type, uint32& lang, std::string& msg);
    void OnPlayerEmote(Player* player, uint32 emote);
    void OnPlayerTextEmote(Player* player, uint32 textEmote, uint32 emoteNum, ObjectGuid guid);
    void OnPlayerSpellCast(Player* player, Spell* spell, bool skipCheck);
    void OnPlayerLogin(Player* player);
    void OnPlayerLoadFromDB(Player* player);
    void OnPlayerBeforeLogout(Player* player);
    void OnPlayerLogout(Player* player);
    void OnPlayerCreate(Player* player);
    bool OnPlayerCreateInitialItems(Player* player, bool& handled);
    void OnPlayerSave(Player* player);
    void OnPlayerSaveInventory(Player* player, CharacterDatabaseTransaction trans);
    void OnPlayerNormalizeActionButtonSpell(Player* player, uint32& action, bool loading);
    void OnPlayerTemporarySpellReplacementNotice(Player* player, uint32 previous, uint32 replacement, bool sent);
    void OnPlayerTemporarySpellLearnNotice(Player* player, uint32 spellId, bool sent);
    void OnPlayerTemporarySpellRemoveNotice(Player* player, uint32 spellId, bool sent);
    void OnPlayerSpellChargeConsumed(Player* player, SpellInfo const* spellInfo, Spell* spell, uint32 recoveryMs, uint64 nowEpochMs);
    void OnPlayerSendSpellChargeStates(Player const* player);
    void OnPlayerSpellCooldownCalculated(Player* player, SpellInfo const* spellInfo, Spell* spell, uint32 recoveryMs);
    void OnPlayerDelete(ObjectGuid guid, uint32 accountId);
    void OnPlayerFailedDelete(ObjectGuid guid, uint32 accountId);
    void OnPlayerBindToInstance(Player* player, Difficulty difficulty, uint32 mapid, bool permanent);
    void OnPlayerUpdateZone(Player* player, uint32 newZone, uint32 newArea);
    void OnPlayerUpdateArea(Player* player, uint32 oldArea, uint32 newArea);
    bool OnPlayerBeforeTeleport(Player* player, uint32 mapid, float x, float y, float z, float orientation, uint32 options, Unit* target);
    void OnPlayerUpdateFaction(Player* player);
    void OnPlayerAddToBattleground(Player* player, Battleground* bg);
    void OnPlayerQueueRandomDungeon(Player* player, uint32 & rDungeonId);
    void OnPlayerRemoveFromBattleground(Player* player, Battleground* bg);
    void OnPlayerAchievementComplete(Player* player, AchievementEntry const* achievement);
    bool OnPlayerBeforeAchievementComplete(Player* player, AchievementEntry const* achievement);
    void OnPlayerCriteriaProgress(Player* player, AchievementCriteriaEntry const* criteria);
    bool OnPlayerBeforeCriteriaProgress(Player* player, AchievementCriteriaEntry const* criteria);
    void OnPlayerAchievementSave(CharacterDatabaseTransaction trans, Player* player, uint32 achiId, CompletedAchievementData achiData);
    void OnPlayerCriteriaSave(CharacterDatabaseTransaction trans, Player* player, uint32 critId, CriteriaProgress criteriaData);
    void OnPlayerGossipSelect(Player* player, uint32 menu_id, uint32 sender, uint32 action);
    void OnPlayerGossipSelectCode(Player* player, uint32 menu_id, uint32 sender, uint32 action, char const* code);
    void OnPlayerBeingCharmed(Player* player, Unit* charmer, uint32 oldFactionId, uint32 newFactionId);
    void OnPlayerAfterSetVisibleItemSlot(Player* player, uint8 slot, Item* item);
    void OnPlayerAfterMoveItemFromInventory(Player* player, Item* it, uint8 bag, uint8 slot, bool update);
    void OnPlayerEquip(Player* player, Item* it, uint8 bag, uint8 slot, bool update);
    void OnPlayerUnequip(Player* player, Item* it);
    void OnPlayerJoinBG(Player* player);
    void OnPlayerJoinArena(Player* player);
    void OnPlayerGetMaxPersonalArenaRatingRequirement(Player const* player, uint32 minSlot, uint32& maxArenaRating) const;
    void OnPlayerLootItem(Player* player, Item* item, uint32 count, ObjectGuid lootguid);
    void OnPlayerBeforeFillQuestLootItem(Player* player, LootItem& item);
    void OnPlayerStoreNewItem(Player* player, Item* item, uint32 count);
    void OnPlayerCreateItem(Player* player, Item* item, uint32 count);
    void OnPlayerQuestRewardItem(Player* player, Item* item, uint32 count);
    bool OnPlayerCanPlaceAuctionBid(Player* player, AuctionEntry* auction);
    void OnPlayerGroupRollRewardItem(Player* player, Item* item, uint32 count, RollVote voteType, Roll* roll);
    bool OnPlayerBeforeOpenItem(Player* player, Item* item);
    bool OnPlayerBeforeQuestComplete(Player* player, uint32 quest_id);
    void OnPlayerQuestComputeXP(Player* player, Quest const* quest, uint32& xpValue);
    void OnPlayerBeforeDurabilityRepair(Player* player, ObjectGuid npcGUID, ObjectGuid itemGUID, float& discountMod, uint8 guildBank);
    bool OnPlayerBankerActivate(Player* player, ObjectGuid banker);
    void OnPlayerBeforeBuyItemFromVendor(Player* player, ObjectGuid vendorguid, uint32 vendorslot, uint32& item, uint8 count, uint8 bag, uint8 slot);
    void OnPlayerBeforeStoreOrEquipNewItem(Player* player, uint32 vendorslot, uint32& item, uint8 count, uint8 bag, uint8 slot, ItemTemplate const* pProto, Creature* pVendor, VendorItem const* crItem, bool bStore);
    void OnPlayerAfterStoreOrEquipNewItem(Player* player, uint32 vendorslot, Item* item, uint8 count, uint8 bag, uint8 slot, ItemTemplate const* pProto, Creature* pVendor, VendorItem const* crItem, bool bStore);
    void OnPlayerAfterUpdateMaxPower(Player* player, Powers& power, float& value);
    void OnPlayerAfterUpdateMaxHealth(Player* player, float& value);
    void OnPlayerBeforeUpdateAttackPowerAndDamage(Player* player, float& level, float& val2, bool ranged);
    void OnPlayerAfterUpdateAttackPowerAndDamage(Player* player, float& level, float& base_attPower, float& attPowerMod, float& attPowerMultiplier, bool ranged);
    void OnPlayerBeforeInitTalentForLevel(Player* player, uint8& level, uint32& talentPointsForLevel);
    void OnPlayerFirstLogin(Player* player);
    void OnPlayerSetMaxLevel(Player* player, uint32& maxPlayerLevel);
    void OnPlayerCompleteQuest(Player* player, Quest const* quest);
    void OnPlayerBattlegroundDesertion(Player* player, BattlegroundDesertionType const desertionType);
    bool OnPlayerCanJoinInBattlegroundQueue(Player* player, ObjectGuid BattlemasterGuid, BattlegroundTypeId BGTypeID, uint8 joinAsGroup, GroupJoinBattlegroundResult& err);
    bool OnPlayerShouldBeRewardedWithMoneyInsteadOfExp(Player* player);
    void OnPlayerBeforeTempSummonInitStats(Player* player, TempSummon* tempSummon, uint32& duration);
    void OnPlayerBeforeGuardianInitStatsForLevel(Player* player, Guardian* guardian, CreatureTemplate const* cinfo, PetType& petType);
    void OnPlayerAfterGuardianInitStatsForLevel(Player* player, Guardian* guardian);
    void OnPlayerBeforeLoadPetFromDB(Player* player, uint32& petentry, uint32& petnumber, bool& current, bool& forceLoadFromDB);
    bool OnPlayerCanJoinInArenaQueue(Player* player, ObjectGuid BattlemasterGuid, uint8 arenaslot, BattlegroundTypeId BGTypeID, uint8 joinAsGroup, uint8 IsRated, GroupJoinBattlegroundResult& err);
    bool OnPlayerCanBattleFieldPort(Player* player, uint8 arenaType, BattlegroundTypeId BGTypeID, uint8 action);
    bool OnPlayerCanGroupInvite(Player* player, std::string& membername);
    bool OnPlayerCanGroupAccept(Player* player, Group* group);
    bool OnPlayerCanSellItem(Player* player, Item* item, Creature* creature);
    bool OnPlayerCanSendMail(Player* player, ObjectGuid receiverGuid, ObjectGuid mailbox, std::string& subject, std::string& body, uint32 money, uint32 COD, Item* item);
    bool OnPlayerCanTakeMailItem(Player* player, Item* item);
    bool OnPlayerCanTakeMailMoney(Player* player, uint32 money);
    void OnPlayerPetitionBuy(Player* player, Creature* creature, uint32& charterid, uint32& cost, uint32& type);
    void OnPlayerPetitionShowList(Player* player, Creature* creature, uint32& CharterEntry, uint32& CharterDispayID, uint32& CharterCost);
    void OnPlayerRewardKillRewarder(Player* player, KillRewarder* rewarder, bool isDungeon, float& rate);
    bool OnPlayerCanGiveMailRewardAtGiveLevel(Player* player, uint8 level);
    void OnPlayerDeleteFromDB(CharacterDatabaseTransaction trans, uint32 guid);
    bool OnPlayerCanRepopAtGraveyard(Player* player);
    std::optional<bool> OnPlayerIsClass(Player const* player, Classes playerClass, ClassContext context);
    void OnPlayerGetMaxSkillValue(Player* player, uint32 skill, int32& result, bool IsPure);
    bool OnPlayerHasActivePowerType(Player const* player, Powers power);
    void OnPlayerUpdateGatheringSkill(Player* player, uint32 skillId, uint32 currentLevel, uint32 gray, uint32 green, uint32 yellow, uint32& gain);
    void OnPlayerUpdateCraftingSkill(Player* player, SkillLineAbilityEntry const* skill, uint32 currentLevel, uint32& gain);
    bool OnPlayerUpdateFishingSkill(Player* player, int32 skill, int32 zone_skill, int32 chance, int32 roll);
    void OnPlayerOpenWaterFishingCatch(Player* player, GameObject* bobber, int32 zone_skill);
    bool OnPlayerCanAreaExploreAndOutdoor(Player* player);
    void OnPlayerVictimRewardBefore(Player* player, Player* victim, uint32& killer_title, int32& victim_rank);
    void OnPlayerVictimRewardAfter(Player* player, Player* victim, uint32& killer_title, int32& victim_rank, float& honor_f);
    void OnPlayerCustomScalingStatValueBefore(Player* player, ItemTemplate const* proto, uint8 slot, bool apply, uint32& CustomScalingStatValue);
    void OnPlayerCustomScalingStatValue(Player* player, ItemTemplate const* proto, uint32& statType, int32& val, uint8 itemProtoStatNumber, uint32 ScalingStatValue, ScalingStatValuesEntry const* ssv);
    void OnPlayerApplyItemModsBefore(Player* player, uint8 slot, bool apply, uint8 itemProtoStatNumber, uint32 statType, int32& val);
    void OnPlayerAfterApplyItemMods(Player* player, Item* item, uint8 slot, bool apply);
    void OnPlayerAfterApplyEnchantment(Player* player, Item* item, EnchantmentSlot slot, bool apply);
    void OnPlayerApplyEnchantmentItemModsBefore(Player* player, Item* item, EnchantmentSlot slot, bool apply, uint32 enchant_spell_id, uint32& enchant_amount);
    void OnPlayerApplyWeaponDamage(Player* player, uint8 slot, ItemTemplate const* proto, float& minDamage, float& maxDamage, uint8 damageIndex);
    bool OnPlayerCanArmorDamageModifier(Player* player);
    void OnPlayerGetFeralApBonus(Player* player, int32& feral_bonus, int32 dpsMod, ItemTemplate const* proto, ScalingStatValuesEntry const* ssv);
    bool OnPlayerCanApplyWeaponDependentAuraDamageMod(Player* player, Item* item, WeaponAttackType attackType, AuraEffect const* aura, bool apply);
    bool OnPlayerCanApplyEquipSpell(Player* player, SpellInfo const* spellInfo, Item* item, bool apply, bool form_change);
    bool OnPlayerCanApplyEquipSpellsItemSet(Player* player, ItemSetEffect* eff);
    bool OnPlayerCanCastItemCombatSpell(Player* player, Unit* target, WeaponAttackType attType, uint32 procVictim, uint32 procEx, Item* item, ItemTemplate const* proto);
    bool OnPlayerCanCastItemUseSpell(Player* player, Item* item, SpellCastTargets const& targets, uint8 cast_count, uint32 glyphIndex);
    void OnPlayerApplyAmmoBonuses(Player* player, ItemTemplate const* proto, float& currentAmmoDPS);
    void OnPlayerGetAmmoDisplay(Player* player, SpellInfo const* spellInfo, uint32& displayId, uint32& inventoryType);
    void OnPlayerGetShapeshiftModel(Player* player, uint8 form, uint32 spellId, uint32& modelId);
    void OnPlayerGetNameQueryRace(Player* player, uint8& race);
    bool OnPlayerCanEquipItem(Player* player, uint8 slot, uint16& dest, Item* pItem, bool swap, bool not_loading);
    bool OnPlayerCanUnequipItem(Player* player, uint16 pos, bool swap);
    bool OnPlayerCanUseItem(Player* player, ItemTemplate const* proto, InventoryResult& result);
    bool OnPlayerCanSaveEquipNewItem(Player* player, Item* item, uint16 pos, bool update);
    bool OnPlayerCanApplyEnchantment(Player* player, Item* item, EnchantmentSlot slot, bool apply, bool apply_dur, bool ignore_condition);
    void OnPlayerGetQuestRate(Player* player, float& result);
    bool OnPlayerPassedQuestKilledMonsterCredit(Player* player, Quest const* qinfo, uint32 entry, uint32 real_entry, ObjectGuid guid);
    bool OnPlayerCheckItemInSlotAtLoadInventory(Player* player, Item* item, uint8 slot, uint8& err, uint16& dest);
    bool OnPlayerNotAvoidSatisfy(Player* player, DungeonProgressionRequirements const* ar, uint32 target_map, bool report); // Wahts that?
    bool OnPlayerNotVisibleGloballyFor(Player* player, Player const* u);
    void OnPlayerGetArenaPersonalRating(Player* player, uint8 slot, uint32& result);
    void OnPlayerFfaPvpStateUpdate(Player* player, bool result);
    void OnPlayerGetArenaTeamId(Player* player, uint8 slot, uint32& result);
    void OnPlayerIsFFAPvP(Player* player, bool& result);
    void OnPlayerIsPvP(Player* player, bool& result);
    void OnPlayerGetMaxSkillValueForLevel(Player* player, uint16& result);
    bool OnPlayerNotSetArenaTeamInfoField(Player* player, uint8 slot, ArenaTeamInfoType type, uint32 value);
    bool OnPlayerCanJoinLfg(Player* player, uint8 roles, lfg::LfgDungeonSet& dungeons, std::string const& comment);
    bool OnPlayerCanLfgTeleport(Player* player);
    bool OnPlayerCanEnterMap(Player* player, MapEntry const* entry, InstanceTemplate const* instance, MapDifficulty const* mapDiff, bool loginCheck);
    bool OnPlayerCanInitTrade(Player* player, Player* target);
    bool OnPlayerCanSetTradeItem(Player* player, Item* tradedItem, uint8 tradeSlot);
    void OnPlayerSetServerSideVisibility(Player* player, ServerSideVisibilityType& type, AccountTypes& sec);
    void OnPlayerSetServerSideVisibilityDetect(Player* player, ServerSideVisibilityType& type, AccountTypes& sec);
    void OnPlayerResurrect(Player* player, float restore_percent, bool& applySickness);
    void OnPlayerBeforeChooseGraveyard(Player* player, TeamId teamId, bool nearCorpse, uint32& graveyardOverride);
    bool OnPlayerCanUseChat(Player* player, uint32 type, uint32 language, std::string& msg);
    bool OnPlayerCanUseChat(Player* player, uint32 type, uint32 language, std::string& msg, Player* receiver);
    bool OnPlayerCanUseChat(Player* player, uint32 type, uint32 language, std::string& msg, Group* group);
    bool OnPlayerCanUseChat(Player* player, uint32 type, uint32 language, std::string& msg, Guild* guild);
    bool OnPlayerCanUseChat(Player* player, uint32 type, uint32 language, std::string& msg, Channel* channel);
    void OnPlayerAfterChat(Player* player, uint32 type, uint32 language, std::string const& msg);
    void OnPlayerAfterChat(Player* player, uint32 type, uint32 language, std::string const& msg, Player* receiver);
    void OnPlayerAfterChat(Player* player, uint32 type, uint32 language, std::string const& msg, Group* group);
    void OnPlayerAfterChat(Player* player, uint32 type, uint32 language, std::string const& msg, Guild* guild);
    void OnPlayerAfterChat(Player* player, uint32 type, uint32 language, std::string const& msg, Channel* channel);
    void OnPlayerAfterSendMail(Player* player, ObjectGuid receiverGuid, uint32 receiverAccount, std::string const& receiverName, uint32 mailId,
        std::string const& subject, std::string const& body);
    void OnPlayerLearnTalents(Player* player, uint32 talentId, uint32 talentRank, uint32 spellid);
    void OnPlayerEnterCombat(Player* player, Unit* enemy);
    void OnPlayerLeaveCombat(Player* player);
    void OnPlayerQuestAbandon(Player* player, uint32 questId);
    void OnPlayerQuestAccept(Player* player, Quest const* quest);
    bool OnPlayerCanSendErrorAlreadyLooted(Player* player);
    void OnPlayerAfterCreatureLoot(Player* player);
    void OnPlayerAfterCreatureLootMoney(Player* player);
    bool OnPlayerCanFlyInZone(Player* player, uint32 mapId, uint32 zoneId, SpellInfo const* bySpell);
    bool OnPlayerCanUpdateSkill(Player* player, uint32 skillId);
    void OnPlayerBeforeUpdateSkill(Player* player, uint32 skill_id, uint32& value, uint32 max, uint32 step);
    void OnPlayerUpdateSkill(Player* player, uint32 skillId, uint32 value, uint32 max, uint32 step, uint32 newValue);
    void OnPlayerSetSkill(Player* player, uint32 skillId, uint32 value, uint32 max, uint32 step, uint32 newValue);
    bool OnPlayerCanResurrect(Player* player);
    bool OnPlayerCanEnterManastorm(Player* player);
    bool OnPlayerCanReleaseSpirit(Player* player);
    void OnPlayerBankWithdraw(Player* player, uint8 kind);
    bool OnPlayerEnvironmentalDamage(Player* player, uint32 type, uint32 damage);
    void OnPlayerModifyEnvironmentalDamage(Player* player, uint32 type, uint32& damage, uint32& absorb);
    bool OnPlayerBreathInverted(Player* player);
    bool OnPlayerCanGiveLevel(Player* player, uint8 newLevel);
    bool OnPlayerCanRegenerate(Player* player, int32 power);
    bool OnPlayerCanEnergize(Player* player, int32 power);
    void OnPlayerSendListInventory(Player* player, ObjectGuid vendorGuid, uint32& vendorEntry);
    void OnPlayerGetReputationPriceDiscount(Player const* player, Creature const* creature, float& discount);
    void OnPlayerGetReputationPriceDiscount(Player const* player, FactionTemplateEntry const* factionTemplate, float& discount);
    void OnPlayerLearnTaxiNode(Player const* player, uint32 nodeId);
    void OnPlayerBeforeGetLevelForXPGain(Player const* player, uint8& level);
    void OnPlayerLearnPetTalent(Player* player, Pet* pet, uint32 spellId);
    void OnPlayerLearnTrainerSpell(Player* player, Creature* trainer, uint32 spellId);
    void OnPlayerTakeMailItem(Player* player, Mail const* mail, uint32 itemEntry);
    void OnPlayerAfterDestroyItem(Player* player, uint32 itemEntry, ObjectGuid::LowType itemGuid, uint32 count);
    void OnPlayerAfterSellItem(Player* player, uint32 itemEntry, ObjectGuid::LowType itemGuid, uint32 count, uint32 money, Creature* vendor);
    void OnPlayerAfterBuyBackItem(Player* player, uint32 itemEntry, ObjectGuid::LowType itemGuid, uint32 count, uint32 price, Creature* vendor);
    void OnPlayerAfterPlaceAuctionBid(Player* player, AuctionEntry const* auction, uint32 paid, bool buyout, CharacterDatabaseTransaction trans);
    void OnPlayerAfterTakeMailItem(Player* player, Mail const* mail, uint32 itemEntry, ObjectGuid::LowType itemGuid, uint32 count, CharacterDatabaseTransaction trans);
    void OnPlayerAfterTakeMailMoney(Player* player, Mail const* mail, uint32 money, CharacterDatabaseTransaction trans);
    void OnPlayerAfterTradeItem(Player* receiver, Player* giver, uint32 itemEntry, ObjectGuid::LowType itemGuid, uint32 count);
    void OnPlayerAfterTradeMoney(Player* receiver, Player* giver, uint32 money);
    bool OnPlayerCanTakeQuest(Player const* player, Quest const* quest);
    bool OnPlayerCanRewardQuest(Player const* player, Quest const* quest);
    bool OnPlayerCanRepeatDailyQuest(Player const* player, Quest const* quest);
    bool OnPlayerQuestGiverChooseReward(Player* player, Object* questGiver, Quest const* quest, uint32 reward);
    bool OnPlayerRefreshQuestGiver(Player* player, Object* questGiver, Quest const* quest);
    void OnPlayerCoAProgress(Player* player, CoAProgressEvent event, uint32 value);
    void OnPlayerCoAPrestige(Player* player, CharacterDatabaseTransaction trans);
    void OnPlayerCoAPrestigeSaved(Player* player);
    void OnPlayerMasterLootItem(Player* player, Item* item, uint32 count, ObjectGuid lootguid);
    std::optional<uint32> OnPlayerGetGameModeMask(Player const* player);
    void OnPlayerCreatureCredit(Player* player, uint32 entry, Creature* creature);

    // Anti cheat
    void AnticheatSetCanFlybyServer(Player* player, bool apply);
    void AnticheatSetUnderACKmount(Player* player);
    void AnticheatSetRootACKUpd(Player* player);
    void AnticheatUpdateMovementInfo(Player* player, MovementInfo const& movementInfo);
    void AnticheatSetJumpingbyOpcode(Player* player, bool jump);
    bool AnticheatHandleDoubleJump(Player* player, Unit* mover);
    bool AnticheatCheckMovementInfo(Player* player, MovementInfo const& movementInfo, Unit* mover, bool jump);

public: /* AccountScript */
    void OnAccountLogin(uint32 accountId);
    void OnBeforeAccountDelete(uint32 accountId);
    void OnLastIpUpdate(uint32 accountId, std::string ip);
    void OnFailedAccountLogin(uint32 accountId);
    void OnEmailChange(uint32 accountId);
    void OnFailedEmailChange(uint32 accountId);
    void OnPasswordChange(uint32 accountId);
    void OnFailedPasswordChange(uint32 accountId);
    bool CanAccountCreateCharacter(uint32 accountId, uint8 charRace, uint8 charClass);

public: /* GuildScript */
    void OnGuildAddMember(Guild* guild, Player* player, uint8& plRank);
    void OnGuildRemoveMember(Guild* guild, Player* player, bool isDisbanding, bool isKicked);
    void OnGuildMOTDChanged(Guild* guild, std::string const& newMotd);
    void OnGuildInfoChanged(Guild* guild, std::string const& newInfo);
    void OnGuildCreate(Guild* guild, Player* leader, std::string const& name);
    void OnGuildDisband(Guild* guild);
    void OnGuildMemberWitdrawMoney(Guild* guild, Player* player, uint32& amount, bool isRepair);
    void OnGuildMemberDepositMoney(Guild* guild, Player* player, uint32& amount);
    void OnGuildItemMove(Guild* guild, Player* player, Item* pItem, bool isSrcBank, uint8 srcContainer, uint8 srcSlotId,
                         bool isDestBank, uint8 destContainer, uint8 destSlotId);
    void OnGuildEvent(Guild* guild, uint8 eventType, ObjectGuid::LowType playerGuid1, ObjectGuid::LowType playerGuid2, uint8 newRank);
    void OnGuildBankEvent(Guild* guild, uint8 eventType, uint8 tabId, ObjectGuid::LowType playerGuid, uint32 itemOrMoney, uint16 itemStackCount, uint8 destTabId);
    bool CanGuildSendBankList(Guild const* guild, WorldSession* session, uint8 tabId, bool sendAllSlots);

public: /* GroupScript */
    void OnGroupAddMember(Group* group, ObjectGuid guid);
    void OnGroupInviteMember(Group* group, ObjectGuid guid);
    void OnGroupRemoveMember(Group* group, ObjectGuid guid, RemoveMethod method, ObjectGuid kicker, char const* reason);
    void OnGroupChangeLeader(Group* group, ObjectGuid newLeaderGuid, ObjectGuid oldLeaderGuid);
    void OnGroupDisband(Group* group);
    bool CanGroupJoinBattlegroundQueue(Group const* group, Player* member, Battleground const* bgTemplate, uint32 MinPlayerCount, bool isRated, uint32 arenaSlot);
    void OnCreate(Group* group, Player* leader);
    void OnGroupLootRollStart(Group* group, Roll const& roll, Loot const& loot, LootItem const& item);

public: /* GlobalScript */
    void OnGlobalItemDelFromDB(CharacterDatabaseTransaction trans, ObjectGuid::LowType itemGuid);
    void OnGlobalMirrorImageDisplayItem(Item const* item, uint32& display);
    void OnBeforeUpdateArenaPoints(ArenaTeam* at, std::map<ObjectGuid, uint32>& ap);
    void OnAfterRefCount(Player const* player, Loot& loot, bool canRate, uint16 lootMode, LootStoreItem* LootStoreItem, uint32& maxcount, LootStore const& store);
    void OnAfterCalculateLootGroupAmount(Player const* player, Loot& loot, uint16 lootMode, uint32& groupAmount, LootStore const& store);
    void OnBeforeDropAddItem(Player const* player, Loot& loot, bool canRate, uint16 lootMode, LootStoreItem* LootStoreItem, LootStore const& store);
    bool OnItemRoll(Player const* player, LootStoreItem const* LootStoreItem, float& chance, Loot& loot, LootStore const& store);
    bool OnBeforeLootEqualChanced(Player const* player, LootStoreItemList EqualChanced, Loot& loot, LootStore const& store);
    void OnInitializeLockedDungeons(Player* player, uint8& level, uint32& lockData, lfg::LFGDungeonData const* dungeon);
    void OnAfterInitializeLockedDungeons(Player* player);
    void OnAfterUpdateEncounterState(Map* map, EncounterCreditType type, uint32 creditEntry, Unit* source, Difficulty difficulty_fixed, DungeonEncounterList const* encounters, uint32 dungeonCompleted, bool updated);
    void OnBeforeWorldObjectSetPhaseMask(WorldObject const* worldObject, uint32& oldPhaseMask, uint32& newPhaseMask, bool& useCombinedPhases, bool& update);
    bool OnIsAffectedBySpellModCheck(SpellInfo const* affectSpell, SpellInfo const* checkSpell, SpellModifier const* mod);
    void OnSpellModFamilyMask(SpellInfo const* affectSpell, SpellInfo const* checkSpell,
        SpellModifier const* mod, bool& affected);
    bool OnSpellHealingBonusTakenNegativeModifiers(Unit const* target, Unit const* caster, SpellInfo const* spellInfo, float& val);
    void OnLoadSpellCustomAttr(SpellInfo* spell);
    bool OnAllowedForPlayerLootCheck(Player const* player, ObjectGuid source);
    bool OnAllowedToLootContainerCheck(Player const* player, ObjectGuid source);
    void OnInstanceIdRemoved(uint32 instanceId);
    void OnBeforeSetBossState(uint32 id, EncounterState newState, EncounterState oldState, Map* instance);
    void AfterInstanceGameObjectCreate(Map* instance, GameObject* go);

public: /* Scheduled scripts */
    uint32 IncreaseScheduledScriptsCount() { return ++_scheduledScripts; }
    uint32 DecreaseScheduledScriptCount() { return --_scheduledScripts; }
    uint32 DecreaseScheduledScriptCount(std::size_t count) { return _scheduledScripts -= count; }
    bool IsScriptScheduled() const { return _scheduledScripts > 0; }

public: /* UnitScript */
    void OnHeal(Unit* healer, Unit* reciever, uint32& gain);
    void OnDamage(Unit* attacker, Unit* victim, uint32& damage);
    void OnBlock(Unit* victim, Unit* attacker);
    void OnPeriodicDamageResult(Unit* target, Unit* attacker, uint32 damage, SpellInfo const* spellInfo);
    void ModifyPeriodicDamageAurasTick(Unit* target, Unit* attacker, uint32& damage, SpellInfo const* spellInfo);
    void ModifyMeleeDamage(Unit* target, Unit* attacker, uint32& damage);
    void ModifyMeleeDamageRange(Unit* target, Unit* attacker, float& minDamage, float& maxDamage);
    void ModifySpellBlockChance(Unit const* attacker, Unit const* victim,
        SpellInfo const* spellInfo, float& blockChance);
    void OnUnitUpdateRunSpeed(Unit* unit, int32& mainSpeedMod, float& stackBonus, float& nonStackBonus);
    void ModifyResolvedSpellDamage(class DamageInfo& damage);
    void ModifySpellDamageTaken(Unit* target, Unit* attacker, int32& damage, SpellInfo const* spellInfo);
    void ModifySpellEffectBaseValue(Unit const* caster, SpellInfo const* spellInfo,
        uint8 effectIndex, float& value);
    void ResolveSpellCast(Unit* caster, SpellInfo const*& spellInfo, AuraEffect const* triggeredByAura);
    void ModifyHealReceived(Unit* first, Unit* second, uint32& addHealth, SpellInfo const* spellInfo,
        Unit* recipient = nullptr);
    void OnBeforeHealAbsorb(HealInfo& healInfo);
    void OnHealResolved(HealInfo const& healInfo, uint32 restoredHealth);
    void OnAfterAuraEffectCalculateAmount(AuraEffect const* effect, Unit* caster, int32& amount);
    uint32 DealDamage(Unit* AttackerUnit, Unit* pVictim, uint32 damage, DamageEffectType damagetype,
                      std::optional<uint32>* scriptHealthLeechDamage = nullptr);
    void OnBeforeRollMeleeOutcomeAgainst(Unit const* attacker, Unit const* victim, WeaponAttackType attType, int32& attackerMaxSkillValueForLevel, int32& victimMaxSkillValueForLevel, int32& attackerWeaponSkill, int32& victimDefenseSkill, int32& crit_chance, int32& miss_chance, int32& dodge_chance, int32& parry_chance, int32& block_chance);
    void OnAuraApply(Unit* /*unit*/, Aura* /*aura*/);
    void OnAuraRemove(Unit* unit, AuraApplication* aurApp, AuraRemoveMode mode);
    void OnAuraStackAmountChange(Unit* unit, Aura* aura, uint8 oldStackAmount);
    void OnSendAuraUpdate(Unit* target, Player* receiver, AuraApplication const* application, bool remove);
    bool IfNormalReaction(Unit const* unit, Unit const* target, ReputationRank& repRank);
    bool CanUnitAttack(Unit const* attacker, Unit const* target, SpellInfo const* spell);
    bool CanUnitAssist(Unit const* assister, Unit const* target, SpellInfo const* spell);
    bool CanUnflaggedAreaSpellHitPlayer(Unit const* attacker, Unit const* target, SpellInfo const* spell);
    Unit* SpellMagnetTarget(Unit* attacker, Unit* victim, SpellInfo const* spell, bool& ignoreM2Los);
    bool CanSetPhaseMask(Unit const* unit, uint32 newPhaseMask, bool update);
    bool IsCustomBuildValuesUpdate(Unit const* unit, uint8 updateType, ByteBuffer& fieldBuffer, Player const* target, uint16 index);
    bool ShouldTrackValuesUpdatePosByIndex(Unit const* unit, uint8 updateType, uint16 index);
    void OnPatchValuesUpdate(Unit const* unit, ByteBuffer& valuesUpdateBuf, BuildValuesCachePosPointers& posPointers, Player* target);
    void OnUnitUpdate(Unit* unit, uint32 diff);
    void OnDisplayIdChange(Unit* unit, uint32 displayId);
    void OnUnitEnterEvadeMode(Unit* unit, uint8 why);
    void OnUnitEnterCombat(Unit* unit, Unit* victim);
    void OnUnitExitCombat(Unit* unit);
    void OnUnitDeath(Unit* unit, Unit* killer);
    void OnUnitSetShapeshiftForm(Unit* unit, uint8 form);
    void OnHealthChanged(Unit* unit);

public: /* MovementHandlerScript */
    void OnPlayerMove(Player* player, MovementInfo movementInfo, uint32 opcode);

public: /* AllCreatureScript */
    //listener function (OnAllCreatureUpdate) is called by OnCreatureUpdate
    //void OnAllCreatureUpdate(Creature* creature, uint32 diff);
    void OnBeforeCreatureSelectLevel(CreatureTemplate const* cinfo, Creature* creature, uint8& level);
    void OnCreatureSelectLevel(CreatureTemplate const* cinfo, Creature* creature);
    void OnCreatureSaveToDB(Creature* creature);

public: /* AllGameobjectScript */
    void OnGameObjectSaveToDB(GameObject* go);

public: /* AllMapScript */
    void OnBeforeCreateInstanceScript(InstanceMap* instanceMap, InstanceScript** instanceData, bool load, std::string data, uint32 completedEncounterMask);
    void OnDestroyInstance(MapInstanced* mapInstanced, Map* map);

public: /* CombatLogScript */
    void OnCombatLogDamage(Map* map, Unit const* source, ObjectGuid sourceGuid, Unit const* target, uint32 spellId,
        uint32 schoolMask, CombatLogDamageKind kind, uint32 amount, uint32 overkill, uint32 absorbed, uint32 resisted,
        uint32 blocked, bool crit);
    void OnCombatLogMiss(Map* map, Unit const* source, Unit const* target, uint32 spellId, bool isSpell,
        uint8 missInfo, uint32 absorbed);
    void OnCombatLogHeal(Map* map, Unit const* source, ObjectGuid sourceGuid, Unit const* target, uint32 spellId,
        bool isPeriodic, uint32 amount, uint32 overheal, uint32 absorbed, bool crit);
    void OnCombatLogAura(Map* map, Unit const* caster, ObjectGuid casterGuid, Unit const* target, uint32 spellId,
        CombatLogAuraOp op, uint16 stacks, bool isDebuff);
    void OnCombatLogCast(Map* map, Unit const* caster, Unit const* target, uint32 spellId, bool isGo);
    void OnCombatLogDispel(Map* map, Unit const* caster, Unit const* target, uint32 spellId, uint32 extraSpellId,
        CombatLogDispelOp op);
    void OnCombatLogEnergize(Map* map, Unit const* source, ObjectGuid sourceGuid, Unit const* target, uint32 spellId,
        uint8 powerType, uint32 amount);
    void OnCombatLogDeath(Map* map, Unit const* victim, Unit const* killer);
    void OnCombatLogEncounterState(Map* map, uint32 encounterId, uint32 bossEntry, char const* bossName, uint8 state);
    void OnCombatLogMythicPlusStart(Map* map, uint32 lfgId, uint32 level, std::vector<uint32> const& affixes,
        uint32 timeLimitMs, uint32 forcesReq);
    void OnCombatLogMythicPlusEnd(Map* map, bool completed, bool timed, uint32 elapsedMs, uint32 forces,
        uint32 forcesReq);
    void OnCombatLogAbsorb(Map* map, Unit const* shieldCaster, ObjectGuid shieldCasterGuid, Unit const* victim,
        uint32 shieldSpellId, uint32 absorbed, Unit const* attacker, ObjectGuid attackerGuid, uint32 attackSpellId);
    void OnCombatLogOpenWorldEncounterStart(Map* map, uint32 virtualMapId, Creature const* boss,
        float centerX, float centerY, float radius);
    void OnCombatLogOpenWorldEncounterEnd(Map* map, uint32 virtualMapId, Creature const* boss, bool kill);

public: /* BattlefieldScript */
    void OnBattlefieldPlayerEnterZone(Battlefield* bf, Player* player);
    void OnBattlefieldPlayerLeaveZone(Battlefield* bf, Player* player);
    void OnBattlefieldPlayerJoinWar(Battlefield* bf, Player* player);
    void OnBattlefieldPlayerLeaveWar(Battlefield* bf, Player* player);
    void OnBattlefieldBeforeInvitePlayerToWar(Battlefield* bf, Player* player);
    void OnBattlefieldWarEnd(Battlefield* bf, bool endByTimer);
    void OnBattlefieldPlayerKill(Battlefield* bf, Player* killer, Player* victim);

public: /* BGScript */
    void OnBattlegroundStart(Battleground* bg);
    void OnBattlegroundEndReward(Battleground* bg, Player* player, TeamId winnerTeamId);
    void OnBattlegroundUpdate(Battleground* bg, uint32 diff);
    void OnBattlegroundAddPlayer(Battleground* bg, Player* player);
    void OnBattlegroundBeforeAddPlayer(Battleground* bg, Player* player);
    void OnBattlegroundRemovePlayerAtLeave(Battleground* bg, Player* player);
    void OnQueueUpdate(BattlegroundQueue* queue, uint32 diff, BattlegroundTypeId bgTypeId, BattlegroundBracketId bracket_id, uint8 arenaType, bool isRated, uint32 arenaRating);
    bool OnQueueUpdateValidity(BattlegroundQueue* queue, uint32 diff, BattlegroundTypeId bgTypeId, BattlegroundBracketId bracket_id, uint8 arenaType, bool isRated, uint32 arenaRating);
    void OnAddGroup(BattlegroundQueue* queue, GroupQueueInfo* ginfo, uint32& index, Player* leader, Group* group, BattlegroundTypeId bgTypeId, PvPDifficultyEntry const* bracketEntry,
        uint8 arenaType, bool isRated, bool isPremade, uint32 arenaRating, uint32 matchmakerRating, uint32 arenaTeamId, uint32 opponentsArenaTeamId);
    bool CanFillPlayersToBG(BattlegroundQueue* queue, Battleground* bg, BattlegroundBracketId bracket_id);
    bool IsCheckNormalMatch(BattlegroundQueue* queue, Battleground* bgTemplate, BattlegroundBracketId bracket_id, uint32 minPlayers, uint32 maxPlayers);
    bool CanSendMessageBGQueue(BattlegroundQueue* queue, Player* leader, Battleground* bg, PvPDifficultyEntry const* bracketEntry);
    bool OnBeforeSendJoinMessageArenaQueue(BattlegroundQueue* queue, Player* leader, GroupQueueInfo* ginfo, PvPDifficultyEntry const* bracketEntry, bool isRated);
    bool OnBeforeSendExitMessageArenaQueue(BattlegroundQueue* queue, GroupQueueInfo* ginfo);
    void OnBattlegroundEnd(Battleground* bg, TeamId winnerTeamId);
    void OnBattlegroundDestroy(Battleground* bg);
    void OnBattlegroundCreate(Battleground* bg);
    void OnBattlegroundSetup(Battleground* bg);
    void OnBattlegroundUpdatePlayerScore(Battleground* bg, Player* player, uint32 type, uint32 value);
    void OnBattlegroundNodeCaptured(Battleground* bg, TeamId teamId);
    bool CanAddGroupToMatchingPool(BattlegroundQueue* queue, GroupQueueInfo* group, uint32 poolPlayerCount, Battleground* bg, BattlegroundBracketId bracketId);
    bool GetPlayerMatchmakingRating(ObjectGuid playerGuid, BattlegroundTypeId bgTypeId, float& outRating);

public: /* Arena Team Script */
    void OnGetSlotByType(const uint32 type, uint8& slot);
    void OnGetArenaPoints(ArenaTeam* at, float& points);
    void OnArenaTypeIDToQueueID(const BattlegroundTypeId bgTypeId, const uint8 arenaType, uint32& queueTypeID);
    void OnArenaQueueIdToArenaType(const BattlegroundQueueTypeId bgQueueTypeId, uint8& ArenaType);
    void OnSetArenaMaxPlayersPerTeam(const uint8 arenaType, uint32& maxPlayerPerTeam);

public: /* SpellSC */
    void OnCalcMaxDuration(Aura const* aura, int32& maxDuration);
    void OnSpellCheckCast(Spell* spell, bool strict, SpellCastResult& res);
    bool OnSpellFocusAnswered(Spell* spell);
    bool CanPrepare(Spell* spell, SpellCastTargets const* targets, AuraEffect const* triggeredByAura);
    bool CanIgnoreShapeshift(Spell const* spell);
    bool CanScalingEverything(Spell* spell);
    bool CanSelectSpecTalent(Spell* spell);
    void OnScaleAuraUnitAdd(Spell* spell, Unit* target, uint32 effectMask, bool checkIfValid, bool implicit, uint8 auraScaleMask, TargetInfo& targetInfo);
    void OnRemoveAuraScaleTargets(Spell* spell, TargetInfo& targetInfo, uint8 auraScaleMask, bool& needErase);
    void OnBeforeAuraRankForLevel(SpellInfo const* spellInfo, SpellInfo const* latestSpellInfo, uint8 level);
    void OnDummyEffect(WorldObject* caster, uint32 spellID, SpellEffIndex effIndex, GameObject* gameObjTarget);
    void OnDummyEffect(WorldObject* caster, uint32 spellID, SpellEffIndex effIndex, Creature* creatureTarget);
    void OnDummyEffect(WorldObject* caster, uint32 spellID, SpellEffIndex effIndex, Item* itemTarget);
    void OnSpellCastCancel(Spell* spell, Unit* caster, SpellInfo const* spellInfo, bool bySelf);
    void OnSpellCast(Spell* spell, Unit* caster, SpellInfo const* spellInfo, bool skipCheck);
    void OnSpellPrepare(Spell* spell, Unit* caster, SpellInfo const* spellInfo);
    void OnSpellBeforeEffects(Spell* spell, Unit* caster, SpellInfo const* spellInfo);
    void OnSpellCalculatedTarget(Spell* spell, Unit* target, TargetInfo& targetInfo);
    void OnSpellHitResult(Spell* spell, Unit* target, uint8 missInfo, uint32 damage,
        uint32 healing, bool critical);
    void OnSpellSuccessfulInterrupt(Spell* spell, Unit* target);
    void OnSpellInterruptDuration(Spell* spell, Unit* target, int32& duration);
    void OnSpellSuccessfulSteal(Spell* spell, Unit* target, uint32 count);
    void OnSpellSuccessfulDispel(Spell* spell, Unit* target, SpellEffIndex effect, uint32 count);
    void OnSpellCritChance(Spell* spell, Unit* target, float& chance);
    void OnGuardianSummoned(Spell* spell, TempSummon* summon);
    void OnSpellGlobalCooldown(Spell* spell, int32& duration);

public: /* GameEventScript */
    void OnGameEventStart(uint16 EventID);
    void OnGameEventStop(uint16 EventID);
    void OnGameEventCheck(uint16 EventID);

public: /* MailScript */
    void OnBeforeMailDraftSendMailTo(MailDraft* mailDraft, MailReceiver const& receiver, MailSender const& sender, MailCheckMask& checked, uint32& deliver_delay, uint32& custom_expiration, bool& deleteMailItemsFromDB, bool& sendMail);
    void OnAfterMailDraftAppendRows(MailDraft const* mailDraft, StagedMail const& staged, CharacterDatabaseTransaction trans);

public: /* AchievementScript */

    void SetRealmCompleted(AchievementEntry const* achievement);
    bool IsCompletedCriteria(AchievementMgr* mgr, AchievementCriteriaEntry const* achievementCriteria, AchievementEntry const* achievement, CriteriaProgress const* progress);
    bool IsRealmCompleted(AchievementGlobalMgr const* globalmgr, AchievementEntry const* achievement, std::chrono::system_clock::time_point completionTime);
    void OnBeforeCheckCriteria(AchievementMgr* mgr, AchievementCriteriaEntryList const* achievementCriteriaList);
    bool CanCheckCriteria(AchievementMgr* mgr, AchievementCriteriaEntry const* achievementCriteria);

public: /* PetScript */

    void OnInitStatsForLevel(Guardian* guardian, uint8 petlevel);
    void OnCalculateMaxTalentPointsForLevel(Pet* pet, uint8 level, uint8& points);
    bool CanUnlearnSpellSet(Pet* pet, uint32 level, uint32 spell);
    bool CanUnlearnSpellDefault(Pet* pet, SpellInfo const* spellInfo);
    bool CanResetTalents(Pet* pet);

public: /* ArenaScript */

    bool CanAddMember(ArenaTeam* team, ObjectGuid PlayerGuid);
    void OnGetPoints(ArenaTeam* team, uint32 memberRating, float& points);
    bool CanSaveToDB(ArenaTeam* team);
    bool OnBeforeArenaCheckWinConditions(Battleground* const bg);
    void OnArenaStart(Battleground* const bg);
    bool OnBeforeArenaTeamMemberUpdate(ArenaTeam* team, Player* player, bool won, uint32 opponentMatchmakerRating, int32 matchmakerChange);
    bool CanSaveArenaStatsForMember(ArenaTeam* team, ObjectGuid playerGuid);
    void OnGetStartPersonalRating(ArenaTeam* team, ObjectGuid playerGuid, uint32& personalRating);

public: /* MiscScript */

    void OnConstructObject(Object* origin);
    void OnDestructObject(Object* origin);
    void OnConstructPlayer(Player* origin);
    void OnDestructPlayer(Player* origin);
    void OnConstructGroup(Group* origin);
    void OnDestructGroup(Group* origin);
    void OnConstructInstanceSave(InstanceSave* origin);
    void OnDestructInstanceSave(InstanceSave* origin);
    void OnItemCreate(Item* item, ItemTemplate const* itemProto, Player const* owner);
    bool CanApplySoulboundFlag(Item* item, ItemTemplate const* proto);
    bool CanItemApplyEquipSpell(Player* player, Item* item);
    bool CanSendAuctionHello(WorldSession const* session, ObjectGuid guid, Creature* creature);
    void ValidateSpellAtCastSpell(Player* player, uint32& oldSpellId, uint32& spellId, uint8& castCount, uint8& castFlags);
    void OnPlayerSetPhase(AuraEffect const* auraEff, AuraApplication const* aurApp, uint8 mode, bool apply, uint32& newPhase);
    void ValidateSpellAtCastSpellResult(Player* player, Unit* mover, Spell* spell, uint32 oldSpellId, uint32 spellId);
    void OnAfterLootTemplateProcess(Loot* loot, LootTemplate const* tab, LootStore const& store, Player* lootOwner, bool personal, bool noEmptyError, uint16 lootMode);
    void OnInstanceSave(InstanceSave* instanceSave);
    void GetDialogStatus(Player* player, Object* questgiver);

public: /* CommandSC */

    void OnHandleDevCommand(Player* player, bool& enable);
    bool OnTryExecuteCommand(ChatHandler& handler, std::string_view cmdStr);
    bool OnBeforeIsInvokerVisible(std::string name, Acore::Impl::ChatCommands::CommandPermissions permissions, ChatHandler const& who);

public: /* DatabaseScript */

    bool OnModuleDatabasesLoading();
    void OnAfterDatabasesLoaded(uint32 updateFlags);
    void OnAfterDatabaseLoadCreatureTemplates(std::vector<CreatureTemplate*> creatureTemplateStore);
    void OnModuleDatabasesKeepAlive();
    void OnModuleDatabasesClosing();
    void OnDatabaseWarnAboutSyncQueries(bool apply);
    void OnDatabaseSelectIndexLogout(Player* player, uint32& statementIndex, uint32& statementParam);
    void OnDatabaseGetDBRevision(std::map<std::string, std::string>& revisions);

public: /* WorldObjectScript */

    void OnWorldObjectDestroy(WorldObject* object);
    void OnWorldObjectCreate(WorldObject* object);
    void OnWorldObjectSetMap(WorldObject* object, Map* map);
    void OnWorldObjectResetMap(WorldObject* object);
    void OnWorldObjectUpdate(WorldObject* object, uint32 diff);

public: /* PetScript */

    void OnPetAddToWorld(Pet* pet);

public: /* LootScript */

    void OnLootMoney(Player* player, uint32 gold);

public: /* PlayerbotScript */

    bool OnPlayerbotCheckLFGQueue(lfg::Lfg5Guids const& guidsList);
    void OnPlayerbotCheckKillTask(Player* player, Unit* victim);
    void OnPlayerbotCheckPetitionAccount(Player* player, bool& found);
    bool OnPlayerbotCheckUpdatesToSend(Player* player);
    void OnPlayerbotPacketSent(Player* player, WorldPacket const* packet);
    void OnPlayerbotUpdate(uint32 diff);
    void OnPlayerbotUpdateSessions(Player* player);
    void OnPlayerbotLogout(Player* player);
    void OnPlayerbotLogoutBots();

public: /* TicketScript */

    void OnTicketCreate(GmTicket* ticket);
    void OnTicketUpdateLastChange(GmTicket* ticket);
    void OnTicketClose(GmTicket* ticket);
    void OnTicketStatusUpdate(GmTicket* ticket);
    void OnTicketResolve(GmTicket* ticket);

private:
    uint32 _scriptCount;

    //atomic op counter for active scripts amount
    std::atomic<long> _scheduledScripts;

    ScriptLoaderCallbackType _script_loader_callback;
    ModulesLoaderCallbackType _modules_loader_callback;
};

#define sScriptMgr ScriptMgr::instance()

template<class TScript>
class ScriptRegistry
{
public:
    typedef std::map<uint32, TScript*> ScriptMap;
    typedef typename ScriptMap::iterator ScriptMapIterator;

    typedef std::vector<std::pair<TScript*,std::vector<uint16>>> ScriptVector;
    typedef typename ScriptVector::iterator ScriptVectorIterator;

    typedef std::vector<std::vector<TScript*>> EnabledHooksVector;
    typedef typename EnabledHooksVector::iterator EnabledHooksVectorIterator;

    // The actual list of scripts. This will be accessed concurrently, so it must not be modified
    // after server startup.
    static ScriptMap ScriptPointerList;
    // After database load scripts
    static ScriptVector ALScripts;
    // The list of hook types with the list of enabled scripts for this specific hook.
    // With this approach, we wouldn't call all available hooks in case if we override just one hook.
    static EnabledHooksVector EnabledHooks;

    static void InitEnabledHooksIfNeeded(uint16 totalAvailableHooks)
    {
        EnabledHooks.resize(totalAvailableHooks);
    }

    static void AddScript(TScript* const script, std::vector<uint16> enabledHooks = {})
    {
        ASSERT(script);

        if (!_checkMemory(script))
            return;

        if (EnabledHooks.empty())
            InitEnabledHooksIfNeeded(script->GetTotalAvailableHooks());

        if (script->isAfterLoadScript())
        {
            ALScripts.emplace_back(script, std::move(enabledHooks));
        }
        else
        {
            script->checkValidity();

            for (uint16 v : enabledHooks)
                EnabledHooks[v].emplace_back(script);

            // We're dealing with a code-only script; just add it.
            ScriptPointerList[_scriptIdCounter++] = script;
            sScriptMgr->IncreaseScriptCount();
        }
    }

    static void AddALScripts()
    {
        for (ScriptVectorIterator it = ALScripts.begin(); it != ALScripts.end(); ++it)
        {
            TScript* const script = (*it).first;

            script->checkValidity();

            if (script->IsDatabaseBound())
            {
                if (!_checkMemory(script))
                {
                    return;
                }

                // Get an ID for the script. An ID only exists if it's a script that is assigned in the database
                // through a script name (or similar).
                uint32 id = sObjectMgr->GetScriptId(script->GetName().c_str());
                if (id)
                {
                    // Try to find an existing script.
                    TScript const* oldScript = nullptr;
                    for (auto iterator = ScriptPointerList.begin(); iterator != ScriptPointerList.end(); ++iterator)
                    {
                        // If the script names match...
                        if (iterator->second->GetName() == script->GetName())
                        {
                            // ... It exists.
                            oldScript = iterator->second;
                            break;
                        }
                    }

                    // If the script is already assigned -> delete it!
                    if (oldScript)
                    {
                        for (auto& vIt : EnabledHooks)
                            for (std::size_t i = 0; i < vIt.size(); ++i)
                                if (vIt[i] == oldScript)
                                {
                                    vIt.erase(vIt.begin() + i);
                                    break;
                                }

                        delete oldScript;
                    }

                    // Assign new script!
                    ScriptPointerList[id] = script;

                    // Increment script count only with new scripts
                    if (!oldScript)
                    {
                        sScriptMgr->IncreaseScriptCount();
                    }
                }
                else
                {
                    // The script uses a script name from database, but isn't assigned to anything.
                    if (script->GetName().find("Smart") == std::string::npos)
                        LOG_ERROR("sql.sql", "Script named '{}' is not assigned in the database.",
                                         script->GetName());
                }
            }
            else
            {
                for (uint16 v : (*it).second)
                    EnabledHooks[v].emplace_back(script);

                // We're dealing with a code-only script; just add it.
                ScriptPointerList[_scriptIdCounter++] = script;
                sScriptMgr->IncreaseScriptCount();
            }
        }
    }

    // Gets a script by its ID (assigned by ObjectMgr).
    static TScript* GetScriptById(uint32 id)
    {
        ScriptMapIterator it = ScriptPointerList.find(id);
        if (it != ScriptPointerList.end())
            return it->second;

        return nullptr;
    }

private:
    // See if the script is using the same memory as another script. If this happens, it means that
    // someone forgot to allocate new memory for a script.
    static bool _checkMemory(TScript* const script)
    {
        // See if the script is using the same memory as another script. If this happens, it means that
        // someone forgot to allocate new memory for a script.
        for (ScriptMapIterator it = ScriptPointerList.begin(); it != ScriptPointerList.end(); ++it)
        {
            if (it->second == script)
            {
                LOG_ERROR("scripts", "Script '{}' has same memory pointer as '{}'.",
                               script->GetName(), it->second->GetName());

                return false;
            }
        }

        return true;
    }

    // Counter used for code-only scripts.
    static uint32 _scriptIdCounter;
};

// Instantiate static members of ScriptRegistry.
template<class TScript> std::map<uint32, TScript*> ScriptRegistry<TScript>::ScriptPointerList;
template<class TScript> std::vector<std::pair<TScript*,std::vector<uint16>>> ScriptRegistry<TScript>::ALScripts;
template<class TScript> std::vector<std::vector<TScript*>> ScriptRegistry<TScript>::EnabledHooks;
template<class TScript> uint32 ScriptRegistry<TScript>::_scriptIdCounter = 0;

#endif
