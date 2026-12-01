-- Gladiator's Vestments (954150), the leather PvP set bonus: "For each second you do not attack an enemy you become
-- increasingly Ravenous, making your next melee attack cause bonus damage ... This effect cannot trigger more than
-- once every 10 seconds." Spell.dbc gives it ProcFlags 20 and no spell_proc row, so SpellMgr::LoadSpellProcs
-- generated one with every spell type and no cooldown: melee-class abilities that deal no damage, such as Ranger
-- Instinct (801434, self-cast) and Blackjack (520568, a sap), cast Ravenous Strike (954153) at their target, and
-- that damage broke Elude and the sap.
-- ProcFlags 20: done melee auto attack and done melee-class spell; SpellTypeMask 1: damage; SpellPhaseMask 2: hit;
-- DisableEffectsMask 1: effect 0 is the periodic Ravenous stack builder, as the generated row had it.
-- Chance 100 is 954150's Spell.dbc ProcChance; Cooldown 10000 is the tooltip's once every 10 seconds.
DELETE FROM `spell_proc` WHERE `SpellId` = 954150;
INSERT INTO `spell_proc` (`SpellId`, `SchoolMask`, `SpellFamilyName`, `SpellFamilyMask0`, `SpellFamilyMask1`,
    `SpellFamilyMask2`, `ProcFlags`, `SpellTypeMask`, `SpellPhaseMask`, `HitMask`, `AttributesMask`,
    `DisableEffectsMask`, `ProcsPerMinute`, `Chance`, `Cooldown`, `Charges`) VALUES
(954150, 0, 0, 0, 0, 0, 20, 1, 2, 0, 0, 1, 0, 100, 10000, 0);
