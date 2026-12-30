#include "Containers.h"
#include "GameObject.h"
#include "GameObjectScript.h"
#include "Group.h"
#include "MountDisplayFallback.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "SpellAuraEffects.h"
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

    uint32 MountDisplay(uint32 mountCreature)
    {
        CreatureTemplate const* creature = sObjectMgr->GetCreatureTemplate(mountCreature);
        if (!creature)
            return MountDisplayFallback::For(mountCreature);

        CreatureModel model = *ObjectMgr::ChooseDisplayId(creature);
        sObjectMgr->GetCreatureModelRandomGender(&model, creature);
        return model.CreatureDisplayID;
    }

    void ShowMountAs(Unit* rider, uint32 mountCreature)
    {
        if (!rider->GetMountID())
            return;

        if (uint32 const display = MountDisplay(mountCreature))
            rider->SetUInt32Value(UNIT_FIELD_MOUNTDISPLAYID, display);
    }

    void ShowMountAsWonka(Unit* rider)
    {
        for (WonkaLook const& look : Looks)
            if (rider->HasAura(look.buff))
                ShowMountAs(rider, look.mountCreature);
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

    void ShowOwnMount(AuraEffect const* /*effect*/, AuraEffectHandleModes /*mode*/)
    {
        Unit::AuraEffectList const& mounts = GetTarget()->GetAuraEffectsByType(SPELL_AURA_MOUNTED);
        if (!mounts.empty())
            ShowMountAs(GetTarget(), mounts.front()->GetMiscValue());
    }

    void Register() override
    {
        AfterEffectApply += AuraEffectApplyFn(spell_azzar_wonka_mount::ReplaceOtherColors,
            EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
        AfterEffectRemove += AuraEffectRemoveFn(spell_azzar_wonka_mount::ShowOwnMount,
            EFFECT_0, SPELL_AURA_DUMMY, AURA_EFFECT_HANDLE_REAL);
    }
};

class AzzarFaireWonkaMountUp final : public UnitScript
{
public:
    AzzarFaireWonkaMountUp() : UnitScript("AzzarFaireWonkaMountUp", true, { UNITHOOK_ON_AURA_APPLY }) { }

    void OnAuraApply(Unit* unit, Aura* aura) override
    {
        if (aura->HasEffectType(SPELL_AURA_MOUNTED))
            ShowMountAsWonka(unit);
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
    new AzzarFaireWonkaMountUp();
    new go_azzar_faire_rainbow_flag();
}
