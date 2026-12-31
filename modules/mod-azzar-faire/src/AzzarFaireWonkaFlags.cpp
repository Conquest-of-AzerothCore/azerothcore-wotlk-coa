#include "AscensionTransformMounts.h"
#include "Containers.h"
#include "DataMap.h"
#include "GameObject.h"
#include "GameObjectScript.h"
#include "Group.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "SpellAuras.h"
#include "SpellScript.h"
#include "SpellScriptLoader.h"
#include "UnitScript.h"
#include <array>

namespace
{
    struct WonkaLook
    {
        uint32 buff;
        uint32 mountCreature;
    };

    constexpr WonkaLook Red = { 364418, 371661 };
    constexpr WonkaLook Cyan = { 364420, 371662 };
    constexpr WonkaLook Purple = { 364422, 371663 };
    constexpr WonkaLook Orange = { 364424, 371664 };
    constexpr WonkaLook Green = { 364426, 373561 };
    constexpr WonkaLook Yellow = { 364428, 373562 };
    constexpr std::array Looks = { Red, Cyan, Purple, Orange, Green, Yellow };

    constexpr char const* WonkaRideKey = "AzzarFaireWonkaRide";

    struct WonkaRide : DataMap::Base
    {
        uint32 ownDisplay = 0;
        uint32 wonkaDisplay = 0;
    };

    uint32 WonkaDisplay(uint32 mountCreature)
    {
        CreatureTemplate const* creature = sObjectMgr->GetCreatureTemplate(mountCreature);
        return creature ? ObjectMgr::ChooseDisplayId(creature)->CreatureDisplayID : 0;
    }

    void SetMountDisplay(Unit* rider, uint32 display)
    {
        rider->SetUInt32Value(UNIT_FIELD_MOUNTDISPLAYID, display);
        if (Player* player = rider->ToPlayer())
            AscensionTransformMounts::UpdateRider(player);
    }

    void ShowMountAsWonka(Unit* rider)
    {
        uint32 const shown = rider->HasMountedAura() ? rider->GetMountID() : 0;
        if (!shown)
            return;

        for (WonkaLook const& look : Looks)
        {
            uint32 const wonka = rider->HasAura(look.buff) ? WonkaDisplay(look.mountCreature) : 0;
            if (!wonka)
                continue;

            WonkaRide* ride = rider->CustomData.GetDefault<WonkaRide>(WonkaRideKey);
            if (shown != ride->wonkaDisplay)
                ride->ownDisplay = shown;

            ride->wonkaDisplay = wonka;
            SetMountDisplay(rider, wonka);
        }
    }

    void ShowOwnMount(Unit* rider)
    {
        WonkaRide const* ride = rider->CustomData.Get<WonkaRide>(WonkaRideKey);
        if (!ride)
            return;

        if (rider->GetMountID() == ride->wonkaDisplay)
            SetMountDisplay(rider, ride->ownDisplay);

        rider->CustomData.Erase(WonkaRideKey);
    }
}

class spell_azzar_wonka_mount : public AuraScript
{
    PrepareAuraScript(spell_azzar_wonka_mount);

    void ReplaceOtherColors(AuraEffect const* /*effect*/, AuraEffectHandleModes /*mode*/)
    {
        for (WonkaLook const& look : Looks)
            if (look.buff != GetId())
                GetTarget()->RemoveAurasDueToSpell(look.buff);

        ShowMountAsWonka(GetTarget());
    }

    void EndWonkaLook(AuraEffect const* /*effect*/, AuraEffectHandleModes /*mode*/)
    {
        ShowOwnMount(GetTarget());
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_azzar_wonka_mount::ReplaceOtherColors,
            EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_azzar_wonka_mount::EndWonkaLook,
            EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

class AzzarFaireWonkaMounts final : public UnitScript
{
public:
    AzzarFaireWonkaMounts() : UnitScript("AzzarFaireWonkaMounts", true,
        { UNITHOOK_ON_AURA_APPLY, UNITHOOK_ON_AURA_REMOVE }) { }

    void OnAuraApply(Unit* unit, Aura* aura) override
    {
        if (aura->HasEffectType(SPELL_AURA_MOUNTED))
            ShowMountAsWonka(unit);
    }

    void OnAuraRemove(Unit* unit, AuraApplication* application, AuraRemoveMode /*mode*/) override
    {
        if (application->GetBase()->HasEffectType(SPELL_AURA_MOUNTED))
            unit->CustomData.Erase(WonkaRideKey);
    }
};

class go_azzar_faire_rainbow_flag : public GameObjectScript
{
public:
    go_azzar_faire_rainbow_flag() : GameObjectScript("go_azzar_faire_rainbow_flag") { }

    bool OnGossipHello(Player* player, GameObject* flag) override
    {
        ObjectGuid const owner = flag->GetOwnerGUID();
        Group const* group = player->GetGroup();
        if (player->GetGUID() == owner || (group && group->IsMember(owner)))
            player->CastSpell(player, Acore::Containers::SelectRandomContainerElement(Looks).buff);

        return false;
    }
};

void AddSC_azzar_faire_wonka_flags()
{
    RegisterSpellScript(spell_azzar_wonka_mount);
    new AzzarFaireWonkaMounts();
    new go_azzar_faire_rainbow_flag();
}
