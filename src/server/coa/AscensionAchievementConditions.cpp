/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "AchievementCriteriaScript.h"
#include "AchievementMgr.h"
#include "AchievementScript.h"
#include "DBCStores.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "RBAC.h"
#include "ScriptMgr.h"
#include "World.h"
#include "WorldSession.h"
#include <string_view>

namespace
{
enum GameMode : uint32
{
    GAME_MODE_IRONMAN = 0x002,
    GAME_MODE_SURVIVALIST = 0x004,
    GAME_MODE_DRAFT = 0x008,
    GAME_MODE_RESOLUTE = 0x020,
    GAME_MODE_WILDCARD = 0x040,
    GAME_MODE_FELFORGED = 0x080,
    GAME_MODE_NIGHTMARE = 0x100
};

struct GameModeCriteria
{
    char const* Name;
    uint32 Modes;
};

constexpr GameModeCriteria GAME_MODE_CRITERIA[] = {
    { "achievement_coa_game_mode_ironman", GAME_MODE_IRONMAN },
    { "achievement_coa_game_mode_survivalist", GAME_MODE_SURVIVALIST },
    { "achievement_coa_game_mode_draft", GAME_MODE_DRAFT },
    { "achievement_coa_game_mode_resolute", GAME_MODE_RESOLUTE },
    { "achievement_coa_game_mode_ironman_resolute", GAME_MODE_IRONMAN | GAME_MODE_RESOLUTE },
    { "achievement_coa_game_mode_wildcard", GAME_MODE_WILDCARD },
    { "achievement_coa_game_mode_felforged", GAME_MODE_FELFORGED },
    { "achievement_coa_game_mode_nightmare", GAME_MODE_NIGHTMARE },
    { "achievement_coa_game_mode_ironman_nightmare", GAME_MODE_IRONMAN | GAME_MODE_NIGHTMARE },
    { "achievement_coa_game_mode_survivalist_nightmare", GAME_MODE_SURVIVALIST | GAME_MODE_NIGHTMARE },
    { "achievement_coa_game_mode_resolute_nightmare", GAME_MODE_RESOLUTE | GAME_MODE_NIGHTMARE },
    { "achievement_coa_game_mode_ironman_resolute_nightmare",
        GAME_MODE_IRONMAN | GAME_MODE_RESOLUTE | GAME_MODE_NIGHTMARE }
};

class AchievementGameModeCriteria final : public AchievementCriteriaScript
{
public:
    explicit AchievementGameModeCriteria(GameModeCriteria const& criteria)
        : AchievementCriteriaScript(criteria.Name), _modes(criteria.Modes) { }

    bool OnCheck(Player* player, Unit*, uint32) override
    {
        std::optional<uint32> const mask = sScriptMgr->OnPlayerGetGameModeMask(player);
        return mask && (*mask & _modes) == _modes;
    }

private:
    uint32 _modes;
};

struct DifficultyCriteria
{
    char const* Name;
    Difficulty SpawnMode;
};

constexpr DifficultyCriteria DIFFICULTY_CRITERIA[] = {
    { "achievement_coa_difficulty_normal", RAID_DIFFICULTY_10MAN_NORMAL },
    { "achievement_coa_difficulty_heroic", RAID_DIFFICULTY_25MAN_NORMAL },
    { "achievement_coa_difficulty_mythic", RAID_DIFFICULTY_10MAN_HEROIC },
    { "achievement_coa_difficulty_ascended", RAID_DIFFICULTY_25MAN_HEROIC }
};

class AchievementDifficultyCriteria final : public AchievementCriteriaScript
{
public:
    explicit AchievementDifficultyCriteria(DifficultyCriteria const& criteria)
        : AchievementCriteriaScript(criteria.Name), _spawnMode(criteria.SpawnMode) { }

