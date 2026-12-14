/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */

#include "EventMap.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include <cmath>

namespace
{
struct go_ascension_guardian_drum : GameObjectAI
{
    explicit go_ascension_guardian_drum(GameObject* object) : GameObjectAI(object)
    {
        events.ScheduleEvent(1, Milliseconds(250));
    }

    EventMap events;

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);
        if (!events.ExecuteEvent())
            return;
        Unit* owner = me->GetOwner();
        if (!owner || !owner->IsAlive() || !owner->IsInWorld() || owner->GetMap() != me->GetMap())
        {
            me->Delete();
            return;
        }
        events.ScheduleEvent(1, Milliseconds(250));
    }
};

class spell_ascension_guardian_drums : public SpellScript
{
    PrepareSpellScript(spell_ascension_guardian_drums);

    bool Load() override
    {
        return GetCaster()->IsPlayer() && GetCaster()->getClass() == CLASS_GUARDIAN;
    }

    void Skip(SpellEffIndex index)
    {
        PreventHitDefaultEffect(index);
    }

    void Summon()
    {
        Unit* caster = GetCaster();
        std::list<GameObject*> previous;
        caster->GetGameObjectListWithEntryInGrid(previous, 9000117, 200.0f);
        std::vector<GameObject*> created;
        for (uint32 i = 0; i < 3; ++i)
        {
            float angle = caster->GetOrientation() + float(i) * float(2.0 * M_PI / 3.0);
            float x, y, z;
            caster->GetClosePoint(x, y, z, DEFAULT_WORLD_OBJECT_SIZE, 3.0f, angle - caster->GetOrientation());
            if (GameObject* object = caster->SummonGameObject(9000117, x, y, z, angle,
                0, 0, std::sin(angle / 2), std::cos(angle / 2), uint32(GetSpellInfo()->GetDuration() / 1000)))
            {
                object->SetSpellId(803683);
                if (dynamic_cast<go_ascension_guardian_drum*>(object->AI()))
                    created.push_back(object);
                else
                    object->Delete();
            }
        }
        if (created.size() == 3)
            for (GameObject* object : previous)
                if (object->GetOwnerGUID() == caster->GetGUID())
                    object->Delete();
        if (created.size() != 3)
            for (GameObject* object : created)
                object->Delete();
    }

    void Register() override
    {
        OnEffectHit += SpellEffectFn(spell_ascension_guardian_drums::Skip, EFFECT_ALL, SPELL_EFFECT_TRANS_DOOR);
        AfterCast += SpellCastFn(spell_ascension_guardian_drums::Summon);
    }
};
}

void AddAscensionGuardianDrumScripts()
{
    RegisterGameObjectAI(go_ascension_guardian_drum);
    RegisterSpellScript(spell_ascension_guardian_drums);
}
