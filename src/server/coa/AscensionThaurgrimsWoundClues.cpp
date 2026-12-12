/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "AscensionQuestClues.h"
#include "GameObjectScript.h"
#include "ScriptMgr.h"

namespace
{
constexpr Ascension::QuestClues ThaurgrimsWoundClues{ 175190, 2302012, "core.coa_thaurgrims_wound_clues", true, 165516 };

struct go_coa_thaurgrims_wound_clue : public Ascension::QuestClueAI
{
    explicit go_coa_thaurgrims_wound_clue(GameObject* go) : QuestClueAI(go, ThaurgrimsWoundClues) { }
};
}

void AddSC_AscensionThaurgrimsWoundClues()
{
    RegisterGameObjectAI(go_coa_thaurgrims_wound_clue);
}