    bool OnCheck(Player* player, Unit*, uint32) override
    {
        return player->GetMap()->GetSpawnMode() == _spawnMode;
    }

private:
    Difficulty _spawnMode;
};

class NightmareModeRealmFirstLock final : public PlayerScript
{
public:
    NightmareModeRealmFirstLock()
        : PlayerScript("NightmareModeRealmFirstLock", { PLAYERHOOK_ON_BEFORE_ACHI_COMPLETE }) { }

    bool OnPlayerBeforeAchievementComplete(Player*, AchievementEntry const* achievement) override
    {
        std::string_view const title = achievement->name[LOCALE_enUS];
        return title.find("Realm First!") == std::string_view::npos
            || title.find("Nightmare Mode") == std::string_view::npos;
    }
};

class RealmFirstAchievementPermission final : public PlayerScript
{
public:
    RealmFirstAchievementPermission()
        : PlayerScript("RealmFirstAchievementPermission", { PLAYERHOOK_ON_BEFORE_ACHI_COMPLETE }) { }

    bool OnPlayerBeforeAchievementComplete(Player* player, AchievementEntry const* achievement) override
    {
        if (!(achievement->flags & (ACHIEVEMENT_FLAG_REALM_FIRST_REACH | ACHIEVEMENT_FLAG_REALM_FIRST_KILL)))
            return true;

        WorldSession* session = player->GetSession();
        return !session || !session->HasPermission(rbac::RBAC_PERM_CANNOT_EARN_REALM_FIRST_ACHIEVEMENTS);
    }
};

struct LoremasterContinent
{
    uint32 Alliance;
    uint32 Horde;
    uint32 MinimumLevelCap;
};

constexpr LoremasterContinent LOREMASTER_CONTINENTS[] = {
    { 1676, 1677, 0 },
    { 1678, 1680, 0 },
    { 1262, 1274, 70 },
    { 41, 1360, 80 }
};

constexpr uint32 THE_LOREMASTER_ALLIANCE = 1681;
constexpr uint32 THE_LOREMASTER_HORDE = 1682;

class ReleasedContentLoremaster final : public PlayerScript
{
public:
    ReleasedContentLoremaster()
        : PlayerScript("ReleasedContentLoremaster", { PLAYERHOOK_ON_LOGIN, PLAYERHOOK_ON_ACHI_COMPLETE }) { }

    void OnPlayerLogin(Player* player) override
    {
        if (!EarnedLoremaster(player))
            return;

        player->m_Events.AddEventAtOffset([guid = player->GetGUID()]
        {
            if (Player* current = ObjectAccessor::FindPlayer(guid))
                CompleteEarnedLoremaster(current);
        }, 1s);
    }

    void OnPlayerAchievementComplete(Player* player, AchievementEntry const* achievement) override
    {
        for (LoremasterContinent const& continent : LOREMASTER_CONTINENTS)
            if (achievement->ID == AchievementOf(player, continent.Alliance, continent.Horde))
            {
                CompleteEarnedLoremaster(player);
                return;
            }
    }

private:
    static uint32 AchievementOf(Player const* player, uint32 alliance, uint32 horde)
    {
        return player->GetTeamId(true) == TEAM_ALLIANCE ? alliance : horde;
    }

    static AchievementEntry const* EarnedLoremaster(Player const* player)
    {
        uint32 const loremaster = AchievementOf(player, THE_LOREMASTER_ALLIANCE, THE_LOREMASTER_HORDE);
        if (player->IsGameMaster() || player->HasAchieved(loremaster))
            return nullptr;

        uint32 const levelCap = sWorld->getIntConfig(CONFIG_MAX_PLAYER_LEVEL);
        for (LoremasterContinent const& continent : LOREMASTER_CONTINENTS)
            if (levelCap >= continent.MinimumLevelCap
                && !player->HasAchieved(AchievementOf(player, continent.Alliance, continent.Horde)))
                return nullptr;

        return sAchievementStore.LookupEntry(loremaster);
    }

