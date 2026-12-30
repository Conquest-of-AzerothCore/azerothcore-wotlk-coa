/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "AscensionTransformMounts.h"
#include "CreatureData.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "PlayerScript.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "UnitScript.h"
#include <algorithm>
#include <array>

namespace
{
constexpr uint32 MaldraxxianCorpsefly = 100398;
constexpr uint32 TheHivemind = 500022;
constexpr uint32 ObsidianNightwing = 500145;
constexpr uint32 HiddenRiderDisplay = 11686;
constexpr std::array<uint8, 3> WeaponSlots = { EQUIPMENT_SLOT_MAINHAND, EQUIPMENT_SLOT_OFFHAND, EQUIPMENT_SLOT_RANGED };

bool IsTransformMount(uint32 creature)
{
    return creature == MaldraxxianCorpsefly || creature == TheHivemind || creature == ObsidianNightwing;
}
}

namespace AscensionTransformMounts
{
bool IsWorn(Player const* player)
{
    for (AuraEffect const* effect : player->GetAuraEffectsByType(SPELL_AURA_MOUNTED))
    {
        uint32 const creature = effect->GetMiscValue();
        if (!IsTransformMount(creature))
            continue;

        CreatureTemplate const* mount = sObjectMgr->GetCreatureTemplate(creature);
        if (mount && mount->GetModelWithDisplayId(player->GetMountID()))
            return true;
    }
    return false;
}
}

namespace
{
void HideTransformedRider(Player* player)
{
    if (player->GetDisplayId() != HiddenRiderDisplay && AscensionTransformMounts::IsWorn(player))
        player->SetDisplayId(HiddenRiderDisplay, player->GetObjectScale());
}

void ClearVisibleWeapon(Player* player, uint8 slot)
{
    player->SetUInt32Value(PLAYER_VISIBLE_ITEM_1_ENTRYID + slot * 2, 0);
    player->SetUInt32Value(PLAYER_VISIBLE_ITEM_1_ENCHANTMENT + slot * 2, 0);
}

void ShowTransformedRider(Player* player)
{
    player->RestoreDisplayId();
    for (uint8 slot : WeaponSlots)
        player->SetVisibleItemSlot(slot, player->GetItemByPos(INVENTORY_SLOT_BAG_0, slot));
}
}

namespace AscensionTransformMounts
{
void UpdateRider(Player* player)
{
    if (IsWorn(player))
    {
        HideTransformedRider(player);
        for (uint8 slot : WeaponSlots)
            ClearVisibleWeapon(player, slot);
    }
    else if (player->GetDisplayId() == HiddenRiderDisplay)
        ShowTransformedRider(player);
}
}

class coa_transform_mount_rider : public UnitScript
{
public:
    coa_transform_mount_rider() : UnitScript("coa_transform_mount_rider", true,
        { UNITHOOK_ON_AURA_APPLY, UNITHOOK_ON_AURA_REMOVE, UNITHOOK_ON_DISPLAYID_CHANGE }) { }

    void OnAuraApply(Unit* unit, Aura* aura) override
    {
        Player* player = unit->ToPlayer();
        if (player && aura->GetSpellInfo()->HasAura(SPELL_AURA_MOUNTED) && AscensionTransformMounts::IsWorn(player))
            AscensionTransformMounts::UpdateRider(player);
    }

    void OnAuraRemove(Unit* unit, AuraApplication* application, AuraRemoveMode) override
    {
        Player* player = unit->ToPlayer();
        if (player && application->GetBase()->GetSpellInfo()->HasAura(SPELL_AURA_MOUNTED))
            AscensionTransformMounts::UpdateRider(player);
    }

    void OnDisplayIdChange(Unit* unit, uint32) override
    {
        if (Player* player = unit->ToPlayer())
            HideTransformedRider(player);
    }
};

class coa_transform_mount_weapons : public PlayerScript
{
public:
    coa_transform_mount_weapons() : PlayerScript("coa_transform_mount_weapons",
        { PLAYERHOOK_ON_AFTER_SET_VISIBLE_ITEM_SLOT }) { }

    void OnPlayerAfterSetVisibleItemSlot(Player* player, uint8 slot, Item*) override
    {
        if (std::ranges::find(WeaponSlots, slot) != WeaponSlots.end() && AscensionTransformMounts::IsWorn(player))
            ClearVisibleWeapon(player, slot);
    }
};

class coa_transform_mount_passenger_save : public PlayerScript
{
public:
    coa_transform_mount_passenger_save() : PlayerScript("coa_transform_mount_passenger_save",
        { PLAYERHOOK_ON_SAVE }) { }

    void OnPlayerSave(Player* player) override
    {
        Unit const* base = player->GetVehicleBase();
        Player const* mount = base ? base->ToPlayer() : nullptr;
        if (mount && AscensionTransformMounts::IsWorn(mount))
            player->Relocate(mount->GetPositionX(), mount->GetPositionY(), mount->GetPositionZ(),
                player->GetOrientation());
    }
};

void AddSC_AscensionTransformMounts()
{
    new coa_transform_mount_rider();
    new coa_transform_mount_weapons();
    new coa_transform_mount_passenger_save();
}
