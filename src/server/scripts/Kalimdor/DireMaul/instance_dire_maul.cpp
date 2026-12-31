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

#include "CreatureScript.h"
#include "InstanceMapScript.h"
#include "InstanceScript.h"
#include "dire_maul.h"
#include <algorithm>

constexpr uint32 MAX_TRIBUTE_GUARDS = 5;

class instance_dire_maul : public InstanceMapScript
{
public:
    instance_dire_maul() : InstanceMapScript(DMScriptName, MAP_DIRE_MAUL) { }

    struct instance_dire_maul_InstanceMapScript : public InstanceScript
    {
        instance_dire_maul_InstanceMapScript(Map* map) : InstanceScript(map) { }

        void Initialize() override
        {
            SetHeaders(DataHeader);
            _eastWingProgress = 0;
            _zevrimDead = 0;
            _hydrospawnDead = 0;
            _westWingProgress = 0;
            _pylonsState = 0;
            _northWingProgress = 0;
            _northWingBosses = 0;
            HighborneSummoners.clear();
        }

        void OnCreatureCreate(Creature* creature) override
        {
            switch (creature->GetEntry())
            {
                case NPC_IMMOL_THAR:
                    _immoltharGUID = creature->GetGUID();
                    if (_pylonsState == ALL_PYLONS_OFF)
                    {
                        creature->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
                    }
                    else
                    {
                        creature->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
                    }
                    break;
                case NPC_HIGHBORNE_SUMMONER:
                    if (_pylonsState == ALL_PYLONS_OFF)
                    {
                        creature->DespawnOrUnsummon(5s);
                    }
                    else
                    {
                        creature->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
                    }
                    HighborneSummoners.push_back(creature->GetGUID());
                    break;
            }
        }

        void OnUnitDeath(Unit* unit) override
        {
            if (unit->GetEntry() != NPC_HYDROSPAWN || _hydrospawnDead)
                return;

            _hydrospawnDead = 1;
            if (_zevrimDead && !_eastWingProgress)
                _eastWingProgress = EAST_WING_IRONBARK_FREED;

            SaveToDB();
        }

        void OnGameObjectCreate(GameObject* gameobject) override
        {
            switch (gameobject->GetEntry())
            {
                case GO_DIRE_MAUL_FORCE_FIELD:
                    if (_pylonsState == ALL_PYLONS_OFF)
                        gameobject->SetGoState(GO_STATE_ACTIVE);
                    break;
                case GO_GORDOK_TRIBUTE:
                    {
                        uint32 fullLootMode = 0x3F;
                        for (uint32 i = 0; i < std::min<uint32>(_northWingBosses, MAX_TRIBUTE_GUARDS); ++i)
                            fullLootMode >>= 1;

                        gameobject->SetLootMode(fullLootMode);
                        break;
                    }
            }
        }

        void SetData(uint32 type, uint32 data) override
        {
            switch (type)
            {
                case TYPE_EAST_WING_PROGRESS:
                    // Zevrim Thornhoof's death reports progress 1, but Old Ironbark opens the way to Alzzin only once
                    // Hydrospawn is dead too. The progress stays 0 until then: 2 to 4 would open the door.
                    if (data == EAST_WING_IRONBARK_FREED && !_eastWingProgress)
                    {
                        _zevrimDead = 1;
                        if (!_hydrospawnDead)
                            break;
                    }
                    _eastWingProgress = data;
                    break;
                case TYPE_WEST_WING_PROGRESS:
                    _westWingProgress = data;
                    break;
                case TYPE_NORTH_WING_PROGRESS:
                    _northWingProgress = data;
                    break;
                case TYPE_NORTH_WING_BOSSES:
                    ++_northWingBosses;
                    break;
                case TYPE_PYLONS_STATE:
                    if (_pylonsState & data)
                        return;
                    _pylonsState |= data;
                    if (_pylonsState == ALL_PYLONS_OFF) // all five active, 31
                    {
                        if (Creature* immol = instance->GetCreature(_immoltharGUID))
                        {
                            immol->setActive(true);
                            immol->GetAI()->SetData(1, 1);
                            immol->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
                        }
                        for (auto const& guid : HighborneSummoners)
                        {
                            if (Creature* summoner = instance->GetCreature(guid))
                            {
                                summoner->RemoveUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
                            }
                        }
                    }
                    break;
            }

            SaveToDB();
        }

        uint32 GetData(uint32 type) const override
        {
            if (type == TYPE_EAST_WING_PROGRESS)
                return _eastWingProgress;
            else if (type == TYPE_WEST_WING_PROGRESS)
                return _westWingProgress;
            else if (type == TYPE_NORTH_WING_PROGRESS)
                return _northWingProgress;

            return 0;
        }

        void ReadSaveDataMore(std::istringstream& data) override
        {
            data >> _eastWingProgress;
            data >> _westWingProgress;
            data >> _pylonsState;
            data >> _northWingProgress;
            data >> _northWingBosses;
            data >> _zevrimDead;
            data >> _hydrospawnDead;
        }

        void WriteSaveDataMore(std::ostringstream& data) override
        {
            data << _eastWingProgress << ' '
                << _westWingProgress << ' '
                << _pylonsState << ' '
                << _northWingProgress << ' '
                << _northWingBosses << ' '
                << _zevrimDead << ' '
                << _hydrospawnDead;
        }

    private:
        uint32 _eastWingProgress;
        uint32 _westWingProgress;
        uint32 _pylonsState;
        uint32 _northWingProgress;
        uint32 _northWingBosses;
        uint32 _zevrimDead;
        uint32 _hydrospawnDead;

        ObjectGuid _immoltharGUID;
        std::vector<ObjectGuid> HighborneSummoners;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_dire_maul_InstanceMapScript(map);
    }
};

void AddSC_instance_dire_maul()
{
    new instance_dire_maul();
}
