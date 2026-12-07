-- Worldforged proc damage/heal spells had no spell_bonus_data row and EffectBonusMultiplier 0,
-- so the SP/AP terms in their tooltips never applied. Coefficients are the tooltips' own, per hit or per tick.

-- Acid Dipped Bolt
DELETE FROM `spell_bonus_data` WHERE `entry` IN (304217, 313399, 317399, 321399);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(304217, 0.05, 0, 0, 0, 'Acid Dipped Bolt (304217)'),
(313399, 0.08, 0, 0.08, 0, 'Acid Dipped Bolt (313399)'),
(317399, 0.092, 0, 0.092, 0, 'Acid Dipped Bolt (317399)'),
(321399, 0.104, 0, 0.104, 0, 'Acid Dipped Bolt (321399)');

-- Acidic Silithid Blood
DELETE FROM `spell_bonus_data` WHERE `entry` IN (304189, 313340, 317340, 321340);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(304189, 0.05, 0, 0.05, 0, 'Acidic Silithid Blood (304189)'),
(313340, 0.08, 0, 0.08, 0, 'Acidic Silithid Blood (313340)'),
(317340, 0.092, 0, 0.092, 0, 'Acidic Silithid Blood (317340)'),
(321340, 0.104, 0, 0.104, 0, 'Acidic Silithid Blood (321340)');

-- Arcane Surge
DELETE FROM `spell_bonus_data` WHERE `entry` IN (355085);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(355085, 0.06, 0, 0.06, 0, 'Arcane Surge (355085)');

-- Arkonite Saber
DELETE FROM `spell_bonus_data` WHERE `entry` IN (313769, 317769, 321769, 901554);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(313769, 0.3, 0, 0.2, 0, 'Arkonite Saber (313768)'),
(317769, 0.3, 0, 0.2, 0, 'Arkonite Saber (317768)'),
(321769, 0.3, 0, 0.2, 0, 'Arkonite Saber (321768)'),
(901554, 0.3, 0, 0.2, 0, 'Arkonite Saber (901555)');

-- Assisting Hand
DELETE FROM `spell_bonus_data` WHERE `entry` IN (201161, 312451, 316451, 320451);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(201161, 0, 0, 0, 0.035, 'Assisting Hand (201161)'),
(312451, 0, 0, 0, 0.04, 'Assisting Hand (312451)'),
(316451, 0, 0, 0, 0.04666, 'Assisting Hand (316451)'),
(320451, 0, 0, 0, 0.052, 'Assisting Hand (320451)');

-- Auroran Winter Slash
DELETE FROM `spell_bonus_data` WHERE `entry` IN (202127, 312706, 316706, 320706);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(202127, 0, 0, 0.05, 0, 'Auroran Winter Slash (202127)'),
(312706, 0.08, 0, 0.08, 0, 'Auroran Winter Slash (312706)'),
(316706, 0.092, 0, 0.092, 0, 'Auroran Winter Slash (316706)'),
(320706, 0.104, 0, 0.104, 0, 'Auroran Winter Slash (320706)');

-- Bleakheart Heartpiercer
DELETE FROM `spell_bonus_data` WHERE `entry` IN (355006);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(355006, 0.08, 0, 0.08, 0, 'Bleakheart Heartpiercer (355048)');

-- Blessed Shell
DELETE FROM `spell_bonus_data` WHERE `entry` IN (304238, 313428, 317428, 321428);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(304238, 0.05, 0, 0.05, 0, 'Blessed Shell (304238)'),
(313428, 0.08, 0, 0.08, 0, 'Blessed Shell (313428)'),
(317428, 0.092, 0, 0.092, 0, 'Blessed Shell (317428)'),
(321428, 0.104, 0, 0.104, 0, 'Blessed Shell (321428)');

-- Blister Chain
DELETE FROM `spell_bonus_data` WHERE `entry` IN (304157, 313274, 317274, 321274);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(304157, 0.05, 0, 0.05, 0, 'Blister Chain (304158)'),
(313274, 0.08, 0, 0.052, 0, 'Blister Chain (313273)'),
(317274, 0.092, 0, 0.06, 0, 'Blister Chain (317273)'),
(321274, 0.104, 0, 0.068, 0, 'Blister Chain (321273)');

-- Bloodkeeper''s Staff
DELETE FROM `spell_bonus_data` WHERE `entry` IN (304195, 313352, 317352, 321352);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(304195, 0.05, 0, 0.05, 0, 'Bloodkeeper''s Staff (304194)'),
(313352, 0.08, 0, 0.05204, 0, 'Bloodkeeper''s Staff (313351)'),
(317352, 0.092, 0, 0.0604, 0, 'Bloodkeeper''s Staff (317351)'),
(321352, 0.104, 0, 0.06804, 0, 'Bloodkeeper''s Staff (321351)');

-- Bogcaller
DELETE FROM `spell_bonus_data` WHERE `entry` IN (313097, 317097, 321097);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(313097, 0.04, 0, 0.026, 0, 'Bogcaller (313095)'),
(317097, 0.046, 0, 0.03, 0, 'Bogcaller (317095)'),
(321097, 0.052, 0, 0.034, 0, 'Bogcaller (321095)');

-- Bones to Gnaw, Bloodtooth Neck
DELETE FROM `spell_bonus_data` WHERE `entry` IN (312842, 316842, 320842);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(312842, 0, 0.06, 0, 0.06, 'Bones to Gnaw, Bloodtooth Neck (312841)'),
(316842, 0, 0.0663, 0, 0.0663, 'Bones to Gnaw, Bloodtooth Neck (316841)'),
(320842, 0, 0.073, 0, 0.073, 'Bones to Gnaw, Bloodtooth Neck (320841)');

-- Bonescourge Dagger
DELETE FROM `spell_bonus_data` WHERE `entry` IN (202090, 312625, 316625, 320625);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(202090, 0, 0.03, 0, 0, 'Bonescourge Dagger (202089)'),
(312625, 0, 0.04, 0, 0.026, 'Bonescourge Dagger (312624)'),
(316625, 0, 0.046, 0, 0.03, 'Bonescourge Dagger (316624)'),
(320625, 0, 0.052, 0, 0.034, 'Bonescourge Dagger (320624)');

-- Branch of Mourning
DELETE FROM `spell_bonus_data` WHERE `entry` IN (201147, 312430, 316430, 320430);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(201147, 0, 0.036, 0, 0, 'Branch of Mourning (201146) - caster staff, 3.6% SP per tick'),
(312430, 0, 0.036, 0, 0, 'Branch of Mourning (312429) - caster staff, 3.6% SP per tick'),
(316430, 0, 0.036, 0, 0, 'Branch of Mourning (316429) - caster staff, 3.6% SP per tick'),
(320430, 0, 0.036, 0, 0, 'Branch of Mourning (320429) - caster staff, 3.6% SP per tick');

-- Bristlebow
DELETE FROM `spell_bonus_data` WHERE `entry` IN (302996, 312782, 316782, 320782);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(302996, 0.28, 0, 0.19, 0, 'Bristlebow (302997)'),
(312782, 0.28, 0, 0.19, 0, 'Bristlebow (312781)'),
(316782, 0.28, 0, 0.19, 0, 'Bristlebow (316781)'),
(320782, 0.28, 0, 0.19, 0, 'Bristlebow (320781)');

