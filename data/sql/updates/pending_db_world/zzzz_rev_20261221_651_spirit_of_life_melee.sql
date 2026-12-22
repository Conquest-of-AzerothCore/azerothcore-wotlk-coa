-- Spirit of Life 840002 (#16408): the Spirits of Primordial Earth 806536 and Eternally Chosen 802888 never struck in
-- melee. Live combat logs of August 2026 show one melee swing for almost every Spirit; the AI script delivers it.
UPDATE `creature_template` SET `ScriptName` = 'npc_ascension_spirit_of_life' WHERE `entry` = 840002;
