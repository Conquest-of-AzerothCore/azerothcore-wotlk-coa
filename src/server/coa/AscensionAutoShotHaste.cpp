/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "Player.h"
#include "ScriptMgr.h"
#include "SharedDefines.h"

namespace
{
constexpr uint32 SPELL_AUTO_SHOT = 75;
constexpr float AUTO_SHOT_COA_RANGED_HASTE_PCT = 33.0f;
constexpr char const* AutoShotHasteKey = "coa_auto_shot_haste";

struct AutoShotHasteApplied final : DataMap::Base
{
};

void SyncAutoShotHaste(Player* player)
{
    bool const applied = player->CustomData.Get<AutoShotHasteApplied>(AutoShotHasteKey) != nullptr;
    bool const wanted = IsAscensionClass(player->getClass()) && player->HasSpell(SPELL_AUTO_SHOT);
    if (applied == wanted)
        return;

    player->ApplyAttackTimePercentMod(RANGED_ATTACK, AUTO_SHOT_COA_RANGED_HASTE_PCT, wanted);
    if (wanted)
        player->CustomData.Set(AutoShotHasteKey, new AutoShotHasteApplied());
    else
        player->CustomData.Erase(AutoShotHasteKey);
}

class coa_auto_shot_haste : public PlayerScript
{
  public:
    coa_auto_shot_haste()
        : PlayerScript("coa_auto_shot_haste",
                       {PLAYERHOOK_ON_LOGIN, PLAYERHOOK_ON_LEARN_SPELL, PLAYERHOOK_ON_FORGOT_SPELL})
    {
    }

    void OnPlayerLogin(Player* player) override { SyncAutoShotHaste(player); }

    void OnPlayerLearnSpell(Player* player, uint32) override { SyncAutoShotHaste(player); }

    void OnPlayerForgotSpell(Player* player, uint32) override { SyncAutoShotHaste(player); }
};
}

void AddSC_AscensionAutoShotHaste()
{
    new coa_auto_shot_haste();
}