-- Captain''s Shield
DELETE FROM `spell_bonus_data` WHERE `entry` IN (303002, 312790, 316790, 320790);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(303002, 0.06, 0, 0.06, 0, 'Captain''s Shield (302999)'),
(312790, 0.028, 0, 0.0182, 0, 'Captain''s Shield (312789)'),
(316790, 0.0322, 0, 0.021, 0, 'Captain''s Shield (316789)'),
(320790, 0.0364, 0, 0.02366, 0, 'Captain''s Shield (320789)');

-- Cauterize
DELETE FROM `spell_bonus_data` WHERE `entry` IN (202137);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(202137, 0, 0, 0.05, 0, 'Cauterize (202137)');

-- Cinderstrike Mace
DELETE FROM `spell_bonus_data` WHERE `entry` IN (201171, 312468, 316468, 320468);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(201171, 0, 0.1, 0, 0, 'Cinderstrike Mace (201171)'),
(312468, 0, 0.04, 0, 0.026, 'Cinderstrike Mace (312468)'),
(316468, 0, 0.046, 0, 0.03, 'Cinderstrike Mace (316468)'),
(320468, 0, 0.052, 0, 0.034, 'Cinderstrike Mace (320468)');

-- Claw of Vagash
DELETE FROM `spell_bonus_data` WHERE `entry` IN (313773, 317773, 321773, 901557);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(313773, 0.08, 0, 0.052, 0, 'Claw of Vagash (313772)'),
(317773, 0.08, 0, 0.052, 0, 'Claw of Vagash (317772)'),
(321773, 0.08, 0, 0.052, 0, 'Claw of Vagash (321772)'),
(901557, 0.3, 0, 0.25, 0, 'Claw of Vagash (901556)');

-- Cleaved Flesh
DELETE FROM `spell_bonus_data` WHERE `entry` IN (304167, 313292, 317292, 321292);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(304167, 0, 0.05, 0, 0.05, 'Cleaved Flesh (304167)'),
(313292, 0, 0.04, 0, 0.04, 'Cleaved Flesh (313292)'),
(317292, 0, 0.046, 0, 0.046, 'Cleaved Flesh (317292)'),
(321292, 0, 0.052, 0, 0.052, 'Cleaved Flesh (321292)');

-- Cowl of the Stone Summoner
DELETE FROM `spell_bonus_data` WHERE `entry` IN (201014, 312208, 316208, 320208);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(201014, 0.01, 0, 0, 0, 'Cowl of the Stone Summoner (200999)'),
(312208, 0.096, 0, 0.0624, 0, 'Cowl of the Stone Summoner (312206)'),
(316208, 0.11, 0, 0.0724, 0, 'Cowl of the Stone Summoner (316206)'),
(320208, 0.125, 0, 0.0814, 0, 'Cowl of the Stone Summoner (320206)');

-- Crushim''s Tally
DELETE FROM `spell_bonus_data` WHERE `entry` IN (304074, 313110, 317110, 321110);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(304074, 0, 0.03, 0, 0, 'Crushim''s Tally (304075)'),
(313110, 0, 0.03, 0, 0, 'Crushim''s Tally (313109)'),
(317110, 0, 0.03, 0, 0, 'Crushim''s Tally (317109)'),
(321110, 0, 0.03, 0, 0, 'Crushim''s Tally (321109)');

-- Cursed Ritual
DELETE FROM `spell_bonus_data` WHERE `entry` IN (202103, 312647, 316647, 320647);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(202103, 0.05, 0, 0.05, 0, 'Cursed Ritual (202103)'),
(312647, 0.064, 0, 0.064, 0, 'Cursed Ritual (312647)'),
(316647, 0.074, 0, 0.074, 0, 'Cursed Ritual (316647)'),
(320647, 0.083, 0, 0.083, 0, 'Cursed Ritual (320647)');

-- Cursed Spirits
DELETE FROM `spell_bonus_data` WHERE `entry` IN (304216, 313396, 317396, 321396);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(304216, 0, 0.05, 0, 0.05, 'Cursed Spirits (304216)'),
(313396, 0, 0.04, 0, 0.026, 'Cursed Spirits (313396)'),
(317396, 0, 0.046, 0, 0.03, 'Cursed Spirits (317396)'),
(321396, 0, 0.052, 0, 0.034, 'Cursed Spirits (321396)');

-- Denflame Channeler
DELETE FROM `spell_bonus_data` WHERE `entry` IN (304071, 312544, 316544, 320544);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(304071, 0.08, 0, 0, 0, 'Denflame Channeler (202038)'),
(312544, 0.08, 0, 0.052, 0, 'Denflame Channeler (312543)'),
(316544, 0.092, 0, 0.06, 0, 'Denflame Channeler (316543)'),
(320544, 0.104, 0, 0.068, 0, 'Denflame Channeler (320543)');

-- Devour Pain
DELETE FROM `spell_bonus_data` WHERE `entry` IN (201069, 312312, 316312, 320312);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(201069, 0.04, 0, 0.04, 0, 'Devour Pain (201069)'),
(312312, 0.064, 0, 0.042, 0, 'Devour Pain (312312)'),
(316312, 0.074, 0, 0.048, 0, 'Devour Pain (316312)'),
(320312, 0.083, 0, 0.054, 0, 'Devour Pain (320312)');

-- Dustbringer
DELETE FROM `spell_bonus_data` WHERE `entry` IN (312218, 316218, 320218);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(312218, 0.04, 0, 0.026, 0, 'Dustbringer (312217)'),
(316218, 0.046, 0, 0.03, 0, 'Dustbringer (316217)'),
(320218, 0.052, 0, 0.034, 0, 'Dustbringer (320217)');

-- Elte Rune
DELETE FROM `spell_bonus_data` WHERE `entry` IN (201054, 312287, 316287, 320287);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(201054, 0, 0.01, 0, 0, 'Elte Rune (201054)'),
(312287, 0, 0.026, 0, 0.017, 'Elte Rune (312287)'),
(316287, 0, 0.03, 0, 0.02, 'Elte Rune (316287)'),
(320287, 0, 0.034, 0, 0.022, 'Elte Rune (320287)');

-- Executioner Axe - Item Spell proc dummy - unfinished
DELETE FROM `spell_bonus_data` WHERE `entry` IN (202077, 312607, 316607, 320607);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(202077, 0, 0, 0.03, 0, 'Executioner Axe - Item Spell proc dummy - unfinished (202076)'),
(312607, 0.04, 0, 0.04, 0, 'Executioner Axe - Item Spell proc dummy - unfinished (312606)'),
(316607, 0.046, 0, 0.046, 0, 'Executioner Axe - Item Spell proc dummy - unfinished (316606)'),
(320607, 0.052, 0, 0.052, 0, 'Executioner Axe - Item Spell proc dummy - unfinished (320606)');

