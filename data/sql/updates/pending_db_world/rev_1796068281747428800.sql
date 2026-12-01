-- Dungeon quest containers: every grouped player on the quest gets their own copy
UPDATE `gameobject_template` SET `data15` = 1 WHERE `type` = 3 AND `entry` IN (
     13891, -- Serpentbloom
     13949, -- Pitted Iron Chest
     19283, -- Compendium of the Fallen
     19284, -- Mythology of the Titans
     20726, -- Beginnings of the Undead Threat
     20920, -- Blueleaf Tuber
     36738, -- The Book of Ur
     91138, -- Jordan's Hammer
    103664, -- Rituals of Power
    113757, -- Shadowforge Cache
    125477, -- Conspicuous Urn
    126049, -- Magenta Cap Clusters
    128293, -- Magenta Cap Clusters
    142088, -- Tablet of Will
    142344, -- Artificial Extrapolator
    142477, -- Thermaplugg's Safe
    165554, -- Heart of the Mountain
    175334, -- Bijou's Belongings
    175382, -- Doomrigger's Coffer
    175385, -- Darkstone Tablet
    175588, -- Spire Spider Egg
    175606, -- Spire Spider Egg
    175785, -- Inconspicuous Documents
    175949, -- Fifth Mosh'aru Tablet
    175950, -- Sixth Mosh'aru Tablet
    175966, -- Enchanted Scarlet Thread
    175970, -- Unforged Runic Breastplate
    176248, -- Premium Siabi Tobacco
    176249, -- Scourge Data
    176484, -- The Deed to Brill
    176485, -- The Deed to Caer Darrow
    176486, -- The Deed to Southshore
    176487, -- The Deed to Tarren Mill
    177287, -- Unfinished Painting
    177964, -- Fathom Stone
    179545, -- The Prince's Chest
    179553, -- Core Fragment
    181671, -- Fel Horde Banner
    182011, -- Crate of Ingots
    182054, -- The Underspore
    182199, -- Keanna's Log
    182940, -- Soul Device
    183050, -- The Saga of Terokk
    183441, -- Soul Mirror
    185015, -- Overcharged Manacell
    186733, -- The Map of Zul'Aman
    192788, -- Berinand's Research
    192826, -- Drakkari History Tablet
    192941, -- Untarnished Silver Bar
    192942, -- Shiny Bauble
    192943, -- Shiny Bauble
    192944, -- Golden Goblet
    192945, -- Jade Statue
    193059, -- Vrykul Weapons
    201592, -- Infused Saronite Bars
    175965, -- Frostwhisper's Embalming Fluid (Scholomance)
    176112, -- Malor's Strongbox (Stratholme)
    176089  -- Unfired Plate Gauntlets (Blackrock Spire)
);

-- Unfired Plate Gauntlets drop only for players on Fiery Plate Gauntlets (5124)
UPDATE `gameobject_loot_template` `gl`
JOIN `gameobject_template` `gt` ON `gt`.`data1` = `gl`.`Entry`
SET `gl`.`QuestRequired` = 1
WHERE (`gt`.`entry`, `gl`.`Item`) IN ((176089, 12812));

-- Medallion of Faith and Frostwhisper's Embalming Fluid stay ordinary loot: no quest in a player's log
-- requires them before they are looted, so a quest-only drop would be hidden from everyone
UPDATE `gameobject_loot_template` `gl`
JOIN `gameobject_template` `gt` ON `gt`.`data1` = `gl`.`Entry`
SET `gl`.`QuestRequired` = 0
WHERE (`gt`.`entry`, `gl`.`Item`) IN ((175965, 12736), (176112, 12845));

-- Party loot: every eligible group member gets their own copy from the container
UPDATE `item_template` SET `Flags` = `Flags` | 2048 WHERE `entry` IN (
    12736, -- Frostwhisper's Embalming Fluid
    12806, -- Unforged Rune Covered Breastplate
    12812, -- Unfired Plate Gauntlets
    12845  -- Medallion of Faith
);

-- Listed dungeon lootable objects that despawn on loot stay gone for the rest of the run.
-- Only `gameobject` spawns of these entries on instance maps change; creatures and open-world spawns are untouched.
UPDATE `gameobject` `g`
JOIN `instance_template` `i` ON `i`.`map` = `g`.`map`
SET `g`.`spawntimesecs` = 604800
WHERE `g`.`spawntimesecs` BETWEEN 0 AND 3599
  AND `g`.`id` IN (
       2040, -- Mithril Deposit
       2047, -- Truesilver Deposit
      20726, -- Beginnings of the Undead Threat
      36738, -- The Book of Ur
     103664, -- Rituals of Power
     160836, -- Relic Coffer
     160845, -- Dark Coffer
     161495, -- Secret Safe
     165554, -- Heart of the Mountain
     165738, -- Dark Iron Ale Mug
     165739, -- Grim Guzzler Boar
     173232, -- Blacksmithing Plans
     173234, -- Blacksmithing Plans
     175245, -- Father Flame
     175382, -- Doomrigger's Coffer
     175385, -- Darkstone Tablet
     175588, -- Spire Spider Egg
     175606, -- Spire Spider Egg
     175886, -- Roughshod Pike
     175949, -- Fifth Mosh'aru Tablet
     175950, -- Sixth Mosh'aru Tablet
     175970, -- Unforged Runic Breastplate
     176089, -- Unfired Plate Gauntlets
     180229, -- Jinxed Hoodoo Pile
     180392, -- Full Jug
     182011, -- Crate of Ingots
     189973, -- Goldclover
     190169, -- Tiger Lily
     190170, -- Talandra's Rose
     190171, -- Lichbloom
     190172, -- Icethorn
     190174, -- Frozen Herb
     190176, -- Frost Lotus
     190586, -- Tribunal Chest
     191019, -- Adder's Tongue
     192826, -- Drakkari History Tablet
     192941, -- Untarnished Silver Bar
     192942, -- Shiny Bauble
     192943, -- Shiny Bauble
     192944, -- Golden Goblet
     192945, -- Jade Statue
     193059, -- Vrykul Weapons
     193996  -- Tribunal Chest
  );
