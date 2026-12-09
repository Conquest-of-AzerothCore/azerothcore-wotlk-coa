/* Copyright (C) 2016+ AzerothCore, GNU AGPL v3. */
#include "ClassDeviceTargeting.h"
#include "Creature.h"
#include "Map.h"
#include "TemporarySummon.h"
#include "Vehicle.h"
#include <algorithm>
#include <array>

namespace
{
constexpr std::array<uint32, 93> DeviceEntries =
{
    50036,    // Shield Beacon (Tinker)
    50037,    // Restorative Beacon (Tinker)
    50045,    // Blast Mine (Tinker)
    50046,    // Sentry Turret (Tinker)
    50053,    // Standard of Recovery (Guardian)
    50055,    // Standard of Rallying (Guardian)
    50057,    // Standard of Valiance (Guardian)
    50063,    // Echo Rune (Runemaster)
    50071,    // Infinite Clone (Chronomancer)
    50074,    // Thunder Orb (Stormbringer)
    50096,    // Tentacle of Y'shaarj (Cultist)
    50104,    // Healing Ward (Witch Doctor)
    50105,    // Serpent Ward (Witch Doctor)
    50106,    // Spirit Idol (Witch Doctor)
    50108,    // Stasis Ward (Witch Doctor)
    50116,    // Serene Idol (Witch Doctor)
    50117,    // Dark Idol (Witch Doctor)
    50118,    // Swift Idol (Witch Doctor)
    50119,    // Shadow Effigy (Witch Doctor)
    50120,    // Hexing Effigy (Witch Doctor)
    50121,    // Cursed Effigy (Witch Doctor)
    50122,    // Graven Effigy (Witch Doctor)
    50132,    // Phylactery (Necromancer)
    50153,    // Standard of Might (Guardian)
    50171,    // Outmaneuver decoy (Ranger)
    50217,    // Cleansing Idol (Witch Doctor)
    50268,    // Dreadsteed Portal (Knight of Xoroth)
    50272,    // Tentacle of C'Thun (Cultist)
    50298,    // Eldritch Ritual (Cultist)
    50331,    // Sun Gate (Sun Cleric)
    50359,    // Roaring Pyre (Pyromancer)
    50519,    // Pavise (Witch Hunter)
    50587,    // Serpent Ward (mass) (Witch Doctor)
    50600,    // Shrapnel Mine (Tinker)
    51036,    // Shield Beacon (Tinker)
    51104,    // Sentry Ward (Witch Doctor)
    51105,    // Viper Ward (Witch Doctor)
    51204,    // Oil Spill Pylon (Tinker)
    51323,    // Chains of Xoroth (Knight of Xoroth)
    52036,    // Noise Box (Tinker)
    52121,    // Brood Trap (Venomancer)
    52258,    // Firestorm (Pyromancer)
    53036,    // Shield Beacon (Tinker)
    54036,    // Shield Beacon (Tinker)
    55036,    // Shield Beacon (Tinker)
    55117,    // Jungle Idol (Witch Doctor)
    56036,    // Shield Beacon (Tinker)
    60057,    // Standard of Valiance (Guardian)
    60058,    // Standard of Valiance (Guardian)
    60059,    // Standard of Valiance (Guardian)
    60060,    // Standard of Valiance (Guardian)
    60061,    // Standard of Valiance (Guardian)
    60062,    // Standard of Valiance (Guardian)
    60063,    // Standard of Valiance (Guardian)
    60064,    // Standard of Valiance (Guardian)
    60065,    // Standard of Supremacy (Guardian)
    220871,   // Standard of Spellwarding (Guardian)
    224861,   // Primal Totem (Primalist)
    254862,   // Witching Idol (Witch Hunter)
    300659,   // Mimic Ward (Witch Doctor)
    300661,   // Soul Marionette clone (Witch Doctor)
    300662,   // Harvesting Grounds (Reaper)
    310603,   // Electrified Water Elemental (Stormbringer)
    310659,   // Bwonsamdi (Witch Doctor)
    315303,   // Blood Orb (Bloodmage)
    347770,   // Battle Turret X-13 (Tinker)
    454239,   // Dream Flower (green) (Ranger)
    454240,   // Dream Flower (red) (Ranger)
    457771,   // Battle Turret X-13 (Tinker)
    457772,   // Battle Turret X-13 (Tinker)
    467073,   // Spider Bomb Factory (Tinker)
    500360,   // Replenishment Beacon (Tinker)
    500361,   // Alarm Beacon (Tinker)
    500362,   // MY GREATEST INVENTION (Tinker)
    500366,   // Repulsion Unit (Tinker)
    500465,   // Tentacle of Yogg-Saron (Cultist)
    501464,   // Tentacle of N'Zoth (Cultist)
    506010,   // Caltrops (Witch Hunter)
    506011,   // Voodoo Cauldron (Witch Doctor)
    506018,   // Mushroom (Venomancer)
    506051,   // Battery Recharge Station (Tinker)
    506250,   // Shadow Trap (Witch Hunter)
    506251,   // Inquisitor's Trap (Witch Hunter)
    506252,   // Death Trap (Witch Hunter)
    506253,   // Scourge Trap (Witch Hunter)
    522106,   // Spirit Link Idol (Witch Doctor)
    533030,   // Apocalyptic Skies portal (Cultist)
    542064,   // Graveyard Tombstone (Necromancer)
    554239,   // Spirit (Witch Doctor)
    575091,   // Summoning Ritual (Necromancer)
    617478,   // Wind Gate (Stormbringer)
    840002,   // Spirit of Life (Primalist)
    4078281   // Raging Zephyr (Stormbringer)
};

static_assert(std::is_sorted(DeviceEntries.begin(), DeviceEntries.end()));

bool OwnedByPlayer(Unit const* unit)
{
    if (unit->GetOwnerGUID().IsPlayer())
        return true;

    TempSummon const* summon = unit->ToTempSummon();
    return summon && summon->GetSummonerGUID().IsPlayer();
}
}

bool ClassDevice::IsDeviceEntry(uint32 entry)
{
    return std::binary_search(DeviceEntries.begin(), DeviceEntries.end(), entry);
}

bool ClassDevice::Ignores(Unit const* caster, Unit const* target)
{
    if (!caster || !target || !caster->IsCreature() || caster->IsControlledByPlayer())
        return false;

    Creature const* device = target->ToCreature();
    if (!device || !IsDeviceEntry(device->GetEntry()) || !OwnedByPlayer(device) || caster->IsFriendlyTo(device))
        return false;

    if (Vehicle* vehicle = device->GetVehicleKit(); vehicle && vehicle->IsVehicleInUse())
        return false;

    Map const* map = caster->FindMap();
    return map && map->IsDungeon();
}

void ClassDevice::RemoveIgnored(Unit const* caster, std::list<Unit*>& targets)
{
    targets.remove_if([caster](Unit const* target) { return Ignores(caster, target); });
}

void ClassDevice::RemoveIgnored(Unit const* caster, std::list<WorldObject*>& targets)
{
    targets.remove_if([caster](WorldObject const* target) { return Ignores(caster, target->ToUnit()); });
}