-- Executioner''s Axe
DELETE FROM `spell_bonus_data` WHERE `entry` IN (304191, 313344, 317344, 321344);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(304191, 0, 0, 0.05, 0, 'Executioner''s Axe (304190)'),
(313344, 0, 0, 0.1, 0, 'Executioner''s Axe (313343)'),
(317344, 0, 0, 0.1, 0, 'Executioner''s Axe (317343)'),
(321344, 0, 0, 0.1, 0, 'Executioner''s Axe (321343)');

-- Fiery Attack
DELETE FROM `spell_bonus_data` WHERE `entry` IN (313811, 317811, 321811);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(313811, 0.04, 0, 0.04, 0, 'Fiery Attack (313810)'),
(317811, 0.04, 0, 0.04, 0, 'Fiery Attack (317810)'),
(321811, 0.04, 0, 0.04, 0, 'Fiery Attack (321810)');

-- Fiery Charge
DELETE FROM `spell_bonus_data` WHERE `entry` IN (201063, 312303, 316303, 320303);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(201063, 0.05, 0, 0.05, 0, 'Fiery Charge (201062)'),
(312303, 0.05, 0, 0.05, 0, 'Fiery Charge (312302)'),
(316303, 0.05888, 0, 0.05, 0, 'Fiery Charge (316302)'),
(320303, 0.065, 0, 0.05, 0, 'Fiery Charge (320302)');

-- Fire Strike
DELETE FROM `spell_bonus_data` WHERE `entry` IN (313765, 317765, 321765, 901552);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(313765, 0.2, 0, 0.2, 0, 'Fire Strike (313764)'),
(317765, 0.2, 0, 0.2, 0, 'Fire Strike (317764)'),
(321765, 0.2, 0, 0.2, 0, 'Fire Strike (321764)'),
(901552, 0.2, 0, 0.2, 0, 'Fire Strike (901553)');

-- Firebrand Libram
DELETE FROM `spell_bonus_data` WHERE `entry` IN (201101, 312359, 316359, 320359);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(201101, 0, 0.025, 0, 0.025, 'Firebrand Libram (201100)'),
(312359, 0, 0.0325, 0, 0.0325, 'Firebrand Libram (312358)'),
(316359, 0, 0.0325, 0, 0.0325, 'Firebrand Libram (316358)'),
(320359, 0, 0.0325, 0, 0.0325, 'Firebrand Libram (320358)');

-- Flamefist Claw
DELETE FROM `spell_bonus_data` WHERE `entry` IN (201134, 312410, 316410, 320410);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(201134, 0.05, 0, 0, 0, 'Flamefist Claw (201134)'),
(312410, 0.08, 0, 0.052, 0, 'Flamefist Claw (312410)'),
(316410, 0.092, 0, 0.06, 0, 'Flamefist Claw (316410)'),
(320410, 0.104, 0, 0.068, 0, 'Flamefist Claw (320410)');

-- Flamescale Spire
DELETE FROM `spell_bonus_data` WHERE `entry` IN (201129, 312403, 316403, 320403);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(201129, 0, 0.05, 0, 0, 'Flamescale Spire (201128)'),
(312403, 0, 0.055, 0, 0.0325, 'Flamescale Spire (312402)'),
(316403, 0, 0.063, 0, 0.0375, 'Flamescale Spire (316402)'),
(320403, 0, 0.072, 0, 0.0425, 'Flamescale Spire (320402)');

-- Flaming Wound
DELETE FROM `spell_bonus_data` WHERE `entry` IN (201006, 312224, 316224, 320224);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(201006, 0, 0.0167, 0, 0, 'Flaming Wound (201006)'),
(312224, 0, 0.017, 0, 0.011, 'Flaming Wound (312224)'),
(316224, 0, 0.019, 0, 0.012, 'Flaming Wound (316224)'),
(320224, 0, 0.022, 0, 0.014, 'Flaming Wound (320224)');

-- Forgefire Strike
DELETE FROM `spell_bonus_data` WHERE `entry` IN (303003, 312793, 316793, 320793);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(303003, 0.06, 0, 0.06, 0, 'Forgefire Strike (303003)'),
(312793, 0.06, 0, 0.06, 0, 'Forgefire Strike (312793)'),
(316793, 0.069, 0, 0.069, 0, 'Forgefire Strike (316793)'),
(320793, 0.078, 0, 0.078, 0, 'Forgefire Strike (320793)');

-- Fungal Strike
DELETE FROM `spell_bonus_data` WHERE `entry` IN (202144, 312747, 316747, 320747);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(202144, 0.3, 0, 0.02, 0, 'Fungal Strike (202144)'),
(312747, 0.08, 0, 0.08, 0, 'Fungal Strike (312747)'),
(316747, 0.092, 0, 0.092, 0, 'Fungal Strike (316747)'),
(320747, 0.104, 0, 0.104, 0, 'Fungal Strike (320747)');

-- Garren''s Pitchfork
DELETE FROM `spell_bonus_data` WHERE `entry` IN (303046, 312778, 316778, 320778);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(303046, 0, 0.02, 0, 0.02, 'Garren''s Pitchfork (302995)'),
(312778, 0, 0.1, 0, 0.1, 'Garren''s Pitchfork (312777)'),
(316778, 0, 0.1, 0, 0.1, 'Garren''s Pitchfork (316777)'),
(320778, 0, 0.1, 0, 0.1, 'Garren''s Pitchfork (320777)');

-- Gravedigger''s Delight - Item spell
DELETE FROM `spell_bonus_data` WHERE `entry` IN (303006, 312945, 316945, 320945);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(303006, 0, 0.02, 0, 0.02, 'Gravedigger''s Delight - Item spell (303110)'),
(312945, 0, 0.04, 0, 0.026, 'Gravedigger''s Delight - Item spell (312944)'),
(316945, 0, 0.046, 0, 0.03, 'Gravedigger''s Delight - Item spell (316944)'),
(320945, 0, 0.052, 0, 0.034, 'Gravedigger''s Delight - Item spell (320944)');

-- Graveyard Slicer
DELETE FROM `spell_bonus_data` WHERE `entry` IN (202092, 312629, 316629, 320629);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(202092, 0.03, 0, 0, 0, 'Graveyard Slicer (202091)'),
(312629, 0.08, 0, 0.08, 0, 'Graveyard Slicer (312628)'),
(316629, 0.092, 0, 0.092, 0, 'Graveyard Slicer (316628)'),
(320629, 0.104, 0, 0.104, 0, 'Graveyard Slicer (320628)');

-- Grim Sorcerer Curse
DELETE FROM `spell_bonus_data` WHERE `entry` IN (313519, 317519, 321519, 355044);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(313519, 0, 0.026, 0, 0.026, 'Grim Sorcerer Curse (313518)'),
(317519, 0, 0.03, 0, 0.03, 'Grim Sorcerer Curse (317518)'),
(321519, 0, 0.034, 0, 0.034, 'Grim Sorcerer Curse (321518)'),
(355044, 0, 0.02, 0, 0.02, 'Grim Sorcerer Curse (355043)');

-- Guide to Elven Restoration - Vol. I
DELETE FROM `spell_bonus_data` WHERE `entry` IN (303053, 312935, 316935, 320935);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(303053, 0.03, 0, 0.03, 0, 'Guide to Elven Restoration - Vol. I (303094)'),
(312935, 0.02, 0, 0.013, 0, 'Guide to Elven Restoration - Vol. I (312934)'),
(316935, 0.023, 0, 0.015, 0, 'Guide to Elven Restoration - Vol. I (316934)'),
(320935, 0.026, 0, 0.017, 0, 'Guide to Elven Restoration - Vol. I (320934)');

