#include "DBCStores.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "GameTime.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"

namespace
{
    constexpr uint32 BeachChairEntry = 2300290;
    constexpr uint32 BeachBarArea = 10093;
    constexpr uint32 ProtectThatSkin = 90064;
    constexpr Milliseconds LongestTimeAway = 30s;
    constexpr float SeatRadius = 0.1f;

    class BeachChairAI final : public GameObjectAI
    {
    public:
        explicit BeachChairAI(GameObject* chair) : GameObjectAI(chair), _lastUpdate(GameTime::GetGameTimeMS()) { }

        void UpdateAI(uint32 /*diff*/) override
        {
            Milliseconds const now = GameTime::GetGameTimeMS();
            if (!SeatedOwner())
                _timeAway += now - _lastUpdate;

            _lastUpdate = now;
        }

        void OnStateChanged(uint32 state, Unit* /*unit*/) override
        {
            if (state != GO_JUST_DEACTIVATED || _timeAway > LongestTimeAway || me->GetAreaId() != BeachBarArea)
                return;

            Player* owner = SeatedOwner();
            AchievementEntry const* achievement = sAchievementStore.LookupEntry(ProtectThatSkin);
            if (owner && achievement)
                owner->CompletedAchievement(achievement);
        }

    private:
        Player* SeatedOwner() const
        {
            Player* owner = ObjectAccessor::GetPlayer(*me, me->GetOwnerGUID());
            uint32 const seated = UNIT_STAND_STATE_SIT_LOW_CHAIR + me->GetGOInfo()->chair.height;
            if (!owner || owner->getStandState() != seated || owner->GetExactDist2d(me) >= SeatRadius)
                return nullptr;

            return owner;
        }

        Milliseconds _lastUpdate;
        Milliseconds _timeAway = 0ms;
    };
}

class AzzarFaireBeachChair final : public AllGameObjectScript
{
public:
    AzzarFaireBeachChair() : AllGameObjectScript("AzzarFaireBeachChair") { }

    GameObjectAI* GetGameObjectAI(GameObject* object) const override
    {
        return object->GetEntry() == BeachChairEntry ? new BeachChairAI(object) : nullptr;
    }
};

void AddSC_azzar_faire_beach_chair()
{
    new AzzarFaireBeachChair();
}
