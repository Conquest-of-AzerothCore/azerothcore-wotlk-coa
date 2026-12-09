-- Chronomancer (class 22) client text corrections approved by the owner (Q-ch-19 A, Q-ch-13 B, Q-ch-18 A and Q-ch-23 C,
-- 2026-12-09). Each text is the Spell.dbc string with only the words below changed; ToolTip NULL keeps the client's own.
-- Q-ch-19 T1 Decomposition 802597 (ADR 0021): one instance deals $s1 and the aura lasts 10 instances without haste.
-- Q-ch-19 T2 Flux Emitter 804435, Singularity Core 804438: the base duration is 5 sec (DurationIndex 28).
-- Q-ch-19 T3 Aeon of Protection 806292: the shield adds the level term of Protection 560374 (59 at level 60).
-- Q-ch-19 T4 Aeon of Renewal 806290 (ADR 0017): every Renewal tick heals $s1% of the Epoch heal.
-- Q-ch-19 T5 Null Orbs 572723 (ADR 0022): critical hits are multiplied by 1 + the spell critical chance, up to x2.
-- Q-ch-19 T6 Infinite Shield 520457, 520458: the heal carries the class factor of 887010; the coefficient is 0.25.
-- Q-ch-19 T7 Rapid Acceleration 570149 (ADR 0034): the instant heal is 12% (15% x the class factor).
-- Q-ch-19 T9 Gravity Bomb 801281: the Dark Star sentence is removed (its $s2 is 0).
-- Q-ch-19 T10 Frayed 510237: the silence lasts $d (4 sec).
-- Q-ch-19 T11 Infinite Keeper 806312: the damage formula is well formed (+ $SP*0.12).
-- Q-ch-19 T12 Arc Collision 524853: the aura text names Arcane Damage, as its description.
-- Q-ch-19 T13 Crystal Cannon 560134: the aura text names 2 wand attacks, as Wand Mastery 806216.
-- Q-ch-19 T14 Hasten 801304, The Bieko Effect 707312: the cooldowns named are the ones talent 706099 names.
-- Q-ch-19 T15 Mass Babify 520855: the cast takes 1 sec, so it is no longer instant.
-- Q-ch-19 T16 Slipstream 707565-707567: the new location is within 20 yds (RangeIndex 3, text of 707555).
-- Q-ch-19 T17 Shimmering Shard 806302: 806303 gives its damage and healing separately ($s1 and $s2).
-- Q-ch-19 T18 Rippling Oblivion 560386: the damage radius is that of 560387 ($560387a, 20 yds).
-- Q-ch-13 B Wonders of Time 560541: only direct healing grants Endless Sands.
-- Q-ch-18 A Discovery 704197: the bonus hit adds the per-level points of 806201 and names the weapon damage it carries.
-- Q-ch-23 C Timerend 801291, 501831-501835, 572578 (ADR 0041): the damage adds 0.19 x spell power per tick.
DELETE FROM `coa_client_spell_description` WHERE `ID` IN (501831, 501832, 501833, 501834, 501835, 510237, 520457, 520458, 520855, 524853, 560134, 560386, 560541, 570149, 572578, 572723, 704197, 707312, 707565, 707566, 707567, 801281, 801291, 801304, 802597, 804435, 804438, 806290, 806292, 806302, 806312);
INSERT INTO `coa_client_spell_description` (`ID`, `Description`, `ToolTip`) VALUES
(501831, 'Rend the fabric of time, dealing ${($d*1000/$t1)*($m1+0+$SP*0.19)} Chromatic Damage over $d.\r\n\r\n@ext:Haste does not decrease the duration but increases the total instances of damage.:ext@', NULL),
(501832, 'Rend the fabric of time, dealing ${($d*1000/$t1)*($m1+0+$SP*0.19)} Chromatic Damage over $d.\r\n\r\n@ext:Haste does not decrease the duration but increases the total instances of damage.:ext@', NULL),
(501833, 'Rend the fabric of time, dealing ${($d*1000/$t1)*($m1+0+$SP*0.19)} Chromatic Damage over $d.\r\n\r\n@ext:Haste does not decrease the duration but increases the total instances of damage.:ext@', NULL),
(501834, 'Rend the fabric of time, dealing ${($d*1000/$t1)*($m1+0+$SP*0.19)} Chromatic Damage over $d.\r\n\r\n@ext:Haste does not decrease the duration but increases the total instances of damage.:ext@', NULL),
(501835, 'Rend the fabric of time, dealing ${($d*1000/$t1)*($m1+0+$SP*0.19)} Chromatic Damage over $d.\r\n\r\n@ext:Haste does not decrease the duration but increases the total instances of damage.:ext@', NULL),
(510237, 'Stop your enemies'' timeline, interrupting their spell cast for $d.\r\n\r\nSuccessfully interrupting an enemy will additionally silence them for $d.', NULL),
(520457, 'Shield an ally with 10 charges of |cFFFFFFFFInfinite Shield|r for $d. Each time they take damage, they will be healed for ${($520458m1+$520458ppl1+$SP*.25)*((100+$887010ppl3)/100)} and lose 1 charge.\r\n\r\nCan only occur once per sec and can only affect 1 target at a time.', NULL),
(520458, 'You will heal for ${$m1+0+$SP*.25} health when you take damage.', 'You will heal for ${$m1+$ppl1+$SP*.25} health when you take damage.'),
(520855, 'Transform all enemies into a baby, preventing them from acting for $d (8 sec vs players), damage dealt will interrupt this effect. \r\n\r\nWhile babified, enemies will rapidly regenerate health. \r\n\r\nScales with modifiers to |cffffffffBabify|r.', NULL),
(524853, '|cffd480ffDistortion Spell|r\r\nCreate a timestorm around an enemy that causes them and up to $i nearby enemies to take ${($d*1000/$T1)*($m1+0+$SP*0.12)} Arcane damage, repeating over $d. \r\n\r\nDuration increased by $/1000;807711s1 sec for each |cffffffffEcho Fragment|r consumed. ', 'Dealing ${$w1} Arcane Damage to enemies within $a1 yds.'),
(560134, '', 'launches 2 wand attacks'),
(560386, '|cFFFFFFFFRipple|r deals periodic damage to enemies within $560387a yds for ${$560387m1+$560387ppl1+$SP*0.385} every $560388t sec.', NULL),
(560541, 'Increases the spell haste of all party and raid members by $s1%.\n\nDoes not stack with similar effects.\r\n\r\nAdditionally, all direct healing done now has a $h% chance to grant you |cffffffffEndless Sands|r.@s:806728:0@', NULL),
(570149, 'Increases the bonus healing scaling of |cffffffffAccelerated Recovery|r by $s1%.\r\n\r\nYour |cffffffffAccelerated Recovery|r instantly heals the target for 12% of the total periodic effect.', NULL),
(572578, 'Rend the fabric of time, dealing ${($d*1000/$t1)*($m1+0+$SP*0.19)} Chromatic Damage over $d.\r\n\r\n@ext:Haste does not decrease the duration but increases the total instances of damage.:ext@', NULL),
(572723, 'Increases the critical damage of |cffffffffChromatic Shard|r and |cffffffffAnomaly Spikes|r by a percentage equal to your spell critical strike chance, up to a maximum of 100%.', 'Increases the critical damage of |cffffffffChromatic Shard|r and |cffffffffAnomaly Spikes|r by a percentage equal to your spell critical strike chance, up to a maximum of 100%.'),
(704197, 'At 3 stacks, your next |cFFFFFFFFWand of Time|r or |cFFFFFFFFArtificer''s Wand|r causes an additional strike for weapon damage plus ${$806201m1+$806201ppl1+$spa*0.212+$spi*0.25+$RAP*0.1} Arcane Damage, scaling with Spirit.', NULL),
(707312, 'While |cfffffffHasten|r is active the cooldowns of |cffffffffDimensional Divergence|r, |cffffffffTemporal Anomaly|r, and |cffffffffTemporal Focus|r are reduced by 10% every 2 sec.', NULL),
(707565, 'Target an enemy and slip them into another dimension for $d, banishing them and making them immune to damage.\r\n\r\nActivate this abilty again before the duration expires to choose a new location to place that enemy within 20 yds.', NULL),
(707566, 'Activate this abilty before the duration of |cffffffffSlipstream|r on your target expires to choose a new location to place that enemy within 20 yds.', NULL),
(707567, 'Activate this abilty before the duration of |cffffffffSlipstream|r on your target expires to choose a new location to place that enemy within 20 yds.', NULL),
(801281, 'Place a gravity bomb on the target. After $d they explode for ${($801282m1+$801282ppl1+$SP*1.2+$RAP*0.3)} Chromatic Damage in a $801254a1 yds radius.\r\n\r\nDirectly before the explosion occurs, all enemies within $801254a2 yds are teleported to the initial target.', NULL),
(801291, 'Rend the fabric of time, dealing ${($d*1000/$t1)*($m1+0+$SP*0.19)} Chromatic Damage over $d.\r\n\r\n@ext:Haste does not decrease the duration but increases the total instances of damage.:ext@', NULL),
(801304, 'Hasten time for an ally, increasing movement speed and haste by $s1%$?s706107[ and granting them a $803382h% chance when they deal damage to strike the target an additional time equal to $803382s1% of the damage dealt][]. Lasts $d.$?s706099[\r\n\r\nWhile active the cooldowns of |cffffffffDimensional Divergence|r, |cffffffffTemporal Anomaly|r, and |cffffffffTemporal Focus|r are reduced by $707312s1% every $712371t1 sec.][]', NULL),
(802597, '$?s92120[|cffd480ffDistortion Spell|r\r\n][]Decompose an enemy, dealing $s1 Chromatic Damage in each of 10 instances over $d (more with haste). This damage is dealt slowly, and accelerates as it reaches the full duration. $?s92120[ \r\n\r\nDamage increased by $804455s1% for each |cffffffffEcho Fragment|r consumed.][]\r\n\r\n@ext:Haste does not decrease the duration but increases the total instances of damage.:ext@', 'Deals $s1 damage in each of 10 instances over $d (more with haste).'),
(804435, '|cFFC49A6CContinuum Spell|r\r\nEmpower Wand attacks to affect up to ${$m1-1} additional nearby enemies for 5 sec plus $/1000;804455s2 sec per |cffffffffEcho Fragment|r. \r\n\r\nAffected attacks deal less damage per additional enemy hit.\r\n\r\nCan only have 1 |cFFC49A6CContinuum|r spell active at a time.', NULL),
(804438, '|cFFC49A6CContinuum Spell|r\r\nEmpower your Wand attacks to deal an additional $804437s2% Ranged Weapon Damage plus ${$804437m1+$SP*0.25+$RAP*0.12} additional Arcane damage for 5 sec plus $/1000;804455s2 sec per |cffffffffEcho Fragment|r.\r\n\r\nCan only have 1 |cFFC49A6CContinuum|r spell active at a time.', NULL),
(806290, 'Reduces |cffffffffEpoch|r''s healing by $s2%, increases its critical strike chance by $s3%, and |cffffffffEpoch|r now heals for an additional $s1% of the amount healed every sec for $560355d.\r\n\r\n@ext:Shares a cooldown with other |cffffffffAeon|r spells. Healing done by this ability cannot critically hit.:ext@', 'Reduces |cffffffffEpoch|r''s healing by ${$w2}% and increases its critical strike chance by ${$w3}% and causes Epoch to heal for an additional $s1% of the amount healed every sec for $560355d.'),
(806292, 'Increases |cffffffffEpoch|r''s cast time by $s2%, healing done by $s3%, and |cffffffffEpoch|r now applies a damage absorption shield equal to $s1% of the amount healed plus ${$560374ppl1} for $560374d.\r\n\r\n@ext:Shares a cooldown with other |cffffffffAeon|r spells.:ext@', 'Increases |cffffffffEpoch|r''s cast time by ${$w2}%, healing done by ${$w3}%, and causes it to apply a damage absorption shield equal to ${$w1}% of the amount healed plus ${$560374ppl1} for $560374d.'),
(806302, 'Activating |cffffffffAeon|r spells now grants you $806303s1% increased damage and $806303s2% increased healing for $806303d, stacking $806303u times.', '|cffffffffAeon|r spells grant you $806303s1% increased damage and $806303s2% increased healing for $806303d, stacking $806303u times.'),
(806312, 'Using |cffffffffUnmake|r on an enemy affected by your |cffffffffTimerend|r now causes the enemy to erupt in a vortex of sand, dealing ${$806313m1+$806313ppl1+$SP*0.12} Chromatic Damage every $806313t1 sec to up to $806313i enemies for $806313d in an $806313a1 yd radius.', NULL);