-- Hatefury Skull Totem
DELETE FROM `spell_bonus_data` WHERE `entry` IN (304140, 313240, 317240, 321240);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(304140, 0.05, 0, 0.05, 0, 'Hatefury Skull Totem (304139)'),
(313240, 0.08, 0, 0.052, 0, 'Hatefury Skull Totem (313239)'),
(317240, 0.092, 0, 0.06, 0, 'Hatefury Skull Totem (317239)'),
(321240, 0.104, 0, 0.068, 0, 'Hatefury Skull Totem (321239)');

-- Hatestrike
DELETE FROM `spell_bonus_data` WHERE `entry` IN (202049, 312567, 316567, 320567);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(202049, 0, 0, 0.03, 0, 'Hatestrike (202049)'),
(312567, 0.03, 0, 0.03, 0, 'Hatestrike (312567)'),
(316567, 0.03444, 0, 0.03444, 0, 'Hatestrike (316567)'),
(320567, 0.04, 0, 0.04, 0, 'Hatestrike (320567)');

-- Heretical Libram
DELETE FROM `spell_bonus_data` WHERE `entry` IN (304136, 313232, 317232, 321232);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(304136, 0.05, 0, 0.05, 0, 'Heretical Libram (304135)'),
(313232, 0.08, 0, 0.052, 0, 'Heretical Libram (313231)'),
(317232, 0.092, 0, 0.06, 0, 'Heretical Libram (317231)'),
(321232, 0.104, 0, 0.068, 0, 'Heretical Libram (321231)');

-- Hivebreaker''s Ward
DELETE FROM `spell_bonus_data` WHERE `entry` IN (304149, 313261, 317261, 321261);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(304149, 0, 0.05, 0, 0.05, 'Hivebreaker''s Ward (304148)'),
(313261, 0, 0.048, 0, 0.03, 'Hivebreaker''s Ward (313260)'),
(317261, 0, 0.055, 0, 0.034, 'Hivebreaker''s Ward (317260)'),
(321261, 0, 0.062, 0, 0.039, 'Hivebreaker''s Ward (321260)');

-- Icon of Hakkar
DELETE FROM `spell_bonus_data` WHERE `entry` IN (202026, 304197, 312525, 313356, 316525, 317356, 320525, 321356);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(202026, 0, 0, 0, 0.04, 'Icon of Hakkar (202027)'),
(304197, 0, 0.05, 0, 0.05, 'Icon of Hakkar (304196)'),
(312525, 0, 0.04, 0, 0.04, 'Icon of Hakkar (312524)'),
(313356, 0, 0.05, 0, 0.05, 'Icon of Hakkar (313355)'),
(316525, 0, 0.046, 0, 0.046, 'Icon of Hakkar (316524)'),
(317356, 0, 0.05, 0, 0.05, 'Icon of Hakkar (317355)'),
(320525, 0, 0.052, 0, 0.052, 'Icon of Hakkar (320524)'),
(321356, 0, 0.05, 0, 0.05, 'Icon of Hakkar (321355)');

-- Idol of Breathing Life
DELETE FROM `spell_bonus_data` WHERE `entry` IN (312488, 316488, 320488);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(312488, 0.06, 0, 0.04, 0, 'Idol of Breathing Life (312487)'),
(316488, 0.069, 0, 0.046, 0, 'Idol of Breathing Life (316487)'),
(320488, 0.078, 0, 0.052, 0, 'Idol of Breathing Life (320487)');

-- Ironfire
DELETE FROM `spell_bonus_data` WHERE `entry` IN (304055, 313078, 317078, 321078);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(304055, 0, 0, 0.03, 0, 'Ironfire (304055)'),
(313078, 0.06, 0, 0.06, 0, 'Ironfire (313078)'),
(317078, 0.06, 0, 0.06, 0, 'Ironfire (317078)'),
(321078, 0.06, 0, 0.06, 0, 'Ironfire (321078)');

-- Jungle Ring of Nature Influence
DELETE FROM `spell_bonus_data` WHERE `entry` IN (304103, 313166, 317166, 321166);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(304103, 0.06, 0, 0.06, 0, 'Jungle Ring of Nature Influence (304102)'),
(313166, 0.05, 0, 0.05, 0, 'Jungle Ring of Nature Influence (313164)'),
(317166, 0.0575, 0, 0.0575, 0, 'Jungle Ring of Nature Influence (317164)'),
(321166, 0.104, 0, 0.068, 0, 'Jungle Ring of Nature Influence (321164)');

-- Junior Mallet
DELETE FROM `spell_bonus_data` WHERE `entry` IN (312448, 316448, 320448);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(312448, 0.08, 0, 0.08, 0, 'Junior Mallet (312448)'),
(316448, 0.092, 0, 0.092, 0, 'Junior Mallet (316448)'),
(320448, 0.104, 0, 0.104, 0, 'Junior Mallet (320448)');

-- Kire, Exaltation of the Ancient Ones
DELETE FROM `spell_bonus_data` WHERE `entry` IN (312434, 316434, 320434);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(312434, 0, 0.266666, 0, 0, 'Kire, Exaltation of the Ancient Ones (312433) - strongest rank scaling'),
(316434, 0, 0.266666, 0, 0, 'Kire, Exaltation of the Ancient Ones (316433) - strongest rank scaling'),
(320434, 0, 0.266666, 0, 0, 'Kire, Exaltation of the Ancient Ones (320433) - strongest rank scaling');

-- Last Guardian
DELETE FROM `spell_bonus_data` WHERE `entry` IN (304019, 312997, 316997, 320997);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(304019, 0.05, 0, 0, 0, 'Last Guardian (304018)'),
(312997, 0.04, 0, 0.026, 0, 'Last Guardian (312996)'),
(316997, 0.046, 0, 0.03, 0, 'Last Guardian (316996)'),
(320997, 0.052, 0, 0.034, 0, 'Last Guardian (320996)');

-- Leeching Chop
DELETE FROM `spell_bonus_data` WHERE `entry` IN (313149, 317149, 321149);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(313149, 0.08, 0, 0.08, 0, 'Leeching Chop (313149)'),
(317149, 0.092, 0, 0.092, 0, 'Leeching Chop (317149)'),
(321149, 0.104, 0, 0.104, 0, 'Leeching Chop (321149)');

-- Libram of Amphibious Devotion
DELETE FROM `spell_bonus_data` WHERE `entry` IN (313460, 317460, 321460);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(313460, 0.06, 0, 0.06, 0, 'Libram of Amphibious Devotion (313459)'),
(317460, 0.0665, 0, 0.0665, 0, 'Libram of Amphibious Devotion (317459)'),
(321460, 0.073, 0, 0.073, 0, 'Libram of Amphibious Devotion (321459)');