    static void CompleteEarnedLoremaster(Player* player)
    {
        if (AchievementEntry const* loremaster = EarnedLoremaster(player))
            player->CompletedAchievement(loremaster);
    }
};

struct UnreleasedCriteria
{
    uint32 Achievement;
    uint32 Criteria;
    uint32 MinimumLevelCap;
};

constexpr UnreleasedCriteria BB_KING_ALLIANCE = { 4436, 12660, 70 };
constexpr UnreleasedCriteria BB_KING_HORDE = { 4437, 12667, 70 };

class ReleasedContentBBKing final : public PlayerScript
{
public:
    ReleasedContentBBKing()
        : PlayerScript("ReleasedContentBBKing", { PLAYERHOOK_ON_LOGIN, PLAYERHOOK_ON_CRITERIA_PROGRESS }) { }

    void OnPlayerLogin(Player* player) override
    {
        if (!EarnedBBKing(player))
            return;

        player->m_Events.AddEventAtOffset([guid = player->GetGUID()]
        {
            if (Player* current = ObjectAccessor::FindPlayer(guid))
                CompleteEarnedBBKing(current);
        }, 1s);
    }

    void OnPlayerCriteriaProgress(Player* player, AchievementCriteriaEntry const* criteria) override
    {
        if (criteria->referredAchievement == BBKingOf(player).Achievement)
            CompleteEarnedBBKing(player);
    }

private:
    static UnreleasedCriteria const& BBKingOf(Player const* player)
    {
        return player->GetTeamId(true) == TEAM_ALLIANCE ? BB_KING_ALLIANCE : BB_KING_HORDE;
    }

    static AchievementEntry const* EarnedBBKing(Player* player)
    {
        UnreleasedCriteria const& bbKing = BBKingOf(player);
        if (sWorld->getIntConfig(CONFIG_MAX_PLAYER_LEVEL) >= bbKing.MinimumLevelCap || player->IsGameMaster()
            || player->HasAchieved(bbKing.Achievement))
            return nullptr;

        AchievementCriteriaEntryList const* leaders =
            sAchievementMgr->GetAchievementCriteriaByAchievement(bbKing.Achievement);
        if (!leaders)
            return nullptr;

        for (AchievementCriteriaEntry const* leader : *leaders)
        {
            if (leader->ID == bbKing.Criteria)
                continue;

            CriteriaProgress const* progress = player->GetAchievementMgr()->GetCriteriaProgress(leader);
            if (!progress || progress->counter < leader->cast_spell.castCount)
                return nullptr;
        }

        return sAchievementStore.LookupEntry(bbKing.Achievement);
    }

    static void CompleteEarnedBBKing(Player* player)
    {
        if (AchievementEntry const* bbKing = EarnedBBKing(player))
            player->CompletedAchievement(bbKing);
    }
};

class LearnSkillLineSpellsCriteriaDataGate final : public AchievementScript
{
public:
    LearnSkillLineSpellsCriteriaDataGate()
        : AchievementScript("LearnSkillLineSpellsCriteriaDataGate", { ACHIEVEMENTHOOK_IS_COMPLETED_CRITERIA }) { }

    bool IsCompletedCriteria(AchievementMgr* mgr, AchievementCriteriaEntry const* achievementCriteria,
        AchievementEntry const*, CriteriaProgress const*) override
    {
        if (achievementCriteria->requiredType != ACHIEVEMENT_CRITERIA_TYPE_LEARN_SKILLLINE_SPELLS)
            return true;

        AchievementCriteriaDataSet const* data = sAchievementMgr->GetCriteriaDataSet(achievementCriteria);
        return !data || data->Meets(mgr->GetPlayer(), nullptr);
    }
};
}

void AddAscensionAchievementConditionScripts()
{
    for (GameModeCriteria const& criteria : GAME_MODE_CRITERIA)
        new AchievementGameModeCriteria(criteria);

    for (DifficultyCriteria const& criteria : DIFFICULTY_CRITERIA)
        new AchievementDifficultyCriteria(criteria);

    new NightmareModeRealmFirstLock();
    new RealmFirstAchievementPermission();
    new ReleasedContentLoremaster();
    new ReleasedContentBBKing();
    new LearnSkillLineSpellsCriteriaDataGate();
}
