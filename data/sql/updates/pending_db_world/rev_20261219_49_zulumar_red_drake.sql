-- Battle at the Bridge. The HD replacement for display 12821 has storm effects.
-- Display 31463 uses the red Northrend drake. Compensate for its 1.0 vs 1.5 DBC scale.
-- The helper keeps the original effective radius (2.25) and combat reach (4.5).
START TRANSACTION;

-- On replay, refresh only the model record owned by this helper.
DELETE FROM `creature_model_info`
WHERE `DisplayID` = 31463 AND `BoundingRadius` = 1.5 AND `CombatReach` = 3
  AND `Gender` = 2 AND `DisplayID_Other_Gender` = 0 AND `VerifiedBuild` = 0
  AND EXISTS (SELECT 1 FROM `creature_template_model`
              WHERE `CreatureID` = 255278 AND `Idx` = 0 AND `CreatureDisplayID` = 31463 AND `DisplayScale` = 1.5);
INSERT INTO `creature_model_info`
(`DisplayID`, `BoundingRadius`, `CombatReach`, `Gender`, `DisplayID_Other_Gender`, `VerifiedBuild`)
SELECT 31463, 1.5, 3, 2, 0, 0
FROM `creature_template_model`
WHERE `CreatureID` = 255278 AND `Idx` = 0
  AND ((`CreatureDisplayID` = 12821 AND `DisplayScale` = 1) OR (`CreatureDisplayID` = 31463 AND `DisplayScale` = 1.5))
ON DUPLICATE KEY UPDATE `DisplayID` = 31463;

UPDATE `creature_template_model`
SET `CreatureDisplayID` = 31463, `DisplayScale` = 1.5
WHERE `CreatureID` = 255278 AND `Idx` = 0 AND `CreatureDisplayID` = 12821 AND `DisplayScale` = 1;

COMMIT;