-- Lightning
DELETE FROM `spell_bonus_data` WHERE `entry` IN (304128, 313214, 317214, 321214);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(304128, 0.06, 0, 0.06, 0, 'Lightning (304128)'),
(313214, 0.08, 0, 0.052, 0, 'Lightning (313214)'),
(317214, 0.092, 0, 0.06, 0, 'Lightning (317214)'),
(321214, 0.104, 0, 0.068, 0, 'Lightning (321214)');

-- Madness
DELETE FROM `spell_bonus_data` WHERE `entry` IN (304173, 313306, 317306, 321306);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(304173, 0.05, 0, 0.05, 0, 'Madness (304173)'),
(313306, 0.08, 0, 0.08, 0, 'Madness (313306)'),
(317306, 0.092, 0, 0.092, 0, 'Madness (317306)'),
(321306, 0.104, 0, 0.104, 0, 'Madness (321306)');

-- Moarg saw shield
DELETE FROM `spell_bonus_data` WHERE `entry` IN (304223, 313415, 317415, 321415);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(304223, 0, 0, 0, 0.05, 'Moarg saw shield (304222)'),
(313415, 0, 0.06, 0, 0.06, 'Moarg saw shield (313414)'),
(317415, 0, 0.06, 0, 0.06, 'Moarg saw shield (317414)'),
(321415, 0, 0.06, 0, 0.06, 'Moarg saw shield (321414)');

-- Mokrash''s Ring
DELETE FROM `spell_bonus_data` WHERE `entry` IN (312981, 316981, 320981);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(312981, 0.012, 0, 0.0078, 0, 'Mokrash''s Ring (312980)'),
(316981, 0.012, 0, 0.0078, 0, 'Mokrash''s Ring (316980)'),
(320981, 0.012, 0, 0.0078, 0, 'Mokrash''s Ring (320980)');

-- Moltenflow Tome
DELETE FROM `spell_bonus_data` WHERE `entry` IN (201111, 312373, 316373, 320373);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(201111, 0.02, 0, 0, 0, 'Moltenflow Tome (201109) - 2% SP per heal tick'),
(312373, 0.02, 0, 0, 0, 'Moltenflow Tome (312371) - 2% SP per heal tick'),
(316373, 0.02, 0, 0, 0, 'Moltenflow Tome (316371) - 2% SP per heal tick'),
(320373, 0.02, 0, 0, 0, 'Moltenflow Tome (320371) - 2% SP per heal tick');

-- Munitions Delivery Package
DELETE FROM `spell_bonus_data` WHERE `entry` IN (312864, 316864, 320864);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(312864, 0.02, 0, 0.02, 0, 'Munitions Delivery Package (312863)'),
(316864, 0.023, 0, 0.023, 0, 'Munitions Delivery Package (316863)'),
(320864, 0.026, 0, 0.026, 0, 'Munitions Delivery Package (320863)');

-- Noon''s Shade Relic
DELETE FROM `spell_bonus_data` WHERE `entry` IN (313285, 317285, 321285);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(313285, 0.05, 0, 0.05, 0, 'Noon''s Shade Relic (313284)'),
(317285, 0.05, 0, 0.05, 0, 'Noon''s Shade Relic (317284)'),
(321285, 0.05, 0, 0.05, 0, 'Noon''s Shade Relic (321284)');

-- Orb of Dawn
DELETE FROM `spell_bonus_data` WHERE `entry` IN (304127, 313211, 317211, 321211);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(304127, 0.05, 0, 0.05, 0, 'Orb of Dawn (304126)'),
(313211, 0.055, 0, 0.055, 0, 'Orb of Dawn (313210) - tier 1 AP+SP 0.055'),
(317211, 0.06, 0, 0.06, 0, 'Orb of Dawn (317210) - tier 2 AP+SP 0.06'),
(321211, 0.065, 0, 0.065, 0, 'Orb of Dawn (321210) - tier 3 AP+SP 0.065');

-- Overwatch Bow, Rusty Defias Gun
DELETE FROM `spell_bonus_data` WHERE `entry` IN (303010, 312786, 316786, 320786);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(303010, 0, 0.02, 0, 0.02, 'Overwatch Bow, Rusty Defias Gun (302998)'),
(312786, 0, 0.08, 0, 0.08, 'Overwatch Bow, Rusty Defias Gun (312785)'),
(316786, 0, 0.08, 0, 0.08, 'Overwatch Bow, Rusty Defias Gun (316785)'),
(320786, 0, 0.08, 0, 0.08, 'Overwatch Bow, Rusty Defias Gun (320785)');

-- Plague Purger
DELETE FROM `spell_bonus_data` WHERE `entry` IN (312727, 316727, 320727);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(312727, 0, 0.056, 0, 0.0364, 'Plague Purger (312726)'),
(316727, 0, 0.064, 0, 0.0424, 'Plague Purger (316726)'),
(320727, 0, 0.073, 0, 0.0474, 'Plague Purger (320726)');

-- Plaguebloom
DELETE FROM `spell_bonus_data` WHERE `entry` IN (202132, 312719, 316719, 320719);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(202132, 0, 0, 0.07, 0, 'Plaguebloom (202132)'),
(312719, 0.08, 0, 0.08, 0, 'Plaguebloom (312719)'),
(316719, 0.092, 0, 0.092, 0, 'Plaguebloom (316719)'),
(320719, 0.104, 0, 0.104, 0, 'Plaguebloom (320719)');

-- Plagued Pitchfork
DELETE FROM `spell_bonus_data` WHERE `entry` IN (312441, 316441, 320441);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(312441, 0, 0.04, 0, 0.04, 'Plagued Pitchfork (312441)'),
(316441, 0, 0.046, 0, 0.046, 'Plagued Pitchfork (316441)'),
(320441, 0, 0.052, 0, 0.052, 'Plagued Pitchfork (320441)');

-- Poisoned Arrow
DELETE FROM `spell_bonus_data` WHERE `entry` IN (304243, 313439, 317439, 321439);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(304243, 0.05, 0.01, 0.05, 0.01, 'Poisoned Arrow (304243)'),
(313439, 0.08, 0.04, 0.08, 0.04, 'Poisoned Arrow (313439)'),
(317439, 0.092, 0.046, 0.092, 0.046, 'Poisoned Arrow (317439)'),
(321439, 0.104, 0.052, 0.104, 0.052, 'Poisoned Arrow (321439)');

-- Qiarji''s Sting
DELETE FROM `spell_bonus_data` WHERE `entry` IN (201084, 312334, 316334, 320334);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(201084, 0, 0.03, 0, 0, 'Qiarji''s Sting (201084)'),
(312334, 0, 0.04, 0, 0.026, 'Qiarji''s Sting (312334)'),
(316334, 0, 0.046, 0, 0.03, 'Qiarji''s Sting (316334)'),
(320334, 0, 0.052, 0, 0.034, 'Qiarji''s Sting (320334)');

-- Ravenclaw Bone Necklace
DELETE FROM `spell_bonus_data` WHERE `entry` IN (303025, 312824, 316824, 320824);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(303025, 0.05, 0, 0.05, 0, 'Ravenclaw Bone Necklace (303036)'),
(312824, 0.08, 0, 0.052, 0, 'Ravenclaw Bone Necklace (312823)'),
(316824, 0.092, 0, 0.06, 0, 'Ravenclaw Bone Necklace (316823)'),
(320824, 0.104, 0, 0.068, 0, 'Ravenclaw Bone Necklace (320823) - tier 3 SP 0.13304 -> 0.104');

