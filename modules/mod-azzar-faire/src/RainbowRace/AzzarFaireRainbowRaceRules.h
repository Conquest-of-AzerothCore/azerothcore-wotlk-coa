#ifndef AZZAR_FAIRE_RAINBOW_RACE_RULES_H
#define AZZAR_FAIRE_RAINBOW_RACE_RULES_H

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <numbers>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace AzzarFaire::RainbowRace
{
    struct Point
    {
        float x;
        float y;
        float z;
    };

    struct Spot
    {
        float x;
        float y;
        float z;
        float o;
    };

    struct Pad
    {
        float x;
        float y;
        float z;
        int32_t point;
    };

    struct Box
    {
        float x;
        float y;
        float z;
        int32_t point;
        uint32_t row;
    };

    struct Coin
    {
        float x;
        float y;
        float z;
        int32_t point;
        uint32_t group;
    };

    constexpr uint32_t MapId = 960;
    constexpr uint32_t FaireMap = 909;
    constexpr Spot FaireSpot = { -1783.32f, -12080.17f, 62.6f, 3.61f };
    constexpr uint32_t Laps = 3;
    constexpr uint32_t MaxPlayers = 5;
    constexpr float JoinRange = 40.0f;
    constexpr float KartSpeed = 4.1f;
    constexpr int32_t Direction = -1;
    constexpr int32_t GridBack = 1;
    constexpr std::array<float, 5> GridSide = { 0.0f, -5.0f, 5.0f, -10.0f, 10.0f };
    constexpr uint32_t ArriveWaitMs = 6000;
    constexpr uint32_t ArriveMaxMs = 30000;
    constexpr uint32_t CountdownSeconds = 10;
    constexpr uint32_t LobbyMaxMs = 300000;
    constexpr uint32_t PendingTimeoutMs = 90000;
    constexpr float PadRadius = 3.5f;
    constexpr uint32_t PadBoostMs = 3000;
    constexpr int32_t PadNear = 2;
    constexpr float PadMaxDz = 5.0f;
    constexpr Spot HostSpot = { -1536.8308f, -4788.413f, 0.6442602f, 3.135657f };
    constexpr int32_t Window = 10;
    constexpr uint32_t MaxPutBacks = 8;
    constexpr float OffTrackDistance = 40.0f;
    constexpr float FallBelow = 12.0f;
    constexpr uint32_t EndAfterFirstMs = 90000;
    constexpr uint32_t MaxRaceMs = 12 * 60000;
    constexpr uint32_t Tickets = 300;
    constexpr uint32_t WinTickets = 500;
    constexpr uint32_t WinRunes = 4000;
    constexpr float BoxUp = 0.3f;
    constexpr float BoxDrop = 12.0f;
    constexpr float BoxReach = 2.9f;
    constexpr uint32_t BoxRespawnMs = 4000;
    constexpr uint32_t RollMs = 3000;
    constexpr int32_t PickupNear = 2;
    constexpr float PickupMaxDz = 7.0f;
    constexpr float CoinUp = 1.0f;
    constexpr float CoinReach = 2.7f;
    constexpr uint32_t CoinRespawnMs = 8000;
    constexpr uint32_t CoinMax = 10;
    constexpr uint32_t CoinSpeedMs = 4000;
    constexpr uint32_t HitCoins = 3;
    constexpr std::array<float, 3> NitroBonus = { 0.25f, 0.40f, 0.60f };
    constexpr uint32_t NitroMs = 3000;
    constexpr uint32_t StageCooldownMs = 3000;
    constexpr float PadBonus = 0.45f;
    constexpr float CoinSpeedBonus = 0.20f;
    constexpr float SlipBonus = 0.12f;
    constexpr float MaxBonus = 2.0f;
    constexpr float SlipMinDistance = 3.0f;
    constexpr float SlipDistance = 16.0f;
    constexpr float SlipMaxDz = 4.0f;
    constexpr float SlipCosine = 0.92f;
    constexpr uint32_t SlipAfterMs = 750;
    constexpr uint32_t SlipHoldMs = 1500;
    constexpr uint32_t DraftAchievementCount = 3;
    constexpr uint32_t StickyMs = 3500;
    constexpr float StickySlow = 0.5f;
    constexpr uint32_t ShrinkMs = 4500;
    constexpr float ShrinkSlow = 0.6f;
    constexpr float ShrinkScale = 0.4f;
    constexpr uint32_t StunMs = 1200;
    constexpr uint32_t ImmuneAfterStunMs = 1500;
    constexpr uint32_t HornCooldownMs = 1000;
    constexpr float KlaxonHearRange = 60.0f;
    constexpr float SonicHornRadius = 11.0f;
    constexpr float SonicHornMaxDz = 6.0f;
    constexpr uint32_t SonicHornStickyMs = 2000;
    constexpr uint32_t FuryMs = 16000;
    constexpr float FuryMultiplier = 2.2f;
    constexpr uint32_t FuryDisplay = 137873;
    constexpr float FuryScale = 1.0f;
    constexpr float FuryReach = 5.0f;
    constexpr float FuryMaxDz = 5.0f;
    constexpr float RocketSpeed = 90.0f;
    constexpr float GreenRocketSpeed = 100.0f;
    constexpr uint32_t RocketMinMs = 400;
    constexpr uint32_t RocketMaxMs = 5000;
    constexpr uint32_t SapphireStickyMs = 3000;
    constexpr int32_t GreenAimPoints = 3;
    constexpr float GreenRadius = 7.0f;
    constexpr float GreenMaxDz = 8.0f;
    constexpr uint32_t GreenAchievementHits = 2;
    constexpr float HazardBehind = 4.5f;
    constexpr float HazardHeight = 0.2f;
    constexpr uint32_t OilLifeMs = 22000;
    constexpr uint32_t OilArmMs = 1500;
    constexpr float OilReach = 3.2f;
    constexpr float OilMaxDz = 6.0f;
    constexpr uint32_t GrenadeLifeMs = 3000;
    constexpr uint32_t GrenadeFuseMs = 1000;
    constexpr float GrenadeRadius = 8.0f;
    constexpr float GrenadeMaxDz = 6.0f;
    constexpr uint32_t GrenadeDespawnMs = 1200;
    constexpr uint32_t HazardExtraLifeMs = 1000;
    constexpr uint32_t PodiumMs = 35000;
    constexpr uint32_t ClosingPodiumMs = 10000;
    constexpr uint32_t AfterMaxMs = 300000;
    constexpr uint32_t FireworkMs = 900;
    constexpr uint32_t KartLifeMs = 15 * 60000;
    constexpr uint32_t HostLifeMs = LobbyMaxMs + 180000;
    constexpr uint32_t PortalLifeMs = AfterMaxMs + 60000;
    constexpr uint32_t LauncherLifeMs = EndAfterFirstMs + PodiumMs + 60000;
    constexpr float LauncherHeight = 6.0f;
    constexpr uint32_t FallerLifeMs = 20000;
    constexpr uint32_t LostCoinLifeMs = 2500;
    constexpr float LostCoinRadius = 3.5f;
    constexpr float LostCoinHeight = 1.5f;
    constexpr uint32_t PodiumGoRespawnSeconds = 600;
    constexpr uint32_t TickMs = 250;
    constexpr uint32_t SpeedResendMs = 2000;
    constexpr float SpeedResendStep = 0.01f;
    constexpr uint32_t FirstStandingsMs = 10000;
    constexpr float PassMargin = 0.4f;
    constexpr uint32_t PassThrottleMs = 4000;
    constexpr float YardsPerPoint = 12.0f;
    constexpr float MetresPerYard = 0.9144f;
    constexpr int32_t MaxShownGap = 10;
    constexpr float TeleportedDistance = 60.0f;
    constexpr float LookAheadTicks = 7.0f * 0.3f;
    constexpr uint32_t BusyMs = 3000;
    constexpr uint32_t ReboardMs = 700;
    constexpr uint32_t AutomoveBackMs = 2000;
    constexpr std::array<uint32_t, 2> DressKartMs = { 600, 1800 };
    constexpr uint32_t SendHomeDelayMs = 600;
    constexpr uint32_t SeatDelayMs = 1500;
    constexpr uint32_t BeamOffMs = 1200;
    constexpr uint32_t NagMs = 4000;
    constexpr uint32_t PodiumTeleportMs = 500;
    constexpr uint32_t KartDespawnMs = 300;
    constexpr float KartHeight = 0.3f;
    constexpr float TeleportHeight = 0.5f;

    constexpr uint32_t BrummEntry = 371923;
    constexpr uint32_t KartEntry = 99550;
    constexpr uint32_t CreditEntry = 379171;
    constexpr uint32_t BoxEntry = 99555;
    constexpr uint32_t FallerEntry = 99549;
    constexpr uint32_t CoinEntry = 99576;
    constexpr uint32_t TarEntry = 99575;
    constexpr uint32_t BombEntry = 99577;
    constexpr uint32_t LauncherEntry = 99554;
    constexpr uint32_t PortalEntry = 9997810;
    constexpr uint32_t PodiumGoEntry = 9997810;

    constexpr uint32_t SpellRide = 46598;
    constexpr uint32_t SpellStun = 255620;
    constexpr uint32_t SpellReturn = 255753;
    constexpr uint32_t SpellReady = 257210;
    constexpr uint32_t SpellAutomove = 255634;
    constexpr uint32_t SpellReadyGo = 257212;
    constexpr uint32_t SpellGridStun = 257214;
    constexpr uint32_t SpellAccelerationZone = 255723;
    constexpr uint32_t SpellSlipstream = 255724;
    constexpr uint32_t SpellBoxVisual = 255654;
    constexpr uint32_t SpellCoinVisual = 255704;
    constexpr uint32_t SpellCoinPlus = 255710;
    constexpr uint32_t SpellCoinMinus = 255751;
    constexpr uint32_t SpellCoinIconZero = 255739;
    constexpr uint32_t SpellCoinSpeed = 255750;
    constexpr uint32_t SpellNitro1 = 255698;
    constexpr uint32_t SpellNitro2 = 255699;
    constexpr uint32_t SpellNitro3 = 255700;
    constexpr uint32_t SpellOil = 255695;
    constexpr uint32_t SpellSticky = 255696;
    constexpr uint32_t SpellRearGrenade = 255705;
    constexpr uint32_t SpellGrenadeVisual = 255706;
    constexpr uint32_t SpellBoom = 255707;
    constexpr uint32_t SpellGreenRocket = 255702;
    constexpr uint32_t SpellSonicHorn = 255711;
    constexpr uint32_t SpellKlaxon = 257217;
    constexpr uint32_t SpellLightningStorm = 255713;
    constexpr uint32_t SpellSpark = 255714;
    constexpr uint32_t SpellObsidianFury = 255715;
    constexpr uint32_t SpellCrimsonRocket = 255716;
    constexpr uint32_t SpellCrimsonMissile = 255717;
    constexpr uint32_t SpellSapphireRocket = 255718;
    constexpr uint32_t SpellSapphireMissile = 255720;
    constexpr uint32_t SpellSapphireMark = 255721;
    constexpr uint32_t SpellFallerTemplateAura = 255651;
    constexpr std::array<uint32_t, 3> SpellFireworks = { 255883, 255884, 255885 };

    constexpr uint32_t SoundTheme = 214904;
    constexpr uint32_t SoundStart = 214905;
    constexpr uint32_t SoundRoll = 214906;
    constexpr uint32_t SoundPickup = 214907;
    constexpr uint32_t SoundKlaxon = 215107;

    constexpr uint32_t PortalDisplay = 137860;
    constexpr uint32_t HostMountDisplay = 137865;
    constexpr std::array<uint32_t, 5> KartLooks = { 137649, 137651, 137652, 137653, 137649 };
    constexpr uint32_t FallerFaction = 35;
    constexpr uint32_t FallerUnitFlags = 33554434;
    constexpr float FallerWalkFactor = 2.8f;
    constexpr float FallerMinSeconds = 0.5f;
    constexpr float ReferenceSpeed = 7.0f;

    constexpr uint32_t AchievementFirstMatch = 90142;
    constexpr uint32_t AchievementSafeRoad = 90149;
    constexpr uint32_t AchievementWinner = 90150;
    constexpr uint32_t AchievementAim = 90160;
    constexpr uint32_t AchievementDraft = 90161;
    constexpr uint32_t QuestBase = 1650229;
    constexpr uint32_t QuestDaily = 1650268;
    constexpr uint32_t TextGreet = 1200149;
    constexpr uint32_t TextMore = 1200150;
    constexpr uint32_t TextPortal = 1200245;
    constexpr uint32_t ItemTicket = 558530;
    constexpr uint32_t ItemRune = 375250;

    constexpr Spot PodiumGoSpot = { -1525.2f, -4787.98f, -1.25f, 3.14159f };
    constexpr std::array<Spot, 5> PodiumSteps = { {
        { -1525.0f, -4788.5f, 2.49f, 0.0f }, { -1525.0f, -4783.7f, 1.24f, 0.0f }, { -1525.0f, -4793.3f, -0.01f, 0.0f },
        { -1514.5f, -4783.4f, -2.55f, 0.0f }, { -1514.5f, -4793.6f, -2.55f, 0.0f },
    } };
    constexpr std::array<Spot, 5> PodiumRoad = { {
        { -1520.2f, -4788.5f, -1.85f, 6.281f }, { -1525.2f, -4793.6f, -1.25f, 6.281f },
        { -1525.2f, -4783.4f, -0.97f, 6.281f }, { -1530.2f, -4793.6f, -0.53f, 6.281f },
        { -1530.2f, -4783.4f, -0.23f, 6.281f },
    } };
    constexpr Spot PortalSpot = { -1567.7f, -4787.8f, 5.65f, 6.222f };
    constexpr std::array<Point, 7> FireworkSpots = { {
        { -1507.2f, -4802.5f, -3.71f }, { -1507.2f, -4774.5f, -3.14f }, { -1532.3f, -4803.5f, -0.52f },
        { -1532.1f, -4773.5f, 0.36f }, { -1492.2f, -4788.5f, -4.65f }, { -1549.4f, -4802.3f, 2.24f },
        { -1549.0f, -4774.3f, 3.09f },
    } };

    constexpr std::array<Point, 253> Track = { {
        { -1531.62f, -4788.48f, -0.18f }, { -1543.61f, -4788.39f, 1.74f }, { -1555.59f, -4788.19f, 3.72f },
        { -1567.57f, -4787.80f, 5.63f }, { -1579.54f, -4787.07f, 7.38f }, { -1591.45f, -4785.78f, 8.83f },
        { -1603.19f, -4783.38f, 9.88f }, { -1614.33f, -4779.08f, 10.40f }, { -1623.37f, -4771.37f, 10.50f },
        { -1628.95f, -4760.84f, 10.51f }, { -1631.71f, -4749.20f, 10.51f }, { -1632.92f, -4737.28f, 10.51f },
        { -1633.43f, -4725.30f, 10.51f }, { -1633.61f, -4713.32f, 10.51f }, { -1633.62f, -4701.33f, 10.51f },
        { -1633.54f, -4689.35f, 10.51f }, { -1633.17f, -4677.37f, 10.51f }, { -1632.07f, -4665.44f, 10.51f },
        { -1629.24f, -4653.82f, 10.52f }, { -1622.88f, -4643.77f, 10.55f }, { -1612.57f, -4637.82f, 10.70f },
        { -1600.94f, -4635.05f, 11.14f }, { -1589.02f, -4633.76f, 11.80f }, { -1577.05f, -4633.18f, 12.64f },
        { -1565.07f, -4632.96f, 13.59f }, { -1553.08f, -4632.89f, 14.62f }, { -1541.10f, -4632.92f, 15.67f },
        { -1529.11f, -4632.95f, 16.69f }, { -1517.12f, -4632.99f, 17.65f }, { -1505.14f, -4632.99f, 18.48f },
        { -1493.15f, -4632.99f, 19.13f }, { -1481.17f, -4632.99f, 19.56f }, { -1469.18f, -4632.99f, 19.81f },
        { -1457.19f, -4632.99f, 19.76f }, { -1445.21f, -4632.99f, 19.46f }, { -1433.22f, -4632.99f, 18.96f },
        { -1421.23f, -4632.99f, 18.25f }, { -1409.25f, -4632.99f, 17.38f }, { -1397.26f, -4632.99f, 16.40f },
        { -1385.28f, -4632.99f, 15.36f }, { -1373.29f, -4632.99f, 14.31f }, { -1361.30f, -4632.99f, 13.30f },
        { -1349.32f, -4632.99f, 12.37f }, { -1337.33f, -4632.99f, 11.58f }, { -1325.34f, -4632.99f, 10.97f },
        { -1313.36f, -4632.99f, 10.61f }, { -1301.37f, -4632.99f, 10.51f }, { -1289.39f, -4632.94f, 10.51f },
        { -1277.41f, -4632.41f, 10.51f }, { -1265.51f, -4631.07f, 10.51f }, { -1253.75f, -4628.76f, 10.51f },
        { -1242.32f, -4625.17f, 10.51f }, { -1231.56f, -4619.93f, 10.51f }, { -1221.99f, -4612.77f, 10.51f },
        { -1214.23f, -4603.68f, 10.51f }, { -1209.12f, -4592.87f, 10.51f }, { -1206.30f, -4581.24f, 10.51f },
        { -1205.51f, -4569.29f, 10.51f }, { -1206.12f, -4557.33f, 10.51f }, { -1208.61f, -4545.62f, 10.51f },
        { -1213.48f, -4534.71f, 10.51f }, { -1220.92f, -4525.36f, 10.51f }, { -1230.55f, -4518.29f, 10.51f },
        { -1241.47f, -4513.39f, 10.51f }, { -1253.08f, -4510.43f, 10.51f }, { -1264.96f, -4508.89f, 10.51f },
        { -1276.93f, -4508.47f, 10.51f }, { -1288.88f, -4509.26f, 10.51f }, { -1300.35f, -4512.54f, 10.51f },
        { -1308.41f, -4520.93f, 10.51f }, { -1309.60f, -4532.78f, 10.51f }, { -1309.21f, -4544.75f, 10.51f },
        { -1311.43f, -4556.42f, 10.51f }, { -1319.44f, -4565.07f, 10.49f }, { -1330.26f, -4570.07f, 10.33f },
        { -1341.96f, -4572.62f, 9.73f }, { -1353.88f, -4573.81f, 8.76f }, { -1365.86f, -4574.22f, 7.48f },
        { -1377.84f, -4574.25f, 5.97f }, { -1389.83f, -4574.25f, 4.34f }, { -1401.82f, -4574.25f, 2.64f },
        { -1413.80f, -4574.25f, 0.97f }, { -1425.79f, -4574.25f, -0.59f }, { -1437.78f, -4574.25f, -1.97f },
        { -1449.76f, -4574.25f, -3.08f }, { -1461.75f, -4574.25f, -3.84f }, { -1473.73f, -4574.25f, -4.30f },
        { -1485.72f, -4574.25f, -4.32f }, { -1497.71f, -4574.25f, -3.89f }, { -1509.69f, -4574.25f, -3.16f },
        { -1521.68f, -4574.25f, -2.07f }, { -1533.67f, -4574.25f, -0.71f }, { -1545.65f, -4574.25f, 0.84f },
        { -1557.64f, -4574.25f, 2.48f }, { -1569.62f, -4574.25f, 3.93f }, { -1581.61f, -4574.25f, 5.04f },
        { -1593.59f, -4574.40f, 5.90f }, { -1605.53f, -4575.45f, 6.54f }, { -1617.29f, -4577.71f, 6.88f },
        { -1628.70f, -4581.39f, 6.77f }, { -1639.62f, -4586.29f, 6.22f }, { -1649.82f, -4592.57f, 5.47f },
        { -1659.22f, -4600.00f, 4.74f }, { -1667.72f, -4608.44f, 4.06f }, { -1675.21f, -4617.80f, 3.43f },
        { -1681.76f, -4627.82f, 2.86f }, { -1687.34f, -4638.43f, 2.35f }, { -1691.92f, -4649.50f, 1.90f },
        { -1695.61f, -4660.90f, 1.54f }, { -1698.36f, -4672.56f, 1.25f }, { -1700.21f, -4684.40f, 1.08f },
        { -1701.19f, -4696.34f, 0.96f }, { -1701.23f, -4708.33f, 0.96f }, { -1700.42f, -4720.28f, 1.10f },
        { -1698.69f, -4732.14f, 1.27f }, { -1696.05f, -4743.83f, 1.57f }, { -1692.53f, -4755.28f, 1.95f },
        { -1688.06f, -4766.40f, 2.39f }, { -1682.66f, -4777.09f, 2.91f }, { -1676.32f, -4787.26f, 3.48f },
        { -1668.92f, -4796.69f, 4.11f }, { -1660.57f, -4805.28f, 4.79f }, { -1651.36f, -4812.93f, 5.52f },
        { -1641.26f, -4819.38f, 6.28f }, { -1630.50f, -4824.63f, 7.15f }, { -1619.17f, -4828.51f, 8.32f },
        { -1607.46f, -4831.06f, 9.82f }, { -1595.55f, -4832.36f, 11.63f }, { -1583.57f, -4832.65f, 13.71f },
        { -1571.59f, -4832.65f, 15.85f }, { -1559.60f, -4832.65f, 17.85f }, { -1547.61f, -4832.65f, 19.68f },
        { -1535.63f, -4832.65f, 21.49f }, { -1523.64f, -4832.65f, 23.26f }, { -1511.65f, -4832.65f, 24.93f },
        { -1499.67f, -4832.65f, 26.43f }, { -1487.68f, -4832.65f, 27.71f }, { -1475.70f, -4832.65f, 28.71f },
        { -1463.71f, -4832.65f, 29.36f }, { -1451.72f, -4832.65f, 29.75f }, { -1439.74f, -4832.65f, 29.71f },
        { -1427.75f, -4832.65f, 29.29f }, { -1415.76f, -4832.65f, 28.59f }, { -1403.78f, -4832.65f, 27.54f },
        { -1391.79f, -4832.65f, 26.23f }, { -1379.81f, -4832.65f, 24.70f }, { -1367.82f, -4832.65f, 23.02f },
        { -1355.83f, -4832.65f, 21.24f }, { -1343.85f, -4832.65f, 19.42f }, { -1331.86f, -4832.65f, 17.62f },
        { -1319.88f, -4832.64f, 15.91f }, { -1307.89f, -4832.44f, 14.32f }, { -1296.31f, -4829.72f, 13.00f },
        { -1287.62f, -4821.89f, 12.18f }, { -1284.76f, -4810.37f, 11.65f }, { -1284.70f, -4798.39f, 9.85f },
        { -1284.28f, -4786.42f, 10.62f }, { -1279.95f, -4775.46f, 10.51f }, { -1269.54f, -4769.96f, 10.51f },
        { -1257.63f, -4768.84f, 10.51f }, { -1245.76f, -4767.30f, 10.51f }, { -1234.75f, -4762.76f, 10.51f },
        { -1225.48f, -4755.19f, 10.51f }, { -1215.38f, -4748.90f, 10.51f }, { -1203.63f, -4746.90f, 10.51f },
        { -1191.67f, -4746.18f, 10.51f }, { -1179.95f, -4743.77f, 10.51f }, { -1169.10f, -4738.79f, 10.51f },
        { -1160.23f, -4730.82f, 10.51f }, { -1154.73f, -4720.25f, 10.51f }, { -1152.58f, -4708.50f, 10.51f },
        { -1153.44f, -4696.58f, 10.51f }, { -1157.74f, -4685.47f, 10.51f }, { -1165.66f, -4676.59f, 10.51f },
        { -1176.28f, -4671.15f, 10.51f }, { -1187.95f, -4668.55f, 10.51f }, { -1199.92f, -4668.05f, 10.51f },
        { -1211.87f, -4668.94f, 10.51f }, { -1223.70f, -4670.81f, 10.51f }, { -1235.41f, -4673.39f, 10.51f },
        { -1247.16f, -4675.68f, 10.51f }, { -1259.14f, -4675.98f, 10.35f }, { -1271.13f, -4675.95f, 9.70f },
        { -1283.11f, -4675.91f, 8.62f }, { -1295.10f, -4675.90f, 7.19f }, { -1307.08f, -4675.90f, 5.48f },
        { -1319.07f, -4675.90f, 3.59f }, { -1331.06f, -4675.90f, 1.58f }, { -1343.04f, -4675.90f, -0.47f },
        { -1355.03f, -4675.90f, -2.46f }, { -1367.01f, -4675.90f, -4.33f }, { -1379.00f, -4675.90f, -5.99f },
        { -1390.99f, -4675.90f, -7.36f }, { -1402.97f, -4675.90f, -8.36f }, { -1414.96f, -4675.90f, -8.97f },
        { -1426.95f, -4675.90f, -9.19f }, { -1438.93f, -4675.90f, -8.81f }, { -1450.92f, -4675.90f, -7.74f },
        { -1462.90f, -4675.90f, -5.90f }, { -1474.89f, -4675.90f, -3.42f }, { -1486.88f, -4675.90f, -0.46f },
        { -1498.86f, -4675.90f, 2.84f }, { -1510.85f, -4675.90f, 6.32f }, { -1522.84f, -4675.90f, 9.83f },
        { -1534.82f, -4675.90f, 13.21f }, { -1546.81f, -4675.90f, 16.30f }, { -1558.79f, -4675.90f, 18.95f },
        { -1570.78f, -4675.91f, 21.02f }, { -1582.54f, -4677.62f, 22.33f }, { -1591.31f, -4685.36f, 23.07f },
        { -1594.17f, -4696.84f, 23.43f }, { -1591.32f, -4708.33f, 23.24f }, { -1582.78f, -4716.39f, 22.93f },
        { -1570.98f, -4717.94f, 22.55f }, { -1558.99f, -4717.94f, 21.86f }, { -1547.00f, -4717.94f, 20.85f },
        { -1535.02f, -4717.94f, 19.63f }, { -1523.03f, -4717.94f, 18.26f }, { -1511.05f, -4717.94f, 16.82f },
        { -1499.06f, -4717.94f, 15.37f }, { -1487.07f, -4717.94f, 13.99f }, { -1475.09f, -4717.94f, 12.57f },
        { -1463.10f, -4717.94f, 10.68f }, { -1451.12f, -4717.94f, 8.41f }, { -1439.13f, -4717.94f, 5.98f },
        { -1427.14f, -4717.94f, 3.54f }, { -1415.16f, -4717.94f, 0.92f }, { -1403.17f, -4717.94f, -1.81f },
        { -1391.18f, -4717.87f, -4.47f }, { -1379.20f, -4717.71f, -6.95f }, { -1367.21f, -4717.66f, -9.07f },
        { -1355.26f, -4718.36f, -10.68f }, { -1343.90f, -4721.89f, -11.87f }, { -1337.44f, -4731.70f, -13.12f },
        { -1335.83f, -4743.55f, -14.05f }, { -1335.94f, -4755.53f, -14.41f }, { -1337.49f, -4767.40f, -14.10f },
        { -1342.35f, -4778.24f, -13.41f }, { -1352.18f, -4784.83f, -12.92f }, { -1363.85f, -4787.42f, -12.76f },
        { -1375.81f, -4788.22f, -12.49f }, { -1387.79f, -4788.48f, -12.04f }, { -1399.78f, -4788.52f, -11.42f },
        { -1411.76f, -4788.52f, -10.64f }, { -1423.75f, -4788.52f, -9.76f }, { -1435.73f, -4788.52f, -8.80f },
        { -1447.72f, -4788.52f, -7.79f }, { -1459.71f, -4788.52f, -6.76f }, { -1471.69f, -4788.52f, -5.92f },
        { -1483.68f, -4788.52f, -5.15f }, { -1495.67f, -4788.52f, -4.45f }, { -1507.65f, -4788.52f, -3.39f },
        { -1519.64f, -4788.51f, -1.93f }
    } };

    constexpr std::array<Pad, 150> Pads = { {
        { -1360.3f, -4796.9f, -11.5f, 1 }, { -1364.8f, -4797.4f, -11.4f, 1 }, { -1610.2f, -4792.1f, 10.3f, 21 },
        { -1608.4f, -4790.4f, 10.2f, 21 }, { -1615.7f, -4789.9f, 10.4f, 22 }, { -1621.3f, -4787.0f, 10.5f, 22 },
        { -1624.1f, -4782.2f, 10.5f, 22 }, { -1613.7f, -4788.4f, 10.4f, 22 }, { -1619.0f, -4785.8f, 10.5f, 22 },
        { -1626.6f, -4783.0f, 10.5f, 23 }, { -1630.7f, -4778.0f, 10.5f, 23 }, { -1631.1f, -4639.1f, 10.5f, 34 },
        { -1625.9f, -4634.4f, 10.5f, 34 }, { -1633.6f, -4638.9f, 10.5f, 34 }, { -1628.4f, -4633.8f, 10.5f, 34 },
        { -1609.1f, -4627.1f, 10.8f, 35 }, { -1620.9f, -4630.8f, 10.5f, 35 }, { -1615.2f, -4628.4f, 10.6f, 35 },
        { -1610.8f, -4625.5f, 10.8f, 35 }, { -1210.2f, -4615.5f, 10.5f, 68 }, { -1212.7f, -4614.9f, 10.5f, 68 },
        { -1206.8f, -4611.0f, 10.5f, 69 }, { -1205.4f, -4605.6f, 10.5f, 69 }, { -1203.3f, -4606.8f, 10.5f, 69 },
        { -1209.3f, -4610.7f, 10.5f, 69 }, { -1203.0f, -4600.7f, 10.5f, 70 }, { -1200.8f, -4601.7f, 10.5f, 70 },
        { -1231.1f, -4508.3f, 10.5f, 77 }, { -1230.1f, -4506.2f, 10.5f, 77 }, { -1235.6f, -4504.6f, 10.5f, 78 },
        { -1240.6f, -4502.8f, 10.5f, 78 }, { -1235.3f, -4507.1f, 10.5f, 78 }, { -1240.2f, -4505.3f, 10.5f, 78 },
        { -1305.3f, -4503.4f, 10.5f, 83 }, { -1312.5f, -4508.4f, 10.5f, 83 }, { -1310.7f, -4510.2f, 10.5f, 83 },
        { -1303.0f, -4504.8f, 10.5f, 83 }, { -1310.2f, -4506.9f, 10.5f, 83 }, { -1315.1f, -4516.6f, 10.5f, 84 },
        { -1317.4f, -4515.5f, 10.5f, 84 }, { -1317.5f, -4522.2f, 10.5f, 84 }, { -1319.7f, -4523.0f, 10.5f, 84 },
        { -1315.7f, -4513.2f, 10.5f, 84 }, { -1319.9f, -4520.5f, 10.5f, 84 }, { -1318.2f, -4528.6f, 10.5f, 85 },
        { -1320.6f, -4528.5f, 10.5f, 85 }, { -1299.2f, -4550.4f, 10.5f, 86 }, { -1301.2f, -4548.9f, 10.5f, 86 },
        { -1304.3f, -4562.6f, 10.5f, 87 }, { -1301.0f, -4556.3f, 10.5f, 87 }, { -1305.8f, -4568.2f, 10.5f, 87 },
        { -1301.8f, -4562.2f, 10.5f, 87 }, { -1308.3f, -4567.9f, 10.5f, 88 }, { -1632.1f, -4571.6f, 7.6f, 114 },
        { -1636.8f, -4573.5f, 7.5f, 114 }, { -1630.3f, -4573.3f, 7.5f, 114 }, { -1634.9f, -4575.1f, 7.4f, 114 },
        { -1640.5f, -4576.3f, 7.2f, 115 }, { -1642.3f, -4575.0f, 7.3f, 115 }, { -1644.9f, -4579.4f, 6.9f, 115 },
        { -1646.1f, -4577.3f, 7.1f, 115 }, { -1646.7f, -4602.4f, 4.3f, 116 }, { -1653.2f, -4607.7f, 3.6f, 117 },
        { -1650.0f, -4605.0f, 3.9f, 117 }, { -1675.9f, -4604.9f, 5.0f, 118 }, { -1677.7f, -4603.3f, 5.3f, 118 },
        { -1679.1f, -4608.8f, 4.8f, 119 }, { -1686.3f, -4615.7f, 4.6f, 119 }, { -1685.0f, -4617.8f, 4.3f, 119 },
        { -1683.4f, -4611.5f, 4.8f, 119 }, { -1680.9f, -4607.3f, 5.1f, 119 }, { -1682.2f, -4613.7f, 4.4f, 119 },
        { -1686.0f, -4791.3f, 4.8f, 134 }, { -1683.1f, -4795.5f, 4.9f, 134 }, { -1684.7f, -4789.2f, 4.4f, 134 },
        { -1681.9f, -4793.3f, 4.6f, 134 }, { -1676.7f, -4803.5f, 5.4f, 135 }, { -1680.0f, -4799.5f, 5.2f, 135 },
        { -1675.7f, -4801.2f, 5.0f, 135 }, { -1678.9f, -4797.3f, 4.8f, 135 }, { -1652.8f, -4799.1f, 3.8f, 136 },
        { -1646.3f, -4804.5f, 4.5f, 137 }, { -1649.6f, -4801.9f, 4.2f, 137 }, { -1645.1f, -4829.1f, 7.2f, 138 },
        { -1640.6f, -4831.4f, 7.5f, 138 }, { -1640.5f, -4828.9f, 7.3f, 138 }, { -1645.0f, -4826.6f, 7.0f, 138 },
        { -1635.9f, -4833.6f, 7.7f, 139 }, { -1631.2f, -4835.5f, 8.1f, 139 }, { -1636.0f, -4831.1f, 7.5f, 139 },
        { -1631.4f, -4833.0f, 7.8f, 139 }, { -1302.1f, -4842.2f, 13.6f, 166 }, { -1312.2f, -4842.4f, 14.9f, 166 },
        { -1307.9f, -4842.2f, 14.3f, 166 }, { -1303.7f, -4840.1f, 13.8f, 166 }, { -1295.8f, -4840.7f, 12.9f, 167 },
        { -1297.8f, -4838.9f, 13.2f, 167 }, { -1284.6f, -4803.4f, 11.3f, 170 }, { -1284.7f, -4798.8f, 11.1f, 170 },
        { -1247.7f, -4757.7f, 10.5f, 175 }, { -1244.2f, -4756.6f, 10.5f, 175 }, { -1226.7f, -4767.5f, 10.5f, 176 },
        { -1237.9f, -4753.0f, 10.5f, 176 }, { -1241.0f, -4755.1f, 10.5f, 176 }, { -1225.3f, -4769.5f, 10.5f, 176 },
        { -1221.4f, -4765.4f, 10.5f, 177 }, { -1222.1f, -4763.0f, 10.5f, 177 }, { -1586.4f, -4669.9f, 22.2f, 223 },
        { -1588.3f, -4668.5f, 22.3f, 223 }, { -1592.7f, -4671.8f, 22.6f, 223 }, { -1586.4f, -4666.9f, 22.1f, 223 },
        { -1598.6f, -4677.9f, 23.0f, 224 }, { -1597.6f, -4680.4f, 23.1f, 224 }, { -1602.1f, -4684.3f, 23.4f, 224 },
        { -1594.9f, -4673.1f, 22.7f, 224 }, { -1600.5f, -4686.5f, 23.4f, 224 }, { -1593.2f, -4675.0f, 22.7f, 224 },
        { -1604.0f, -4691.2f, 23.5f, 225 }, { -1602.0f, -4693.0f, 23.5f, 225 }, { -1604.4f, -4698.9f, 23.5f, 225 },
        { -1602.2f, -4697.4f, 23.5f, 225 }, { -1600.8f, -4712.4f, 23.1f, 226 }, { -1601.7f, -4705.1f, 23.4f, 226 },
        { -1594.3f, -4717.8f, 22.9f, 226 }, { -1604.0f, -4705.7f, 23.4f, 226 }, { -1596.1f, -4719.5f, 22.8f, 226 },
        { -1599.4f, -4710.1f, 23.2f, 226 }, { -1597.4f, -4717.3f, 22.8f, 226 }, { -1589.6f, -4724.1f, 22.6f, 227 },
        { -1582.3f, -4727.5f, 22.3f, 227 }, { -1582.9f, -4725.2f, 22.5f, 227 }, { -1590.6f, -4721.0f, 22.7f, 227 },
        { -1592.1f, -4723.0f, 22.6f, 227 }, { -1584.9f, -4727.5f, 22.3f, 227 }, { -1327.3f, -4769.1f, -13.8f, 251 },
        { -1326.7f, -4763.0f, -14.2f, 251 }, { -1329.2f, -4775.4f, -13.3f, 251 }, { -1329.1f, -4767.4f, -13.9f, 251 },
        { -1330.7f, -4773.3f, -13.5f, 251 }, { -1332.3f, -4781.7f, -12.7f, 252 }, { -1337.2f, -4788.8f, -12.0f, 252 },
        { -1339.3f, -4786.6f, -12.4f, 252 }, { -1333.4f, -4779.3f, -13.0f, 252 }, { -1336.4f, -4786.1f, -12.3f, 252 },
        { -1349.3f, -4794.8f, -11.5f, 253 }, { -1355.5f, -4795.5f, -11.6f, 253 }, { -1343.1f, -4792.0f, -11.7f, 253 },
        { -1353.9f, -4797.2f, -11.3f, 253 }, { -1342.9f, -4789.4f, -12.1f, 253 }, { -1348.8f, -4792.3f, -11.9f, 253 }
    } };

    constexpr std::array<Box, 35> Boxes = { {
        { -1487.2f, -4798.7f, -5.04f, 250, 1 }, { -1487.2f, -4793.6f, -4.99f, 250, 1 },
        { -1487.2f, -4788.5f, -4.94f, 250, 1 }, { -1487.2f, -4783.4f, -4.89f, 250, 1 },
        { -1487.2f, -4778.3f, -4.83f, 250, 1 }, { -1551.1f, -4686.1f, 17.21f, 206, 2 },
        { -1551.1f, -4681.0f, 17.24f, 206, 2 }, { -1551.1f, -4675.9f, 17.26f, 206, 2 },
        { -1551.1f, -4670.8f, 17.28f, 206, 2 }, { -1551.1f, -4665.7f, 17.29f, 206, 2 },
        { -1225.8f, -4681.7f, 10.51f, 179, 3 }, { -1226.9f, -4676.7f, 10.51f, 179, 3 },
        { -1228.0f, -4671.8f, 10.51f, 179, 3 }, { -1229.1f, -4666.8f, 10.51f, 179, 3 },
        { -1230.2f, -4661.8f, 10.51f, 179, 3 }, { -1475.7f, -4822.4f, 28.56f, 138, 4 },
        { -1475.7f, -4827.5f, 28.64f, 138, 4 }, { -1475.7f, -4832.6f, 28.71f, 138, 4 },
        { -1475.7f, -4837.8f, 28.78f, 138, 4 }, { -1475.7f, -4842.8f, 28.85f, 138, 4 },
        { -1688.7f, -4676.7f, -0.48f, 110, 5 }, { -1693.7f, -4675.9f, 0.37f, 110, 5 },
        { -1698.8f, -4675.1f, 1.21f, 110, 5 }, { -1703.8f, -4674.3f, 1.65f, 110, 5 },
        { -1708.8f, -4673.5f, 0.89f, 110, 5 }, { -1479.5f, -4584.4f, -4.29f, 87, 6 },
        { -1479.5f, -4579.4f, -4.31f, 87, 6 }, { -1479.5f, -4574.2f, -4.31f, 87, 6 },
        { -1479.5f, -4569.1f, -4.31f, 87, 6 }, { -1479.5f, -4564.1f, -4.30f, 87, 6 },
        { -1216.4f, -4579.6f, 10.51f, 57, 7 }, { -1211.3f, -4579.9f, 10.51f, 57, 7 },
        { -1206.2f, -4580.3f, 10.51f, 57, 7 }, { -1201.1f, -4580.6f, 10.51f, 57, 7 },
        { -1196.1f, -4580.9f, 10.51f, 57, 7 }
    } };

    constexpr std::array<Coin, 69> Coins = { {
        { -1431.3f, -4793.6f, -8.98f, 246, 1 }, { -1425.3f, -4793.6f, -9.42f, 245, 1 },
        { -1419.3f, -4793.6f, -9.84f, 245, 1 }, { -1413.3f, -4793.6f, -10.24f, 244, 1 },
        { -1407.3f, -4793.6f, -10.61f, 244, 1 }, { -1330.8f, -4742.8f, -13.94f, 235, 2 },
        { -1335.8f, -4743.5f, -14.04f, 235, 2 }, { -1340.9f, -4744.2f, -14.13f, 235, 2 },
        { -1446.9f, -4723.0f, 7.16f, 224, 3 }, { -1452.9f, -4723.0f, 8.37f, 224, 3 },
        { -1458.9f, -4723.0f, 9.54f, 223, 3 }, { -1464.9f, -4723.0f, 10.65f, 223, 3 },
        { -1573.0f, -4710.0f, 23.08f, 214, 4 }, { -1579.6f, -4714.3f, 22.96f, 213, 4 },
        { -1586.8f, -4716.1f, 22.91f, 213, 4 }, { -1594.7f, -4715.7f, 21.64f, 212, 4 },
        { -1384.4f, -4686.1f, -6.36f, 192, 5 }, { -1378.4f, -4686.1f, -5.64f, 192, 5 },
        { -1372.4f, -4686.1f, -4.79f, 191, 5 }, { -1366.4f, -4686.1f, -3.94f, 191, 5 },
        { -1360.4f, -4686.1f, -2.99f, 190, 5 }, { -1157.8f, -4706.4f, 10.51f, 171, 6 },
        { -1152.8f, -4706.0f, 10.51f, 171, 6 }, { -1147.7f, -4705.6f, 10.51f, 171, 6 },
        { -1251.6f, -4762.9f, 10.28f, 161, 7 }, { -1257.6f, -4763.7f, 10.49f, 160, 7 },
        { -1263.4f, -4764.3f, 10.51f, 160, 7 }, { -1269.4f, -4764.8f, 10.51f, 159, 7 },
        { -1333.4f, -4825.0f, 18.07f, 150, 8 }, { -1339.4f, -4830.1f, 18.82f, 149, 8 },
        { -1345.4f, -4835.2f, 19.57f, 149, 8 }, { -1351.4f, -4840.3f, 20.33f, 148, 8 },
        { -1587.7f, -4832.6f, 13.00f, 129, 9 }, { -1593.7f, -4832.4f, 11.96f, 128, 9 },
        { -1599.6f, -4831.9f, 11.01f, 128, 9 }, { -1605.6f, -4831.3f, 10.10f, 127, 9 },
        { -1611.5f, -4830.2f, 9.30f, 127, 9 }, { -1683.3f, -4764.6f, 1.63f, 118, 10 },
        { -1687.8f, -4766.9f, 2.41f, 118, 10 }, { -1692.4f, -4769.2f, 2.74f, 118, 10 },
        { -1591.5f, -4574.4f, 5.75f, 97, 11 }, { -1585.5f, -4574.3f, 5.32f, 96, 11 },
        { -1579.5f, -4574.2f, 4.84f, 96, 11 }, { -1573.5f, -4574.2f, 4.29f, 95, 11 },
        { -1335.7f, -4579.0f, 10.10f, 76, 12 }, { -1331.0f, -4572.8f, 10.30f, 75, 12 },
        { -1327.1f, -4565.7f, 10.37f, 75, 12 }, { -1323.8f, -4558.6f, 10.44f, 74, 12 },
        { -1252.2f, -4510.7f, 10.51f, 65, 13 }, { -1246.4f, -4512.1f, 10.51f, 64, 13 },
        { -1240.6f, -4513.8f, 10.51f, 64, 13 }, { -1235.2f, -4516.2f, 10.51f, 63, 13 },
        { -1229.8f, -4518.9f, 10.51f, 63, 13 }, { -1341.1f, -4627.9f, 11.90f, 44, 14 },
        { -1341.1f, -4633.0f, 11.83f, 44, 14 }, { -1341.1f, -4638.1f, 11.77f, 44, 14 },
        { -1468.3f, -4638.1f, 19.81f, 33, 15 }, { -1474.3f, -4638.1f, 19.72f, 33, 15 },
        { -1480.3f, -4638.1f, 19.60f, 32, 15 }, { -1486.3f, -4638.1f, 19.41f, 32, 15 },
        { -1596.2f, -4626.9f, 11.33f, 22, 16 }, { -1601.9f, -4632.7f, 11.09f, 22, 16 },
        { -1606.5f, -4639.1f, 10.94f, 21, 16 }, { -1609.1f, -4644.7f, 10.80f, 21, 16 },
        { -1622.6f, -4738.1f, 10.51f, 12, 17 }, { -1622.0f, -4744.1f, 10.51f, 11, 17 },
        { -1621.3f, -4748.7f, 10.51f, 11, 17 }, { -1620.0f, -4754.5f, 10.51f, 10, 17 },
        { -1619.0f, -4757.8f, 10.51f, 10, 17 }
    } };

    constexpr int32_t TrackSize = int32_t(Track.size());
    constexpr int32_t HalfTrack = TrackSize / 2;
    constexpr uint32_t FallingRow = 1;

    enum class ItemKind : uint8_t
    {
        Oil,
        Nitro1,
        Nitro2,
        Nitro3,
        RearGrenade,
        SonicHorn,
        LightningStorm,
        ObsidianFury,
        SapphireRocket,
        CrimsonRocket,
        GreenRocket
    };

    struct ItemInfo
    {
        ItemKind kind;
        std::string_view key;
        uint32_t icon;
        uint32_t bar;
        std::string_view name;
    };

    constexpr std::array<ItemInfo, 11> Items = { {
        { ItemKind::Oil, "oil", 255726, SpellOil, "Oil Trap" },
        { ItemKind::Nitro1, "acc1", 255728, SpellNitro1, "Nitro Booster I" },
        { ItemKind::Nitro2, "acc2", 255729, SpellNitro2, "Nitro Booster II" },
        { ItemKind::Nitro3, "acc3", 255730, SpellNitro3, "Nitro Booster III" },
        { ItemKind::RearGrenade, "bomb", 255731, SpellRearGrenade, "Rear Grenade" },
        { ItemKind::SonicHorn, "static", 255732, SpellSonicHorn, "Sonic Horn" },
        { ItemKind::LightningStorm, "shrink", 255733, SpellLightningStorm, "Lightning Storm" },
        { ItemKind::ObsidianFury, "bullet", 255734, SpellObsidianFury, "Obsidian Fury" },
        { ItemKind::SapphireRocket, "first", 255735, SpellSapphireRocket, "Sapphire Seeker Rocket" },
        { ItemKind::CrimsonRocket, "target", 255736, SpellCrimsonRocket, "Crimson Rocket" },
        { ItemKind::GreenRocket, "mortar", 255737, SpellGreenRocket, "Green Rocket" },
    } };

    constexpr std::array<uint32_t, 12> RollIcons = {
        255727, 255731, 255732, 255737, 255729, 255733, 255735, 255734, 255736, 255730, 255728, 255726 };

    constexpr std::array<uint32_t, 12> BarSpells = {
        SpellOil, SpellNitro1, SpellNitro2, SpellNitro3, SpellRearGrenade, SpellSonicHorn, SpellLightningStorm,
        SpellObsidianFury, SpellSapphireRocket, SpellCrimsonRocket, SpellGreenRocket, SpellKlaxon };

    constexpr uint8_t BarItemSlots = 2;
    constexpr uint8_t BarKlaxonSlot = 4;

    struct Weight
    {
        ItemKind kind;
        uint32_t weight;
    };

    enum class OddsTable : uint8_t
    {
        Solo,
        First,
        Middle,
        Last
    };

    constexpr std::array<Weight, 7> OddsSolo = { {
        { ItemKind::Nitro3, 30 }, { ItemKind::Nitro2, 10 }, { ItemKind::Oil, 15 }, { ItemKind::RearGrenade, 10 },
        { ItemKind::SonicHorn, 10 }, { ItemKind::GreenRocket, 15 }, { ItemKind::ObsidianFury, 10 },
    } };
    constexpr std::array<Weight, 6> OddsFirst = { {
        { ItemKind::Oil, 28 }, { ItemKind::RearGrenade, 20 }, { ItemKind::SonicHorn, 14 }, { ItemKind::Nitro3, 20 },
        { ItemKind::Nitro2, 6 }, { ItemKind::GreenRocket, 12 },
    } };
    constexpr std::array<Weight, 9> OddsMiddle = { {
        { ItemKind::Nitro3, 24 }, { ItemKind::Nitro2, 8 }, { ItemKind::GreenRocket, 15 },
        { ItemKind::CrimsonRocket, 20 }, { ItemKind::Oil, 10 }, { ItemKind::RearGrenade, 8 },
        { ItemKind::SonicHorn, 4 }, { ItemKind::LightningStorm, 5 }, { ItemKind::SapphireRocket, 6 },
    } };
    constexpr std::array<Weight, 7> OddsLast = { {
        { ItemKind::ObsidianFury, 14 }, { ItemKind::LightningStorm, 12 }, { ItemKind::SapphireRocket, 13 },
        { ItemKind::CrimsonRocket, 20 }, { ItemKind::Nitro3, 24 }, { ItemKind::Nitro2, 4 },
        { ItemKind::GreenRocket, 13 },
    } };

    enum class Phase : uint8_t
    {
        Arriving,
        Lobby,
        Seating,
        Grid,
        Racing,
        Podium,
        After
    };

    constexpr ItemInfo const& Info(ItemKind kind)
    {
        return Items[std::size_t(kind)];
    }

    inline std::optional<ItemKind> ItemFromKey(std::string_view key)
    {
        for (ItemInfo const& info : Items)
            if (info.key == key)
                return info.kind;
        return std::nullopt;
    }

    inline std::optional<ItemKind> ItemFromBar(uint32_t spell)
    {
        for (ItemInfo const& info : Items)
            if (info.bar == spell)
                return info.kind;
        return std::nullopt;
    }

    constexpr bool IsBarSpell(uint32_t spell)
    {
        return std::ranges::find(BarSpells, spell) != BarSpells.end();
    }

    constexpr int32_t FloorMod(int32_t value, int32_t modulus)
    {
        int32_t const rest = value % modulus;
        return rest < 0 ? rest + modulus : rest;
    }

    constexpr int32_t FloorDiv(int32_t value, int32_t divisor)
    {
        return (value - FloorMod(value, divisor)) / divisor;
    }

    constexpr int32_t Wrap(int32_t point)
    {
        return FloorMod(point - 1, TrackSize) + 1;
    }

    constexpr Point TrackPoint(int32_t point)
    {
        return Track[std::size_t(Wrap(point) - 1)];
    }

    constexpr int32_t CircularDelta(int32_t to, int32_t from)
    {
        return FloorMod(to - from + HalfTrack, TrackSize) - HalfTrack;
    }

    constexpr bool Near(int32_t first, int32_t second, int32_t reach)
    {
        int32_t const delta = CircularDelta(first, second);
        return delta >= -reach && delta <= reach;
    }

    inline float Heading(int32_t point)
    {
        Point const from = TrackPoint(point);
        Point const to = TrackPoint(point + Direction);
        float const angle = std::atan2(to.y - from.y, to.x - from.x);
        float const full = 2.0f * std::numbers::pi_v<float>;
        return angle - full * std::floor(angle / full);
    }

    constexpr int32_t GridPoint()
    {
        return Wrap(1 - GridBack * Direction);
    }

    inline Spot GridSpot(uint8_t slot)
    {
        int32_t const point = GridPoint();
        Point const at = TrackPoint(point);
        float const heading = Heading(point);
        float const side = GridSide[std::size_t((slot - 1) % GridSide.size())];
        return { at.x - std::sin(heading) * side, at.y + std::cos(heading) * side, at.z, heading };
    }

    inline float SegmentDistanceSquared(float px, float py, float ax, float ay, float bx, float by)
    {
        float const sx = bx - ax;
        float const sy = by - ay;
        float const lengthSquared = sx * sx + sy * sy;
        float const along = std::clamp(lengthSquared > 0.0f ? ((px - ax) * sx + (py - ay) * sy) / lengthSquared : 0.0f,
            0.0f, 1.0f);
        float const dx = px - (ax + sx * along);
        float const dy = py - (ay + sy * along);
        return dx * dx + dy * dy;
    }

    constexpr float WeightedDistanceSquared(Point point, float x, float y, float z)
    {
        float const dx = point.x - x;
        float const dy = point.y - y;
        float const dz = (point.z - z) * 2.0f;
        return dx * dx + dy * dy + dz * dz;
    }

    struct Nearest
    {
        int32_t point;
        float planar;
    };

    inline Nearest NearestInWindow(int32_t from, float x, float y, float z)
    {
        int32_t best = Wrap(from - Window);
        float bestDistance = WeightedDistanceSquared(TrackPoint(best), x, y, z);
        for (int32_t offset = -Window + 1; offset <= Window; ++offset)
        {
            int32_t const point = Wrap(from + offset);
            float const distance = WeightedDistanceSquared(TrackPoint(point), x, y, z);
            if (distance < bestDistance)
            {
                best = point;
                bestDistance = distance;
            }
        }
        Point const at = TrackPoint(best);
        return { best, std::hypot(at.x - x, at.y - y) };
    }

    inline int32_t NearestTrackPoint(float x, float y, float z)
    {
        int32_t best = 1;
        float bestDistance = WeightedDistanceSquared(TrackPoint(1), x, y, z);
        for (int32_t point = 2; point <= TrackSize; ++point)
        {
            float const distance = WeightedDistanceSquared(TrackPoint(point), x, y, z);
            if (distance < bestDistance)
            {
                best = point;
                bestDistance = distance;
            }
        }
        return best;
    }

    inline float SegmentFraction(int32_t point, float x, float y)
    {
        Point const from = TrackPoint(point);
        Point const to = TrackPoint(point + Direction);
        float const sx = to.x - from.x;
        float const sy = to.y - from.y;
        return std::clamp(((x - from.x) * sx + (y - from.y) * sy) / (sx * sx + sy * sy), -0.5f, 0.5f);
    }

    constexpr int32_t LapsDone(int32_t total)
    {
        return FloorDiv(total, TrackSize);
    }

    constexpr bool IsOffTrack(float planar, float z, float trackZ)
    {
        return planar > OffTrackDistance || z < trackZ - FallBelow;
    }

    struct Standing
    {
        bool finished = false;
        uint32_t place = 0;
        float progress = 0.0f;
        uint8_t slot = 0;
    };

    inline bool RanksBefore(Standing const& first, Standing const& second)
    {
        if (first.finished || second.finished)
        {
            if (first.finished && second.finished)
                return first.place < second.place;
            return first.finished;
        }
        if (first.progress != second.progress)
            return first.progress > second.progress;
        return first.slot < second.slot;
    }

    inline std::vector<std::size_t> RankOrder(std::span<Standing const> standings)
    {
        std::vector<std::size_t> order(standings.size());
        for (std::size_t index = 0; index < order.size(); ++index)
            order[index] = index;
        std::ranges::stable_sort(order, [standings](std::size_t first, std::size_t second)
        {
            return RanksBefore(standings[first], standings[second]);
        });
        return order;
    }

    inline uint32_t RollRank(std::size_t self, std::span<Standing const> standings)
    {
        uint32_t rank = 1;
        for (std::size_t index = 0; index < standings.size(); ++index)
            if (index != self && (standings[index].finished || standings[index].progress > standings[self].progress))
                ++rank;
        return rank;
    }

    constexpr OddsTable OddsFor(uint32_t racers, uint32_t rank)
    {
        if (racers <= 1)
            return OddsTable::Solo;
        if (rank == 1)
            return OddsTable::First;
        if (rank == racers)
            return OddsTable::Last;
        return OddsTable::Middle;
    }

    inline std::span<Weight const> Odds(OddsTable table)
    {
        switch (table)
        {
            case OddsTable::Solo:
                return OddsSolo;
            case OddsTable::First:
                return OddsFirst;
            case OddsTable::Last:
                return OddsLast;
            default:
                return OddsMiddle;
        }
    }

    inline ItemKind PickItem(OddsTable table, float roll)
    {
        std::span<Weight const> const weights = Odds(table);
        uint32_t sum = 0;
        for (Weight const& weight : weights)
            sum += weight.weight;
        float left = roll * float(sum);
        ItemKind pick = weights.front().kind;
        for (Weight const& weight : weights)
        {
            pick = weight.kind;
            left -= float(weight.weight);
            if (left <= 0.0f)
                break;
        }
        return pick;
    }

    struct SpeedState
    {
        bool fury = false;
        bool pad = false;
        float nitro = 0.0f;
        bool coinSpeed = false;
        bool slip = false;
        bool sticky = false;
        bool shrunk = false;
    };

    inline float KartRate(SpeedState const& state)
    {
        if (state.fury)
            return KartSpeed * FuryMultiplier;

        float bonus = state.nitro;
        if (state.pad)
            bonus += PadBonus;
        if (state.coinSpeed)
            bonus += CoinSpeedBonus;
        if (state.slip)
            bonus += SlipBonus;
        float rate = KartSpeed * std::min(1.0f + bonus, MaxBonus);
        if (state.sticky)
            rate *= StickySlow;
        if (state.shrunk)
            rate *= ShrinkSlow;
        return rate;
    }

    inline bool SpeedNeedsResend(std::optional<float> sent, float rate, uint32_t sinceSentMs)
    {
        return !sent || std::abs(*sent - rate) > SpeedResendStep || sinceSentMs >= SpeedResendMs;
    }

    struct NitroUse
    {
        uint32_t aura;
        float bonus;
        std::optional<ItemKind> next;
    };

    constexpr std::optional<NitroUse> NitroFor(ItemKind kind)
    {
        switch (kind)
        {
            case ItemKind::Nitro3:
                return NitroUse{ SpellNitro3, NitroBonus[2], ItemKind::Nitro2 };
            case ItemKind::Nitro2:
                return NitroUse{ SpellNitro2, NitroBonus[1], ItemKind::Nitro1 };
            case ItemKind::Nitro1:
                return NitroUse{ SpellNitro1, NitroBonus[0], std::nullopt };
            default:
                return std::nullopt;
        }
    }

    struct CoinGain
    {
        uint32_t coins;
        bool speed;
    };

    constexpr CoinGain AddCoin(uint32_t coins)
    {
        return coins >= CoinMax ? CoinGain{ coins, true } : CoinGain{ coins + 1, false };
    }

    constexpr uint32_t CoinsLost(uint32_t coins)
    {
        return std::min(HitCoins, coins);
    }

    constexpr uint32_t CoinIcon(uint32_t coins, bool speed)
    {
        return speed ? SpellCoinSpeed : SpellCoinIconZero + std::min(coins, CoinMax);
    }

    inline uint32_t FlightMs(float distance, float speed)
    {
        return uint32_t(std::clamp(distance / speed * 1000.0f, float(RocketMinMs), float(RocketMaxMs)));
    }

    inline int32_t GapMetres(float aheadProgress, float progress)
    {
        return int32_t(std::floor((aheadProgress - progress) * YardsPerPoint * MetresPerYard + 0.5f));
    }

    constexpr bool ShowsGap(int32_t gap, bool aheadFinished)
    {
        return !aheadFinished && gap >= 1 && gap < MaxShownGap;
    }

    constexpr bool Passes(float behindProgress, float aheadProgress)
    {
        return behindProgress > aheadProgress + PassMargin;
    }

    constexpr int32_t CountdownLeft(uint32_t sinceGridMs)
    {
        return int32_t(CountdownSeconds) - int32_t(sinceGridMs / 1000);
    }

    constexpr uint32_t FallDurationMs(float roll)
    {
        return uint32_t(2000.0f + roll * 1500.0f);
    }

    constexpr uint32_t LandAfterMs(float roll)
    {
        return uint32_t(float(CountdownSeconds * 1000) - 300.0f - roll * 1200.0f);
    }

    inline float FallerRate(uint32_t leftMs)
    {
        float const seconds = std::max(FallerMinSeconds, float(leftMs) / 1000.0f);
        return BoxDrop / seconds / ReferenceSpeed;
    }

    struct FinishReward
    {
        uint32_t tickets = 0;
        uint32_t runes = 0;
        bool firstMatch = false;
        bool safeRoad = false;
        bool winner = false;
    };

    constexpr FinishReward FinishRewards(uint32_t place, uint32_t falls, uint32_t distinctRacers)
    {
        bool const won = place == 1 && distinctRacers >= 2;
        FinishReward reward;
        reward.tickets = won ? WinTickets : Tickets;
        reward.runes = won ? WinRunes : 0;
        reward.firstMatch = true;
        reward.safeRoad = falls == 0;
        reward.winner = won;
        return reward;
    }

    constexpr Spot PodiumSpot(uint32_t place, bool podiumObject)
    {
        std::array<Spot, 5> const& spots = podiumObject ? PodiumSteps : PodiumRoad;
        return spots[std::size_t(std::clamp<uint32_t>(place, 1, uint32_t(spots.size())) - 1)];
    }

    inline std::string PlaceName(std::size_t place)
    {
        static constexpr std::array<std::string_view, 5> Names = { "1st", "2nd", "3rd", "4th", "5th" };
        return place >= 1 && place <= Names.size() ? std::string(Names[place - 1]) : "#" + std::to_string(place);
    }

    inline std::string FormatClock(uint32_t ms)
    {
        char text[16];
        std::snprintf(text, sizeof(text), "%02u:%02u.%03u", ms / 60000, (ms / 1000) % 60, ms % 1000);
        return text;
    }
}

#endif
