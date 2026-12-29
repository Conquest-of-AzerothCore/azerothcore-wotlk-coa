-- Fallen Aspirant corpses (2300512) could be opened from across the Moonlit Ossuary: their display's DBC row holds
-- a placeholder 96 by 87 yard box, and GameObject::IsAtInteractDistance adds the spell range to that box. Use the
-- vertex bounds of the model, AQ_mummy03.m2. ModelName repeats the DBC's path, because clients receive the whole
-- row. The Remains of Riscell's relatives (2300540, 2300543) share the display.
DELETE FROM `gameobjectdisplayinfo_dbc` WHERE `ID` = 84863;
INSERT INTO `gameobjectdisplayinfo_dbc` (`ID`, `ModelName`, `GeoBoxMinX`, `GeoBoxMinY`, `GeoBoxMinZ`, `GeoBoxMaxX`,
    `GeoBoxMaxY`, `GeoBoxMaxZ`) VALUES
(84863,
    CONCAT_WS(CHAR(92 USING utf8mb4), 'World', 'KALIMDOR', 'SILITHUS', 'PASSIVEDOODADS', 'Mummies', 'AQ_mummy03.mdx'),
    -1.2018639, -0.41277048, -0.044859085, 1.2018639, 0.43152478, 0.39385366);