-- Ravenwind
DELETE FROM `spell_bonus_data` WHERE `entry` IN (312570, 316570, 320570);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(312570, 0.04, 0, 0.04, 0, 'Ravenwind (312570)'),
(316570, 0.046, 0, 0.046, 0, 'Ravenwind (316570)'),
(320570, 0.052, 0, 0.052, 0, 'Ravenwind (320570)');

-- Scalding Shells
DELETE FROM `spell_bonus_data` WHERE `entry` IN (312521, 316521, 320521);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(312521, 0.026, 0, 0.041, 0, 'Singed Flintlock Scalding Shells (T1) - 2.6% SP, 4.1% RAP'),
(316521, 0.026, 0, 0.041, 0, 'Singed Flintlock Scalding Shells (T2) - 2.6% SP, 4.1% RAP'),
(320521, 0.026, 0, 0.041, 0, 'Singed Flintlock Scalding Shells (T3) - 2.6% SP, 4.1% RAP');

-- Scarlet Wrath
DELETE FROM `spell_bonus_data` WHERE `entry` IN (202143, 312744, 316744, 320744);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(202143, 0.05, 0, 0.05, 0, 'Scarlet Wrath (202143)'),
(312744, 0.04, 0, 0.03, 0, 'Scarlet Wrath (312744)'),
(316744, 0.046, 0, 0.034, 0, 'Scarlet Wrath (316744)'),
(320744, 0.052, 0, 0.039, 0, 'Scarlet Wrath (320744)');

-- Scorching Arrow
DELETE FROM `spell_bonus_data` WHERE `entry` IN (304070, 313102, 317102, 321102);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(304070, 0, 0, 0, 0.03, 'Scorching Arrow (304070)'),
(313102, 0, 0.04, 0, 0.04, 'Scorching Arrow (313102)'),
(317102, 0, 0.04666, 0, 0.04, 'Scorching Arrow (317102)'),
(321102, 0, 0.052, 0, 0.04, 'Scorching Arrow (321102)');

-- Shadowflame Bolt
DELETE FROM `spell_bonus_data` WHERE `entry` IN (313864, 317864, 321864);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(313864, 0.08, 0.04, 0.052, 0.026, 'Shadowflame Bolt (313864)'),
(317864, 0.092, 0.046, 0.06, 0.03, 'Shadowflame Bolt (317864)'),
(321864, 0.104, 0.052, 0.068, 0.034, 'Shadowflame Bolt (321864)');

-- Shadowsilk Seared Cuirass
DELETE FROM `spell_bonus_data` WHERE `entry` IN (304233, 313378, 317378, 321378);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(304233, 0.03, 0, 0.03, 0, 'Shadowsilk Seared Cuirass (304206)'),
(313378, 0.02, 0, 0.013, 0, 'Shadowsilk Seared Cuirass (313376)'),
(317378, 0.023, 0, 0.015, 0, 'Shadowsilk Seared Cuirass (317376)'),
(321378, 0.026, 0, 0.017, 0, 'Shadowsilk Seared Cuirass (321376)');

-- Shaper''s Storm
DELETE FROM `spell_bonus_data` WHERE `entry` IN (313443, 317443, 321443);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(313443, 0.01, 0, 0.01, 0, 'Shaper''s Storm (313442)'),
(317443, 0.012, 0, 0.012, 0, 'Shaper''s Storm (317442)'),
(321443, 0.013, 0, 0.013, 0, 'Shaper''s Storm (321442)');

-- Sharpened Raptor Tooth
DELETE FROM `spell_bonus_data` WHERE `entry` IN (304003, 312970, 316970, 320970);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(304003, 0, 0.02, 0, 0.02, 'Sharpened Raptor Tooth (304002)'),
(312970, 0, 0.1, 0, 0.1, 'Sharpened Raptor Tooth (312969)'),
(316970, 0, 0.115, 0, 0.115, 'Sharpened Raptor Tooth (316969)'),
(320970, 0, 0.13, 0, 0.13, 'Sharpened Raptor Tooth (320969)');

-- Shockspike
DELETE FROM `spell_bonus_data` WHERE `entry` IN (303009, 312796, 316796, 320796);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(303009, 0.02, 0, 0.06, 0, 'Shockspike (303009)'),
(312796, 0.02, 0, 0.06, 0, 'Shockspike (312796)'),
(316796, 0.02, 0, 0.06, 0, 'Shockspike (316796)'),
(320796, 0.02, 0, 0.06, 0, 'Shockspike (320796)');

-- Slimeburst
DELETE FROM `spell_bonus_data` WHERE `entry` IN (313142, 317142, 321142);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(313142, 0.04, 0, 0.04, 0, 'Slimeburst (313142)'),
(317142, 0.04, 0, 0.04, 0, 'Slimeburst (317142)'),
(321142, 0.04, 0, 0.04, 0, 'Slimeburst (321142)');

-- Smash
DELETE FROM `spell_bonus_data` WHERE `entry` IN (304047, 313058, 317058, 321058);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(304047, 0.04, 0, 0.04, 0, 'Smash (304047)'),
(313058, 0.1, 0, 0.1, 0, 'Smash (313058)'),
(317058, 0.115, 0, 0.115, 0, 'Smash (317058)'),
(321058, 0.13, 0, 0.13, 0, 'Smash (321058)');

-- Sorrow Bolter
DELETE FROM `spell_bonus_data` WHERE `entry` IN (313289, 317289, 321289);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(313289, 0.04, 0, 0.04, 0, 'Sorrow Bolter (313288)'),
(317289, 0.04, 0, 0.04, 0, 'Sorrow Bolter (317288)'),
(321289, 0.04, 0, 0.04, 0, 'Sorrow Bolter (321288)');

-- Spark of Infernus
DELETE FROM `spell_bonus_data` WHERE `entry` IN (312228, 316228, 320228);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(312228, 0, 0.053, 0, 0.035, 'Spark of Infernus (312227)'),
(316228, 0, 0.061, 0, 0.04, 'Spark of Infernus (316227)'),
(320228, 0, 0.069, 0, 0.045, 'Spark of Infernus (320227)');

-- Stonebloom Idol
DELETE FROM `spell_bonus_data` WHERE `entry` IN (312552, 316552, 320552);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(312552, 0.02, 0, 0.02, 0, 'Stonebloom Idol (312550)'),
(316552, 0.02, 0, 0.02, 0, 'Stonebloom Idol (316550)'),
(320552, 0.02, 0, 0.02, 0, 'Stonebloom Idol (320550)');

-- Stonewalker''s Totem
DELETE FROM `spell_bonus_data` WHERE `entry` IN (312540, 316540, 320540);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(312540, 0.016, 0, 0.0104, 0, 'Stonewalker''s Totem (312538)'),
(316540, 0.018, 0, 0.01204, 0, 'Stonewalker''s Totem (316538)'),
(320540, 0.021, 0, 0.01404, 0, 'Stonewalker''s Totem (320538)');

