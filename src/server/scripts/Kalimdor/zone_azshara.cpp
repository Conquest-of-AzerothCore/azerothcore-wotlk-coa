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

#include "Creature.h"
#include "CreatureAI.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "TemporarySummon.h"

namespace
{
    constexpr uint32 QuestWordsForTheGoddess = 85011;
    constexpr uint32 WellWatchers[] = { 916180, 916179, 916178 };
    constexpr float PrayerRange = 6.0f;

    class player_azshara_moonwells final : public PlayerScript
    {
    public:
        player_azshara_moonwells() : PlayerScript("player_azshara_moonwells", { PLAYERHOOK_ON_TEXT_EMOTE }) { }

        void OnPlayerTextEmote(Player* player, uint32 emote, uint32, ObjectGuid target) override
        {
            if (emote != TEXT_EMOTE_PRAY || player->GetMapId() != MAP_KALIMDOR ||
                player->GetQuestStatus(QuestWordsForTheGoddess) != QUEST_STATUS_INCOMPLETE)
                return;

            Creature* nearest = nullptr;
            for (uint32 entry : WellWatchers)
            {
                // ChatHandler already dispatches a targeted prayer to the watcher.
                if (target.IsCreature() && target.GetEntry() == entry)
                    return;

                Creature* watcher = player->FindNearestCreature(entry, PrayerRange + 2.0f, true);
                if (!watcher || !watcher->AI() || !player->CanSeeOrDetect(watcher) ||
                    !player->IsWithinLOSInMap(watcher))
                    continue;

                float distance = player->GetDistance(watcher);
                if (distance <= PrayerRange && (!nearest || distance < player->GetDistance(nearest)))
                    nearest = watcher;
            }

            if (nearest)
                nearest->AI()->ReceiveEmote(player, emote);
        }
    };

    void CheckMemorialLoot(Creature* spirit)
    {
        spirit->m_Events.AddEventAtOffset([spirit]()
        {
            if (spirit->getDeathState() != DeathState::Corpse)
                return;

            if (spirit->loot.isLooted() && !spirit->loot.HasLooters())
                spirit->DespawnOrUnsummon(1ms);
            else
                CheckMemorialLoot(spirit);
        }, 1s);
    }

    class unit_azshara_memorials final : public UnitScript
    {
    public:
        unit_azshara_memorials() : UnitScript("unit_azshara_memorials", true, { UNITHOOK_ON_UNIT_DEATH }) { }

        void OnUnitDeath(Unit* unit, Unit*) override
        {
            if (unit->GetEntry() < 97524 || unit->GetEntry() > 97527 || unit->GetMapId() != MAP_KALIMDOR)
                return;

            TempSummon* spirit = unit->ToTempSummon();
            if (!spirit)
                return;

            ObjectGuid shrine = spirit->GetSummonerGUID();
            if (shrine.IsGameObject() && shrine.GetEntry() >= 1000216 && shrine.GetEntry() <= 1000219)
                CheckMemorialLoot(spirit);
        }
    };
}

void AddSC_azshara()
{
    new player_azshara_moonwells();
    new unit_azshara_memorials();
}
