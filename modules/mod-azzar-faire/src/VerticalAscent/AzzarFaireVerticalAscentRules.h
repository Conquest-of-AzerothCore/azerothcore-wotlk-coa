#ifndef AZZAR_FAIRE_VERTICAL_ASCENT_RULES_H
#define AZZAR_FAIRE_VERTICAL_ASCENT_RULES_H

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <numbers>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace AzzarFaire::VerticalAscent
{
    struct Point
    {
        float x = 0.0f;
        float y = 0.0f;
        float z = 0.0f;
    };

    struct Spot
    {
        float x = 0.0f;
        float y = 0.0f;
        float z = 0.0f;
        float o = 0.0f;
    };

    struct Target
    {
        Point pos;
        std::array<float, 2> alt = {};
        uint8_t altCount = 0;
        bool hasRespawn = false;
        Point respawn;
    };

    struct Decor
    {
        uint32_t aura = 0;
        Point pos;
        float scale = 0.0f;
        uint32_t display = 0;
        uint32_t count = 0;
        float ringIn = 0.0f;
        float ringOut = 0.0f;
        float size = 0.0f;
    };

    struct ThemePiece
    {
        uint32_t aura = 0;
        uint32_t display = 0;
        uint32_t cast = 0;
        float scale = 0.0f;
        uint32_t freezeAfterMs = 0;
        bool hasSpot = false;
        Point spot;
    };

    struct Course
    {
        std::string_view key;
        std::string_view name;
        uint32_t portalEntry = 0;
        uint32_t litDisplay = 0;
        float portalX = 0.0f;
        float portalY = 0.0f;
        uint32_t achievement = 0;
        Spot arrive;
        Point spring;
        std::string_view springName;
        float springRadius = 0.0f;
        float safeRadius = 0.0f;
        float floor = 0.0f;
        float fallMargin = 0.0f;
        bool deathFalls = false;
        std::array<Target, 4> checkpoints = {};
        uint8_t checkpointCount = 0;
        Target goal;
        Spot back;
        uint32_t checkpointSplash = 0;
        bool checkpointExplosion = true;
        uint32_t checkpointMarker = 0;
        uint32_t checkpointMarkerLoopMs = 0;
        uint32_t suitAura = 0;
        uint32_t goalMarker = 0;
        std::array<Decor, 3> decor = {};
        uint8_t decorCount = 0;
        bool hasLife = false;
        Point themeAt;
        std::array<ThemePiece, 5> theme = {};
        uint8_t themeCount = 0;
    };

    enum class Phase : uint8_t
    {
        Lobby,
        Selecting,
        Portal,
        Running,
        Over
    };

    constexpr uint32_t MapId = 960;
    constexpr Spot LobbyArrive = { 5748.0f, -4697.8f, 9.95f, 3.14f };
    constexpr Spot BelleSpot = { 5743.4883f, -4702.922f, 9.947f, 6.156687f };
    constexpr Spot ExitPortal = { 5743.1494f, -4693.0547f, 9.947f, 6.138f };
    constexpr float LobbyCentreX = 5742.7f;
    constexpr float LobbyCentreY = -4697.8f;
    constexpr float PortalZ = 9.95f;
    constexpr uint32_t MaxPlayers = 5;
    constexpr float JoinRange = 60.0f;
    constexpr uint32_t GameSeconds = 900;
    constexpr float PortalRadius = 2.5f;
    constexpr float CoursePortalSlack = 0.5f;
    constexpr float PortalHeight = 3.0f;
    constexpr float ExitPortalClickRadius = 5.0f;
    constexpr uint32_t PortalWaitSeconds = 60;
    constexpr float SpringHeight = 3.0f;
    constexpr float CheckpointRadius = 4.0f;
    constexpr float CheckpointHeight = 4.0f;
    constexpr float SpringSafeSlack = 2.5f;
    constexpr float ClimbedHeight = 6.0f;
    constexpr uint32_t AfterGameSeconds = 30;
    constexpr uint32_t LobbyIdleSeconds = 300;
    constexpr uint32_t RouletteStepMs = 180;
    constexpr uint32_t RouletteLaps = 2;
    constexpr uint32_t RouletteSlowSteps = 6;
    constexpr uint32_t RouletteSlowMs = 120;
    constexpr uint32_t Tickets = 300;
    constexpr uint32_t BelleMount = 142795;
    constexpr uint32_t TickMs = 500;
    constexpr uint32_t PendingTimeoutMs = 90000;
    constexpr uint32_t NoPlayersGraceMs = 60000;
    constexpr uint32_t StatusEveryMs = 60000;
    constexpr uint32_t ReadyAuraEveryMs = 30000;
    constexpr uint32_t OwnMoveMs = 1500;
    constexpr uint32_t LobbyMoveMs = 3000;
    constexpr uint32_t LavaMoveMs = 4000;
    constexpr uint32_t LavaReviveMs = 2500;
    constexpr uint32_t FirstBoardRetryMs = 700;
    constexpr uint32_t BoardRetryMs = 1000;
    constexpr uint32_t BoardFailLimit = 5;
    constexpr uint32_t SuitDespawnMs = 500;
    constexpr uint32_t VehicleExitDelayMs = 1500;
    constexpr uint32_t CheckpointMarkerEveryMs = 2000;
    constexpr uint32_t ThreeMinutesMs = 180000;
    constexpr uint32_t TwoMinutesMs = 120000;
    constexpr float LobbySlotRadius = 2.0f;
    constexpr float ArrivalLift = 0.3f;
    constexpr float CourseSlotAngle = 0.6f;
    constexpr float CourseSlotRadius = 1.5f;
    constexpr float SuitLift = 0.2f;
    constexpr float DropLift = 0.5f;
    constexpr float RespawnLift = 1.0f;
    constexpr uint32_t SpawnLifeMs = 4 * 3600 * 1000;
    constexpr uint32_t InvisibleDisplay = 11686;
    constexpr uint32_t SuitDefaultDisplay = 137643;
    constexpr uint32_t IdlePortalDisplayBase = 137903;
    constexpr std::array<std::array<uint32_t, 2>, 5> ShopSuits = { {
        { 364382, 137643 }, { 364753, 137644 }, { 364754, 137645 }, { 364755, 137646 }, { 364756, 137647 } } };
    constexpr std::array<std::string_view, 5> PlaceNames = { "First", "Second", "Third", "Fourth", "Fifth" };

    constexpr uint32_t AchievementJumps = 90173;
    constexpr uint32_t AchievementAdept = 90174;
    constexpr uint32_t AchievementVeteran = 90175;
    constexpr uint32_t AchievementExpert = 90176;
    constexpr uint32_t AchievementMaster = 90177;
    constexpr uint32_t AchievementWinner = 90198;
    constexpr uint32_t AdeptCourses = 3;
    constexpr uint32_t VeteranCourses = 6;
    constexpr uint32_t ExpertCourses = 9;

    constexpr float DecorStepZ = 0.02f;
    constexpr uint32_t ParrotEntry = 9600;
    constexpr Point ParrotCentre = { 5448.5f, -4704.5f, 0.0f };
    constexpr float ParrotRadiusMin = 25.0f;
    constexpr float ParrotRadiusMax = 55.0f;
    constexpr float ParrotZMin = 28.0f;
    constexpr float ParrotZMax = 55.0f;
    constexpr std::array<uint32_t, 6> ParrotDisplays = { 80412, 80413, 142957, 5207, 6192, 9554 };
    constexpr float ParrotStepMin = 0.25f;
    constexpr float ParrotStepRange = 0.2f;
    constexpr float ParrotBob = 2.0f;
    constexpr float ParrotBobRate = 3.0f;
    constexpr uint32_t ParrotEveryMs = 1500;
    constexpr uint32_t LifeFaction = 35;

    struct Duel
    {
        Spot at;
        uint32_t a = 0;
        uint32_t b = 0;
        uint32_t mage = 0;
    };

    constexpr std::array<Duel, 3> Duels = { {
        { { 5414.8945f, -4730.2744f, 9.947f, 0.522f }, 1561, 7855, 0 },
        { { 5481.897f, -4733.968f, 9.947f, 2.081f }, 1563, 7902, 1562 },
        { { 5469.908f, -4653.5522f, 9.947f, 4.430f }, 4506, 7899, 0 } } };
    constexpr float DuelSpacing = 1.4f;
    constexpr float MageDistance = 6.0f;
    constexpr float MageAngle = 1.2f;
    constexpr uint32_t DuelEmoteState = 333;
    constexpr std::array<uint32_t, 6> DuelEmotes = { 36, 36, 36, 54, 60, 43 };
    constexpr float DuelEmoteChance = 0.55f;
    constexpr uint32_t MageEmote = 51;
    constexpr float MageEmoteChance = 0.35f;
    constexpr uint32_t DuelEveryMs = 900;

    constexpr std::array<Spot, 4> CannonGuns = { {
        { 5398.626f, -4717.64f, 9.947f, 6.1335f }, { 5440.21f, -4667.6885f, 9.947f, 6.2827f },
        { 5483.8433f, -4658.676f, 9.947f, 3.4239f }, { 5469.321f, -4748.366f, 9.947f, 1.4525f } } };
    constexpr uint32_t CannonDisplay = 410587;
    constexpr uint32_t CannonBallDisplay = 410409;
    constexpr uint32_t CannonBallEntry = 9600;
    constexpr uint32_t CannonFuse = 50558;
    constexpr uint32_t CannonFire = 68416;
    constexpr uint32_t CannonImpact = 992005;
    constexpr float CannonDistMin = 15.0f;
    constexpr float CannonDistMax = 45.0f;
    constexpr float CannonCone = 0.5f;
    constexpr float CannonFloorZ = 9.95f;
    constexpr float CannonFloorChance = 0.7f;
    constexpr float CannonHighMin = 6.0f;
    constexpr float CannonHighRange = 20.0f;
    constexpr float CannonMuzzle = 1.5f;
    constexpr float CannonMuzzleHeight = 1.2f;
    constexpr uint32_t CannonEveryMinMs = 4000;
    constexpr uint32_t CannonEveryMaxMs = 8000;
    constexpr uint32_t CannonFuseMs = 1500;
    constexpr uint32_t CannonBallLifeMs = 6000;
    constexpr float CannonSpeedXY = 30.0f;
    constexpr float CannonSpeedZ = 12.0f;
    constexpr uint32_t CannonImpactSlackMs = 300;
    constexpr uint32_t CannonBallDespawnMs = 700;

    constexpr uint32_t WaterSplash = 36005;
    constexpr uint32_t FireRing = 992872;

    constexpr std::array<Course, 9> Courses = { {
        {
            .key = "kultiran", .name = "Kul Tiras", .portalEntry = 99641, .litDisplay = 137894,
            .portalX = 5702.9f, .portalY = -4704.6f, .achievement = 90164,
            .arrive = { 5386.0176f, -4696.756f, 10.2726f, 6.2026f },
            .spring = { 5398.884f, -4697.4727f, 11.0236f }, .springName = "bed", .springRadius = 2.5f,
            .safeRadius = 30.0f, .floor = 10.27f, .fallMargin = 3.0f,
            .checkpoints = { {
                { { 5448.4f, -4653.9f, 18.7238f } },
                { { 5444.4707f, -4716.1123f, 17.016f } },
                { { 5446.015f, -4741.7065f, 23.4613f } },
                { { 5492.8413f, -4705.594f, 30.8191f } } } },
            .checkpointCount = 4,
            .goal = { { 5476.9775f, -4686.629f, 50.926f } },
            .back = { 5379.4f, -4723.15f, 10.27f, 0.264f },
            .checkpointSplash = WaterSplash, .checkpointExplosion = false,
            .hasLife = true,
            .themeAt = { 5692.0923f, -4705.4277f, 9.947f },
            .theme = { { { .aura = 255817 } } }, .themeCount = 1
        },
        {
            .key = "mechagnome", .name = "Mechagnome", .portalEntry = 99642, .litDisplay = 137895,
            .portalX = 5707.2f, .portalY = -4677.3f, .achievement = 90166,
            .arrive = { 5279.765f, -4674.103f, 9.69f, 3.477f },
            .spring = { 5261.50f, -4680.47f, 10.74f }, .springName = "teleport pad", .springRadius = 3.5f,
            .safeRadius = 31.0f, .floor = 9.95f, .fallMargin = 3.0f,
            .checkpoints = { {
                { { 5175.96f, -4708.35f, 26.23f } },
                { { 5227.48f, -4747.63f, 34.51f } },
                { { 5256.11f, -4717.08f, 36.00f } } } },
            .checkpointCount = 3,
            .goal = { { 5250.21f, -4685.33f, 19.02f } },
            .back = { 5274.71f, -4701.03f, 10.26f, 3.09f },
            .themeAt = { 5698.798f, -4677.144f, 9.947f },
            .theme = { {
                { .aura = 255821 }, { .display = 135284 }, { .display = 135151 },
                { .aura = 257606, .hasSpot = true, .spot = { 5707.2114f, -4677.429f, 10.823f } } } },
            .themeCount = 4
        },
        {
            .key = "titan", .name = "Titan", .portalEntry = 99643, .litDisplay = 137896,
            .portalX = 5728.2f, .portalY = -4659.4f, .achievement = 90172,
            .arrive = { 4999.76f, -4698.783f, 9.69f, 3.129f },
            .spring = { 4993.36f, -4698.70f, 9.69f }, .springName = "light", .springRadius = 3.5f,
            .safeRadius = 23.0f, .floor = 9.95f, .fallMargin = 2.0f,
            .checkpoints = { {
                { { 4915.11f, -4645.08f, 38.09f }, { 32.78f, 16.73f }, 2 },
                { { 4867.09f, -4695.73f, 13.98f } },
                { { 4918.54f, -4751.89f, 13.37f } } } },
            .checkpointCount = 3,
            .goal = { { 4967.48f, -4715.02f, 37.86f }, { 31.46f, 17.16f }, 2 },
            .back = { 4998.55f, -4679.75f, 9.69f, 3.367f },
            .decor = { { { .aura = 255816, .pos = { 4993.36f, -4698.70f, 9.69f } } } }, .decorCount = 1,
            .themeAt = { 5727.038f, -4654.556f, 9.947f },
            .theme = { { { .aura = 255818 } } }, .themeCount = 1
        },
        {
            .key = "volcanic", .name = "Volcanic", .portalEntry = 99644, .litDisplay = 137897,
            .portalX = 5757.0f, .portalY = -4660.7f, .achievement = 90168,
            .arrive = { 5288.818f, -4409.7783f, 9.686f, 2.666f },
            .spring = { 5278.3955f, -4404.8794f, 10.3114f }, .springName = "fire ring", .springRadius = 3.5f,
            .safeRadius = 18.0f, .floor = 9.69f, .fallMargin = 1.0f, .deathFalls = true,
            .checkpoints = { {
                { { 5278.9243f, -4386.596f, 26.3887f } },
                { { 5227.1f, -4318.3f, 31.0513f } },
                { { 5158.3f, -4375.9f, 32.0793f } },
                { { 5214.367f, -4441.155f, 36.5871f } } } },
            .checkpointCount = 4,
            .goal = { { 5261.7446f, -4423.3477f, 38.8104f } },
            .back = { 5296.1f, -4395.6f, 9.69f, 2.94f },
            .goalMarker = 76006,
            .decor = { {
                { .aura = FireRing, .pos = { 5278.3955f, -4404.8794f, 10.3114f } },
                { .pos = { 5218.3f, -4379.9f, 10.1f }, .scale = 1.0f, .display = 135249, .count = 4,
                    .ringIn = 28.0f, .ringOut = 58.0f, .size = 11.0f },
                { .pos = { 5218.3f, -4379.9f, 10.1f }, .scale = 1.0f, .display = 407016, .count = 5,
                    .ringIn = 28.0f, .ringOut = 58.0f, .size = 8.0f } } },
            .decorCount = 3,
            .themeAt = { 5755.410f, -4650.981f, 9.947f },
            .theme = { { { .aura = 255819 }, { .aura = 255824 }, { .display = 135289 }, { .cast = 255754 } } },
            .themeCount = 4
        },
        {
            .key = "emerald", .name = "Emerald Dream", .portalEntry = 99645, .litDisplay = 137898,
            .portalX = 5776.4507f, .portalY = -4677.419f, .achievement = 90170,
            .arrive = { 4997.7715f, -4363.327f, 9.686f, 4.5965f },
            .spring = { 4995.9f, -4376.9f, 9.7f }, .springRadius = 3.5f,
            .safeRadius = 18.0f, .floor = 9.69f, .fallMargin = 3.0f,
            .checkpoints = { {
                { { 4974.37f, -4379.078f, 31.666f } },
                { { 4922.6523f, -4327.0396f, 31.376f } },
                { { 4869.211f, -4380.563f, 32.559f } },
                { { 4922.626f, -4432.8755f, 32.552f } } } },
            .checkpointCount = 4,
            .goal = { { 4959.397f, -4378.613f, 42.409f } },
            .back = { 4996.245f, -4348.3555f, 9.685f, 3.436f },
            .checkpointMarker = 255489,
            .themeAt = { 5782.528f, -4670.107f, 9.947f },
            .theme = { {
                { .aura = 255820 }, { .aura = 255825 }, { .display = 133710, .scale = 4.0f },
                { .display = 133498, .scale = 6.0f, .freezeAfterMs = 2000 }, { .display = 133510 } } },
            .themeCount = 5
        },
        {
            .key = "naga", .name = "Naga", .portalEntry = 99646, .litDisplay = 137899,
            .portalX = 5785.7f, .portalY = -4704.9f, .achievement = 90171,
            .arrive = { 5294.001f, -4151.0747f, 9.686f, 3.0407f },
            .spring = { 5268.99f, -4148.88f, 10.88f }, .springName = "fountain", .springRadius = 5.0f,
            .safeRadius = 30.0f, .floor = 9.95f, .fallMargin = 3.0f,
            .checkpoints = { {
                { { 5262.1504f, -4124.373f, 23.2118f } },
                { { 5219.695f, -4106.1187f, 23.268f } },
                { { 5167.07f, -4148.12f, 43.10f }, {}, 0, true, { 5169.104f, -4148.1377f, 43.099f } },
                { { 5217.19f, -4200.38f, 28.14f }, {}, 0, true, { 5217.0576f, -4198.5547f, 28.143f } } } },
            .checkpointCount = 4,
            .goal = { { 5268.634f, -4163.468f, 28.599f } },
            .back = { 5293.5f, -4124.4f, 9.69f, 3.448f },
            .checkpointSplash = WaterSplash, .checkpointExplosion = false,
            .checkpointMarker = 463649, .checkpointMarkerLoopMs = 2000, .suitAura = 256054,
            .decor = { {
                { .pos = { 5220.2f, -4148.0f, 9.95f }, .scale = 1.0f, .display = 410327 },
                { .aura = 256053, .pos = { 5268.99f, -4148.88f, 10.88f } } } },
            .decorCount = 2,
            .themeAt = { 5793.7627f, -4705.7236f, 9.947f },
            .theme = { { { .aura = 255817 }, { .display = 135377 }, { .display = 130686 } } }, .themeCount = 3
        },
        {
            .key = "darkiron", .name = "Blackrock", .portalEntry = 99647, .litDisplay = 137900,
            .portalX = 5768.7f, .portalY = -4729.0f, .achievement = 90165,
            .arrive = { 4995.654f, -4157.083f, 9.69f, 3.025f },
            .spring = { 4984.73f, -4155.80f, 10.25f }, .springName = "fire ring", .springRadius = 3.5f,
            .safeRadius = 26.0f, .floor = 9.95f, .fallMargin = 3.0f,
            .checkpoints = { {
                { { 4921.76f, -4200.52f, 32.55f } },
                { { 4870.30f, -4148.61f, 32.55f } },
                { { 4921.49f, -4096.62f, 32.55f } } } },
            .checkpointCount = 3,
            .goal = { { 4974.36f, -4148.48f, 32.55f } },
            .back = { 5000.15f, -4135.36f, 9.69f, 3.309f },
            .decor = { { { .aura = FireRing, .pos = { 4984.73f, -4155.80f, 10.25f } } } }, .decorCount = 1,
            .themeAt = { 5776.879f, -4732.217f, 9.947f },
            .theme = { { { .aura = 255819 }, { .display = 135252 }, { .display = 129823 } } }, .themeCount = 3
        },
        {
            .key = "zandalari", .name = "Troll", .portalEntry = 99648, .litDisplay = 137901,
            .portalX = 5742.5f, .portalY = -4738.9f, .achievement = 90167,
            .arrive = { 5297.878f, -3849.126f, 9.69f, 3.173f },
            .spring = { 5286.88f, -3849.47f, 10.68f }, .springName = "bed", .springRadius = 3.0f,
            .safeRadius = 21.0f, .floor = 9.95f, .fallMargin = 3.0f,
            .checkpoints = { {
                { { 5217.92f, -3803.21f, 21.91f } },
                { { 5169.57f, -3850.07f, 31.57f } },
                { { 5217.92f, -3900.66f, 21.91f } } } },
            .checkpointCount = 3,
            .goal = { { 5254.43f, -3870.79f, 27.96f } },
            .back = { 5297.19f, -3832.57f, 9.69f, 3.378f },
            .themeAt = { 5742.4683f, -4754.3184f, 9.947f },
            .theme = { { { .display = 135974 }, { .display = 136320 }, { .display = 135972 }, { .display = 136326 } } },
            .themeCount = 4
        },
        {
            .key = "legion", .name = "Demonic", .portalEntry = 99649, .litDisplay = 137902,
            .portalX = 5716.0f, .portalY = -4730.4f, .achievement = 90169,
            .arrive = { 4993.567f, -3835.949f, 9.69f, 3.372f },
            .spring = { 4982.86f, -3838.46f, 10.24f }, .springName = "fire ring", .springRadius = 3.5f,
            .safeRadius = 18.0f, .floor = 9.95f, .fallMargin = 3.0f,
            .checkpoints = { {
                { { 4921.59f, -3901.93f, 21.19f } },
                { { 4870.91f, -3851.84f, 30.80f } },
                { { 4921.61f, -3801.15f, 32.50f } } } },
            .checkpointCount = 3,
            .goal = { { 4921.38f, -3852.71f, 32.84f } },
            .back = { 4998.80f, -3830.62f, 9.69f, 3.422f },
            .decor = { { { .aura = FireRing, .pos = { 4982.86f, -3838.46f, 10.24f } } } }, .decorCount = 1,
            .themeAt = { 5716.2173f, -4730.1553f, 10.575f },
            .theme = { { { .aura = 255815 }, { .display = 126863 } } }, .themeCount = 2
        } } };

    constexpr float Pi = std::numbers::pi_v<float>;

    inline float Planar(Point from, float x, float y)
    {
        return std::hypot(x - from.x, y - from.y);
    }

    inline std::optional<std::size_t> CourseIndex(std::string_view key)
    {
        for (std::size_t index = 0; index < Courses.size(); ++index)
            if (Courses[index].key == key)
                return index;
        return std::nullopt;
    }

    constexpr std::string_view SpringName(Course const& course)
    {
        return course.springName.empty() ? std::string_view("spring") : course.springName;
    }

    constexpr uint32_t IdlePortalDisplay(std::size_t courseIndex)
    {
        return IdlePortalDisplayBase + uint32_t(courseIndex);
    }

    inline float FacingLobbyCentre(float x, float y)
    {
        return std::atan2(LobbyCentreY - y, LobbyCentreX - x);
    }

    inline Spot LobbySlot(uint8_t slot)
    {
        float const angle = float(slot - 1) * (2.0f * Pi / float(MaxPlayers));
        return { LobbyArrive.x + LobbySlotRadius * std::cos(angle), LobbyArrive.y + LobbySlotRadius * std::sin(angle),
            LobbyArrive.z + ArrivalLift, LobbyArrive.o };
    }

    inline Spot CourseArrival(Course const& course, uint8_t slot)
    {
        float const angle = float(slot - 1) * CourseSlotAngle;
        return { course.arrive.x + CourseSlotRadius * std::cos(angle),
            course.arrive.y + CourseSlotRadius * std::sin(angle),
            course.arrive.z + ArrivalLift, course.arrive.o };
    }

    inline bool AtPortal(Spot portal, Point player)
    {
        return Planar(player, portal.x, portal.y) <= PortalRadius && std::fabs(player.z - portal.z) < PortalHeight;
    }

    inline bool AtCoursePortal(Course const& course, Point player)
    {
        return Planar(player, course.portalX, course.portalY) <= PortalRadius + CoursePortalSlack;
    }

    inline std::optional<float> TouchedHeight(Target const& target, Point player)
    {
        if (Planar(player, target.pos.x, target.pos.y) > CheckpointRadius)
            return std::nullopt;
        if (std::fabs(player.z - target.pos.z) <= CheckpointHeight)
            return target.pos.z;
        for (uint8_t index = 0; index < target.altCount; ++index)
            if (std::fabs(player.z - target.alt[index]) <= CheckpointHeight)
                return target.alt[index];
        return std::nullopt;
    }

    inline Point RespawnPoint(Target const& target, float touchedZ)
    {
        if (touchedZ != target.pos.z)
            return { target.pos.x, target.pos.y, touchedZ };
        return target.hasRespawn ? target.respawn : target.pos;
    }

    inline bool InSpring(Course const& course, Point player)
    {
        return Planar(player, course.spring.x, course.spring.y) <= course.springRadius &&
            std::fabs(player.z - course.spring.z) <= SpringHeight;
    }

    inline bool OnSafeGround(Course const& course, Point player)
    {
        return Planar(player, course.arrive.x, course.arrive.y) <= course.safeRadius ||
            Planar(player, course.spring.x, course.spring.y) <= course.springRadius + SpringSafeSlack;
    }

    constexpr bool IsFall(Course const& course, float z, bool safe, bool ownMoveOver, uint32_t checkpoint, bool climbed)
    {
        return z < course.floor + course.fallMargin && !safe && ownMoveOver &&
            (checkpoint > 0 || climbed || course.deathFalls);
    }

    constexpr bool HasClimbed(Course const& course, float z)
    {
        return z > course.floor + ClimbedHeight;
    }

    constexpr uint32_t RouletteSteps(uint32_t start, uint32_t pick)
    {
        uint32_t const count = uint32_t(Courses.size());
        return RouletteLaps * count + (pick + count - start) % count;
    }

    constexpr uint32_t RouletteIndex(uint32_t start, uint32_t step)
    {
        return (start + step) % uint32_t(Courses.size());
    }

    constexpr uint32_t RouletteDelayMs(uint32_t stepsLeft)
    {
        return RouletteStepMs + (stepsLeft < RouletteSlowSteps ? (RouletteSlowSteps - stepsLeft) * RouletteSlowMs : 0);
    }

    inline std::string FormatClock(int64_t seconds)
    {
        int64_t const clamped = std::max<int64_t>(0, seconds);
        std::string const secs = std::to_string(clamped % 60);
        return std::to_string(clamped / 60) + ":" + (secs.size() < 2 ? "0" + secs : secs);
    }

    inline std::string PlaceText(uint32_t place)
    {
        if (place >= 1 && place <= PlaceNames.size())
            return std::string(PlaceNames[place - 1]);
        return "#" + std::to_string(place);
    }

    constexpr bool EarnsWinner(uint32_t place, uint32_t racers)
    {
        return place == 1 && racers >= 2;
    }

    constexpr bool RunComplete(uint32_t racers, uint32_t finished)
    {
        return racers > 0 && finished == racers;
    }

    inline std::vector<uint32_t> TierAchievements(uint32_t coursesDone)
    {
        std::vector<uint32_t> earned;
        if (coursesDone >= AdeptCourses)
            earned.push_back(AchievementAdept);
        if (coursesDone >= VeteranCourses)
            earned.push_back(AchievementVeteran);
        if (coursesDone >= ExpertCourses)
        {
            earned.push_back(AchievementExpert);
            earned.push_back(AchievementMaster);
        }
        return earned;
    }

    constexpr bool AllPresentReady(uint32_t present, uint32_t ready)
    {
        return present > 0 && ready == present;
    }

    constexpr uint32_t CannonFlightMs(float distance)
    {
        return uint32_t(distance / CannonSpeedXY * 1000.0f) + CannonImpactSlackMs;
    }

    inline Point ParrotPoint(float angle, float radius, float height)
    {
        return { ParrotCentre.x + radius * std::cos(angle), ParrotCentre.y + radius * std::sin(angle),
            height + ParrotBob * std::sin(angle * ParrotBobRate) };
    }

    inline float DecorRadius(Decor const& decor, float roll)
    {
        float const low = decor.ringIn + decor.size;
        float const high = decor.ringOut - decor.size;
        return low + roll * std::max(0.0f, high - low);
    }
}

#endif
