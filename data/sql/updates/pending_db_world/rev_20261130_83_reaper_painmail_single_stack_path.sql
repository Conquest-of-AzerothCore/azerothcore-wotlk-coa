-- Painmail 801325 added two stacks per hit: HandleAscensionReaperPainmailHit (one stack, no refresh) and this
-- proc row (800171 -> ModifyAscensionAuraStacks -> Aura::ModStackAmount, which refreshes the duration).
-- The hit handler alone keeps "Additional applications do not refresh the effect."
DELETE FROM `spell_proc` WHERE `SpellId` = 801325;
