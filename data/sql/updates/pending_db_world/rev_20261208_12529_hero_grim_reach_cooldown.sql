-- Grim Reach capstone 818219: "This effect can only occur once every 15 seconds." The proc row carried no cooldown,
-- so Grim Strike could trigger on every periodic Shadow tick within melee range (#12529).
UPDATE `spell_proc` SET `Cooldown` = 15000 WHERE `SpellId` = 818219;