-- Stormgarde Buckler
DELETE FROM `spell_bonus_data` WHERE `entry` IN (304144, 313250, 317250, 321250);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(304144, 0.05, 0, 0.05, 0, 'Stormgarde Buckler (304143)'),
(313250, 0.04, 0, 0.026, 0, 'Stormgarde Buckler (313249)'),
(317250, 0.046, 0, 0.03, 0, 'Stormgarde Buckler (317249)'),
(321250, 0.052, 0, 0.034, 0, 'Stormgarde Buckler (321249)');

-- Stormpiercer
DELETE FROM `spell_bonus_data` WHERE `entry` IN (304113, 313186, 317186, 321186);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(304113, 0.06, 0, 0.06, 0, 'Stormpiercer (304116)'),
(313186, 0.112, 0, 0.112, 0, 'Stormpiercer (313185)'),
(317186, 0.112, 0, 0.112, 0, 'Stormpiercer (317185)'),
(321186, 0.112, 0, 0.112, 0, 'Stormpiercer (321185)');

-- Stormslicer
DELETE FROM `spell_bonus_data` WHERE `entry` IN (201087, 312340, 316340, 320340);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(201087, 0.05, 0, 0.05, 0, 'Stormslicer (201087)'),
(312340, 0.064, 0, 0.042, 0, 'Stormslicer (312340)'),
(316340, 0.074, 0, 0.048, 0, 'Stormslicer (316340)'),
(320340, 0.083, 0, 0.054, 0, 'Stormslicer (320340)');

-- Stormwitch Staff
DELETE FROM `spell_bonus_data` WHERE `entry` IN (303001, 312856, 316856, 320856);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(303001, 0.02, 0, 0.06, 0, 'Stormwitch Staff (303052)'),
(312856, 0.02, 0, 0.06, 0, 'Stormwitch Staff (312855)'),
(316856, 0.02, 0, 0.06, 0, 'Stormwitch Staff (316855)'),
(320856, 0.02, 0, 0.06, 0, 'Stormwitch Staff (320855)');

-- Stubbed Toe
DELETE FROM `spell_bonus_data` WHERE `entry` IN (304076, 313113, 317113, 321113);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(304076, 0, 0, 0.03, 0, 'Stubbed Toe (304076)'),
(313113, 0, 0, 0.03, 0, 'Stubbed Toe (313113)'),
(317113, 0, 0, 0.03, 0, 'Stubbed Toe (317113)'),
(321113, 0, 0, 0.03, 0, 'Stubbed Toe (321113)');

-- Sulfuron Fortitude
DELETE FROM `spell_bonus_data` WHERE `entry` IN (304046, 313055, 317055, 321055);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(304046, 0.02, 0, 0.02, 0, 'Sulfuron Fortitude (304045)'),
(313055, 0.048, 0, 0.048, 0, 'Sulfuron Fortitude (313054)'),
(317055, 0.0552, 0, 0.0552, 0, 'Sulfuron Fortitude (317054)'),
(321055, 0.0624, 0, 0.0624, 0, 'Sulfuron Fortitude (321054)');

-- Tainted Wasteblade
DELETE FROM `spell_bonus_data` WHERE `entry` IN (202138, 312734, 316734, 320734);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(202138, 0.05, 0, 0.05, 0, 'Tainted Wasteblade (202139)'),
(312734, 0.08, 0, 0.052, 0, 'Tainted Wasteblade (312733)'),
(316734, 0.092, 0, 0.06, 0, 'Tainted Wasteblade (316733)'),
(320734, 0.104, 0, 0.068, 0, 'Tainted Wasteblade (320733)');

-- Talon Rip
DELETE FROM `spell_bonus_data` WHERE `entry` IN (304203, 313369, 317369, 321369);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(304203, 0, 0, 0, 0.05, 'Talon Rip (304203)'),
(313369, 0, 0.05, 0, 0.05, 'Talon Rip (313369)'),
(317369, 0, 0.058, 0, 0.058, 'Talon Rip (317369)'),
(321369, 0, 0.065, 0, 0.065, 'Talon Rip (321369)');

-- Tectonic Shift
DELETE FROM `spell_bonus_data` WHERE `entry` IN (201055, 312290, 316290, 320290);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(201055, 0.06, 0, 0.06, 0, 'Tectonic Shift (201055)'),
(312290, 0.048, 0, 0.0312, 0, 'Tectonic Shift (312290)'),
(316290, 0.055, 0, 0.0362, 0, 'Tectonic Shift (316290)'),
(320290, 0.062, 0, 0.0412, 0, 'Tectonic Shift (320290)');

-- The Undying Eye
DELETE FROM `spell_bonus_data` WHERE `entry` IN (304125, 313207, 317207, 321207);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(304125, 0.05, 0, 0.05, 0, 'The Undying Eye (304124)'),
(313207, 0.04, 0, 0.04, 0, 'The Undying Eye (313206) - tier 1 AP+SP like the base'),
(317207, 0.0466, 0, 0.0466, 0, 'The Undying Eye (317206) - tier 2 AP+SP like the base'),
(321207, 0.052, 0, 0.052, 0, 'The Undying Eye (321206) - tier 3 AP+SP like the base');

-- Thistlefur Fur Shroud
DELETE FROM `spell_bonus_data` WHERE `entry` IN (303065, 312881, 316881, 320881);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(303065, 0.02, 0, 0.02, 0, 'Thistlefur Fur Shroud (303066)'),
(312881, 0.02, 0, 0.02, 0, 'Thistlefur Fur Shroud (312880)'),
(316881, 0.02, 0, 0.02, 0, 'Thistlefur Fur Shroud (316880)'),
(320881, 0.02, 0, 0.02, 0, 'Thistlefur Fur Shroud (320880)');

-- Thunderer''s Fur Cloak
DELETE FROM `spell_bonus_data` WHERE `entry` IN (304115, 313182, 317182, 321182);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(304115, 0.04, 0, 0.04, 0, 'Thunderer''s Fur Cloak (304114)'),
(313182, 0, 0, 0.08, 0, 'Thunderer''s Fur Cloak (313181)'),
(317182, 0, 0, 0.092, 0, 'Thunderer''s Fur Cloak (317181)'),
(321182, 0, 0, 0.104, 0, 'Thunderer''s Fur Cloak (321181)');

-- Thunderfall Wand
DELETE FROM `spell_bonus_data` WHERE `entry` IN (303047, 312846, 316846, 320846);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(303047, 0.06, 0, 0.06, 0, 'Thunderfall Wand (303048)'),
(312846, 0.08, 0, 0.052, 0, 'Thunderfall Wand (312845)'),
(316846, 0.092, 0, 0.06, 0, 'Thunderfall Wand (316845)'),
(320846, 0.104, 0, 0.068, 0, 'Thunderfall Wand (320845)');

-- Time Stream Slasher
DELETE FROM `spell_bonus_data` WHERE `entry` IN (202052, 312574, 316574, 320574);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(202052, 0, 0, 0.04, 0, 'Time Stream Slasher (202053)'),
(312574, 0.08, 0, 0.052, 0, 'Time Stream Slasher (312573)'),
(316574, 0.092, 0, 0.06, 0, 'Time Stream Slasher (316573)'),
(320574, 0.104, 0, 0.068, 0, 'Time Stream Slasher (320573)');

