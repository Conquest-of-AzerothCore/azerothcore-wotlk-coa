-- The world sends the whole display row at login, including ModelName. An empty string
-- produces the missing-model cube even when GameObjectDisplayInfo.dbc has the right path.
-- World\Expansion02\Doodads\BoreanTundra\Barnacles\borean_barnacleSM03.mdx
-- Preserve the corrected interaction bounds and both the 32 usable and 27 decorative shells.
UPDATE `gameobjectdisplayinfo_dbc`
SET `ModelName` = 0x576F726C645C457870616E73696F6E30325C446F6F646164735C426F7265616E54756E6472615C4261726E61636C65735C626F7265616E5F6261726E61636C65534D30332E6D6478
WHERE `ID` = 62717 AND `ModelName` = ''
    AND ABS(`GeoBoxMinX` + 0.08954428881) < 0.000001 AND ABS(`GeoBoxMinY` + 0.07499358803) < 0.000001
    AND ABS(`GeoBoxMinZ` + 0.008130323142) < 0.000001 AND ABS(`GeoBoxMaxX` - 0.06156802922) < 0.000001
    AND ABS(`GeoBoxMaxY` - 0.08210810274) < 0.000001 AND ABS(`GeoBoxMaxZ` - 0.06459286809) < 0.000001
    AND EXISTS (SELECT 1 FROM `gameobject_template` WHERE `entry` = 255014 AND `displayId` = 62717 AND `Data0` = 5001)
    AND NOT EXISTS (SELECT 1 FROM `gameobject_template` WHERE `displayId` = 62717 AND `entry` NOT IN (255014, 1000030));