-- Tome of Sundered Souls
DELETE FROM `spell_bonus_data` WHERE `entry` IN (304095, 313153, 317153, 321153);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(304095, 0, 0.01, 0, 0.01, 'Tome of Sundered Souls (304096)'),
(313153, 0, 0.04, 0, 0.04, 'Tome of Sundered Souls (313152)'),
(317153, 0, 0.046, 0, 0.046, 'Tome of Sundered Souls (317152)'),
(321153, 0, 0.052, 0, 0.052, 'Tome of Sundered Souls (321152)');

-- Torn Flesh
DELETE FROM `spell_bonus_data` WHERE `entry` IN (303017, 312802, 316802, 320802);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(303017, 0, 0.02, 0, 0.02, 'Torn Flesh (303017)'),
(312802, 0, 0.04, 0, 0.04, 'Torn Flesh (312802)'),
(316802, 0, 0.046, 0, 0.046, 'Torn Flesh (316802)'),
(320802, 0, 0.052, 0, 0.052, 'Torn Flesh (320802)');

-- Totem of Venc
DELETE FROM `spell_bonus_data` WHERE `entry` IN (312252, 316252, 320252);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(312252, 0.016, 0, 0.0104, 0, 'Totem of Venc (312251)'),
(316252, 0.018, 0, 0.01204, 0, 'Totem of Venc (316251)'),
(320252, 0.021, 0, 0.01404, 0, 'Totem of Venc (320251)');

-- Twilight Smite
DELETE FROM `spell_bonus_data` WHERE `entry` IN (313626, 317626, 321626, 809920);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(313626, 0.08, 0, 0.052, 0, 'Twilight Smite (313626)'),
(317626, 0.092, 0, 0.06, 0, 'Twilight Smite (317626)'),
(321626, 0.104, 0, 0.068, 0, 'Twilight Smite (321626)'),
(809920, 0.25, 0, 0, 0, 'Twilight Smite (809920)');

-- Venom infused screwdriver
DELETE FROM `spell_bonus_data` WHERE `entry` IN (304153, 313266, 317266, 321266);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(304153, 0, 0.0375, 0, 0.0375, 'Venom infused screwdriver (304152)'),
(313266, 0, 0.0375, 0, 0.0375, 'Venom infused screwdriver (313264)'),
(317266, 0, 0.043125, 0, 0.043125, 'Venom infused screwdriver (317264)'),
(321266, 0, 0.04875, 0, 0.04875, 'Venom infused screwdriver (321264)');

-- Veridian Eye
DELETE FROM `spell_bonus_data` WHERE `entry` IN (313515, 317515, 321515, 355041);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(313515, 0.063, 0, 0.026, 0, 'Veridian Eye Veridian Mist (T1) - 4% + 2.3% SP'),
(317515, 0.069, 0, 0.03, 0, 'Veridian Eye Veridian Mist (T2) - 4.6% + 2.3% SP'),
(321515, 0.075, 0, 0.034, 0, 'Veridian Eye Veridian Mist (T3) - 5.2% + 2.3% SP'),
(355041, 0.048, 0, 0, 0, 'Veridian Eye Veridian Mist - 2.5% + 2.3% SP');

-- Vilebranch Ritual Dagger
DELETE FROM `spell_bonus_data` WHERE `entry` IN (304201, 313366, 317366, 321366);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(304201, 0, 0, 0, 0.05, 'Vilebranch Ritual Dagger (304200)'),
(313366, 0, 0, 0, 0.05, 'Vilebranch Ritual Dagger (313365)'),
(317366, 0, 0, 0, 0.05, 'Vilebranch Ritual Dagger (317365)'),
(321366, 0, 0, 0, 0.05, 'Vilebranch Ritual Dagger (321365)');

-- Volley of Arrows
DELETE FROM `spell_bonus_data` WHERE `entry` IN (312590, 316590, 320590);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(312590, 0.026, 0, 0.041, 0, 'Elune''s Glow Volley of Arrows (T1) - 2.6% SP, 4.1% RAP'),
(316590, 0.026, 0, 0.041, 0, 'Elune''s Glow Volley of Arrows (T2) - 2.6% SP, 4.1% RAP'),
(320590, 0.026, 0, 0.041, 0, 'Elune''s Glow Volley of Arrows (T3) - 2.6% SP, 4.1% RAP');

-- Water Binder''s Staff
DELETE FROM `spell_bonus_data` WHERE `entry` IN (201021, 312247, 316247, 320247);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(201021, 0.05, 0, 0, 0, 'Water Binder''s Staff (201020)'),
(312247, 0.08, 0, 0.052, 0, 'Water Binder''s Staff (312246)'),
(316247, 0.092, 0, 0.06, 0, 'Water Binder''s Staff (316246)'),
(320247, 0.104, 0, 0.068, 0, 'Water Binder''s Staff (320246)');

-- Winter Star
DELETE FROM `spell_bonus_data` WHERE `entry` IN (202147);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(202147, 0, 0, 0.05, 0, 'Winter Star (202147)');

-- Worn Grunt Axe, Mother''s Loose Fang, Githyiss'' Dripping Fang
DELETE FROM `spell_bonus_data` WHERE `entry` IN (313527, 317527, 321527, 355047);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(313527, 0.06, 0, 0.039, 0, 'Worn Grunt Axe, Mother''s Loose Fang, Githyiss'' Dripping Fang (313526)'),
(317527, 0.069, 0, 0.04485, 0, 'Worn Grunt Axe, Mother''s Loose Fang, Githyiss'' Dripping Fang (317526)'),
(321527, 0.078, 0, 0.0507, 0, 'Worn Grunt Axe, Mother''s Loose Fang, Githyiss'' Dripping Fang (321526)'),
(355047, 0.06, 0, 0, 0, 'Worn Grunt Axe, Mother''s Loose Fang, Githyiss'' Dripping Fang (355046)');

-- Zaetar''s blessing
DELETE FROM `spell_bonus_data` WHERE `entry` IN (202054, 312767, 316767, 320767);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(202054, 0, 0.02, 0, 0.02, 'Zaetar''s blessing (202825)'),
(312767, 0, 0.02, 0, 0.013, 'Zaetar''s blessing (312766)'),
(316767, 0, 0.023, 0, 0.015, 'Zaetar''s blessing (316766)'),
(320767, 0, 0.026, 0, 0.017, 'Zaetar''s blessing (320766)');

-- Zapping Rod
DELETE FROM `spell_bonus_data` WHERE `entry` IN (201019, 312243, 316243, 320243);
INSERT INTO `spell_bonus_data` (`entry`, `direct_bonus`, `dot_bonus`, `ap_bonus`, `ap_dot_bonus`, `comments`) VALUES
(201019, 0.05, 0, 0, 0, 'Zapping Rod (201018)'),
(312243, 0.08, 0, 0.052, 0, 'Zapping Rod (312242)'),
(316243, 0.092, 0, 0.06, 0, 'Zapping Rod (316242)'),
(320243, 0.104, 0, 0.068, 0, 'Zapping Rod (320242)');
