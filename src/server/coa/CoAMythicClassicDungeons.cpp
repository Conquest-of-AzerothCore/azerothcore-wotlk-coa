#include "CoADungeonTuning.h"
#include "AllCreatureScript.h"
#include "AllSpellScript.h"
#include "AscensionBossControlRolesPolicy.h"
#include "AscensionSpecialization.h"
#include "Chat.h"
#include "ChatCommand.h"
#include "CoAMythicExtras.h"
#include "CoAShareDamage.h"
#include "CommandScript.h"
#include "Config.h"
#include "Containers.h"
#include "Creature.h"
#include "DungeonModePolicy.h"
#include "DynamicObject.h"
#include "GameObject.h"
#include "GameTime.h"
#include "InstanceScript.h"
#include "LFGMgr.h"
#include "LootMgr.h"
#include "Map.h"
#include "MotionMaster.h"
#include "MoveSpline.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SmartAI.h"
#include "Spell.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"
#include "TemporarySummon.h"
#include "UnitScript.h"
#include "WorldPacket.h"
#include "WorldScript.h"
#include "WorldSession.h"
#include <algorithm>
#include <atomic>
#include <cmath>
#include <functional>
#include <list>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace
{
    constexpr uint32 MapStockade = 34;
    constexpr uint32 MapDeadmines = 36;
    constexpr uint32 MapWailingCaverns = 43;
    constexpr uint32 MapRazorfenKraul = 47;
    constexpr uint32 MapBlackfathom = 48;
    constexpr uint32 MapUldaman = 70;
    constexpr uint32 MapGnomeregan = 90;
    constexpr uint32 MapSunkenTemple = 109;
    constexpr uint32 MapRazorfenDowns = 129;
    constexpr uint32 MapScarletMonastery = 189;
    constexpr uint32 MapZulFarrak = 209;
    constexpr uint32 MapBlackrockSpire = 229;
    constexpr uint32 MapBlackrockDepths = 230;
    constexpr uint32 MapScholomance = 289;
    constexpr uint32 MapStratholme = 329;
    constexpr uint32 MapMaraudon = 349;
    constexpr uint32 MapRagefireChasm = 389;
    constexpr uint32 MapDireMaul = 429;
    constexpr uint32 GoShallowGrave = 128308;
    constexpr uint32 GoShallowGraveAlt = 128403;

    enum Npc : uint32
    {
        NpcTargorr = 1696,
        NpcKamDeepfury = 1666,
        NpcBazil = 1716,
        NpcRhahkZor = 644,
        NpcShredder = 642,
        NpcGilnid = 1763,
        NpcSmite = 646,
        NpcGreenskin = 647,
        NpcAnacondra = 3671,
        NpcCobrahn = 3669,
        NpcKresh = 3653,
        NpcPythas = 3670,
        NpcSerpentis = 3673,
        NpcVerdan = 5775,
        NpcRioter = 9980003,
        NpcScreechBat = 9980048,
        NpcParrot = 9980004,
        NpcRoogug = 6168,
        NpcAggem = 4424,
        NpcJargba = 4428,
        NpcRamtusk = 4420,
        NpcSpearhide = 4438,
        NpcHalmgar = 4842,
        NpcAgathelos = 4422,
        NpcBlindHunter = 4425,
        NpcCharlga = 4421,
        NpcGhamoora = 4887,
        NpcGhamooraDummy = 300206,
        NpcSarevess = 4831,
        NpcGelihast = 6243,
        NpcLorgus = 12902,
        NpcKelris = 4832,
        NpcSerrakis = 4830,
        NpcAkumai = 4829,
        NpcPlagueTotem = 9980005,
        NpcGraspRoot = 9980006,
        NpcTidalMurloc = 9980007,
        NpcLightningTotem = 9980008,
        NpcTroggSpirit = 9980009,
        NpcFireKeg = 9980010,
        NpcFrenzyTotem = 9980011,
        NpcCapacitor = 9980012,
        NpcRevelosh = 6910,
        NpcIronaya = 7228,
        NpcObsidianSentinel = 7023,
        NpcStoneKeeper = 7206,
        NpcGalgann = 7291,
        NpcGrimlok = 4854,
        NpcGrubbis = 7361,
        NpcChomper = 6215,
        NpcFallout = 7079,
        NpcElectrocutioner = 6235,
        NpcPummeler = 6229,
        NpcThermaplugg = 7800,
        NpcWalkingBomb = 7915,
        NpcAtalalarion = 8580,
        NpcJammalan = 5710,
        NpcOgom = 5711,
        NpcMorphaz = 5719,
        NpcWeaver = 5720,
        NpcDreamscythe = 5721,
        NpcHazzas = 5722,
        NpcEranikus = 5709,
        NpcAvatar = 8443,
        NpcTutenkash = 7355,
        NpcMordresh = 7357,
        NpcRagglesnout = 7354,
        NpcVishas = 3983,
        NpcThalnos = 4543,
        NpcTrackingHound = 4304,
        NpcLoksey = 3974,
        NpcDoan = 6487,
        NpcHerod = 3975,
        NpcFairbanks = 4542,
        NpcMograine = 3976,
        NpcWhitemane = 3977,
        NpcSunkenSpirit = 9980013,
        NpcBloodSlime = 9980014,
        NpcCorruptedEssence = 9980015,
        NpcCocoonWeb = 9980016,
        NpcSanguineOrb = 9980017,
        NpcArcaneTome = 9980018,
        NpcLokseyHound = 9980019,
        NpcAntusul = 8127,
        NpcTheka = 7272,
        NpcZumrah = 7271,
        NpcUkorz = 7267,
        NpcRuuzlu = 7797,
        NpcBroodHatchling = 9980020,
        NpcGraveZombie = 9980021,
        NpcSandVortex = 9980022,
        NpcUkorzSpirit = 9980023,
        NpcRuuzluSpirit = 9980024,
        NpcVelratha = 7795,
        NpcStampede = 9980025,
        NpcTidecaller = 9980026,
        NpcAcidWeb = 9980027,
        NpcSoakRing = 162745,
        DisplaySoakRing = 132245,
        NpcOmokk = 9196,
        NpcVoshgajin = 9236,
        NpcVoone = 9237,
        NpcSmolderweb = 10596,
        NpcZigris = 9736,
        NpcWyrmthalak = 9568,
        NpcGerstahn = 9018,
        NpcRoccor = 9025,
        NpcGrebmar = 9319,
        NpcGrimstone = 10096,
        NpcGorosh = 9027,
        NpcGrizzle = 9028,
        NpcEviscerator = 9029,
        NpcOkthor = 9030,
        NpcAnubshiah = 9031,
        NpcHedrum = 9032,
        NpcTheldren = 16059,
        NpcLoregrain = 9024,
        NpcStilgiss = 9041,
        NpcVerek = 9042,
        NpcIncendius = 9017,
        NpcBaelgar = 9016,
        NpcAngerforge = 9033,
        NpcArgelmach = 8983,
        NpcHurley = 9537,
        NpcSpazzring = 9499,
        NpcScrewspigot = 9543,
        NpcMagmus = 9938,
        NpcMagmaCrystal = 9980028,
        NpcBloodhound = 9980029,
        NpcMagmaShell = 9980030,
        NpcRollingBoulder = 9980031,
        NpcSpawnOfBaelgar = 9436,
        NpcKirtonos = 10506,
        NpcJandice = 10503,
        NpcRattlegore = 11622,
        NpcMalicia = 10505,
        NpcPolkelt = 10901,
        NpcUnforgiven = 10516,
        NpcForresten = 10558,
        NpcTimmy = 10808,
        NpcWilley = 10997,
        NpcGalford = 10811,
        NpcNoxxion = 13282,
        NpcRazorlash = 12258,
        NpcVyletongue = 12236,
        NpcNoxxionSpawn = 13456,
        NpcOggleflint = 11517,
        NpcJergosh = 11518,
        NpcBazzalan = 11519,
        NpcTaragaman = 11520,
        NpcTsuzee = 11467,
        NpcPusillin = 14354,
        NpcZevrim = 11490,
        NpcHydrospawn = 13280,
        NpcLethtendris = 14327,
        NpcTendris = 11489,
        NpcIllyanna = 11488,
        NpcFerra = 14308,
        NpcKalendris = 11487,
        NpcHydroling = 14350,
        NpcVoidwalkerMinion = 8996,
        NpcSummonedMagmaTotem = 106017,
        NpcOggleFollower = 9980033,
        NpcFelEye = 9980034,
        NpcLethVoidwalker = 9980035,
        NpcLethSuccubus = 9980036,
        NpcLethFelhunter = 9980037,
        NpcLivingRoot = 9980038,
        NpcPhantasmalClone = 9980039,
        NpcArcaneOrb = 9980040,
        NpcBookOfFlames = 9980041,
        NpcBookOfSilence = 9980042,
        NpcBookOfDecay = 9980043,
        NpcRedBrew = 9980044,
        NpcGreenBrew = 9980045,
        NpcBlueBrew = 9980046,
        NpcGordokExecutioner = 9980047,
        NpcImmolthar = 11496,
        NpcTortheldrin = 11486,
        NpcMoldar = 14326,
        NpcKreeg = 14322,
        NpcFengus = 14321,
        NpcKromcrush = 14325,
        NpcSlipkik = 14323,
        NpcChorush = 14324,
        NpcKingGordok = 11501,
        NpcAlzzin = 11492,
    };

    enum SpellId : uint32
    {
        SpellPocketSand = 806258,
        SpellPocketSandBoulder = 9985395,
        SpellIncite = 54175,
        SpellShrapnelBomb = 38753,
        SpellFanOfKnives = 51723,
        SpellEarthquakeZone = 41966,
        SpellRumblingEarth = 2102514,
        SpellRumblingIndicator = 992227,
        SpellRockShower = 60919,
        SpellTunnelCollapse = 9985396,
        SpellChilled = 12484,
        SpellSpark = 21027,
        SpellMoltenSplash = 9985397,
        SpellHeatWave = 35236,
        SpellWhirlwindCharge = 9985398,
        SpellParrotDive = 9985399,
        SpellAnacondraSleep = 2102600,
        SpellNightmareSpores = 9985400,
        SpellHiddenStun = 31248,
        SpellCobraSpit = 9985401,
        SpellTidalSurge = 9985461,
        SpellJawbreaker = 364769,
        SpellNecroticAbsorb = 71951,
        SpellArcingLightning = 9985402,
        SpellStaticZap = 38281,
        SpellLightningStrike = 7674,
        SpellDevourEssence = 704427,
        SpellDrainLife = 689,
        SpellThornVolley = 9985424,
        SpellHexOfWeakness = 25816,
        SpellShadowNova = 33846,
        SpellWailPulse = 9985404,
        SpellWailVeil = 9985405,
        SpellGraspRoot = 9985406,
        SpellSpearhideLunge = 9985407,
        SpellImpalingCharge = 54956,
        SpellChainLightning = 421,
        SpellUnstoppableCharge = 9985409,
        SpellUnstoppableGore = 9985410,
        SpellFeast = 9985411,
        SpellFeastShield = 9985412,
        SpellBloodSplash = 41067,
        SpellHuntersMark = 14325,
        SpellBlindRage = 9985413,
        SpellMindFlay = 15407,
        SpellLightningNova = 2102774,
        SpellTorrent = 2102687,
        SpellFrozenTether = 9985414,
        SpellTetherFreeze = 9985416,
        SpellTidalMurlocSwarm = 9985417,
        SpellTotemZap = 9985418,
        SpellVoidCollapse = 9985419,
        SpellVoidCollapseNova = 9985420,
        SpellLeechingBite = 9985421,
        SpellThrashingTail = 9985422,
        SpellFrenziedFeeding = 9985423,
        SpellPoisonSpit = 32093,
        SpellPoisonSpitDot = 35387,
        SpellThrash = 3417,
        SpellThrashAura = 12787,
        SpellLightningStrikeCast = 9985030,
        SpellHexOfTheSwine = 9985403,
        SpellAgathelosEnrage = 30485,
        SpellFrostBeam = 45846,
        SpellGeyser = 37478,
        SpellDebugSpeed = 72883,
        SpellGhostVisual = 22650,
        SpellFireBeam = 49119,
        SpellLightningBeam = 45537,
        SpellCallAncestors = 9985000,
        SpellAncestralDrain = 9985001,
        SpellRioterWhirlwind = 9985361,
        SpellBoulderMark = 9985362,
        SpellWailDot = 9985363,
        SpellGraspNova = 9985364,
        SpellRallyBleed = 9985365,
        SpellRallyCast = 9985366,
        SpellFelFlamestrike = 9985367,
        SpellCrushingCone = 9985368,
        SpellOverchargePulse = 9985369,
        SpellOvercharged = 9985370,
        SpellScentOfBlood = 9985371,
        SpellBloodTrail = 9985372,
        SpellBloodFeast = 9985373,
        SpellScreechingSwarm = 9985374,
        SpellBatDrain = 9985375,
        SpellSwarmFrenzy = 9985376,
        SpellBatLatch = 9985377,
        SpellWailEruption = 9985378,
        SpellSanguinePool = 9985379,
        SpellBlockEscape = 9985380,
        SpellEscapePotion = 9985381,
        SpellEscapePoison = 9985382,
        SpellUnstablePot = 9985383,
        SpellPotThunder = 9985384,
        SpellEscapeSlow = 9985394,
        SpellImpalingBleed = 9985408,
        SpellFrozenTetherTick = 9985415,
        SpellPolarityNovaPositive = 9985385,
        SpellPolarityNovaNegative = 9985386,
        SpellEssenceSpotlight = 9985387,
        SpellBloodNova = 9985388,
        SpellIncendiaryMark = 9985389,
        SpellIncendiaryArrow = 9985390,
        SpellIncendiaryPatch = 9985391,
        SpellAxeSwirl = 9985392,
        SpellNetworkBurn = 9985393,
        SpellStampedeLaneBrown = 9985089,
        SpellTutenkashDrainLife = 115010,
        SpellWyrmthalakBlastKnock = 11130,
        GoVooneAxe = 193695,
        SpellRhahkBladestorm = 2102554,
        SpellRamtuskThunderClap = 2102619,
        SpellMassiveFireNovaMythic = 2102518,
        SpellOverload = 9985002,
        SpellArcaneDetonation = 9985003,
        SpellObsidianShards = 9985004,
        SpellMirrorCarapace = 9985005,
        SpellReflectHit = 9985006,
        SpellBurdenOfStone = 9985007,
        SpellPetrify = 9985008,
        SpellCrushingSands = 9985009,
        SpellKegExplosion = 9985010,
        SpellCauterize = 9985011,
        SpellExposed = 9985012,
        SpellTotemFrenzy = 9985013,
        SpellCleaveSplash = 9985014,
        SpellCaveIn = 9985015,
        SpellBloodBond = 9985016,
        SpellCorrosiveAcid = 9985017,
        SpellOvercharge = 9985018,
        SpellElectrifiedGround = 9985019,
        SpellOverdrive = 9985020,
        SpellGroundShake = 9985021,
        SpellShrinkRay = 9985022,
        SpellStompTarget = 9985023,
        SpellMekgineerStomp = 9985024,
        SpellMeltdown = 9985025,
        SpellCoreMeltdown = 9985026,
        SpellEmpoweredShell = 9985027,
        SpellShellBurst = 9985028,
        SpellShatteredShell = 9985029,
        SpellRedGlowTag = 20370,
        SpellSweepingSlam = 12887,
        SpellHexOfJammalan = 12479,
        SpellHexOfJammalanCharm = 12480,
        SpellHerodWhirlwind = 8989,
        SpellConcussiveShockwave = 9985031,
        SpellDrownedFrostbolt = 9985032,
        SpellDrowningCurse = 9985066,
        SpellAftershock = 9985067,
        SpellShreddedArmor = 9985068,
        SpellSwarmOfTheScarab = 9985069,
        SpellScarabSwarm = 9985070,
        SpellGraveyardEruption = 9985071,
        SpellPutridBurst = 9985072,
        SpellSandstormVortex = 9985073,
        SpellSandBlast = 9985074,
        SpellSandChoked = 9985075,
        SpellTribalFury = 9985076,
        SpellPoisonDart = 9985077,
        SpellSullithuzBrood = 9985078,
        SpellCavernStampede = 9985079,
        SpellStampedeTrample = 9985080,
        SpellQuicksandEruption = 9985081,
        SpellQuicksand = 9985082,
        SpellPlagueBurst = 9985083,
        SpellPlaguePool = 9985084,
        SpellTidalFrostboltVolley = 9985085,
        SpellTidalBarrier = 9985086,
        SpellCallOfTheTides = 9985087,
        SpellStampedeLane = 9985088,
        SpellOgresTantrum = 9985090,
        SpellTantrumBoulder = 9985091,
        SpellShakingGround = 9985092,
        SpellCurseOfBlood = 9985093,
        SpellBloodPulse = 9985094,
        SpellRendingThrow = 9985095,
        SpellRendingWound = 9985096,
        SpellSpinningAxe = 9985097,
        SpellAxeCharge = 9985098,
        SpellCorrosiveWeb = 9985099,
        SpellCorrosiveBurst = 9985100,
        SpellCorrosiveVenom = 9985101,
        SpellWeightedNet = 9985102,
        SpellPiercingShot = 9985103,
        SpellNetExplosion = 9985104,
        SpellIncendiaryVolley = 9985105,
        SpellIncendiaryBurn = 9985106,
        SpellIncendiaryFire = 9985107,
        SpellSearingBrand = 9985108,
        SpellBrandExplosion = 9985109,
        SpellWarlordsExecution = 9985110,
        SpellExecutionRing = 9985111,
        SpellCower = 9985112,
        SpellExecutionImpact = 9985113,
        SpellBloodPool = 9985114,
        SpellBloodBurst = 9985115,
        SpellScarabBurst = 9985116,
        SpellBrandMark = 9985117,
        SpellWyrmthalakKnockAway = 20686,
        SpellPsychicBrand = 9985118,
        SpellPsychicDetonation = 9985119,
        SpellPsychicTerror = 9985120,
        SpellAgonizingTorment = 9985121,
        SpellTormentPulse = 9985122,
        SpellCrystallineSpires = 9985123,
        SpellLiquify = 9985124,
        SpellCrystalEruption = 9985125,
        SpellBloodhoundsScent = 9985126,
        SpellLaceratingBite = 9985127,
        SpellPackFrenzy = 9985128,
        SpellCrowdTorch = 9985129,
        SpellArenaFire = 9985130,
        SpellChampionsChallenge = 9985131,
        SpellChallengeMark = 9985132,
        SpellChallengeStun = 9985133,
        SpellUnderdog = 9985134,
        SpellCauterizingBrand = 9985135,
        SpellBrandRupture = 9985136,
        SpellBackdraft = 9985137,
        SpellBackdraftNova = 9985138,
        SpellBackdraftStun = 9985139,
        SpellShadowflameBreath = 9985140,
        SpellIceCold = 9985141,
        SpellFrozen = 9985142,
        SpellMagmaBubble = 9985143,
        SpellShellHeat = 9985144,
        SpellMagmaShellBurst = 9985145,
        SpellSeismicRoar = 9985146,
        SpellSeismicShock = 9985147,
        SpellHoldTheLine = 9985148,
        SpellLineStun = 9985149,
        SpellLineSlow = 9985150,
        SpellMortarMark = 9985151,
        SpellMortarShell = 9985152,
        SpellPositiveCharge = 9985153,
        SpellPositiveIcon = 9985154,
        SpellNegativeCharge = 9985155,
        SpellNegativeIcon = 9985156,
        SpellPolarityBlast = 9985157,
        SpellSteamVent = 9985158,
        SpellSpilledAle = 9985159,
        SpellAlePuddle = 9985160,
        SpellSlipped = 9985161,
        SpellHangover = 9985162,
        SpellVialPoison = 9985163,
        SpellVialFire = 9985164,
        SpellVialShadow = 9985165,
        SpellPoisonPuddle = 9985166,
        SpellFirePuddle = 9985167,
        SpellShadowPuddle = 9985168,
        SpellToxicSpill = 9985169,
        SpellBurningSpill = 9985170,
        SpellDarkSpill = 9985171,
        SpellSapperCharge = 9985172,
        SpellSapperBlast = 9985173,
        SpellOverheatedCore = 9985174,
        SpellCorePulse = 9985175,
        SpellSoakMarkerPurple = 9985425,
        SpellSoakMarkerWhite = 9985426,
        SpellSoakMarkerRed = 9985427,
        SpellSoakMarkerGreen = 9985428,
        SpellSoakMarkerBrown = 9985429,
        SpellSoakMarkerRedLarge = 9985430,
        SpellAnvilResonance = 9985176,
        SpellResonanceWave = 9985177,
        SpellGetOutLane = 9985178,
        SpellBoulderCrush = 9985179,
        SpellBoulderStun = 9985180,
        SpellPsychicBrandMark = 9985181,
        SpellIceboundWard = 9985182,
        SpellMagmaShellGlow = 9985183,
        SpellRollingBoulder = 9985184,
        SpellSpawnHeat = 9985185,
        SpellGargoyleSwoop = 9985186,
        SpellSwoopMark = 9985187,
        SpellSwoopCrash = 9985188,
        SpellSwoopStun = 9985189,
        SpellSwoopExposed = 9985190,
        SpellSanguineClaws = 9985191,
        SpellSanguineWounds = 9985192,
        SpellJandiceVolley = 9985194,
        SpellBoneSpikes = 9985197,
        SpellBoneSpike = 9985198,
        SpellImpaled = 9985199,
        SpellAgonizingLash = 9985200,
        SpellUnendingCorruption = 9985201,
        SpellVolatileFormula = 9985202,
        SpellFormulaBurst = 9985203,
        SpellFormulaToxin = 9985204,
        SpellWailingCone = 9985205,
        SpellPiercingSolo = 9985206,
        SpellSoloStun = 9985207,
        SpellSoloResonance = 9985208,
        SpellRavenousPounce = 9985209,
        SpellPounceKnockdown = 9985210,
        SpellMauled = 9985211,
        SpellTantrumSlam = 9985212,
        SpellTantrum = 9985213,
        SpellCannonBarrage = 9985214,
        SpellCannonball = 9985215,
        SpellSnipersAim = 9985216,
        SpellSniperShot = 9985217,
        SpellSearingChains = 9985218,
        SpellChainBeam = 9985219,
        SpellCausticVapor = 9985220,
        SpellThornyWhip = 9985221,
        SpellThornLaceration = 9985222,
        SpellCursedVenom = 9985223,
        SpellVenomBurst = 9985224,
        SpellMaliciaVolley = 9985225,
        SpellMaliciaVolleyDot = 9985226,
        SpellSoloPrelude = 9985227,
        SpellSoloMark = 9985228,
        SpellRazorlashVolley = 9985229,
        SpellRazorlashBarrage = 9985230,
        SpellRazorThorn = 9985231,
        SpellRazorLash = 9985232,
        SpellRazorRend = 9985233,
        SpellUnforgivenStealth = 8822,
        SpellMagmaEruption = 9985234,
        SpellOggleflintFury = 9985235,
        SpellChosenIcon = 9985236,
        SpellChosenRage = 9985237,
        SpellTroggChainLightning = 9985238,
        SpellTroggFireNova = 9985239,
        SpellTroggEarthquake = 9985240,
        SpellTroggQuakeZone = 9985241,
        SpellExposedChieftain = 9985242,
        SpellConsumingHunger = 9985243,
        SpellHungerPool = 9985244,
        SpellHungerChannel = 9985245,
        SpellHungerDrain = 9985246,
        SpellFelPulse = 9985247,
        SpellFelEyeGlow = 9985248,
        SpellFelLink = 9985249,
        SpellFelNova = 9985250,
        SpellFelWave = 9985251,
        SpellDeadlyMark = 9985252,
        SpellDeadlyAmbush = 9985253,
        SpellAmbushZone = 9985254,
        SpellToxicTrail = 9985255,
        SpellToxicInstinct = 9985256,
        SpellImpishSwap = 9985257,
        SpellImpishNova = 9985258,
        SpellAltarRune = 9985259,
        SpellRunePulse = 9985260,
        SpellRuneBurst = 9985261,
        SpellUndertowPull = 9985262,
        SpellTidalUndertow = 9985263,
        SpellSummoningRitual = 9985264,
        SpellDarkPortal = 9985265,
        SpellTorture = 9985266,
        SpellTortureHold = 9985267,
        SpellVoidSacrifice = 9985268,
        SpellVoidShield = 9985269,
        SpellShadowLeash = 9985270,
        SpellShadowBite = 9985271,
        SpellShadowBiteAbsorb = 9985272,
        SpellNatureOfTheFel = 9985273,
        SpellFelKnockdown = 9985274,
        SpellFelSilence = 9985275,
        SpellCreepingBramble = 9985276,
        SpellBrambleThorns = 9985277,
        SpellBrambleRoot = 9985278,
        SpellLivingBark = 9985279,
        SpellBarkThorns = 9985280,
        SpellCallOfTheCompanion = 9985281,
        SpellGnaw = 9985282,
        SpellGnawKnockdown = 9985283,
        SpellGnawBleed = 9985284,
        SpellGoForTheThroat = 9985285,
        SpellThroatHunt = 9985286,
        SpellThroatSilence = 9985287,
        SpellRampage = 9985288,
        SpellFreshWounds = 9985289,
        SpellIllyannaScream = 9985290,
        SpellIllyannaGrief = 9985291,
        SpellGriefSplash = 9985292,
        SpellPhantasmalShockwave = 9985293,
        SpellPhantasmalForm = 9985294,
        SpellShadowWave = 9985295,
        SpellShadowWaveMark = 9985296,
        SpellBrambleLane = 9985297,
        SpellSoloWaves = 9985298,
        SpellSoloMarch = 9985299,
        SpellVyleShadowstep = 9985300,
        SpellShadowstepBurst = 9985301,
        SpellVyleSmokeBomb = 2100743,
        SpellHydrolingCollapse = 9985302,
        SpellHot = 9985303,
        SpellOverheated = 9985304,
        SpellGeyserMark = 9985305,
        SpellScaldingGeyser = 9985306,
        SpellLivingRoots = 9985307,
        SpellShadowWaveCast = 9985308,
        SpellUnstableStomp = 9985309,
        SpellUnstableStompChannel = 9985310,
        SpellStompQuake = 9985311,
        SpellShaken = 9985312,
        SpellArcaneOverload = 9985313,
        SpellArcaneOverloadChannel = 9985314,
        SpellArcaneWard = 9985316,
        SpellOverloadBlast = 9985317,
        SpellForbiddenKnowledge = 9985318,
        SpellBookOfFlames = 9985319,
        SpellFlamePulse = 9985320,
        SpellBookOfSilence = 9985321,
        SpellBookSilence = 9985322,
        SpellBookOfDecay = 9985323,
        SpellDecayEmpower = 9985324,
        SpellDecayWither = 9985325,
        SpellOgresChallenge = 9985326,
        SpellChallengeLost = 9985327,
        SpellChallengeWon = 9985328,
        SpellGroundbreaker = 9985329,
        SpellGroundbreakerLane = 9985330,
        SpellRedBrewToss = 9985332,
        SpellGreenBrewToss = 9985333,
        SpellBlueBrewToss = 9985334,
        SpellBrewShatter = 9985335,
        SpellBrewCircle = 9985336,
        SpellRedBrew = 9985339,
        SpellGreenBrew = 9985340,
        SpellBlueBrew = 9985341,
        SpellRedBrewBlast = 9985342,
        SpellRedBrewHangover = 9985343,
        SpellRedBrewNova = 9985344,
        SpellGreenBrewPoison = 9985345,
        SpellGreenBrewPuddle = 9985346,
        SpellBlueBrewFreeze = 9985347,
        SpellBlueBrewFrozen = 9985348,
        SpellBlueBrewChill = 9985349,
        SpellOgreToss = 9985350,
        SpellOgreGrab = 9985351,
        SpellOgreTossMark = 9985352,
        SpellOgreTossImpact = 9985353,
        SpellExecuteOrder = 9985354,
        SpellExecutionLane = 9985355,
        SpellExecutionCharge = 9985356,
        SpellGeyserSplash = 9985357,
        SpellOgreDuel = 9985358,
        SpellBrambleSwirl = 9985359,
        SpellMagmaSwirl = 9985360,
        SpellAlzzinWrath = 2100282,
        SpellAlzzinWolfForm = 22660,
        SpellAlzzinTreeForm = 22688,
        SpellSilenceBeam = 5138,
        SpellDecayBeam = 689,
        SpellMassiveFireNova = 2102516,
        SpellRazorlashThrash = 12787,
        SpellZevrimSacrifice = 22651,
        SpellZevrimSacrificeKit = 2100215,
        SpellSummonIllusions = 17773,
        SpellFeveredPlague = 8600,
        SpellFeveredPlagueKit = 378020,
        SpellRedBeam = 31515,
        SpellAntusulChainLightning = 16006,
        SpellAntusulChainLightningAlt = 2100080,
        SpellDetonation = 9435,
        SpellThekaTransform = 11089,
        SpellSiphonOfDespair = 9985033,
        SpellHexEcho = 9985034,
        SpellEmeraldNightmare = 9985035,
        SpellCorruptedEssence = 9985036,
        SpellShadowMiasma = 9985037,
        SpellShadowMiasmaSlow = 9985038,
        SpellRainOfBlood = 9985039,
        SpellBloodInfusion = 9985040,
        SpellCocoonWrap = 9985041,
        SpellVenomousSplash = 9985042,
        SpellVenomousPoison = 9985043,
        SpellFuneralPyre = 9985044,
        SpellFlamePillar = 9985045,
        SpellBurningGround = 9985046,
        SpellSearingGaze = 9985047,
        SpellHexOfTheDead = 9985048,
        SpellNecroticPulse = 9985049,
        SpellInstrumentOfTorture = 9985050,
        SpellTortured = 9985051,
        SpellBrandOfTheHeretic = 9985052,
        SpellHereticFlame = 9985053,
        SpellSanguineDetonation = 9985054,
        SpellPackFerocity = 9985055,
        SpellTomeMissiles = 9985056,
        SpellBladestormShrapnel = 9985057,
        SpellSinfulBurden = 9985058,
        SpellPurgingFlame = 9985059,
        SpellPurgingFlameBurn = 9985060,
        SpellCrusadersJudgementMark = 9985061,
        SpellCrusadersJudgement = 9985062,
        SpellCrusaderConsecration = 9985063,
        SpellMassPenance = 9985064,
    };

    constexpr uint32 NpcInvisibleStalker = 15214;

    enum Kit : uint32
    {
        KitWhirlwindCast = 369,
        KitWhirlwindImpact = 437,
    };

    constexpr uint32 SmiteAxe = 5196;

    using Key = std::pair<uint32, ObjectGuid>;

    Key KeyOf(WorldObject const* object)
    {
        return { object->GetInstanceId(), object->GetGUID() };
    }

    uint32 Now()
    {
        return uint32(GameTime::GetGameTimeMS().count());
    }

    bool InMythicDungeon(WorldObject const* object)
    {
        Map const* map = object ? object->GetMap() : nullptr;
        return map && map->IsDungeon() && map->GetSpawnMode() == DungeonMode::SpawnModeMythic;
    }

    bool IsMythicClassic(WorldObject const* object)
    {
        Map const* map = object ? object->GetMap() : nullptr;
        if (!CoAMythicExtrasEnabled() || !map || !map->IsDungeon()
            || map->GetSpawnMode() != DungeonMode::SpawnModeMythic)
            return false;
        uint32 const id = map->GetId();
        return id == MapStockade || id == MapDeadmines || id == MapWailingCaverns || id == MapRazorfenKraul
            || id == MapBlackfathom
            || id == MapUldaman || id == MapGnomeregan || id == MapSunkenTemple || id == MapRazorfenDowns
                || id == MapScarletMonastery
            || id == MapZulFarrak || id == MapBlackrockSpire || id == MapBlackrockDepths
            || id == MapScholomance || id == MapStratholme || id == MapMaraudon || id == MapRagefireChasm
                || id == MapDireMaul;
    }

    std::vector<Player*> PlayersNear(Unit* source, float range = 100.0f)
    {
        std::vector<Player*> result;
        for (auto const& ref : source->GetMap()->GetPlayers())
        {
            Player* player = ref.GetSource();
            if (player && player->IsAlive() && !player->IsGameMaster() && source->IsWithinDistInMap(player, range))
                result.push_back(player);
        }
        return result;
    }

    std::vector<Player*> PlayersAround(Unit* anchor, Position const& pos, float radius)
    {
        std::vector<Player*> result;
        for (Player* player : PlayersNear(anchor))
            if (player->GetExactDist2d(pos.GetPositionX(), pos.GetPositionY()) <= radius)
                result.push_back(player);
        return result;
    }

    bool IsDireMaulNorthBoss(Unit const* unit)
    {
        if (!unit || !unit->ToCreature())
            return false;
        switch (unit->GetEntry())
        {
            case NpcMoldar: case NpcKreeg: case NpcFengus: case NpcSlipkik: case NpcKromcrush: case NpcChorush:
            case NpcKingGordok:
                return IsMythicClassic(unit);
            default:
                return false;
        }
    }

    bool IsPhysical(SpellInfo const* spellInfo)
    {
        return spellInfo && (spellInfo->GetSchoolMask() & SPELL_SCHOOL_MASK_NORMAL);
    }

    bool IsTank(Creature* boss, Player* player)
    {
        return player == boss->GetVictim() || (sLFGMgr->GetRoles(player->GetGUID()) & lfg::PLAYER_ROLE_TANK);
    }

    bool IsHealer(Player* player)
    {
        if ((sLFGMgr->GetRoles(player->GetGUID()) & lfg::PLAYER_ROLE_HEALER) || player->HasHealSpec())
            return true;
        uint32 const specialization = GetAscensionActiveSpecialization(player);
        return std::find(BossControlRoles::HealerSpecializations.begin(), BossControlRoles::HealerSpecializations.end(),
            specialization) != BossControlRoles::HealerSpecializations.end();
    }

    Player* RandomOf(std::vector<Player*> const& players)
    {
        return players.empty() ? nullptr : players[urand(0, players.size() - 1)];
    }

    Player* RandomNonTank(Creature* boss)
    {
        std::vector<Player*> all = PlayersNear(boss);
        std::vector<Player*> picks;
        for (Player* player : all)
            if (!IsTank(boss, player))
                picks.push_back(player);
        return RandomOf(picks.empty() ? all : picks);
    }

    std::vector<Player*> ByDistanceDesc(Creature* boss)
    {
        std::vector<Player*> players = PlayersNear(boss);
        std::sort(players.begin(), players.end(),
            [boss](Player* a, Player* b) { return boss->GetExactDist2d(a) > boss->GetExactDist2d(b); });
        return players;
    }

    std::vector<Unit*> AsUnits(std::vector<Player*> const& players)
    {
        return std::vector<Unit*>(players.begin(), players.end());
    }

    uint32 Hit(Unit* source, Unit* target, uint32 spellId, uint32 amount,
        SpellSchoolMask school = SPELL_SCHOOL_MASK_NONE, bool raw = false)
    {
        SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId);
        if (!info || !source || !target || !target->IsAlive())
            return 0;
        SpellNonMeleeDamage damage(source, target, info,
            school != SPELL_SCHOOL_MASK_NONE ? school : info->GetSchoolMask());
        if (raw)
            damage.damage = DungeonTuning::HealCheckDamage(source, target, info, damage.schoolMask, amount);
        else
            source->CalculateSpellDamageTaken(&damage,
                int32(target->SpellDamageBonusTaken(source, info, amount, SPELL_DIRECT_DAMAGE)), info);
        Unit::DealDamageMods(target, damage.damage, &damage.absorb);
        source->SendSpellNonMeleeDamageLog(&damage);
        source->DealSpellDamage(&damage, true);
        return damage.damage;
    }

    void ShareOrHit(Unit* source, Unit* target, uint32 spellId, uint32 amount, float percent,
        SpellSchoolMask school = SPELL_SCHOOL_MASK_NONE)
    {
        if (DungeonSpellDamage::BossSpellHealthScaling())
            CoADamage::Share(source, target, spellId, percent, school);
        else
            CoADamage::Fixed(source, target, spellId, amount, school);
    }

    void SpreadOrHit(Unit* source, Unit* target, uint32 spellId, uint32 amount, SpellSchoolMask school,
        bool raw = false)
    {
        if (DungeonSpellDamage::BossSpellHealthScaling())
            CoADamage::Spread(source, target, spellId, amount, school, raw);
        else
            CoADamage::Fixed(source, target, spellId, amount, school,
                raw ? CoADamage::FixedDamage::Raw : CoADamage::FixedDamage::TakenBonus);
    }

    Aura* Apply(Unit* source, Unit* target, uint32 spellId, int32 duration)
    {
        Aura* aura = source->AddAura(spellId, target);
        if (aura && duration > 0)
        {
            aura->SetMaxDuration(duration);
            aura->SetDuration(duration);
        }
        return aura;
    }

    Aura* Mark(Unit* source, Unit* target, uint32 spellId, int32 duration)
    {
        Aura* aura = Apply(source, target, spellId, duration);
        if (aura)
            for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
                if (AuraEffect* effect = aura->GetEffect(i))
                {
                    effect->SetPeriodic(false);
                    effect->ChangeAmount(0);
                }
        return aura;
    }

    void Slow(Unit* source, Unit* target, int32 pct, int32 duration)
    {
        if (Aura* aura = Apply(source, target, SpellChilled, duration))
            if (AuraEffect* effect = aura->GetEffect(EFFECT_0))
                effect->ChangeAmount(-pct);
    }

    void WriteTarget(WorldPacket& data, Unit* target, Position const* dest)
    {
        uint32 flags = TARGET_FLAG_NONE;
        if (target)
            flags |= TARGET_FLAG_UNIT;
        if (dest)
            flags |= TARGET_FLAG_DEST_LOCATION;
        data << flags;
        if (target)
            data << target->GetPackGUID();
        if (dest)
        {
            data << uint8(0);
            data << dest->GetPositionX() << dest->GetPositionY() << dest->GetPositionZ();
        }
    }

    void SendCastStart(Unit* caster, uint32 spellId, Unit* target, uint32 castMs, Position const* dest = nullptr)
    {
        WorldPacket data(SMSG_SPELL_START, 50);
        data << caster->GetPackGUID();
        data << caster->GetPackGUID();
        data << uint8(0);
        data << uint32(spellId);
        data << uint32(CAST_FLAG_HAS_TRAJECTORY);
        data << int32(castMs);
        WriteTarget(data, target, dest);
        caster->SendMessageToSet(&data, true);
    }

    void SendCastGo(Unit* caster, uint32 spellId, Unit* target, std::vector<Unit*> const& hits,
        Position const* dest = nullptr)
    {
        WorldPacket data(SMSG_SPELL_GO, 60 + hits.size() * 8);
        data << caster->GetPackGUID();
        data << caster->GetPackGUID();
        data << uint8(0);
        data << uint32(spellId);
        data << uint32(CAST_FLAG_HAS_TRAJECTORY | CAST_FLAG_NO_GCD);
        data << uint32(Now());
        uint8 const count = uint8(std::min<std::size_t>(hits.size(), 255));
        data << count;
        for (uint8 i = 0; i < count; ++i)
            data << hits[i]->GetGUID();
        data << uint8(0);
        WriteTarget(data, target, dest);
        caster->SendMessageToSet(&data, true);
    }

    void SendCastFailed(Unit* caster, uint32 spellId)
    {
        WorldPacket data(SMSG_SPELL_FAILURE, 8 + 1 + 4 + 1);
        data << caster->GetPackGUID();
        data << uint8(0);
        data << uint32(spellId);
        data << uint8(SPELL_FAILED_INTERRUPTED);
        caster->SendMessageToSet(&data, true);
        data.Initialize(SMSG_SPELL_FAILED_OTHER, 8 + 1 + 4 + 1);
        data << caster->GetPackGUID();
        data << uint8(0);
        data << uint32(spellId);
        data << uint8(SPELL_FAILED_INTERRUPTED);
        caster->SendMessageToSet(&data, true);
    }

    void SendChannelStart(Unit* caster, uint32 spellId, uint32 beamSpell, Unit* target, uint32 duration)
    {
        WorldPacket data(MSG_CHANNEL_START, 8 + 4 + 4);
        data << caster->GetPackGUID();
        data << uint32(spellId);
        data << uint32(duration);
        caster->SendMessageToSet(&data, true);
        caster->SetGuidValue(UNIT_FIELD_CHANNEL_OBJECT, target ? target->GetGUID() : ObjectGuid::Empty);
        caster->SetUInt32Value(UNIT_CHANNEL_SPELL, beamSpell);
    }

    void SendChannelStop(Unit* caster)
    {
        caster->SetGuidValue(UNIT_FIELD_CHANNEL_OBJECT, ObjectGuid::Empty);
        caster->SetUInt32Value(UNIT_CHANNEL_SPELL, 0);
        WorldPacket data(MSG_CHANNEL_UPDATE, 8 + 4);
        data << caster->GetPackGUID();
        data << uint32(0);
        caster->SendMessageToSet(&data, true);
    }

    struct BossState;
    void Knock(Unit* unit, float x, float y, float speedXY, float speedZ);

    void Drag(Unit* unit, Position const& center, float keep)
    {
        if (unit->GetExactDist2d(center.GetPositionX(), center.GetPositionY()) > keep)
            Knock(unit, center.GetPositionX(), center.GetPositionY(), -5.0f, 1.2f);
    }
    using Finish = std::function<void(Creature*, BossState&, Unit*)>;
    using Tick = std::function<bool(Creature*, BossState&, Unit*)>;

    struct Dot
    {
        ObjectGuid target;
        uint32 spell = 0;
        uint32 amount = 0;
        uint32 next = 0;
        uint32 period = 1000;
        uint8 left = 0;
        uint32 needAura = 0;
        float splashRadius = 0.0f;
        uint32 splashAmount = 0;
        SpellSchoolMask school = SPELL_SCHOOL_MASK_NONE;
        bool leech = false;
        float share = 0.0f;
    };

    struct Lunge
    {
        ObjectGuid add;
        ObjectGuid target;
        uint32 hitAt = 0;
        uint32 chargeAt = 0;
    };

    struct Zone
    {
        Position pos;
        float radius = 0.0f;
        uint32 end = 0;
        uint32 next = 0;
        uint32 spell = SpellTunnelCollapse;
        uint32 amount = 591;
        int32 slow = 30;
        float grow = 0.0f;
        uint32 growNext = 0;
        float tiled = -1.0f;
        uint32 debuff = 0;
        int32 debuffDuration = 0;
        std::vector<ObjectGuid> dyns;
    };

    struct Stampede
    {
        uint32 at = 0;
        Position start;
        Position end;
        ObjectGuid from;
        ObjectGuid to;
        ObjectGuid runner;
        bool shown = false;
    };

    struct Rune
    {
        Position pos;
        ObjectGuid object;
        uint32 end = 0;
        uint32 since = 0;
        uint32 next = 0;
    };

    struct Strike
    {
        Position pos;
        uint32 at = 0;
        ObjectGuid target;
        uint32 kind = 0;
        uint32 until = 0;
    };

    struct Roll
    {
        Position start;
        float angle = 0.0f;
        float length = 0.0f;
        uint32 at = 0;
        uint32 lane = 0;
        std::vector<ObjectGuid> hit;
    };

    struct Brew
    {
        ObjectGuid player;
        uint32 spell = 0;
        uint32 end = 0;
        uint32 next = 0;
    };

    struct BossState
    {
        uint32 start = 0;
        uint32 first = 0;
        uint32 second = 0;
        uint32 third = 0;
        bool once = false;
        bool twice = false;
        bool thrice = false;
        uint32 counter = 0;
        uint32 stacks = 0;
        uint32 stackNext = 0;
        std::vector<Dot> dots;
        std::vector<Zone> zones;
        std::vector<ObjectGuid> summons;
        ObjectGuid marked;
        uint32 markEnd = 0;
        uint32 markNext = 0;
        uint32 pendingAt = 0;
        Position pendingPos;
        ObjectGuid chaseTarget;
        uint32 chaseAt = 0;
        bool sporesPending = false;
        bool holding = false;
        bool morphed = false;
        bool hasted = false;
        bool allowCast = false;
        float speedRate = 0.0f;
        uint32 feastEnd = 0;
        uint32 munched = 0;
        uint32 tetherEnd = 0;
        uint32 tetherNext = 0;
        uint32 tetherGrace = 0;
        ObjectGuid tetherA;
        ObjectGuid tetherB;
        ObjectGuid castObject;
        ObjectGuid focus;
        uint32 stunEnd = 0;
        float scale = 0.0f;
        std::vector<Lunge> lunges;
        std::vector<std::pair<ObjectGuid, uint32>> bleeds;
        uint32 bleedNext = 0;
        uint32 charges = 0;
        ObjectGuid jumpTarget;
        uint32 jumpAt = 0;
        uint32 landAt = 0;
        bool guarded = false;
        uint32 chaseCheck = 0;
        bool spirited = false;
        std::vector<Stampede> stampedes;
        std::vector<Strike> strikes;
        std::vector<Strike> pendingStrikes;
        std::vector<Roll> rolls;
        std::vector<std::pair<ObjectGuid, float>> rends;
        std::vector<ObjectGuid> afflicted;
        uint32 afflictNext = 0;
        Position chargeFrom;

        uint32 castEnd = 0;
        uint32 castSpell = 0;
        bool castInterruptible = false;
        ObjectGuid castTarget;
        Finish castFinish;

        uint32 channelEnd = 0;
        uint32 channelSpell = 0;
        uint32 channelNext = 0;
        uint32 channelPeriod = 1000;
        bool channelInterruptible = false;
        ObjectGuid channelTarget;
        Tick channelTick;
        std::vector<ObjectGuid> adds;
        std::vector<Rune> runes;
        std::map<ObjectGuid, uint32> recent;
        std::vector<ObjectGuid> queue;
        ObjectGuid companion;
        uint32 phase = 0;
        uint32 phaseEnd = 0;
        uint32 step = 0;
        float lastAngle = -1.0f;
        Position trail;
        bool trailed = false;
        std::vector<Brew> brews;
        uint32 baseHealth = 0;
        uint32 companionHealth = 0;
        std::vector<std::pair<ObjectGuid, Position>> scents;
        std::vector<Position> pools;
        uint32 poolNext = 0;
        uint32 scentEnd = 0;
        uint32 scentCount = 0;
        bool leaping = false;
        ObjectGuid tortured;
        uint32 tortureEnd = 0;
        uint32 potNext = 0;
        uint32 potTicks = 0;
        ObjectGuid potMarker;
        ObjectGuid potRing;
        uint32 dodgeUntil = 0;
        uint32 quietUntil = 0;
        bool golemsCalled = false;
        std::map<ObjectGuid, uint32> touched;
    };

    struct MinionState
    {
        Key owner;
        ObjectGuid target;
        uint32 castAt = 0;
        uint32 hitAt = 0;
        uint32 aura = 0;
        uint32 endAt = 0;
        bool done = false;
        Position dest;
        ObjectGuid from;
        ObjectGuid to;
        std::set<ObjectGuid> struck;
        uint32 spell = 0;
        uint32 casts = 0;
        bool flag = false;
    };

    std::set<Key>& SeenBombs()
    {
        static std::set<Key> seen;
        return seen;
    }

    std::map<Key, BossState> Bosses;
    std::map<Key, MinionState> Minions;
    constexpr uint32 SarevessRay = 984513;
    std::atomic<float (*)(Map*)> HealthFactorSource{ nullptr };
    float GhamooraHealthFactor = 1.0f;
    uint32 OwnAuraCasts = 0;
    Aura* CastAura(Unit* source, Unit* target, uint32 spellId, int32 duration = 0);
    void RunStrikes(BossState& state, std::function<void(Strike const&)> const& fire);
    TempSummon* Stalker(Creature* boss, BossState& state, Position const& pos, uint32 duration);
    void AddZone(Creature* boss, BossState& state, uint32 spell, Position const& pos, float radius, uint32 duration,
        uint32 amount, uint32 debuff, int32 debuffDuration);
    Position OnGround(Creature* boss, Position pos);
    void HoldGround(Creature* boss, BossState& state);
    bool Ready(Creature* boss, BossState const& state);

    std::map<uint32, std::vector<std::pair<ObjectGuid, uint32>>>& DebugHidden()
    {
        static std::map<uint32, std::vector<std::pair<ObjectGuid, uint32>>> hidden;
        return hidden;
    }

    bool Due(uint32 at)
    {
        return at && Now() >= at;
    }

    bool Busy(BossState const& state)
    {
        return state.castEnd || state.channelEnd || state.chaseAt;
    }

    void Hold(Creature* boss, BossState& state)
    {
        if (!state.holding)
            boss->SetControlled(true, UNIT_STATE_ROOT);
        state.holding = true;
        boss->StopMoving();
        boss->AddUnitState(UNIT_STATE_CASTING);
    }

    void Release(Creature* boss, BossState& state)
    {
        if (!state.holding)
            return;
        state.holding = false;
        boss->SetControlled(false, UNIT_STATE_ROOT);
        if (!boss->IsNonMeleeSpellCast(false))
            boss->ClearUnitState(UNIT_STATE_CASTING);
        if (state.focus)
        {
            state.focus.Clear();
            if (Unit* victim = boss->GetVictim())
                boss->SetTarget(victim->GetGUID());
        }
        boss->resetAttackTimer(BASE_ATTACK);
        if (boss->haveOffhandWeapon())
            boss->setAttackTimer(OFF_ATTACK,
                boss->getAttackTimer(BASE_ATTACK) + int32(boss->GetAttackTime(OFF_ATTACK) / 2));
    }

    void StaggerOffhand(Creature* boss)
    {
        if (!boss->haveOffhandWeapon())
            return;
        int32 const base = boss->getAttackTimer(BASE_ATTACK);
        int32 const half = int32(boss->GetAttackTime(BASE_ATTACK) / 2);
        if (std::abs(base - boss->getAttackTimer(OFF_ATTACK)) < half / 2)
            boss->setAttackTimer(OFF_ATTACK, base + half);
    }

    void Begin(Creature* boss, BossState& state, uint32 spellId, Unit* target, uint32 castMs, bool hold,
        bool interruptible, Finish finish, Position const* dest = nullptr)
    {
        SendCastStart(boss, spellId, target, castMs, dest);
        state.castSpell = spellId;
        state.castTarget = target ? target->GetGUID() : ObjectGuid::Empty;
        state.castEnd = Now() + castMs;
        state.castInterruptible = interruptible;
        state.castFinish = std::move(finish);
        if (hold)
            Hold(boss, state);
    }

    void Channel(Creature* boss, BossState& state, uint32 spellId, uint32 beamSpell, Unit* target, uint32 duration,
        uint32 period, bool interruptible, Tick tick)
    {
        SendChannelStart(boss, spellId, beamSpell, target, duration);
        state.channelSpell = spellId;
        state.channelTarget = target ? target->GetGUID() : ObjectGuid::Empty;
        state.channelEnd = Now() + duration;
        state.channelNext = Now() + period;
        state.channelPeriod = period;
        state.channelInterruptible = interruptible;
        state.channelTick = std::move(tick);
        Hold(boss, state);
    }

    void StopChannel(Creature* boss, BossState& state)
    {
        state.channelEnd = 0;
        state.channelTick = nullptr;
        SendChannelStop(boss);
        if (!state.castEnd)
            Release(boss, state);
    }

    void RunCast(Creature* boss, BossState& state)
    {
        if (state.holding)
            boss->AddUnitState(UNIT_STATE_CASTING);
        if (state.focus && state.castEnd)
            boss->SetTarget(state.focus);
        if (Due(state.castEnd))
        {
            state.castEnd = 0;
            Finish finish = std::move(state.castFinish);
            state.castFinish = nullptr;
            if (!state.channelEnd)
                Release(boss, state);
            Unit* target = state.castTarget ? ObjectAccessor::GetUnit(*boss, state.castTarget) : nullptr;
            if (finish)
                finish(boss, state, target);
        }
        if (state.channelEnd)
        {
            Unit* target = state.channelTarget ? ObjectAccessor::GetUnit(*boss, state.channelTarget) : nullptr;
            if (Due(state.channelNext))
            {
                state.channelNext += state.channelPeriod;
                if (state.channelTick && !state.channelTick(boss, state, target))
                {
                    StopChannel(boss, state);
                    return;
                }
            }
            if (Now() >= state.channelEnd)
                StopChannel(boss, state);
        }
    }

    bool Interrupt(Creature* boss, BossState& state)
    {
        if (state.castEnd && state.castInterruptible)
        {
            SendCastFailed(boss, state.castSpell);
            state.castEnd = 0;
            state.castFinish = nullptr;
            Release(boss, state);
            return true;
        }
        if (state.channelEnd && state.channelInterruptible)
        {
            StopChannel(boss, state);
            return true;
        }
        return false;
    }

    void AddDot(BossState& state, Unit* target, uint32 spell, uint32 amount, uint8 ticks, uint32 period = 1000)
    {
        Dot dot;
        dot.target = target->GetGUID();
        dot.spell = spell;
        dot.amount = amount;
        dot.period = period;
        dot.next = Now() + period;
        dot.left = ticks;
        state.dots.push_back(dot);
    }

    void RunDots(Creature* boss, BossState& state)
    {
        for (Dot& dot : state.dots)
        {
            if (!dot.left || Now() < dot.next)
                continue;
            Unit* target = ObjectAccessor::GetUnit(*boss, dot.target);
            if (!target || !target->IsAlive() || (dot.needAura && !target->HasAura(dot.needAura)))
            {
                dot.left = 0;
                continue;
            }
            uint32 dealt = 0;
            if (dot.share > 0.0f)
                ShareOrHit(boss, target, dot.spell, dot.amount, dot.share, dot.school);
            else
                dealt = Hit(boss, target, dot.spell, dot.amount, dot.school);
            if (dot.leech && dealt)
                boss->ModifyHealth(int32(dealt));
            if (dot.splashRadius > 0.0f)
                for (Player* player : PlayersAround(boss, *target, dot.splashRadius))
                    if (player != target)
                        Hit(boss, player, dot.spell, dot.splashAmount, dot.school);
            --dot.left;
            dot.next += dot.period;
        }
        state.dots.erase(std::remove_if(state.dots.begin(), state.dots.end(), [](Dot const& dot) { return !dot.left; }),
            state.dots.end());
    }

    void Arm(DynamicObject* dyn, Unit* caster, uint32 spellId, int32 duration)
    {
        SpellInfo const* info = sSpellMgr->GetSpellInfo(spellId);
        if (!info || spellId < 9985000 || spellId > 9985999 || !info->HasEffect(SPELL_EFFECT_PERSISTENT_AREA_AURA))
            return;
        if (Aura* aura = Aura::TryCreate(info, MAX_EFFECT_MASK, dyn, caster))
        {
            aura->SetMaxDuration(duration);
            aura->SetDuration(duration);
            aura->_RegisterForTargets();
        }
    }

    void TileZone(Creature* boss, Zone& zone)
    {
        if (zone.tiled < 0.0f)
            return;
        while (zone.tiled + 7.0f <= std::min(zone.radius - 3.0f, 42.0f))
        {
            zone.tiled += 7.0f;
            uint32 const count = std::max<uint32>(6, uint32(std::ceil(2.0f * float(M_PI) * zone.tiled / 7.0f)));
            for (uint32 i = 0; i < count; ++i)
            {
                float const angle = 2.0f * float(M_PI) * float(i) / float(count);
                Position pos = zone.pos;
                pos.m_positionX += zone.tiled * std::cos(angle);
                pos.m_positionY += zone.tiled * std::sin(angle);
                float const ground = boss->GetMapHeight(pos.GetPositionX(), pos.GetPositionY(),
                    pos.GetPositionZ() + 2.0f);
                if (ground > INVALID_HEIGHT)
                    pos.m_positionZ = ground;
                DynamicObject* dyn = new DynamicObject();
                if (dyn->CreateDynamicObject(boss->GetMap()->GenerateLowGuid<HighGuid::DynamicObject>(), boss,
                    zone.spell, pos, 5.0f, DYNAMIC_OBJECT_AREA_SPELL))
                {
                    int32 const duration = int32(zone.end > Now() ? zone.end - Now() : 1000);
                    dyn->SetDuration(duration);
                    Arm(dyn, boss, zone.spell, duration);
                    zone.dyns.push_back(dyn->GetGUID());
                }
                else
                    delete dyn;
            }
        }
    }

    void DropZones(Creature* boss, BossState& state, uint32 spell, Position const* at = nullptr)
    {
        for (Zone& zone : state.zones)
        {
            if (zone.spell != spell || (at && zone.pos.GetExactDist2d(at->GetPositionX(), at->GetPositionY()) > 0.1f))
                continue;
            for (ObjectGuid const& guid : zone.dyns)
                if (DynamicObject* dyn = ObjectAccessor::GetDynamicObject(*boss, guid))
                    dyn->Remove();
            zone.end = 0;
        }
        state.zones.erase(std::remove_if(state.zones.begin(), state.zones.end(),
            [](Zone const& zone) { return !zone.end; }), state.zones.end());
    }

    void RunZones(Creature* boss, BossState& state)
    {
        for (Zone& zone : state.zones)
        {
            if (!Due(zone.next))
                continue;
            zone.next += 1000;
            if (zone.grow > 0.0f && Due(zone.growNext))
            {
                zone.growNext += 2000;
                zone.radius += zone.grow;
                if (!zone.dyns.empty())
                    if (DynamicObject* dyn = ObjectAccessor::GetDynamicObject(*boss, zone.dyns.front()))
                        dyn->SetFloatValue(DYNAMICOBJECT_RADIUS, zone.radius);
                TileZone(boss, zone);
            }
            for (Player* player : PlayersAround(boss, zone.pos, zone.radius))
            {
                if (zone.debuff)
                    CastAura(boss, player, zone.debuff, zone.debuffDuration);
                if (zone.amount && !player->IsImmunedToDamage(boss, sSpellMgr->GetSpellInfo(zone.spell)))
                    Hit(boss, player, zone.spell, zone.amount);
                if (zone.slow)
                    Slow(boss, player, zone.slow, 1500);
            }
        }
        for (Zone& zone : state.zones)
            if (Now() >= zone.end)
            {
                for (ObjectGuid const& guid : zone.dyns)
                    if (DynamicObject* dyn = ObjectAccessor::GetDynamicObject(*boss, guid))
                        dyn->Remove();
                zone.end = 0;
            }
        state.zones.erase(std::remove_if(state.zones.begin(), state.zones.end(),
            [](Zone const& zone) { return !zone.end; }), state.zones.end());
    }

    bool Casting(Unit* caster, uint32 spellId)
    {
        for (CurrentSpellTypes type : { CURRENT_GENERIC_SPELL, CURRENT_CHANNELED_SPELL })
            if (Spell* current = caster->GetCurrentSpell(type); current && current->GetSpellInfo()->Id == spellId)
                return true;
        return false;
    }

    uint32 GuardedSpell(uint32 entry)
    {
        if (entry == NpcGhamoora)
            return SpellTorrent;
        if (entry == NpcDoan)
            return SpellDetonation;
        if (entry == NpcTaragaman)
            return SpellMassiveFireNovaMythic;
        return 0;
    }

    bool CastingGuarded(Creature* boss)
    {
        if (boss->GetEntry() == NpcTaragaman && Casting(boss, SpellMassiveFireNova))
            return true;
        return Casting(boss, GuardedSpell(boss->GetEntry()));
    }

    void Guard(Creature* boss, BossState& state, bool active)
    {
        uint32 const spellId = GuardedSpell(boss->GetEntry());
        if (!spellId || active == state.guarded)
            return;
        state.guarded = active;
        boss->ApplySpellImmune(spellId, IMMUNITY_EFFECT, SPELL_EFFECT_INTERRUPT_CAST, active);
        for (uint32 mechanic : { MECHANIC_SILENCE, MECHANIC_STUN, MECHANIC_FEAR, MECHANIC_KNOCKOUT, MECHANIC_SLEEP,
            MECHANIC_POLYMORPH,
                 MECHANIC_HORROR, MECHANIC_DISORIENTED, MECHANIC_SAPPED, MECHANIC_CHARM, MECHANIC_BANISH,
                     MECHANIC_FREEZE, MECHANIC_INTERRUPT })
            boss->ApplySpellImmune(spellId, IMMUNITY_MECHANIC, mechanic, active);
    }

    void StopCowering(Creature* boss, BossState& state);
    void ScaleHealth(Creature* creature, float factor);
    void EndOgreChallenge(Creature* boss, BossState& state);

    void Cleanup(Creature* boss, BossState& state)
    {
        Guard(boss, state, false);
        for (Lunge const& lunge : state.lunges)
            if (Creature* add = lunge.chargeAt ? ObjectAccessor::GetCreature(*boss, lunge.add) : nullptr)
                add->SetControlled(false, UNIT_STATE_ROOT);
        for (ObjectGuid const& guid : state.summons)
            if (Creature* summon = ObjectAccessor::GetCreature(*boss, guid))
                summon->DespawnOrUnsummon();
        for (Zone const& zone : state.zones)
            for (ObjectGuid const& guid : zone.dyns)
                if (DynamicObject* dyn = ObjectAccessor::GetDynamicObject(*boss, guid))
                    dyn->Remove();
        for (Player* player : PlayersNear(boss))
            for (uint32 spell : { SpellBatLatch, SpellScentOfBlood, SpellWailDot, SpellRallyBleed })
                player->RemoveAurasDueToSpell(spell);
        if (state.channelEnd || state.feastEnd)
            SendChannelStop(boss);
        Release(boss, state);
        if (state.morphed)
            boss->DeMorph();
        if (state.hasted)
        {
            boss->ApplyAttackTimePercentMod(BASE_ATTACK, 30.0f, false);
            boss->RemoveAurasDueToSpell(SpellFrenziedFeeding);
        }
        if (state.speedRate > 0.0f)
            boss->SetSpeed(MOVE_RUN, state.speedRate, true);
        if (state.scale > 0.0f)
            boss->SetObjectScale(state.scale);
        if (boss->GetEntry() == NpcGelihast || boss->GetEntry() == NpcElectrocutioner)
            boss->SetReactState(REACT_AGGRESSIVE);
        if (state.spirited)
        {
            boss->RemoveAurasDueToSpell(SpellGhostVisual);
            boss->RemoveAurasDueToSpell(SpellTribalFury);
        }
        for (uint32 spell : { SpellEmpoweredShell, SpellShatteredShell, SpellRedGlowTag, SpellMirrorCarapace,
            SpellExposed, SpellOverdrive, SpellCoreMeltdown, SpellBloodBond, SpellTotemFrenzy, SpellExposedChieftain,
            SpellVoidShield, SpellLivingBark, SpellLivingRoots, SpellIllyannaGrief })
            boss->RemoveAurasDueToSpell(spell);
        for (auto const& bleed : state.bleeds)
            if (Player* player = ObjectAccessor::GetPlayer(*boss, bleed.first))
                player->RemoveAurasDueToSpell(SpellObsidianShards);
        if (Player* player = state.jumpTarget ? ObjectAccessor::GetPlayer(*boss, state.jumpTarget) : nullptr)
        {
            player->RemoveAurasDueToSpell(SpellShrinkRay);
            player->RemoveAurasDueToSpell(SpellStompTarget);
        }
        for (ObjectGuid const& guid : { state.tetherA, state.tetherB })
            if (Player* player = ObjectAccessor::GetPlayer(*boss, guid))
                player->RemoveAurasDueToSpell(SpellFrozenTether);
        for (ObjectGuid const& guid : { state.tetherA, state.tetherB })
            if (Player* player = ObjectAccessor::GetPlayer(*boss, guid))
            {
                player->RemoveAurasDueToSpell(SpellBrandMark);
                player->RemoveAurasDueToSpell(SpellBrandOfTheHeretic);
                player->RemoveAurasDueToSpell(SpellSearingBrand);
                player->RemoveAurasDueToSpell(SpellSearingChains);
            }
        for (ObjectGuid const& guid : state.afflicted)
            if (Player* player = ObjectAccessor::GetPlayer(*boss, guid))
                for (uint32 spell : { SpellCurseOfBlood, SpellPositiveCharge, SpellPositiveIcon, SpellNegativeCharge,
                    SpellNegativeIcon, SpellOverheatedCore, SpellBloodhoundsScent, SpellMauled, SpellCursedVenom })
                    player->RemoveAurasDueToSpell(spell);
        if (Player* player = state.tortured ? ObjectAccessor::GetPlayer(*boss, state.tortured) : nullptr)
            player->RemoveAurasDueToSpell(SpellTortured);
        for (auto const& rend : state.rends)
            if (Player* player = ObjectAccessor::GetPlayer(*boss, rend.first))
                player->RemoveAurasDueToSpell(SpellRendingWound);
        if (boss->GetEntry() == NpcZigris)
            SendChannelStop(boss);
        if (boss->GetEntry() == NpcOggleflint && state.stacks)
            boss->SetMaxHealth(state.stacks);
        if (boss->GetEntry() == NpcIllyanna)
        {
            StopCowering(boss, state);
            if (state.baseHealth)
                ScaleHealth(boss, 1.0f);
            if (Creature* ferra = state.companion ? ObjectAccessor::GetCreature(*boss, state.companion) : nullptr)
                if (state.companionHealth)
                    ScaleHealth(ferra, 1.0f);
            boss->SetStandState(UNIT_STAND_STATE_STAND);
            boss->SetReactState(REACT_AGGRESSIVE);
            if (Creature* ferra = state.companion ? ObjectAccessor::GetCreature(*boss, state.companion) : nullptr)
            {
                ferra->RemoveAurasDueToSpell(SpellThroatHunt);
                ferra->SetControlled(false, UNIT_STATE_ROOT);
                ferra->ClearUnitState(UNIT_STATE_CASTING);
                SendChannelStop(ferra);
            }
        }
        if (boss->GetEntry() == NpcImmolthar)
            boss->RemoveAurasDueToSpell(SpellArcaneOverload);
        if (boss->GetEntry() == NpcMoldar)
            EndOgreChallenge(boss, state);
        if (boss->GetEntry() == NpcKreeg)
        {
            boss->SetControlled(false, UNIT_STATE_STUNNED);
            boss->RemoveAurasDueToSpell(SpellGreenBrewPoison);
            boss->RemoveAurasDueToSpell(SpellBlueBrewFreeze);
        }
        if (boss->GetEntry() == NpcTortheldrin)
            boss->RemoveAurasDueToSpell(SpellDecayEmpower);
        if (boss->GetEntry() == NpcImmolthar || boss->GetEntry() == NpcTortheldrin || boss->GetEntry() == NpcMoldar
            || boss->GetEntry() == NpcKreeg || boss->GetEntry() == NpcFengus || boss->GetEntry() == NpcKromcrush)
            for (Player* player : PlayersNear(boss, 500.0f))
                for (uint32 spell : { SpellShaken, SpellArcaneWard, SpellBookSilence, SpellDecayWither,
                    SpellChallengeLost, SpellOgreDuel, SpellRedBrew, SpellGreenBrew, SpellBlueBrew,
                    SpellRedBrewHangover,
                         SpellBlueBrewFrozen, SpellBlueBrewChill, SpellOgreGrab, SpellExecuteOrder })
                    player->RemoveAurasDueToSpell(spell);
        if (boss->GetEntry() == NpcHydrospawn)
            for (Player* player : PlayersNear(boss, 500.0f))
            {
                player->RemoveAurasDueToSpell(SpellHot);
                player->RemoveAurasDueToSpell(SpellOverheated);
            }
        if (Player* player = state.marked ? ObjectAccessor::GetPlayer(*boss, state.marked) : nullptr)
        {
            for (uint32 spell : { SpellEmeraldNightmare, SpellFuneralPyre, SpellHexOfTheDead, SpellInstrumentOfTorture,
                SpellSinfulBurden, SpellCrusadersJudgementMark, SpellOgresTantrum, SpellWeightedNet,
                     SpellPsychicBrand, SpellPsychicBrandMark, SpellBloodhoundsScent, SpellBackdraft, SpellSapperCharge,
                         SpellChampionsChallenge, SpellChallengeMark, SpellVolatileFormula, SpellSoloMark,
                         SpellSoloWaves, SpellSoloMarch, SpellSoloStun, SpellDeadlyMark, SpellAmbushZone })
                player->RemoveAurasDueToSpell(spell);
            player->RemoveAurasDueToSpell(SpellHuntersMark);
            player->RemoveAurasDueToSpell(SpellHexOfTheSwine);
            player->RemoveAurasDueToSpell(SpellOverload);
            for (uint32 spell : { SpellSoakMarkerPurple, SpellSoakMarkerWhite, SpellSoakMarkerGreen })
                player->RemoveAurasDueToSpell(spell);
            player->RemoveAurasDueToSpell(SpellBurdenOfStone);
        }
        Key const key = KeyOf(boss);
        for (auto it = Minions.begin(); it != Minions.end();)
        {
            if (it->second.owner != key)
            {
                ++it;
                continue;
            }
            if (it->second.aura)
                if (Player* player = ObjectAccessor::GetPlayer(*boss, it->second.target))
                    player->RemoveAurasDueToSpell(it->second.aura);
            it = Minions.erase(it);
        }
    }

    Position Ahead(Creature* boss, float angle, float distance)
    {
        return Position(boss->GetPositionX() + std::cos(angle) * distance,
            boss->GetPositionY() + std::sin(angle) * distance, boss->GetPositionZ(), angle);
    }

    bool InLine(Creature* boss, Player* player, float angle, float length, float halfWidth)
    {
        float const dx = player->GetPositionX() - boss->GetPositionX();
        float const dy = player->GetPositionY() - boss->GetPositionY();
        float const along = dx * std::cos(angle) + dy * std::sin(angle);
        float const across = std::fabs(-dx * std::sin(angle) + dy * std::cos(angle));
        return along >= 0.0f && along <= length && across <= halfWidth + player->GetCombatReach();
    }

    void PocketSand(Creature* boss, BossState& state)
    {
        Player* target = RandomNonTank(boss);
        if (!target)
            return;
        SendCastGo(boss, SpellPocketSand, target, { target });
        Mark(boss, target, SpellPocketSand, 4000);
        Position const dest = target->GetPosition();
        TempSummon* dummy = boss->SummonCreature(NpcInvisibleStalker, dest.GetPositionX(), dest.GetPositionY(),
            dest.GetPositionZ(), 0.0f, TEMPSUMMON_TIMED_DESPAWN, 7000);
        if (dummy)
        {
            dummy->SetReactState(REACT_PASSIVE);
            dummy->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        }
        boss->TextEmote("Targorr throws sand in " + target->GetName()
            + "'s eyes and hurls a boulder where they stood! Dodge it!", target, true);
        if (TempSummon* mark = Stalker(boss, state, dest, 5500))
            Apply(mark, mark, SpellBoulderMark, 5000);
        Begin(boss, state, SpellPocketSandBoulder, dummy, 5000, true, false,
            [dest](Creature* boss, BossState&, Unit* unit)
        {
            std::vector<Player*> hit = PlayersAround(boss, dest, 3.0f);
            SendCastGo(boss, SpellPocketSandBoulder, unit, AsUnits(hit), &dest);
            if (unit && unit->ToCreature())
                unit->ToCreature()->DespawnOrUnsummon();
            for (Player* player : hit)
                Hit(boss, player, SpellPocketSandBoulder, 5091);
        }, &dest);
        if (dummy)
        {
            state.focus = dummy->GetGUID();
            boss->SetTarget(dummy->GetGUID());
            boss->SetFacingToObject(dummy);
        }
    }

    void DropThrash(Creature* boss)
    {
        boss->RemoveAurasDueToSpell(SpellThrash);
        boss->RemoveAurasDueToSpell(SpellThrashAura);
    }

    void UpdateTargorr(Creature* boss, BossState& state)
    {
        DropThrash(boss);
        if (Due(state.stackNext))
        {
            state.stackNext = Now() + 3000;
            ++state.stacks;
        }
        if (!Ready(boss, state))
            return;
        float const hp = boss->GetHealthPct();
        if (!state.once && hp <= 66.0f)
        {
            state.once = true;
            PocketSand(boss, state);
            return;
        }
        if (!state.twice && hp <= 33.0f)
        {
            state.twice = true;
            PocketSand(boss, state);
            return;
        }
        if (!state.thrice && hp <= 20.0f)
        {
            state.thrice = true;
            boss->TextEmote("Targorr the Dread incites a riot!", nullptr, true);
            SendCastGo(boss, SpellIncite, nullptr, {});
            std::vector<Player*> players = PlayersNear(boss);
            for (uint8 i = 0; i < 3; ++i)
            {
                Position pos = Ahead(boss, boss->GetOrientation() + float(M_PI) * (0.5f + i * 0.5f), 6.0f);
                TempSummon* rioter = boss->SummonCreature(NpcRioter, pos.GetPositionX(), pos.GetPositionY(),
                    pos.GetPositionZ(), boss->GetOrientation(), TEMPSUMMON_MANUAL_DESPAWN);
                if (!rioter)
                    continue;
                rioter->SetMaxHealth(40000);
                rioter->SetFullHealth();
                MinionState minion;
                minion.owner = KeyOf(boss);
                Minions[KeyOf(rioter)] = minion;
                state.summons.push_back(rioter->GetGUID());
                if (Player* target = RandomOf(players))
                {
                    rioter->SetInCombatWith(target);
                    rioter->AddThreat(target, 100.0f);
                    if (rioter->AI())
                        rioter->AI()->AttackStart(target);
                }
            }
            state.stackNext = Now() + 3000;
        }
    }

    void UpdateRioter(Creature* rioter, MinionState& minion)
    {
        if (!rioter->IsAlive())
        {
            minion.done = true;
            return;
        }
        if (!minion.castAt)
        {
            minion.castAt = Now() + 3000;
            return;
        }
        if (!Due(minion.castAt))
            return;
        minion.castAt = Now() + 3000;
        std::vector<Player*> hit = PlayersAround(rioter, rioter->GetPosition(), 8.0f);
        SendCastGo(rioter, SpellRioterWhirlwind, nullptr, AsUnits(hit));
        for (Player* player : hit)
            Hit(rioter, player, SpellRioterWhirlwind, 733, SPELL_SCHOOL_MASK_NORMAL);
    }

    void UpdateKam(Creature* boss, BossState& state)
    {
        if (!state.first)
            state.first = state.start + 8000;
        if (Due(state.pendingAt))
        {
            state.pendingAt = 0;
            for (Player* player : PlayersAround(boss, state.pendingPos, 10.0f))
                Hit(boss, player, SpellShrapnelBomb, 1838);
        }
        if (!Due(state.first) || Busy(state))
            return;
        state.first = Now() + 8000;
        Player* target = RandomOf(PlayersNear(boss));
        if (!target)
            return;
        boss->TextEmote("Kam Deepfury pulls the pin on a shrapnel grenade!", target, true);
        Begin(boss, state, SpellShrapnelBomb, target, 1000, false, false,
            [](Creature* boss, BossState& state, Unit* unit)
        {
            if (!unit)
                return;
            Position const dest = unit->GetPosition();
            SendCastGo(boss, SpellShrapnelBomb, nullptr, {}, &dest);
            state.pendingPos = dest;
            state.pendingAt = Now() + 1000;
        });
    }

    void UpdateBazil(Creature* boss, BossState& state)
    {
        if (!state.first)
            state.first = state.start + 6000;
        if (!Due(state.first))
            return;
        state.first = Now() + 4000;
        std::vector<Player*> hit;
        for (Player* player : PlayersNear(boss))
            if (boss->IsWithinLOSInMap(player))
                hit.push_back(player);
        SendCastGo(boss, SpellFanOfKnives, nullptr, AsUnits(hit));
        for (Player* player : hit)
            Hit(boss, player, SpellFanOfKnives, 886);
    }

    void UpdateRhahkZor(Creature* boss, BossState& state)
    {
        if (!state.first)
            state.first = state.start + 7000;
        RunZones(boss, state);
        if (!Due(state.first) || !Ready(boss, state) || boss->HasAura(SpellRhahkBladestorm))
            return;
        state.first = Now() + 18000;
        Player* target = RandomOf(PlayersNear(boss));
        if (!target)
            return;
        Position const dest = target->GetPosition();
        boss->TextEmote("Rhahk'Zor smashes the ground beneath " + target->GetName() + "!", target, true);
        Begin(boss, state, SpellTunnelCollapse, target, 1000, true, false,
            [dest](Creature* boss, BossState& state, Unit*)
        {
            SendCastGo(boss, SpellTunnelCollapse, nullptr, {}, &dest);
            Zone zone;
            zone.pos = dest;
            zone.radius = 6.0f;
            zone.end = Now() + 6000;
            zone.next = Now();
            if (TempSummon* marker = boss->SummonCreature(NpcInvisibleStalker, dest.GetPositionX(), dest.GetPositionY(),
                dest.GetPositionZ(), 0.0f, TEMPSUMMON_TIMED_DESPAWN, 6000))
            {
                marker->SetReactState(REACT_PASSIVE);
                marker->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
                Apply(marker, marker, SpellRumblingIndicator, 6000);
                state.summons.push_back(marker->GetGUID());
            }
            for (std::pair<uint32, float> const visual :
                { std::make_pair(uint32(SpellRumblingEarth), 6.0f), std::make_pair(uint32(SpellRockShower), 4.0f) })
            {
                DynamicObject* dyn = new DynamicObject();
                if (dyn->CreateDynamicObject(boss->GetMap()->GenerateLowGuid<HighGuid::DynamicObject>(), boss,
                    visual.first, dest, visual.second, DYNAMIC_OBJECT_AREA_SPELL))
                {
                    dyn->SetDuration(6000);
                    zone.dyns.push_back(dyn->GetGUID());
                }
                else
                    delete dyn;
            }
            state.zones.push_back(zone);
        }, &dest);
    }

    void Spark(Creature* shredder, BossState& state)
    {
        if (++state.counter % 2)
            return;
        Player* target = RandomNonTank(shredder);
        if (!target || IsTank(shredder, target))
            return;
        SendCastGo(shredder, SpellSpark, target, { target });
        Hit(shredder, target, SpellSpark, 1553, SPELL_SCHOOL_MASK_FIRE);
        Player* next = nullptr;
        for (Player* player : PlayersNear(shredder))
            if (player != target && (!next || target->GetExactDist(player) < target->GetExactDist(next)))
                next = player;
        if (!next)
            return;
        SendCastGo(target, SpellSpark, next, { next });
        Hit(shredder, next, SpellSpark, 1231, SPELL_SCHOOL_MASK_FIRE);
    }

    void MoltenSplash(Creature* boss, BossState& state)
    {
        Player* target = RandomOf(PlayersNear(boss));
        if (!target)
            return;
        boss->TextEmote("Gilnid hurls molten metal at " + target->GetName() + "! Stay away from them!", target, true);
        SendCastGo(boss, SpellMoltenSplash, target, { target });
        Mark(boss, target, SpellMoltenSplash, 8000);
        Dot dot;
        dot.target = target->GetGUID();
        dot.spell = SpellMoltenSplash;
        dot.amount = 718;
        dot.period = 2000;
        dot.next = Now() + 2000;
        dot.left = 4;
        dot.splashRadius = 8.0f;
        dot.splashAmount = 1184;
        state.dots.push_back(dot);
    }

    void UpdateGilnid(Creature* boss, BossState& state)
    {
        RunDots(boss, state);
        if (Busy(state))
            return;
        float const hp = boss->GetHealthPct();
        if (!state.once && hp <= 90.0f)
        {
            state.once = true;
            MoltenSplash(boss, state);
            return;
        }
        if (!state.twice && hp <= 50.0f)
        {
            state.twice = true;
            boss->TextEmote("Gilnid stokes the furnace! Interrupt the heat wave!", nullptr, true);
            Begin(boss, state, SpellHeatWave, nullptr, 3000, true, false, [](Creature* boss, BossState& state, Unit*)
            {
                Channel(boss, state, SpellHeatWave, SpellHeatWave, nullptr, 10000, 2000, true,
                    [](Creature* boss, BossState&, Unit*)
                {
                    std::vector<Player*> players = PlayersNear(boss);
                    SendCastGo(boss, SpellHeatWave, nullptr, AsUnits(players));
                    for (Player* player : players)
                        Hit(boss, player, SpellHeatWave, 1534);
                    return true;
                });
            });
            return;
        }
        if (!state.thrice && hp <= 20.0f)
        {
            state.thrice = true;
            MoltenSplash(boss, state);
        }
    }

    void UpdateSmite(Creature* boss, BossState& state)
    {
        DropThrash(boss);
        StaggerOffhand(boss);
        if (!state.once)
        {
            bool const axes = boss->GetUInt32Value(UNIT_VIRTUAL_ITEM_SLOT_ID) == SmiteAxe;
            if (!axes || boss->getStandState() != UNIT_STAND_STATE_STAND || !boss->GetVictim())
            {
                state.first = 0;
                return;
            }
            if (!state.first)
                state.first = Now() + 1000;
            if (!Due(state.first) || Busy(state))
                return;
            state.once = true;
            std::vector<Player*> sorted = ByDistanceDesc(boss);
            if (sorted.empty())
                return;
            Player* target = sorted.front();
            boss->TextEmote("Mr. Smite charges " + target->GetName() + " with his axes!", target, true);
            boss->GetMotionMaster()->MoveCharge(target->GetPositionX(), target->GetPositionY(), target->GetPositionZ());
            state.chaseTarget = target->GetGUID();
            state.chaseAt = Now() + uint32(boss->GetExactDist(target) / SPEED_CHARGE * 1000.0f) + 150;
            return;
        }
        if (!Due(state.chaseAt))
            return;
        state.chaseAt = 0;
        state.pendingPos = boss->GetPosition();
        boss->SendPlaySpellVisual(KitWhirlwindCast);
        Channel(boss, state, SpellWhirlwindCharge, 0, nullptr, 3000, 1000, false,
            [](Creature* boss, BossState& state, Unit*)
        {
            boss->SendPlaySpellVisual(KitWhirlwindCast);
            for (Player* player : PlayersAround(boss, state.pendingPos, 8.0f))
            {
                player->SendPlaySpellVisual(KitWhirlwindImpact);
                Hit(boss, player, SpellWhirlwindCharge, 1184);
            }
            return true;
        });
        state.channelNext = Now();
    }

    void UpdateParrot(Creature* parrot, MinionState& minion);

    void UpdateGreenskin(Creature* boss, BossState& state)
    {
        for (ObjectGuid const& guid : state.summons)
            if (Creature* parrot = ObjectAccessor::GetCreature(*boss, guid))
                if (parrot->GetEntry() == NpcParrot)
                {
                    auto it = Minions.find(KeyOf(parrot));
                    if (it != Minions.end() && !it->second.done)
                        UpdateParrot(parrot, it->second);
                }
        if (!state.first)
            state.first = state.start + 8000;
        if (!Due(state.first))
            return;
        state.first = Now() + 8000;
        Player* target = RandomOf(PlayersNear(boss, 60.0f));
        if (!target)
            return;
        Position pos = Ahead(boss, boss->GetOrientation() + float(M_PI) / 2.0f, 2.5f);
        TempSummon* parrot = boss->SummonCreature(NpcParrot, pos.GetPositionX(), pos.GetPositionY(),
            pos.GetPositionZ() + 2.0f, boss->GetOrientation(), TEMPSUMMON_TIMED_DESPAWN, 10000);
        if (!parrot)
            return;
        parrot->SetObjectScale(parrot->GetObjectScale() * 0.2f);
        parrot->SetReactState(REACT_PASSIVE);
        parrot->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        parrot->SetFacingToObject(target);
        SendCastStart(parrot, SpellParrotDive, target, 1000);
        MinionState minion;
        minion.owner = KeyOf(boss);
        minion.target = target->GetGUID();
        minion.castAt = Now() + 1000;
        Minions[KeyOf(parrot)] = minion;
        state.summons.push_back(parrot->GetGUID());
    }

    void UpdateParrot(Creature* parrot, MinionState& minion)
    {
        Player* target = ObjectAccessor::GetPlayer(*parrot, minion.target);
        if (Due(minion.castAt))
        {
            minion.castAt = 0;
            if (!target || !target->IsAlive())
            {
                parrot->DespawnOrUnsummon();
                minion.done = true;
                return;
            }
            SendCastGo(parrot, SpellParrotDive, target, { target });
            parrot->GetMotionMaster()->MoveCharge(target->GetPositionX(), target->GetPositionY(),
                target->GetPositionZ());
            minion.hitAt = Now() + uint32(parrot->GetExactDist(target) / SPEED_CHARGE * 1000.0f) + 150;
            return;
        }
        if (!Due(minion.hitAt))
            return;
        minion.hitAt = 0;
        if (target && target->IsAlive())
        {
            target->InterruptNonMeleeSpells(false);
            Creature* boss = ObjectAccessor::GetCreature(*parrot, minion.owner.second);
            Hit(boss ? static_cast<Unit*>(boss) : parrot, target, SpellParrotDive, target->CountPctFromMaxHealth(22),
                SPELL_SCHOOL_MASK_NORMAL, true);
        }
        auto owner = Bosses.find(minion.owner);
        if (owner != Bosses.end())
            ++owner->second.stacks;
        parrot->KillSelf();
        minion.done = true;
    }

    void UpdateAnacondra(Creature* boss, BossState& state)
    {
        RunDots(boss, state);
        if (!state.sporesPending || Busy(state))
            return;
        state.sporesPending = false;
        Player* target = RandomOf(PlayersNear(boss));
        if (!target)
            return;
        boss->TextEmote("Lady Anacondra engulfs " + target->GetName() + " in nightmare spores!", target, true);
        SendCastGo(boss, SpellNightmareSpores, target, { target });
        Apply(boss, target, SpellHiddenStun, 6000);
        AddDot(state, target, SpellNightmareSpores, 511, 6);
        state.dots.back().school = SPELL_SCHOOL_MASK_NATURE;
    }

    void UpdateCobrahn(Creature* boss, BossState& state)
    {
        if (!state.first)
            state.first = state.start + 10000;
        RunDots(boss, state);
        if (!Due(state.first) || Busy(state))
            return;
        state.first = Now() + 15000;
        std::vector<Player*> sorted = ByDistanceDesc(boss);
        if (sorted.size() > 2)
            sorted.resize(2);
        if (sorted.empty())
            return;
        SendCastGo(boss, SpellCobraSpit, sorted.front(), AsUnits(sorted));
        for (Player* player : sorted)
        {
            Hit(boss, player, SpellCobraSpit, 1534, SPELL_SCHOOL_MASK_NATURE);
            Mark(boss, player, SpellCobraSpit, 8000);
            AddDot(state, player, SpellCobraSpit, 258, 8);
            state.dots.back().needAura = SpellCobraSpit;
        }
    }

    void UpdateKresh(Creature* boss, BossState& state)
    {
        if (!state.first)
            state.first = state.start + 10000;
        if (state.stunEnd)
        {
            if (!Due(state.stunEnd))
                return;
            state.stunEnd = 0;
            Release(boss, state);
        }
        if (Busy(state))
            return;
        if (!state.once && boss->GetHealthPct() <= 30.0f)
        {
            state.once = true;
            boss->TextEmote("Kresh stomps the ground and sends out a tidal surge!", nullptr, true);
            Begin(boss, state, SpellTidalSurge, nullptr, 1000, true, false, [](Creature* boss, BossState&, Unit*)
            {
                std::vector<Player*> players = PlayersNear(boss);
                SendCastGo(boss, SpellTidalSurge, nullptr, AsUnits(players));
                for (Player* player : players)
                {
                    ShareOrHit(boss, player, SpellTidalSurge, 2058, 35.0f);
                    Slow(boss, player, 30, 6000);
                    if (player->IsAlive())
                        Knock(player, boss->GetPositionX(), boss->GetPositionY(), 20.0f, 8.0f);
                }
            });
            return;
        }
        if (!Due(state.first))
            return;
        state.first = Now() + 20000;
        Unit* victim = boss->GetVictim();
        if (!victim)
            return;
        Begin(boss, state, SpellJawbreaker, victim, 1000, false, false, [](Creature* boss, BossState& state, Unit* unit)
        {
            if (!unit || !unit->IsAlive())
                return;
            SendCastGo(boss, SpellJawbreaker, unit, { unit });
            Hold(boss, state);
            state.stunEnd = Now() + 1000;
            Apply(boss, boss, SpellHiddenStun, 1000);
            uint32 const maxHealth = unit->GetMaxHealth();
            Hit(boss, unit, SpellJawbreaker, uint32(DungeonSpellDamage::GrowWithKeystone(boss, unit, maxHealth / 4.0f)),
                SPELL_SCHOOL_MASK_NORMAL, true);
            if (unit->IsAlive())
                if (Aura* absorb = Apply(boss, unit, SpellNecroticAbsorb, 20000))
                    if (AuraEffect* effect = absorb->GetEffect(EFFECT_1))
                        effect->ChangeAmount(int32(maxHealth / 2));
        });
    }

    void UpdatePythas(Creature* boss, BossState& state)
    {
        if (!state.first)
            state.first = state.start + 8000;
        if (state.markEnd)
        {
            Player* charged = ObjectAccessor::GetPlayer(*boss, state.marked);
            if (!charged || !charged->IsAlive() || Now() >= state.markEnd)
            {
                if (charged)
                    charged->RemoveAurasDueToSpell(SpellArcingLightning);
                state.markEnd = 0;
                state.marked.Clear();
            }
            else if (Due(state.markNext))
            {
                state.markNext += 1000;
                std::vector<Player*> hit;
                for (Player* player : PlayersAround(boss, *charged, 8.0f))
                    if (player != charged)
                        hit.push_back(player);
                if (!hit.empty())
                    SendCastGo(charged, SpellStaticZap, nullptr, AsUnits(hit));
                for (Player* player : hit)
                    Hit(boss, player, SpellStaticZap, 762);
            }
        }
        if (!Due(state.first) || Busy(state))
            return;
        state.first = Now() + 18000;
        Player* target = RandomOf(PlayersNear(boss));
        if (!target)
            return;
        boss->TextEmote("Lord Pythas charges " + target->GetName() + " with arcing lightning! Stay away from them!",
            target, true);
        SendCastGo(boss, SpellArcingLightning, target, { target });
        Mark(boss, target, SpellArcingLightning, 10000);
        state.marked = target->GetGUID();
        state.markEnd = Now() + 10000;
        state.markNext = Now() + 1000;
    }

    void SerpentisStrike(Creature* boss, Unit* unit)
    {
        if (!boss || !unit || !unit->IsAlive())
            return;
        std::vector<Player*> splash;
        for (Player* player : PlayersAround(boss, *unit, 10.0f))
            if (player != unit)
                splash.push_back(player);
        Hit(boss, unit, SpellLightningStrikeCast, unit->CountPctFromMaxHealth(70), SPELL_SCHOOL_MASK_NATURE, true);
        for (Player* player : splash)
            Hit(boss, player, SpellLightningStrikeCast, player->CountPctFromMaxHealth(35), SPELL_SCHOOL_MASK_NATURE,
                true);
    }

    void UpdateSerpentis(Creature* boss, BossState& state)
    {
        if (state.counter && !boss->HasUnitState(UNIT_STATE_CASTING))
        {
            state.counter = 0;
            state.marked.Clear();
        }
        if (!state.first)
            state.first = state.start + 12000;
        if (!Due(state.first) || Busy(state) || boss->HasUnitState(UNIT_STATE_CASTING))
            return;
        Player* target = RandomNonTank(boss);
        if (!target || IsTank(boss, target))
            return;
        int32 const zero = 0;
        if (boss->CastCustomSpell(target, SpellLightningStrikeCast, &zero, nullptr, nullptr, false) != SPELL_CAST_OK)
            return;
        state.counter = 1;
        state.marked = target->GetGUID();
        state.first = Now() + 20000;
        boss->TextEmote("Lord Serpentis calls the wrath of the sky upon " + target->GetName() + "! Interrupt him!",
            target, true);
    }

    void UpdateVerdan(Creature* boss, BossState& state)
    {
        if (!state.first)
            state.first = state.start + 10000;
        if (!Due(state.first) || Busy(state))
            return;
        state.first = Now() + 20000;
        Player* target = RandomNonTank(boss);
        if (!target || IsTank(boss, target))
            return;
        boss->TextEmote("Verdan the Everliving devours " + target->GetName() + "'s essence!", target, true);
        Channel(boss, state, SpellDevourEssence, SpellDrainLife, target, 8000, 1000, false,
            [](Creature* boss, BossState&, Unit* unit)
        {
            if (!unit || !unit->IsAlive())
                return false;
            boss->ModifyHealth(int32(Hit(boss, unit, SpellDevourEssence, 625, SPELL_SCHOOL_MASK_SHADOW)));
            return true;
        });
    }

    std::vector<Player*> Shuffled(std::vector<Player*> players)
    {
        for (std::size_t i = players.size(); i > 1; --i)
            std::swap(players[i - 1], players[urand(0, uint32(i - 1))]);
        return players;
    }

    std::vector<Player*> NonTanks(Creature* boss, std::size_t count)
    {
        std::vector<Player*> picks;
        for (Player* player : PlayersNear(boss))
            if (!IsTank(boss, player))
                picks.push_back(player);
        picks = Shuffled(picks);
        if (picks.size() > count)
            picks.resize(count);
        return picks;
    }

    Creature* OwnerOf(Creature* minion, MinionState const& state)
    {
        return ObjectAccessor::GetCreature(*minion, state.owner.second);
    }

    TempSummon* SummonMinion(Creature* boss, BossState& state, uint32 entry, Position const& pos, uint32 health,
        Unit* target)
    {
        TempSummon* summon = boss->SummonCreature(entry, pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(),
            boss->GetOrientation(), TEMPSUMMON_MANUAL_DESPAWN);
        if (!summon)
            return nullptr;
        summon->SetMaxHealth(health);
        summon->SetFullHealth();
        MinionState minion;
        minion.owner = KeyOf(boss);
        if (target)
            minion.target = target->GetGUID();
        Minions[KeyOf(summon)] = minion;
        state.summons.push_back(summon->GetGUID());
        return summon;
    }

    void Fixate(Creature* boss, Unit* target)
    {
        boss->AddThreat(target, 1000000.0f);
    }

    void Knock(Unit* unit, float x, float y, float speedXY, float speedZ)
    {
        if (speedXY < 0.0f)
        {
            x = 2.0f * unit->GetPositionX() - x;
            y = 2.0f * unit->GetPositionY() - y;
            speedXY = -speedXY;
        }
        unit->KnockbackFrom(x, y, speedXY, speedZ);
    }

    void Unfixate(Creature* boss, Unit* target)
    {
        if (target)
            boss->GetThreatMgr().ModifyThreatByPercent(target, -100);
    }

    void SetRunRate(Creature* boss, BossState& state, float factor)
    {
        if (state.speedRate <= 0.0f)
            state.speedRate = boss->GetSpeedRate(MOVE_RUN);
        boss->SetSpeed(MOVE_RUN, state.speedRate * factor, true);
    }

    void ResetRunRate(Creature* boss, BossState& state)
    {
        if (state.speedRate <= 0.0f)
            return;
        boss->SetSpeed(MOVE_RUN, state.speedRate, true);
        state.speedRate = 0.0f;
    }

    void ChargeTo(Creature* boss, BossState& state, Unit* target)
    {
        boss->GetMotionMaster()->MoveCharge(target->GetPositionX(), target->GetPositionY(), target->GetPositionZ());
        state.chaseTarget = target->GetGUID();
        state.chaseAt = Now() + uint32(boss->GetExactDist(target) / SPEED_CHARGE * 1000.0f) + 150;
    }

    Unit* Arrived(Creature* boss, BossState& state)
    {
        if (!Due(state.chaseAt))
            return nullptr;
        state.chaseAt = 0;
        Unit* target = ObjectAccessor::GetUnit(*boss, state.chaseTarget);
        state.chaseTarget.Clear();
        return target && target->IsAlive() ? target : nullptr;
    }

    void UpdateRoogug(Creature* boss, BossState& state)
    {
        if (!state.first)
            state.first = state.start + 6000;
        RunDots(boss, state);
        if (!Due(state.first) || Busy(state))
            return;
        state.first = Now() + 14000;
        std::vector<Player*> picks = NonTanks(boss, 2);
        if (picks.empty())
            return;
        SendCastGo(boss, SpellThornVolley, picks.front(), AsUnits(picks));
        for (Player* player : picks)
        {
            Mark(boss, player, SpellThornVolley, 7000);
            AddDot(state, player, SpellThornVolley, 429, 7);
            state.dots.back().school = SPELL_SCHOOL_MASK_NATURE;
        }
    }

    void Swine(Creature* boss, BossState& state, Player* target)
    {
        Mark(boss, target, SpellHexOfTheSwine, 3500);
        state.marked = target->GetGUID();
        state.markEnd = Now() + 3000;
        state.markNext = Now() + 1000;
    }

    void UpdateAggem(Creature* boss, BossState& state)
    {
        if (state.markEnd)
        {
            Player* target = ObjectAccessor::GetPlayer(*boss, state.marked);
            if (!target || !target->IsAlive() || !target->HasAura(SpellHexOfTheSwine))
            {
                state.markEnd = 0;
                state.marked.Clear();
                state.first = std::max(state.first, Now() + 8000);
            }
            else
            {
                if (Due(state.markNext))
                {
                    state.markNext += 1000;
                    Hit(boss, target, SpellHexOfTheSwine, 334, SPELL_SCHOOL_MASK_NATURE);
                }
                if (Now() >= state.markEnd)
                {
                    target->RemoveAurasDueToSpell(SpellHexOfTheSwine);
                    state.markEnd = 0;
                    state.marked.Clear();
                    Player* next = nullptr;
                    for (Player* player : PlayersAround(boss, *target, 15.0f))
                        if (player != target && (!next || target->GetExactDist(player) < target->GetExactDist(next)))
                            next = player;
                    if (!next || !next->IsAlive())
                        state.first = std::max(state.first, Now() + 8000);
                    if (next)
                    {
                        std::vector<Player*> all = PlayersNear(boss);
                        SendCastGo(target, SpellHexOfTheSwine, next, AsUnits(all));
                        for (Player* player : all)
                            Hit(boss, player, SpellHexOfTheSwine, 1031, SPELL_SCHOOL_MASK_NATURE);
                        if (next->IsAlive())
                            Swine(boss, state, next);
                    }
                }
            }
        }
        if (!state.first)
            state.first = state.start + 8000;
        if (!Due(state.first) || Busy(state) || state.markEnd)
            return;
        state.first = Now() + 20000;
        Player* target = RandomOf(PlayersNear(boss));
        if (!target)
            return;
        boss->TextEmote("Aggem Thorncurse places the Hex of the Swine on " + target->GetName()
            + "! Dispel it or keep your distance!", target, true);
        SendCastGo(boss, SpellHexOfTheSwine, target, { target });
        Swine(boss, state, target);
    }

    Player* RangedOrHealer(Creature* boss)
    {
        std::vector<Player*> picks;
        for (Player* player : PlayersNear(boss))
            if (!IsTank(boss, player)
                && (IsHealer(player) || boss->GetExactDist2d(player) >= 10.0f))
                picks.push_back(player);
        return picks.empty() ? RandomNonTank(boss) : RandomOf(picks);
    }

    void UpdateJargba(Creature* boss, BossState& state)
    {
        if (!state.first)
            state.first = state.start + 12000;
        RunDots(boss, state);
        if (!Ready(boss, state))
            return;
        if (!state.once && boss->GetHealthPct() <= 50.0f)
        {
            state.once = true;
            state.step = 0;
            boss->TextEmote("Death Speaker Jargba begins a wail of the damned!", nullptr, true);
            Channel(boss, state, SpellWailPulse, 0, nullptr, 3000, 1000, false,
                [](Creature* boss, BossState& state, Unit*)
            {
                std::vector<Player*> players = PlayersNear(boss);
                SendCastGo(boss, SpellWailPulse, nullptr, AsUnits(players));
                SendCastGo(boss, SpellWailEruption, nullptr, AsUnits(players));
                bool const last = ++state.step >= 3;
                for (Player* player : players)
                {
                    ShareOrHit(boss, player, SpellWailPulse, 834, 10.0f, SPELL_SCHOOL_MASK_SHADOW);
                    if (Aura* veil = Apply(boss, player, SpellWailVeil, 6000))
                        if (AuraEffect* effect = veil->GetEffect(EFFECT_0))
                            effect->ChangeAmount(-25);
                    if (last)
                    {
                        Mark(boss, player, SpellWailDot, 8000);
                        AddDot(state, player, SpellWailDot, 313, 8);
                        state.dots.back().share = 5.0f;
                        state.dots.back().school = SPELL_SCHOOL_MASK_SHADOW;
                    }
                }
                return true;
            });
            return;
        }
        if (!Due(state.first))
            return;
        state.first = Now() + 25000;
        Player* target = RangedOrHealer(boss);
        if (!target || IsTank(boss, target))
            return;
        TempSummon* root = SummonMinion(boss, state, NpcGraspRoot, target->GetPosition(), 42000, target);
        if (!root)
            return;
        root->SetReactState(REACT_PASSIVE);
        root->SetControlled(true, UNIT_STATE_ROOT);
        Minions[KeyOf(root)].aura = SpellGraspRoot;
        Minions[KeyOf(root)].castAt = Now() + 1000;
        boss->TextEmote("Death Speaker Jargba binds " + target->GetName() + " in a grasp of decay! Destroy the thorns!",
            target, true);
        SendCastGo(boss, SpellGraspRoot, target, { target });
        Mark(boss, target, SpellGraspRoot, 60000);
    }

    void UpdateGraspRoot(Creature* root, MinionState& minion)
    {
        Player* target = ObjectAccessor::GetPlayer(*root, minion.target);
        Creature* boss = OwnerOf(root, minion);
        if (!root->IsAlive() || !target || !target->IsAlive() || !boss)
        {
            if (target)
                target->RemoveAurasDueToSpell(SpellGraspRoot);
            if (root->IsAlive())
                root->DespawnOrUnsummon();
            minion.done = true;
            return;
        }
        if (!target->HasAura(SpellGraspRoot))
            Mark(boss, target, SpellGraspRoot, 60000);
        if (!Due(minion.castAt))
            return;
        minion.castAt += 1000;
        std::vector<Player*> hit = PlayersAround(boss, target->GetPosition(), 6.0f);
        SendCastGo(target, SpellGraspNova, nullptr, AsUnits(hit));
        for (Player* player : hit)
            Hit(boss, player, SpellGraspNova, 762, SPELL_SCHOOL_MASK_NATURE);
    }

    void Rally(Creature* boss, BossState& state)
    {
        std::list<Creature*> found;
        boss->GetCreatureListWithEntryInGrid(found, NpcSpearhide, 60.0f);
        std::vector<Player*> players = Shuffled(PlayersNear(boss));
        if (players.empty())
            return;
        std::size_t index = 0;
        for (Creature* add : found)
        {
            if (index >= 2 || !add->IsAlive())
                continue;
            Player* target = players[index % players.size()];
            ++index;
            add->StopMoving();
            add->SetControlled(true, UNIT_STATE_ROOT);
            add->SetFacingToObject(target);
            SendCastStart(add, SpellRallyCast, target, 2000);
            Lunge lunge;
            lunge.add = add->GetGUID();
            lunge.target = target->GetGUID();
            lunge.chargeAt = Now() + 2000;
            state.lunges.push_back(lunge);
        }
        if (index)
            boss->TextEmote("Overlord Ramtusk rallies his spearhides!", nullptr, true);
    }

    void RunLunges(Creature* boss, BossState& state)
    {
        for (Lunge& lunge : state.lunges)
        {
            if (lunge.chargeAt)
            {
                if (!Due(lunge.chargeAt))
                    continue;
                lunge.chargeAt = 0;
                Creature* add = ObjectAccessor::GetCreature(*boss, lunge.add);
                if (add)
                    add->SetControlled(false, UNIT_STATE_ROOT);
                Player* target = ObjectAccessor::GetPlayer(*boss, lunge.target);
                if (!add || !add->IsAlive() || !target || !target->IsAlive())
                    continue;
                add->GetMotionMaster()->MoveCharge(target->GetPositionX(), target->GetPositionY(),
                    target->GetPositionZ());
                lunge.hitAt = Now() + uint32(add->GetExactDist(target) / SPEED_CHARGE * 1000.0f) + 150;
                continue;
            }
            if (!Due(lunge.hitAt))
                continue;
            lunge.hitAt = 0;
            Creature* add = ObjectAccessor::GetCreature(*boss, lunge.add);
            Player* target = ObjectAccessor::GetPlayer(*boss, lunge.target);
            if (!add || !add->IsAlive() || !target || !target->IsAlive())
                continue;
            std::vector<Player*> hit = PlayersAround(boss, *target, 5.0f);
            SendCastGo(add, SpellSpearhideLunge, target, AsUnits(hit));
            for (Player* player : hit)
            {
                Hit(boss, player, SpellSpearhideLunge, 1184, SPELL_SCHOOL_MASK_NORMAL);
                Mark(boss, player, SpellRallyBleed, 10000);
                AddDot(state, player, SpellRallyBleed, 497, 10);
                state.dots.back().school = SPELL_SCHOOL_MASK_NORMAL;
            }
            if (add->AI())
                add->AI()->AttackStart(target);
        }
        state.lunges.erase(std::remove_if(state.lunges.begin(), state.lunges.end(),
            [](Lunge const& lunge) { return !lunge.hitAt && !lunge.chargeAt; }), state.lunges.end());
    }

    void UpdateRamtusk(Creature* boss, BossState& state)
    {
        if (!state.once)
        {
            state.once = true;
            Rally(boss, state);
        }
        RunLunges(boss, state);
        RunDots(boss, state);
        if (Unit* target = Arrived(boss, state))
        {
            SendCastGo(boss, SpellImpalingCharge, target, { target });
            Mark(boss, target, SpellImpalingBleed, 10000);
            AddDot(state, target, SpellImpalingBleed, 258, 10);
        }
        if (!state.first)
            state.first = state.start + 10000;
        if (!Due(state.first) || !Ready(boss, state))
            return;
        state.first = Now() + 15000;
        Player* target = RandomNonTank(boss);
        if (!target || IsTank(boss, target))
            return;
        boss->TextEmote("Overlord Ramtusk charges " + target->GetName() + "!", target, true);
        ChargeTo(boss, state, target);
    }

    std::vector<Unit*> ChainFrom(Creature* boss, Unit* first, std::size_t count)
    {
        std::vector<Unit*> chain { first };
        std::vector<Player*> pool = PlayersNear(boss);
        while (chain.size() < count)
        {
            Unit* last = chain.back();
            Player* next = nullptr;
            for (Player* player : pool)
                if (std::find(chain.begin(), chain.end(), player) == chain.end() && last->GetExactDist(player) <= 12.0f
                    && (!next || last->GetExactDist(player) < last->GetExactDist(next)))
                    next = player;
            if (!next)
                break;
            chain.push_back(next);
        }
        return chain;
    }

    void UpdateHalmgar(Creature* boss, BossState& state)
    {
        if (!state.morphed && boss->GetHealthPct() <= 25.0f)
        {
            state.morphed = true;
            if (state.castEnd)
            {
                SendCastFailed(boss, state.castSpell);
                state.castEnd = 0;
                state.castFinish = nullptr;
                Release(boss, state);
            }
            boss->InterruptNonMeleeSpells(false);
            boss->SetDisplayId(453);
            state.scale = boss->GetObjectScale();
            boss->SetObjectScale(2.5f);
            boss->TextEmote("Earthcaller Halmgar becomes one with the earth!", nullptr, true);
            return;
        }
        if (state.morphed)
            return;
        if (!state.first)
            state.first = state.start + 8000;
        if (!Due(state.first) || Busy(state))
            return;
        state.first = Now() + 12000;
        Player* target = RandomOf(PlayersNear(boss));
        if (!target)
            return;
        Begin(boss, state, SpellChainLightning, target, 2000, true, true, [](Creature* boss, BossState&, Unit* unit)
        {
            if (!unit || !unit->IsAlive())
                return;
            std::vector<Unit*> chain = ChainFrom(boss, unit, 3);
            SendCastGo(boss, SpellChainLightning, unit, chain);
            for (Unit* hit : chain)
                Hit(boss, hit, SpellChainLightning, 2062, SPELL_SCHOOL_MASK_NATURE);
        });
    }

    void HalmgarStrike(Creature* boss, Unit* victim)
    {
        std::vector<Player*> others;
        for (Player* player : PlayersNear(boss))
            if (player != victim)
                others.push_back(player);
        if (others.empty())
            return;
        SendCastGo(boss, SpellChainLightning, others.front(), AsUnits(others));
        for (Player* player : others)
            Hit(boss, player, SpellChainLightning, 1368, SPELL_SCHOOL_MASK_NATURE);
    }

    void EndFeast(Creature* boss, BossState& state)
    {
        state.feastEnd = 0;
        SendChannelStop(boss);
        ResetRunRate(boss, state);
        Unfixate(boss, ObjectAccessor::GetUnit(*boss, state.marked));
        state.marked.Clear();
    }

    void UpdateAgathelos(Creature* boss, BossState& state)
    {
        RunDots(boss, state);
        if (Unit* target = Arrived(boss, state))
        {
            SendCastGo(boss, SpellUnstoppableCharge, target, { target });
            Hit(boss, target, SpellUnstoppableGore, 2058, SPELL_SCHOOL_MASK_NORMAL);
            Apply(boss, target, SpellHiddenStun, 3000);
            AddDot(state, target, SpellUnstoppableGore, 389, 5);
        }
        if (state.feastEnd)
        {
            Unit* target = ObjectAccessor::GetUnit(*boss, state.marked);
            if (!target || !target->IsAlive() || (Now() >= state.feastEnd && state.twice))
            {
                EndFeast(boss, state);
                return;
            }
            if (Now() >= state.feastEnd && !state.twice)
            {
                state.twice = true;
                state.feastEnd = Now() + 3000;
                boss->GetMotionMaster()->MoveCharge(target->GetPositionX(), target->GetPositionY(),
                    target->GetPositionZ());
                return;
            }
            if (!boss->IsWithinMeleeRange(target))
                return;
            EndFeast(boss, state);
            boss->TextEmote("Agathelos catches " + target->GetName() + " and feasts!", target, true);
            Apply(boss, target, SpellHiddenStun, 3000);
            state.munched = 0;
            Channel(boss, state, SpellFeast, SpellFeast, target, 3000, 1000, false,
                [](Creature* boss, BossState& state, Unit* unit)
            {
                if (!unit || !unit->IsAlive())
                    return false;
                state.munched += Hit(boss, unit, SpellFeast, unit->CountPctFromMaxHealth(25), SPELL_SCHOOL_MASK_NORMAL,
                    true);
                if (Aura* shield = Apply(boss, boss, SpellFeastShield, 30000))
                    if (AuraEffect* effect = shield->GetEffect(EFFECT_0))
                        effect->ChangeAmount(int32(state.munched * 3 / 2));
                return true;
            });
            return;
        }
        if (!state.once && boss->GetHealthPct() <= 30.0f && Ready(boss, state))
        {
            std::vector<Player*> sorted = ByDistanceDesc(boss);
            Player* target = sorted.empty() ? nullptr : sorted.front();
            if (!target)
                return;
            state.once = true;
            state.twice = false;
            boss->TextEmote("Agathelos hungers for " + target->GetName() + "! Run!", target, true);
            state.marked = target->GetGUID();
            state.feastEnd = Now() + 5000;
            Fixate(boss, target);
            SetRunRate(boss, state, 0.7f);
            SendChannelStart(boss, SpellFeast, 0, target, 5000);
            return;
        }
        if (state.once)
            return;
        if (!state.first)
            state.first = state.start + 10000;
        if (!Due(state.first) || !Ready(boss, state))
            return;
        state.first = Now() + 26000;
        std::vector<Player*> sorted = ByDistanceDesc(boss);
        if (sorted.empty())
            return;
        boss->TextEmote("Agathelos charges " + sorted.front()->GetName() + "!", sorted.front(), true);
        ChargeTo(boss, state, sorted.front());
    }

    void UpdateScreechBat(Creature* bat, MinionState& minion)
    {
        Creature* boss = OwnerOf(bat, minion);
        Player* target = ObjectAccessor::GetPlayer(*bat, minion.target);
        if (!bat->IsAlive() || !boss)
        {
            if (target)
                target->RemoveAurasDueToSpell(SpellBatLatch);
            if (bat->IsAlive())
                bat->DespawnOrUnsummon();
            minion.done = true;
            return;
        }
        if (!target || !target->IsAlive())
        {
            std::vector<Player*> free;
            for (Player* player : PlayersNear(boss))
                if (!player->HasAura(SpellBatLatch))
                    free.push_back(player);
            target = RandomOf(free.empty() ? PlayersNear(boss) : free);
            if (!target)
                return;
            minion.target = target->GetGUID();
            minion.flag = false;
        }
        if (!minion.flag)
        {
            minion.flag = true;
            Mark(boss, target, SpellBatLatch, 600000);
            bat->GetMotionMaster()->Clear();
            bat->GetMotionMaster()->MoveFollow(target, 0.0f, 0.0f);
            minion.castAt = Now() + 1000;
        }
        if (bat->GetExactDist2d(target) > 4.0f)
            bat->NearTeleportTo(target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(),
                target->GetOrientation());
        if (!Due(minion.castAt))
            return;
        minion.castAt += 1000;
        SendCastGo(bat, SpellBatDrain, target, { target });
        Hit(boss, target, SpellBatDrain, 597, SPELL_SCHOOL_MASK_SHADOW);
    }

    void ScreechingSwarm(Creature* boss, BossState& state)
    {
        boss->TextEmote("The Blind Hunter lets out a deafening screech! Bats swarm the party!", nullptr, true);
        Begin(boss, state, SpellScreechingSwarm, nullptr, 3000, true, false, [](Creature* boss, BossState& state, Unit*)
        {
            std::vector<Player*> players = PlayersNear(boss);
            SendCastGo(boss, SpellScreechingSwarm, nullptr, AsUnits(players));
            for (Player* player : players)
                ShareOrHit(boss, player, SpellScreechingSwarm, 1613, 25.0f, SPELL_SCHOOL_MASK_NATURE);
            std::vector<Player*> targets = Shuffled(players);
            for (uint32 i = 0; i < 5 && !targets.empty(); ++i)
            {
                Player* target = targets[i % targets.size()];
                TempSummon* bat = SummonMinion(boss, state, NpcScreechBat,
                    Ahead(boss, float(i) * 2.0f * float(M_PI) / 5.0f, 3.0f), 31000, target);
                if (!bat)
                    continue;
                bat->SetReactState(REACT_PASSIVE);
                state.adds.push_back(bat->GetGUID());
            }
        });
    }

    void SwarmFrenzy(Creature* boss, BossState& state)
    {
        uint32 alive = 0;
        for (ObjectGuid const& guid : state.adds)
            if (Creature* bat = ObjectAccessor::GetCreature(*boss, guid); bat && bat->IsAlive())
                ++alive;
        Aura* frenzy = boss->GetAura(SpellSwarmFrenzy);
        if (!alive)
        {
            if (frenzy)
                boss->RemoveAurasDueToSpell(SpellSwarmFrenzy);
            return;
        }
        if (!frenzy)
            frenzy = boss->AddAura(SpellSwarmFrenzy, boss);
        if (frenzy && frenzy->GetStackAmount() != alive)
            frenzy->SetStackAmount(uint8(alive));
    }

    void ScentOfBlood(Creature* boss, BossState& state)
    {
        std::vector<Player*> picks = NonTanks(boss, 3);
        if (picks.empty())
            return;
        state.scents.clear();
        for (Player* player : picks)
        {
            Mark(boss, player, SpellScentOfBlood, 12000);
            state.scents.emplace_back(player->GetGUID(), player->GetPosition());
        }
        state.scentEnd = Now() + 12000;
        boss->TextEmote("The Blind Hunter catches the scent of blood! Marked players leave a trail when they move!",
            nullptr, true);
    }

    void RunScent(Creature* boss, BossState& state)
    {
        if (state.scentEnd)
        {
            for (auto& scent : state.scents)
            {
                Player* player = ObjectAccessor::GetPlayer(*boss, scent.first);
                if (!player || !player->IsAlive() || !player->HasAura(SpellScentOfBlood))
                    continue;
                if (player->GetExactDist2d(scent.second.GetPositionX(), scent.second.GetPositionY()) < 3.0f)
                    continue;
                AddZone(boss, state, SpellBloodTrail, OnGround(boss, scent.second), 1.5f, 3600000, 607, 0, 0);
                scent.second = player->GetPosition();
            }
            if (Now() < state.scentEnd)
                return;
            state.scentEnd = 0;
            state.scents.clear();
            state.pools.clear();
            for (Zone const& zone : state.zones)
                if (zone.spell == SpellBloodTrail)
                    state.pools.push_back(zone.pos);
            if (state.pools.empty())
                return;
            boss->TextEmote("The Blind Hunter leaps from trail to trail, devouring the blood!", nullptr, true);
            state.poolNext = Now();
            state.chaseAt = Now() + 600000;
            return;
        }
        if (state.pools.empty() || !Due(state.poolNext))
            return;
        if (state.leaping)
        {
            Position const landed = state.pools.front();
            state.pools.erase(state.pools.begin());
            DropZones(boss, state, SpellBloodTrail, &landed);
            std::vector<Player*> players = PlayersNear(boss);
            SendCastGo(boss, SpellBloodFeast, nullptr, AsUnits(players));
            for (Player* player : players)
                Hit(boss, player, SpellBloodFeast, 1013, SPELL_SCHOOL_MASK_NORMAL);
            state.leaping = false;
            if (state.pools.empty())
            {
                state.chaseAt = 0;
                state.poolNext = 0;
                return;
            }
        }
        Position const& next = state.pools.front();
        boss->GetMotionMaster()->MoveJump(next.GetPositionX(), next.GetPositionY(), next.GetPositionZ(), 30.0f, 6.0f);
        state.leaping = true;
        state.poolNext = Now() + std::max<uint32>(400,
            uint32(boss->GetExactDist2d(next.GetPositionX(), next.GetPositionY()) / 30.0f * 1000.0f) + 200);
    }

    void UpdateBlindHunter(Creature* boss, BossState& state)
    {
        RunZones(boss, state);
        RunScent(boss, state);
        SwarmFrenzy(boss, state);
        if (state.scentEnd || !state.pools.empty() || !Ready(boss, state))
            return;
        float const hp = boss->GetHealthPct();
        if (state.scentCount < 2 && hp <= (state.scentCount ? 33.0f : 66.0f))
        {
            ++state.scentCount;
            ScentOfBlood(boss, state);
            return;
        }
        if (!state.twice && hp <= 50.0f)
        {
            state.twice = true;
            ScreechingSwarm(boss, state);
            return;
        }
        if (!state.first)
            state.first = state.start + 8000;
        if (!Due(state.first))
            return;
        state.first = Now() + 12000;
        Player* first = RandomOf(PlayersNear(boss));
        if (!first)
            return;
        SendCastGo(boss, SpellBlindRage, first, { first });
        Hit(boss, first, SpellBlindRage, 2058, SPELL_SCHOOL_MASK_NATURE);
        Player* second = nullptr;
        for (Player* player : PlayersNear(boss))
            if (player != first && (!second || first->GetExactDist(player) < first->GetExactDist(second)))
                second = player;
        if (!second)
            return;
        SendCastGo(first, SpellBlindRage, second, { second });
        Hit(boss, second, SpellBlindRage, 2807, SPELL_SCHOOL_MASK_NATURE);
        Slow(boss, second, 30, 6000);
    }

    void HoldTorrentFacing(Creature* boss, BossState& state)
    {
        Spell* channel = boss->GetCurrentSpell(CURRENT_CHANNELED_SPELL);
        if (channel && channel->GetSpellInfo()->Id == SpellTorrent)
        {
            state.thrice = true;
            return;
        }
        if (state.thrice)
        {
            state.thrice = false;
            state.third = Now() + 2000;
        }
        if (!state.third)
            return;
        if (Now() < state.third)
        {
            if (boss->GetTarget())
                boss->SetTarget();
            return;
        }
        state.third = 0;
        if (Unit* victim = boss->GetVictim())
            boss->SetTarget(victim->GetGUID());
    }

    void UpdateGhamoora(Creature* boss, BossState& state)
    {
        HoldTorrentFacing(boss, state);
        if (state.markEnd)
        {
            Aura* shell = boss->GetAura(SpellEmpoweredShell);
            if (!shell)
            {
                state.markEnd = 0;
                boss->TextEmote("Ghamoo-ra's shell shatters! He is vulnerable!", nullptr, true);
                CastAura(boss, boss, SpellShatteredShell, 30000);
                CastAura(boss, boss, SpellRedGlowTag, 30000);
            }
            else if (Now() >= state.markEnd)
            {
                state.markEnd = 0;
                AuraEffect* absorb = shell->GetEffect(EFFECT_0);
                uint32 const left = absorb ? uint32(std::max(absorb->GetAmount(), 0)) : 0;
                boss->RemoveAurasDueToSpell(SpellEmpoweredShell);
                uint32 const damage = std::clamp<uint32>(left / 10, 1000, 4000);
                std::vector<Player*> players = PlayersNear(boss);
                boss->TextEmote("Ghamoo-ra's empowered shell bursts!", nullptr, true);
                SendCastGo(boss, SpellShellBurst, nullptr, AsUnits(players));
                for (Player* player : players)
                    SpreadOrHit(boss, player, SpellShellBurst, damage, SPELL_SCHOOL_MASK_NORMAL, true);
            }
        }
        if (!state.second)
            state.second = state.start + 12000;
        if (!state.markEnd && Due(state.second) && Ready(boss, state))
            if (Unit* victim = boss->GetVictim())
            {
                state.second = Now() + 40000;
                Creature* dummy = boss->FindNearestCreature(NpcGhamooraDummy, 150.0f);
                boss->CastSpell(dummy ? static_cast<Unit*>(dummy) : victim, SpellTorrent,
                    TRIGGERED_IGNORE_POWER_AND_REAGENT_COST);
                return;
            }
        if (state.once || boss->GetHealthPct() > 30.0f || !Ready(boss, state))
            return;
        state.once = true;
        if (Aura* shell = CastAura(boss, boss, SpellEmpoweredShell, 10500))
        {
            if (AuraEffect* absorb = shell->GetEffect(EFFECT_0))
                absorb->ChangeAmount(int32(float(absorb->GetAmount()) * GhamooraHealthFactor));
            state.markEnd = Now() + 10000;
            boss->TextEmote("Ghamoo-ra retracts into his empowered shell!", nullptr, true);
        }
    }

    void EndTether(Creature* boss, BossState& state)
    {
        if (Creature* beam = state.castObject ? ObjectAccessor::GetCreature(*boss, state.castObject) : nullptr)
            beam->DespawnOrUnsummon();
        state.castObject.Clear();
        for (ObjectGuid const& guid : { state.tetherA, state.tetherB })
            if (Player* player = ObjectAccessor::GetPlayer(*boss, guid))
                player->RemoveAurasDueToSpell(SpellFrozenTether);
        state.tetherEnd = 0;
        state.tetherA.Clear();
        state.tetherB.Clear();
    }

    void TetherMark(Creature* boss, Player* player)
    {
        Aura* aura = Apply(boss, player, SpellFrozenTether, 8000);
        if (!aura)
            return;
        int32 const amounts[MAX_SPELL_EFFECTS] = { -10, -10, 0 };
        for (uint8 i = 0; i < MAX_SPELL_EFFECTS; ++i)
            if (AuraEffect* effect = aura->GetEffect(i))
                effect->ChangeAmount(amounts[i]);
    }

    std::vector<Player*> ClosestPair(Creature* boss)
    {
        std::vector<Player*> pool;
        for (Player* player : PlayersNear(boss))
            if (!IsTank(boss, player))
                pool.push_back(player);
        if (pool.size() < 2)
            pool = PlayersNear(boss);
        std::vector<Player*> best;
        float bestDist = 0.0f;
        for (std::size_t i = 0; i < pool.size(); ++i)
            for (std::size_t j = i + 1; j < pool.size(); ++j)
            {
                float const dist = pool[i]->GetExactDist(pool[j]);
                if (best.empty() || dist < bestDist)
                {
                    best = { pool[i], pool[j] };
                    bestDist = dist;
                }
            }
        return best;
    }

    void UpdateSarevess(Creature* boss, BossState& state)
    {
        HoldGround(boss, state);
        if (state.tetherEnd)
        {
            Player* a = ObjectAccessor::GetPlayer(*boss, state.tetherA);
            Player* b = ObjectAccessor::GetPlayer(*boss, state.tetherB);
            if (!a || !b || !a->IsAlive() || !b->IsAlive() || Now() >= state.tetherEnd)
                EndTether(boss, state);
            else if (Now() >= state.tetherGrace && a->GetExactDist(b) > 15.0f)
            {
                boss->TextEmote("The frozen tether between " + a->GetName() + " and " + b->GetName() + " snaps!",
                    nullptr, true);
                EndTether(boss, state);
                SendCastGo(boss, SpellTetherFreeze, a, { a, b });
                for (Player* player : { a, b })
                {
                    Apply(boss, player, SpellTetherFreeze, 8000);
                    Hit(boss, player, SpellTetherFreeze, 2911, SPELL_SCHOOL_MASK_FROST);
                }
            }
            else if (Due(state.tetherNext))
            {
                state.tetherNext += 1000;
                for (Player* player : { a, b })
                    Hit(boss, player, SpellFrozenTetherTick, 389, SPELL_SCHOOL_MASK_FROST);
            }
        }
        if (!state.first)
            state.first = state.start + 10000;
        if (!Due(state.first) || Busy(state) || state.tetherEnd)
            return;
        state.first = Now() + 25000;
        std::vector<Player*> pair = ClosestPair(boss);
        if (pair.size() < 2)
            return;
        boss->TextEmote("Lady Sarevess binds " + pair[0]->GetName() + " and " + pair[1]->GetName()
            + " with a frozen tether! Stay close together!", nullptr, true);
        SendCastGo(boss, SpellFrozenTether, pair[0], AsUnits(pair));
        for (Player* player : pair)
            TetherMark(boss, player);
        if (TempSummon* beam = boss->SummonCreature(NpcInvisibleStalker, pair[0]->GetPositionX(),
            pair[0]->GetPositionY(), pair[0]->GetPositionZ(), 0.0f, TEMPSUMMON_TIMED_DESPAWN, 9000))
        {
            beam->SetReactState(REACT_PASSIVE);
            beam->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
            beam->GetMotionMaster()->MoveFollow(pair[0], 0.0f, 0.0f);
            SendChannelStart(beam, SarevessRay, SarevessRay, pair[1], 8000);
            state.castObject = beam->GetGUID();
            state.summons.push_back(beam->GetGUID());
        }
        state.tetherA = pair[0]->GetGUID();
        state.tetherB = pair[1]->GetGUID();
        state.tetherEnd = Now() + 8000;
        state.tetherNext = Now() + 1000;
        state.tetherGrace = Now() + 2000;
    }

    void MakeRelentless(Creature* creature)
    {
        creature->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, true);
        creature->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, true);
        for (uint32 mechanic : { MECHANIC_CHARM, MECHANIC_DISORIENTED, MECHANIC_FEAR, MECHANIC_ROOT, MECHANIC_SLEEP,
            MECHANIC_SNARE, MECHANIC_STUN,
            MECHANIC_FREEZE, MECHANIC_KNOCKOUT, MECHANIC_POLYMORPH, MECHANIC_BANISH, MECHANIC_HORROR, MECHANIC_SAPPED,
                MECHANIC_SILENCE,
            MECHANIC_INTERRUPT, MECHANIC_DAZE, MECHANIC_GRIP, MECHANIC_TURN, MECHANIC_SHACKLE })
            creature->ApplySpellImmune(0, IMMUNITY_MECHANIC, mechanic, true);
    }

    void UpdateGelihast(Creature* boss, BossState& state)
    {
        if (state.chaseAt)
        {
            if (!Due(state.chaseAt))
                return;
            state.chaseAt = 0;
            boss->SetFacingTo(1.5825362f);
            boss->TextEmote("Gelihast calls the tide!", nullptr, true);
            Begin(boss, state, SpellTidalMurlocSwarm, nullptr, 3000, true, false,
                [](Creature* boss, BossState& state, Unit*)
            {
                boss->SetReactState(REACT_AGGRESSIVE);
                std::vector<Player*> players = PlayersNear(boss);
                boss->TextEmote("Tidal Murlocs swarm from the water!", nullptr, true);
                for (std::size_t i = 0; i < players.size(); ++i)
                {
                    TempSummon* murloc = SummonMinion(boss, state, NpcTidalMurloc,
                        Ahead(boss, float(M_PI) * 2.0f * float(i) / float(players.size()), 5.0f), 32000, players[i]);
                    if (!murloc)
                        continue;
                    MakeRelentless(murloc);
                    Minions[KeyOf(murloc)].castAt = Now();
                }
            });
            return;
        }
        if (state.once || boss->GetHealthPct() > 30.0f || Busy(state))
            return;
        state.once = true;
        std::vector<Player*> players = PlayersNear(boss);
        boss->TextEmote("Gelihast lets out a deafening croak and flees into the water!", nullptr, true);
        SendCastGo(boss, SpellHiddenStun, nullptr, AsUnits(players));
        for (Player* player : players)
            Apply(boss, player, SpellHiddenStun, 4000);
        Position const pool(-412.8428f, 41.110527f, -48.202095f, 1.5825362f);
        boss->InterruptNonMeleeSpells(false);
        boss->AttackStop();
        boss->SetReactState(REACT_PASSIVE);
        boss->GetMotionMaster()->Clear();
        boss->GetMotionMaster()->MovePoint(0, pool);
        float const speed = std::max(boss->GetSpeed(MOVE_RUN), 1.0f);
        state.chaseAt = Now() + uint32(boss->GetExactDist(&pool) / speed * 1000.0f) + 300;
    }

    void MurlocGeyser(Creature* murloc)
    {
        auto it = Minions.find(KeyOf(murloc));
        if (it == Minions.end() || it->second.done)
            return;
        it->second.done = true;
        Creature* boss = OwnerOf(murloc, it->second);
        if (!boss)
            return;
        Position const pos = murloc->GetPosition();
        std::vector<Player*> players = PlayersNear(boss);
        SendCastGo(boss, SpellGeyser, nullptr, AsUnits(players), &pos);
        for (Player* player : players)
            Hit(boss, player, SpellGeyser, 718, SPELL_SCHOOL_MASK_FROST);
    }

    void UpdateTidalMurloc(Creature* murloc, MinionState& minion)
    {
        Creature* boss = OwnerOf(murloc, minion);
        if (!murloc->IsAlive() || !boss)
        {
            minion.done = true;
            return;
        }
        if (!Due(minion.castAt))
            return;
        minion.castAt = Now() + 1000;
        Player* target = ObjectAccessor::GetPlayer(*murloc, minion.target);
        if (!target || !target->IsAlive())
        {
            target = RandomOf(PlayersNear(boss));
            if (!target)
                return;
            minion.target = target->GetGUID();
        }
        if (murloc->GetVictim() == target)
            return;
        murloc->SetInCombatWith(target);
        murloc->AddThreat(target, 10000000.0f);
        if (murloc->AI())
            murloc->AI()->AttackStart(target);
    }

    void UpdateLorgus(Creature* boss, BossState& state)
    {
        if (!state.first)
            state.first = state.start + 8000;
        if (!Due(state.first) || Busy(state))
            return;
        state.first = Now() + 30000;
        TempSummon* totem = SummonMinion(boss, state, NpcLightningTotem,
            Ahead(boss, boss->GetOrientation() + float(M_PI), 4.0f), 38000, nullptr);
        if (!totem)
            return;
        totem->SetReactState(REACT_PASSIVE);
        totem->SetControlled(true, UNIT_STATE_ROOT);
        Minions[KeyOf(totem)].castAt = Now() + 2000;
        boss->TextEmote("Lorgus Jett drops a corrupted lightning totem!", nullptr, true);
    }

    void UpdateLightningTotem(Creature* totem, MinionState& minion)
    {
        Creature* boss = OwnerOf(totem, minion);
        if (!totem->IsAlive() || !boss)
        {
            if (totem->IsAlive())
                totem->DespawnOrUnsummon();
            minion.done = true;
            return;
        }
        if (!Due(minion.castAt))
            return;
        minion.castAt += 2000;
        std::vector<Player*> picks = Shuffled(PlayersNear(boss));
        if (picks.size() > 2)
            picks.resize(2);
        for (Player* player : picks)
        {
            SendCastGo(totem, SpellTotemZap, player, { player });
            Hit(boss, player, SpellTotemZap, 1648, SPELL_SCHOOL_MASK_NATURE);
        }
    }

    void UpdateKelris(Creature* boss, BossState& state)
    {
        if (state.castEnd && state.castSpell == SpellVoidCollapse && Due(state.second))
        {
            state.second = Now() + 3000;
            std::vector<Player*> players = PlayersNear(boss);
            SendCastGo(boss, SpellVoidCollapseNova, nullptr, AsUnits(players));
            for (Player* player : players)
                ShareOrHit(boss, player, SpellVoidCollapseNova, 1031, 15.0f, SPELL_SCHOOL_MASK_SHADOW);
        }
        if (state.once || !Ready(boss, state) || boss->GetHealthPct() > 30.0f)
            return;
        state.once = true;
        state.second = Now() + 3000;
        boss->TextEmote("Twilight Lord Kelris begins a void collapse! Kill him before it completes!", nullptr, true);
        Begin(boss, state, SpellVoidCollapse, nullptr, 20000, true, false, [](Creature* boss, BossState&, Unit*)
        {
            boss->TextEmote("The void collapses!", nullptr, true);
            std::vector<Player*> players = PlayersNear(boss);
            SendCastGo(boss, SpellVoidCollapse, nullptr, AsUnits(players));
            bool const healCheck = DungeonTuning::UseHealChecks(boss->GetMap());
            for (Player* player : players)
            {
                if (healCheck)
                    Hit(boss, player, SpellVoidCollapse, player->CountPctFromMaxHealth(120), SPELL_SCHOOL_MASK_SHADOW, true);
                else
                    Unit::Kill(boss, player);
            }
            if (!healCheck && boss->IsAIEnabled && boss->AI())
                boss->AI()->EnterEvadeMode();
        });
    }

    void UpdateSerrakis(Creature* boss, BossState& state)
    {
        RunDots(boss, state);
        bool feeding = false;
        for (Player* player : PlayersNear(boss))
            if (player->GetHealthPct() < 35.0f)
                feeding = true;
        if (feeding != state.hasted)
        {
            state.hasted = feeding;
            boss->ApplyAttackTimePercentMod(BASE_ATTACK, 30.0f, feeding);
            if (feeding)
                Mark(boss, boss, SpellFrenziedFeeding, 600000);
            else
                boss->RemoveAurasDueToSpell(SpellFrenziedFeeding);
        }
        if (Unit* target = Arrived(boss, state))
        {
            SendCastGo(boss, SpellLeechingBite, target, { target });
            Hit(boss, target, SpellLeechingBite, 2058, SPELL_SCHOOL_MASK_NORMAL);
            Mark(boss, target, SpellLeechingBite, 8000);
            AddDot(state, target, SpellLeechingBite, 389, 8);
            state.dots.back().leech = true;
        }
        if (!state.second)
            state.second = state.start + 5000;
        if (Due(state.second) && !Busy(state))
        {
            state.second = Now() + 8000;
            std::vector<Player*> hit;
            for (Player* player : PlayersNear(boss, 15.0f))
                if (boss->isInBackInMap(player, 12.0f, float(M_PI) * 2.0f / 3.0f))
                    hit.push_back(player);
            SendCastGo(boss, SpellThrashingTail, nullptr, AsUnits(hit));
            for (Player* player : hit)
                Hit(boss, player, SpellThrashingTail, 1184, SPELL_SCHOOL_MASK_NORMAL);
        }
        if (!state.first)
            state.first = state.start + 6000;
        if (!Due(state.first) || Busy(state))
            return;
        state.first = Now() + 12000;
        Player* target = RandomNonTank(boss);
        if (!target || IsTank(boss, target))
            return;
        boss->TextEmote("Old Serra'kis lunges at " + target->GetName() + "!", target, true);
        ChargeTo(boss, state, target);
    }

    void UpdateAkumai(Creature* boss, BossState& state)
    {
        if (!state.first)
            state.first = state.start + 8000;
        RunDots(boss, state);
        if (!Due(state.first) || Busy(state))
            return;
        state.first = Now() + 15000;
        std::vector<Player*> picks = Shuffled(PlayersNear(boss));
        if (picks.size() > 2)
            picks.resize(2);
        if (picks.empty())
            return;
        SendCastGo(boss, SpellPoisonSpit, picks.front(), AsUnits(picks));
        for (Player* player : picks)
        {
            Mark(boss, player, SpellPoisonSpitDot, 9000);
            AddDot(state, player, SpellPoisonSpit, 333, 9);
            state.dots.back().needAura = SpellPoisonSpitDot;
            state.dots.back().school = SPELL_SCHOOL_MASK_NATURE;
        }
    }

    BossState* StateOf(Unit const* unit);

    Aura* Permanent(Unit* source, Unit* target, uint32 spellId)
    {
        Aura* aura = Apply(source, target, spellId, 0);
        if (aura)
        {
            aura->SetMaxDuration(-1);
            aura->SetDuration(-1);
        }
        return aura;
    }

    Aura* CastAura(Unit* source, Unit* target, uint32 spellId, int32 duration)
    {
        if (!source || !target || !target->IsAlive())
            return nullptr;
        CustomSpellValues values;
        if (duration > 0)
            values.AddSpellMod(SPELLVALUE_AURA_DURATION, duration);
        ++OwnAuraCasts;
        source->CastCustomSpell(spellId, values, target, TRIGGERED_FULL_MASK);
        --OwnAuraCasts;
        return target->GetAura(spellId, source->GetGUID());
    }

    Player* LowestHealth(Creature* boss)
    {
        Player* low = nullptr;
        for (Player* player : PlayersNear(boss))
            if (!low || player->GetHealthPct() < low->GetHealthPct())
                low = player;
        return low;
    }

    Player* RandomDamageDealer(Creature* boss)
    {
        std::vector<Player*> picks;
        for (Player* player : PlayersNear(boss))
            if (!IsTank(boss, player) && !IsHealer(player))
                picks.push_back(player);
        return picks.empty() ? RandomNonTank(boss) : RandomOf(picks);
    }

    TempSummon* SummonObject(Creature* boss, BossState& state, uint32 entry, Position const& pos, uint32 health)
    {
        TempSummon* summon = SummonMinion(boss, state, entry, pos, health, nullptr);
        if (!summon)
            return nullptr;
        summon->SetReactState(REACT_PASSIVE);
        summon->SetControlled(true, UNIT_STATE_ROOT);
        summon->AttackStop();
        return summon;
    }

    std::vector<Player*> Pick(Creature* boss, std::size_t count)
    {
        std::vector<Player*> picks = Shuffled(PlayersNear(boss));
        if (picks.size() > count)
            picks.resize(count);
        return picks;
    }

    void HitAll(Unit* source, Creature* boss, uint32 spellId, uint32 amount, SpellSchoolMask school)
    {
        std::vector<Player*> players = PlayersNear(boss);
        SendCastGo(source, spellId, nullptr, AsUnits(players));
        for (Player* player : players)
            Hit(source, player, spellId, amount, school);
    }

    void ShareAll(Unit* source, Creature* boss, uint32 spellId, uint32 amount, float percent, SpellSchoolMask school)
    {
        std::vector<Player*> players = PlayersNear(boss);
        SendCastGo(source, spellId, nullptr, AsUnits(players));
        for (Player* player : players)
            ShareOrHit(source, player, spellId, amount, percent, school);
    }

    void SpreadAll(Creature* boss, uint32 spellId, uint32 amount, SpellSchoolMask school)
    {
        std::vector<Player*> players = PlayersNear(boss);
        if (!DungeonSpellDamage::BossSpellHealthScaling())
            SendCastGo(boss, spellId, nullptr, AsUnits(players));
        for (Player* player : players)
            SpreadOrHit(boss, player, spellId, amount, school);
    }

    Position OnGround(Creature* boss, Position pos)
    {
        float const ground = boss->GetMapHeight(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ() + 2.0f);
        if (ground > INVALID_HEIGHT)
            pos.m_positionZ = ground;
        return pos;
    }

    bool InCone(Creature* boss, Player* player, float angle, float length, float halfAngle)
    {
        if (boss->GetExactDist2d(player) > length)
            return false;
        return std::fabs(std::remainder(boss->GetAngle(player) - angle, 2.0f * float(M_PI))) <= halfAngle;
    }

    void UpdateRevelosh(Creature* boss, BossState& state)
    {
        if (!state.first)
            state.first = state.start + 10000;
        if (!Due(state.first) || Busy(state))
            return;
        state.first = Now() + 20000;
        boss->TextEmote("Revelosh calls upon his trogg ancestors! Interrupt or destroy the spirits!", nullptr, true);
        SendCastGo(boss, SpellCallAncestors, nullptr, {});
        for (float side : { -0.5f, 0.5f })
        {
            TempSummon* spirit = SummonObject(boss, state, NpcTroggSpirit,
                Ahead(boss, boss->GetOrientation() + float(M_PI) * side, 6.0f), 26000);
            if (!spirit)
                continue;
            Permanent(spirit, spirit, SpellGhostVisual);
            MinionState& minion = Minions[KeyOf(spirit)];
            minion.castAt = Now() + 1000;
            minion.endAt = Now() + 20000;
        }
    }

    void UpdateTroggSpirit(Creature* spirit, MinionState& minion)
    {
        Creature* boss = OwnerOf(spirit, minion);
        if (!spirit->IsAlive() || !boss)
        {
            minion.done = true;
            return;
        }
        if (Now() >= minion.endAt)
        {
            spirit->InterruptNonMeleeSpells(false);
            spirit->DespawnOrUnsummon();
            minion.done = true;
            return;
        }
        if (!Due(minion.castAt) || spirit->GetCurrentSpell(CURRENT_CHANNELED_SPELL))
            return;
        minion.castAt = Now() + 500;
        std::set<ObjectGuid> taken;
        for (auto const& other : Minions)
            if (&other.second != &minion && other.second.owner == minion.owner && !other.second.done
                && other.second.target)
                taken.insert(other.second.target);
        Player* target = nullptr;
        for (Player* player : PlayersNear(boss))
            if (!taken.count(player->GetGUID()) && (!target || player->GetHealthPct() < target->GetHealthPct()))
                target = player;
        if (!target)
            return;
        minion.target = target->GetGUID();
        spirit->SetFacingToObject(target);
        spirit->CastSpell(target, SpellAncestralDrain, false);
    }

    void CloseBook(Creature* book, MinionState& minion, Unit* credit);

    void InterruptMinion(Creature* minionUnit, Unit* credit)
    {
        auto it = Minions.find(KeyOf(minionUnit));
        if (it == Minions.end() || it->second.done)
            return;
        if ((minionUnit->GetEntry() == NpcBookOfFlames || minionUnit->GetEntry() == NpcBookOfSilence
            || minionUnit->GetEntry() == NpcBookOfDecay) && minionUnit->IsAlive())
        {
            CloseBook(minionUnit, it->second, credit);
            return;
        }
        if (minionUnit->GetEntry() == NpcTidecaller && minionUnit->IsAlive() && it->second.hitAt)
        {
            it->second.done = true;
            minionUnit->TextEmote(credit->GetName() + " disrupts the tidecaller elemental and it collapses!", credit,
                false);
            SendCastFailed(minionUnit, SpellTidalFrostboltVolley);
            Unit::Kill(credit, minionUnit);
            return;
        }
        if (minionUnit->GetEntry() != NpcTroggSpirit || !minionUnit->IsAlive())
            return;
        it->second.done = true;
        minionUnit->TextEmote(credit->GetName() + " shatters the trogg spirit!", credit, false);
        minionUnit->InterruptNonMeleeSpells(false);
        Unit::Kill(credit, minionUnit);
    }

    void UpdateIronaya(Creature* boss, BossState& state)
    {
        if (state.markEnd && Now() >= state.markEnd)
        {
            state.markEnd = 0;
            Player* target = ObjectAccessor::GetPlayer(*boss, state.marked);
            state.marked.Clear();
            if (target && target->IsAlive())
            {
                target->RemoveAurasDueToSpell(SpellOverload);
                std::vector<Player*> hit = PlayersAround(boss, *target, 6.0f);
                uint32 const share = 8302 / uint32(std::max<std::size_t>(hit.size(), 1));
                SendCastGo(target, SpellArcaneDetonation, nullptr, AsUnits(hit));
                for (Player* player : hit)
                    Hit(boss, player, SpellArcaneDetonation, share, SPELL_SCHOOL_MASK_ARCANE);
            }
        }
        if (!state.first)
            state.first = state.start + 8000;
        if (!Due(state.first) || Busy(state) || state.markEnd)
            return;
        state.first = Now() + 18000;
        Player* target = RandomOf(PlayersNear(boss));
        if (!target)
            return;
        boss->TextEmote("Ironaya charges " + target->GetName() + " with titan energy! Share the detonation!", target,
            true);
        CastAura(boss, target, SpellOverload, 4500);
        CastAura(boss, target, SpellSoakMarkerPurple, 4500);
        state.marked = target->GetGUID();
        state.markEnd = Now() + 4000;
    }

    void UpdateObsidianSentinel(Creature* boss, BossState& state)
    {
        static float const marks[] = { 80.0f, 60.0f, 40.0f, 20.0f };
        while (state.counter < 4 && boss->GetHealthPct() <= marks[state.counter])
        {
            ++state.counter;
            boss->TextEmote("Obsidian Sentinel bursts into sharp splinters! Keep moving to lessen the bleeding!",
                nullptr, true);
            for (Player* player : Pick(boss, 3))
                if (CastAura(boss, player, SpellObsidianShards, 7000))
                    state.bleeds.emplace_back(player->GetGUID(), Now() + 7000);
            if (!state.bleedNext && !state.bleeds.empty())
                state.bleedNext = Now() + 1000;
        }
        if (Due(state.bleedNext))
        {
            state.bleedNext += 1000;
            for (auto const& bleed : state.bleeds)
            {
                Player* player = ObjectAccessor::GetPlayer(*boss, bleed.first);
                if (player && player->IsAlive() && Now() <= bleed.second + 100 && player->HasAura(SpellObsidianShards))
                    Hit(boss, player, SpellObsidianShards, player->isMoving() ? 300 : 800, SPELL_SCHOOL_MASK_NORMAL);
            }
            uint32 const now = Now();
            state.bleeds.erase(std::remove_if(state.bleeds.begin(), state.bleeds.end(),
                [now](std::pair<ObjectGuid, uint32> const& bleed) { return now >= bleed.second; }), state.bleeds.end());
            if (state.bleeds.empty())
                state.bleedNext = 0;
        }
        if (!state.first)
            state.first = state.start + 9000;
        if (!Due(state.first) || Busy(state))
            return;
        state.first = Now() + 18000;
        state.charges = 3;
        if (Aura* mirror = CastAura(boss, boss, SpellMirrorCarapace))
            mirror->SetCharges(3);
        boss->TextEmote("Obsidian Sentinel's carapace turns to mirror! The next three spells are reflected!", nullptr,
            true);
    }

    void ReflectCarapace(Unit* boss, Unit* attacker, int32& damage)
    {
        BossState* state = StateOf(boss);
        if (!state || !state->charges)
            return;
        Unit* caster = attacker->GetCharmerOrOwnerOrSelf();
        if (!caster || !caster->IsPlayer())
            return;
        uint32 const back = uint32(std::min(damage, 1000));
        damage = 0;
        --state->charges;
        if (Aura* mirror = boss->GetAura(SpellMirrorCarapace))
            mirror->DropCharge();
        if (!state->charges)
            boss->RemoveAurasDueToSpell(SpellMirrorCarapace);
        Hit(boss, caster, SpellReflectHit, back, SPELL_SCHOOL_MASK_ARCANE, true);
    }

    void CrushingSands(Creature* boss, BossState& state)
    {
        Unit* tank = boss->GetVictim();
        if (!tank)
            return;
        float const angle = boss->GetAngle(tank);
        state.focus = tank->GetGUID();
        boss->SetFacingToObject(tank);
        Position cone = boss->GetPosition();
        cone.SetOrientation(angle);
        if (TempSummon* marker = Stalker(boss, state, cone, 2500))
        {
            marker->SetControlled(true, UNIT_STATE_ROOT);
            marker->SetFacingTo(angle);
            Apply(marker, marker, SpellCrushingCone, 2000);
        }
        Begin(boss, state, SpellCrushingSands, tank, 2000, true, false,
            [angle](Creature* boss, BossState&, Unit* target)
        {
            std::vector<Player*> hit;
            for (Player* player : PlayersNear(boss, 30.0f))
                if (player == target || InCone(boss, player, angle, 25.0f, float(M_PI) / 8.0f))
                    hit.push_back(player);
            Position const dest = OnGround(boss, Ahead(boss, angle, 10.0f));
            SendCastGo(boss, SpellCrushingSands, nullptr, AsUnits(hit), &dest);
            for (Player* player : hit)
                Hit(boss, player, SpellCrushingSands, 2911, SPELL_SCHOOL_MASK_NORMAL);
        });
    }

    void UpdateStoneKeeper(Creature* boss, BossState& state)
    {
        if (state.marked)
        {
            Player* target = ObjectAccessor::GetPlayer(*boss, state.marked);
            Aura* dust = target ? target->GetAura(SpellBurdenOfStone) : nullptr;
            if (!target || !target->IsAlive() || !dust)
                state.marked.Clear();
            else if (Due(state.stackNext))
            {
                state.stackNext += 3000;
                if (dust->GetStackAmount() + 1 >= 5)
                {
                    target->RemoveAurasDueToSpell(SpellBurdenOfStone);
                    state.marked.Clear();
                    boss->TextEmote(target->GetName() + " turns to stone!", target, true);
                    CastAura(boss, target, SpellPetrify, 8000);
                    Hit(boss, target, SpellPetrify, 2911, SPELL_SCHOOL_MASK_NATURE);
                }
                else
                    dust->ModStackAmount(1);
            }
        }
        if (!state.second)
            state.second = state.start + 5000;
        if (Due(state.second) && !Busy(state))
        {
            state.second = Now() + 10000;
            CrushingSands(boss, state);
            return;
        }
        if (!state.first)
            state.first = state.start + 8000;
        if (!Due(state.first) || Busy(state) || state.marked)
            return;
        state.first = Now() + 20000;
        Player* target = RandomOf(PlayersNear(boss));
        if (!target || !CastAura(boss, target, SpellBurdenOfStone, 20000))
            return;
        boss->TextEmote("Ancient Stone Keeper covers " + target->GetName() + " in petrifying dust! Dispel it!", target,
            true);
        state.marked = target->GetGUID();
        state.stackNext = Now() + 3000;
    }

    void UpdateGalgann(Creature* boss, BossState& state)
    {
        if (!state.once && !Busy(state) && boss->GetHealthPct() <= 50.0f)
            if (Player* target = RandomDamageDealer(boss))
            {
                state.once = true;
                state.counter = 0;
                boss->TextEmote("Galgann Firehammer channels a cauterizing flame on " + target->GetName()
                    + "! Interrupt him!", target, true);
                Hit(boss, target, SpellCauterize, 303, SPELL_SCHOOL_MASK_FIRE);
                Channel(boss, state, SpellCauterize, SpellFireBeam, target, 10000, 1000, true,
                    [](Creature* boss, BossState& state, Unit* target)
                {
                    if (!target || !target->IsAlive())
                        return false;
                    Hit(boss, target, SpellCauterize, std::min<uint32>(400 + 100 * state.counter++, 1300),
                        SPELL_SCHOOL_MASK_FIRE);
                    return true;
                });
                return;
            }
        if (!state.first)
            state.first = state.start + 12000;
        if (!Due(state.first) || Busy(state))
            return;
        state.first = Now() + 24000;
        Player* anchor = RandomOf(PlayersNear(boss));
        if (!anchor)
            return;
        float const angle = frand(0.0f, 2.0f * float(M_PI));
        Position const pos = OnGround(boss,
            Position(anchor->GetPositionX() + std::cos(angle) * 4.0f, anchor->GetPositionY() + std::sin(angle) * 4.0f,
            anchor->GetPositionZ(), 0.0f));
        TempSummon* keg = SummonObject(boss, state, NpcFireKeg, pos, 27000);
        if (!keg)
            return;
        Minions[KeyOf(keg)].endAt = Now() + 5000;
        boss->TextEmote("Galgann Firehammer rolls out a volatile fire keg! Destroy it or get away!", nullptr, true);
    }

    void UpdateFireKeg(Creature* keg, MinionState& minion)
    {
        Creature* boss = OwnerOf(keg, minion);
        if (!keg->IsAlive() || !boss)
        {
            minion.done = true;
            return;
        }
        if (Now() < minion.endAt)
            return;
        Position const pos = keg->GetPosition();
        std::vector<Player*> hit = PlayersAround(boss, pos, 16.0f);
        SendCastGo(keg, SpellKegExplosion, nullptr, AsUnits(hit), &pos);
        for (Player* player : hit)
            SpreadOrHit(boss, player, SpellKegExplosion, 3928, SPELL_SCHOOL_MASK_FIRE);
        keg->DespawnOrUnsummon();
        minion.done = true;
    }

    void ExposeGalgann(Creature* boss)
    {
        CastAura(boss, boss, SpellExposed, 5000);
    }

    void UpdateGrimlok(Creature* boss, BossState& state)
    {
        if (!state.first)
            state.first = state.start + 10000;
        if (!Due(state.first) || Busy(state))
            return;
        state.first = Now() + 18000;
        TempSummon* totem = SummonObject(boss, state, NpcFrenzyTotem,
            Ahead(boss, boss->GetOrientation() + float(M_PI), 4.0f), 25000);
        if (!totem)
            return;
        Minions[KeyOf(totem)].castAt = Now();
        boss->InterruptNonMeleeSpells(false);
        boss->TextEmote("Grimlok plants a bloodlust totem! Destroy it!", nullptr, true);
    }

    void UpdateFrenzyTotem(Creature* totem, MinionState& minion)
    {
        Creature* boss = OwnerOf(totem, minion);
        if (!totem->IsAlive() || !boss)
        {
            minion.done = true;
            return;
        }
        if (!Due(minion.castAt))
            return;
        minion.castAt += 1000;
        std::vector<Unit*> buffed;
        for (auto const& [spawnId, creature] : totem->GetMap()->GetCreatureBySpawnIdStore())
            if (creature && creature != boss && creature->IsAlive() && creature->IsInCombat()
                && creature->IsHostileToPlayers() && totem->GetExactDist(creature) <= 20.0f)
                buffed.push_back(creature);
        if (totem->GetExactDist(boss) <= 30.0f)
            buffed.push_back(boss);
        for (Unit* unit : buffed)
        {
            if (Aura* frenzy = unit->GetAura(SpellTotemFrenzy))
                frenzy->RefreshDuration();
            else
                CastAura(totem, unit, SpellTotemFrenzy, 2000);
        }
    }

    void TotemSplash(Unit* attacker, Unit* target, uint32 damage)
    {
        if (!target || !target->IsPlayer())
            return;
        uint32 const splash = damage / 5;
        if (!splash)
            return;
        std::vector<Player*> others;
        if (attacker->GetEntry() == NpcGrimlok)
        {
            for (Player* player : PlayersNear(attacker))
                if (player != target)
                    others.push_back(player);
        }
        else
        {
            for (Player* player : PlayersAround(attacker, *target, 5.0f))
                if (player != target)
                    others.push_back(player);
        }
        if (others.empty())
            return;
        SendCastGo(attacker, SpellCleaveSplash, others.front(), AsUnits(others));
        for (Player* player : others)
            Hit(attacker, player, SpellCleaveSplash, splash, SPELL_SCHOOL_MASK_NORMAL, true);
    }

    void UpdateGrubbis(Creature* boss, BossState& state)
    {
        if (!state.first)
            state.first = state.start + 6000;
        if (!Due(state.first) || Busy(state))
            return;
        state.first = Now() + 12000;
        ShareAll(boss, boss, SpellCaveIn, 2058, 35.0f, SPELL_SCHOOL_MASK_NORMAL);
    }

    void BloodBond(Creature* dead)
    {
        uint32 const other = dead->GetEntry() == NpcChomper ? NpcGrubbis : NpcChomper;
        for (auto const& [spawnId, creature] : dead->GetMap()->GetCreatureBySpawnIdStore())
        {
            if (!creature || creature->GetEntry() != other || !creature->IsAlive()
                || dead->GetExactDist(creature) > 60.0f)
                continue;
            CastAura(creature, creature, SpellBloodBond);
            creature->TextEmote(creature->GetName() + " flies into a rage as " + dead->GetName() + " falls!", nullptr,
                true);
        }
    }

    void UpdateFallout(Creature* boss, BossState& state)
    {
        static float const marks[] = { 75.0f, 25.0f };
        while (state.counter < 2 && boss->GetHealthPct() <= marks[state.counter])
        {
            ++state.counter;
            boss->TextEmote("Viscous Fallout splashes corrosive sludge!", nullptr, true);
            for (Player* player : Pick(boss, 3))
            {
                CastAura(boss, player, SpellCorrosiveAcid, 5000);
                Hit(boss, player, SpellCorrosiveAcid, 1184, SPELL_SCHOOL_MASK_NATURE);
            }
        }
    }

    void ElectrifyGround(Creature* boss, BossState& state, Position const& pos)
    {
        Zone zone;
        zone.pos = pos;
        zone.radius = 10.0f;
        zone.end = Now() + 3600000;
        zone.next = Now() + 1000;
        zone.spell = SpellElectrifiedGround;
        zone.amount = 1031;
        zone.slow = 0;
        zone.grow = 1.5f;
        zone.growNext = Now() + 2000;
        zone.tiled = 0.0f;
        DynamicObject* dyn = new DynamicObject();
        if (dyn->CreateDynamicObject(boss->GetMap()->GenerateLowGuid<HighGuid::DynamicObject>(), boss,
            SpellElectrifiedGround, pos, zone.radius, DYNAMIC_OBJECT_AREA_SPELL))
        {
            dyn->SetDuration(3600000);
            Arm(dyn, boss, SpellElectrifiedGround, 3600000);
            zone.dyns.push_back(dyn->GetGUID());
        }
        else
            delete dyn;
        TileZone(boss, zone);
        state.zones.push_back(zone);
    }

    void ResumeFight(Creature* boss, BossState& state)
    {
        boss->RemoveAurasDueToSpell(SpellOvercharged);
        state.castObject.Clear();
        state.chaseAt = 0;
        if (state.channelEnd)
            StopChannel(boss, state);
        Release(boss, state);
        boss->SetReactState(REACT_AGGRESSIVE);
    }

    Position const CapacitorSpot = { -555.7758f, 483.8272f, -216.81f, 1.32933f };
    Position const ElectrocutionerSpot = { -556.4628f, 489.4827f, -216.81f, 4.494499f };

    void Pin(Creature* summon)
    {
        for (uint32 effect : { SPELL_EFFECT_KNOCK_BACK, SPELL_EFFECT_KNOCK_BACK_DEST, SPELL_EFFECT_PULL_TOWARDS,
            SPELL_EFFECT_PULL_TOWARDS_DEST, SPELL_EFFECT_JUMP, SPELL_EFFECT_JUMP_DEST, SPELL_EFFECT_TELEPORT_UNITS,
            SPELL_EFFECT_LEAP_BACK })
            summon->ApplySpellImmune(0, IMMUNITY_EFFECT, effect, true);
        for (uint32 mechanic : { MECHANIC_GRIP, MECHANIC_STUN, MECHANIC_ROOT, MECHANIC_FEAR, MECHANIC_CHARM,
            MECHANIC_DISORIENTED, MECHANIC_KNOCKOUT, MECHANIC_SNARE, MECHANIC_POLYMORPH, MECHANIC_BANISH,
            MECHANIC_SAPPED, MECHANIC_HORROR })
            summon->ApplySpellImmune(0, IMMUNITY_MECHANIC, mechanic, true);
    }

    void UpdateElectrocutioner(Creature* boss, BossState& state)
    {
        RunZones(boss, state);
        if (state.castObject)
        {
            Creature* capacitor = ObjectAccessor::GetCreature(*boss, state.castObject);
            if (!capacitor || !capacitor->IsAlive())
            {
                ResumeFight(boss, state);
                return;
            }
            if (state.chaseAt && (boss->GetExactDist2d(&ElectrocutionerSpot) <= 1.0f || Now() >= state.chaseAt))
            {
                state.chaseAt = 0;
                boss->StopMoving();
                if (boss->GetExactDist2d(&ElectrocutionerSpot) > 1.0f)
                    boss->NearTeleportTo(ElectrocutionerSpot.GetPositionX(), ElectrocutionerSpot.GetPositionY(),
                        ElectrocutionerSpot.GetPositionZ(), ElectrocutionerSpot.GetOrientation());
                boss->SetFacingToObject(capacitor);
                boss->TextEmote("Electrocutioner 6000 overcharges the capacitor! Destroy it!", nullptr, true);
                CastAura(boss, boss, SpellOvercharged);
                Channel(boss, state, SpellOvercharge, SpellLightningBeam, capacitor, 600000, 1000, false,
                    [](Creature* boss, BossState&, Unit* target)
                {
                    if (!target || !target->IsAlive())
                        return false;
                    ShareAll(boss, boss, SpellOverchargePulse, 1273, 15.0f, SPELL_SCHOOL_MASK_NATURE);
                    return true;
                });
            }
            return;
        }
        if (state.once || !Ready(boss, state) || boss->GetHealthPct() > 50.0f)
            return;
        state.once = true;
        TempSummon* capacitor = SummonObject(boss, state, NpcCapacitor, CapacitorSpot, 100000);
        if (!capacitor)
            return;
        Pin(capacitor);
        state.castObject = capacitor->GetGUID();
        boss->InterruptNonMeleeSpells(false);
        boss->AttackStop();
        boss->SetReactState(REACT_PASSIVE);
        boss->GetMotionMaster()->Clear();
        boss->GetMotionMaster()->MovePoint(0, ElectrocutionerSpot);
        float const speed = std::max(boss->GetSpeed(MOVE_RUN), 1.0f);
        state.chaseAt = Now() + uint32(boss->GetExactDist(&ElectrocutionerSpot) / speed * 1000.0f) + 1500;
        boss->TextEmote("Electrocutioner 6000 deploys an overloaded capacitor!", nullptr, true);
    }

    void UpdateCapacitor(Creature* capacitor, MinionState& minion)
    {
        if (capacitor->IsAlive())
        {
            if (capacitor->GetExactDist2d(&CapacitorSpot) > 0.5f)
                capacitor->NearTeleportTo(CapacitorSpot.GetPositionX(), CapacitorSpot.GetPositionY(),
                    CapacitorSpot.GetPositionZ(), CapacitorSpot.GetOrientation());
            return;
        }
        minion.done = true;
        Creature* boss = OwnerOf(capacitor, minion);
        BossState* state = boss && boss->IsAlive() ? StateOf(boss) : nullptr;
        if (!state)
            return;
        boss->TextEmote("The capacitor bursts and electrifies the ground!", nullptr, true);
        ElectrifyGround(boss, *state, capacitor->GetPosition());
    }

    void UpdatePummeler(Creature* boss, BossState& state)
    {
        if (state.once || boss->GetHealthPct() > 30.0f || boss->IsNonMeleeSpellCast(false))
            return;
        state.once = true;
        state.counter = 0;
        CastAura(boss, boss, SpellOverdrive);
        boss->TextEmote("Crowd Pummeler 9-60 goes into overdrive! Every third blow shakes the ground!", nullptr, true);
    }

    void PummelerShake(Creature* boss)
    {
        BossState* state = StateOf(boss);
        if (!state || !state->once || ++state->counter % 3)
            return;
        ShareAll(boss, boss, SpellGroundShake, 1838, 30.0f, SPELL_SCHOOL_MASK_NORMAL);
    }

    void UpdateThermaplugg(Creature* boss, BossState& state)
    {
        if (state.landAt && Now() >= state.landAt)
        {
            state.landAt = 0;
            if (Player* target = ObjectAccessor::GetPlayer(*boss, state.jumpTarget))
            {
                target->RemoveAurasDueToSpell(SpellShrinkRay);
                target->RemoveAurasDueToSpell(SpellStompTarget);
            }
            Position const landing = boss->GetPosition();
            std::vector<Player*> hit = PlayersAround(boss, landing, 8.0f);
            SendCastGo(boss, SpellMekgineerStomp, nullptr, AsUnits(hit), &landing);
            for (Player* player : hit)
                Hit(boss, player, SpellMekgineerStomp, 2058, SPELL_SCHOOL_MASK_NORMAL);
            state.jumpTarget.Clear();
        }
        if (state.jumpAt && Now() >= state.jumpAt)
        {
            state.jumpAt = 0;
            Player* target = ObjectAccessor::GetPlayer(*boss, state.jumpTarget);
            if (target && target->IsAlive())
            {
                float const flight = boss->GetExactDist2d(target) / 20.0f * 1000.0f;
                boss->GetMotionMaster()->MoveJump(target->GetPositionX(), target->GetPositionY(),
                    target->GetPositionZ(), 20.0f, 12.0f);
                state.landAt = Now() + std::max<uint32>(1000, uint32(flight) + 150);
            }
            else
            {
                if (target)
                {
                    target->RemoveAurasDueToSpell(SpellShrinkRay);
                    target->RemoveAurasDueToSpell(SpellStompTarget);
                }
                state.jumpTarget.Clear();
            }
        }
        if (!state.once && boss->GetHealthPct() <= 25.0f)
        {
            state.once = true;
            state.second = Now() + 3000;
            CastAura(boss, boss, SpellCoreMeltdown);
            boss->TextEmote("Mekgineer Thermaplugg's core is melting down!", nullptr, true);
        }
        if (state.once && Due(state.second))
        {
            state.second += 3000;
            ShareAll(boss, boss, SpellMeltdown, 2058, 35.0f, SPELL_SCHOOL_MASK_FIRE);
        }
        if (!state.first)
            state.first = state.start + 8000;
        if (state.once || !Due(state.first) || Busy(state) || state.jumpTarget)
            return;
        state.first = Now() + 15000;
        Player* target = RandomNonTank(boss);
        if (!target)
            return;
        CastAura(boss, target, SpellShrinkRay, 8000);
        CastAura(boss, target, SpellStompTarget, 7000);
        Hit(boss, target, SpellShrinkRay,
            uint32(DungeonSpellDamage::GrowWithKeystone(boss, target, target->GetMaxHealth() * 0.3f)),
            SPELL_SCHOOL_MASK_ARCANE, true);
        boss->TextEmote("Mekgineer Thermaplugg shrinks " + target->GetName() + " and gets ready to stomp them!", target,
            true);
        state.jumpTarget = target->GetGUID();
        state.jumpAt = Now() + 5000;
    }

    void HandleBomb(Creature* bomb)
    {
        auto& seen = SeenBombs();
        if (!seen.insert(KeyOf(bomb)).second)
            return;
        for (auto const& [key, state] : Bosses)
        {
            if (!state.once || key.first != bomb->GetInstanceId())
                continue;
            Creature* boss = ObjectAccessor::GetCreature(*bomb, key.second);
            if (!boss || boss->GetEntry() != NpcThermaplugg)
                continue;
            if (Creature* extra = boss->SummonCreature(bomb->GetEntry(), bomb->GetPositionX() + frand(-2.0f, 2.0f),
                bomb->GetPositionY() + frand(-2.0f, 2.0f), bomb->GetPositionZ(), bomb->GetOrientation(),
                TEMPSUMMON_CORPSE_TIMED_DESPAWN, 16000))
            {
                seen.insert(KeyOf(extra));
                extra->SetInCombatWithZone();
            }
            return;
        }
    }

    Player* Healer(Creature* boss)
    {
        std::vector<Player*> picks;
        for (Player* player : PlayersNear(boss))
            if (IsHealer(player))
                picks.push_back(player);
        if (!picks.empty())
            return RandomOf(picks);
        Player* best = nullptr;
        for (Player* player : PlayersNear(boss))
            if (!IsTank(boss, player) && player->GetMaxPower(POWER_MANA) > 0
                && (!best || player->GetMaxPower(POWER_MANA) > best->GetMaxPower(POWER_MANA)))
                best = player;
        return best ? best : RandomNonTank(boss);
    }

    Player* RandomOther(Creature* boss, Unit* except)
    {
        std::vector<Player*> picks;
        for (Player* player : PlayersNear(boss))
            if (player != except)
                picks.push_back(player);
        return RandomOf(picks);
    }

    void AddZone(Creature* boss, BossState& state, uint32 spell, Position const& pos, float radius, uint32 duration,
        uint32 amount, uint32 debuff = 0, int32 debuffDuration = 0)
    {
        Zone zone;
        zone.pos = pos;
        zone.radius = radius;
        zone.end = Now() + duration;
        zone.next = Now() + 1000;
        zone.spell = spell;
        zone.amount = amount;
        zone.slow = 0;
        zone.debuff = debuff;
        zone.debuffDuration = debuffDuration;
        DynamicObject* dyn = new DynamicObject();
        if (dyn->CreateDynamicObject(boss->GetMap()->GenerateLowGuid<HighGuid::DynamicObject>(), boss, spell, pos,
            radius, DYNAMIC_OBJECT_AREA_SPELL))
        {
            dyn->SetDuration(int32(duration));
            Arm(dyn, boss, spell, int32(duration));
            zone.dyns.push_back(dyn->GetGUID());
        }
        else
            delete dyn;
        state.zones.push_back(zone);
    }

    void Drain(Unit* target, uint32 pct)
    {
        uint32 const max = target->GetMaxPower(POWER_MANA);
        if (!max)
            return;
        int32 const amount = int32(max * pct / 100);
        target->ModifyPower(POWER_MANA, -std::min<int32>(amount, int32(target->GetPower(POWER_MANA))));
    }

    bool Feigning(Creature* boss)
    {
        return boss->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE) || boss->getStandState() == UNIT_STAND_STATE_DEAD
            || boss->HealthBelowPct(2);
    }

    bool Ready(Creature* boss, BossState const& state)
    {
        return !Busy(state) && !boss->IsNonMeleeSpellCast(false) && !Feigning(boss)
            && boss->GetMotionMaster()->GetCurrentMovementGeneratorType() != EFFECT_MOTION_TYPE;
    }

    void UpdateAtalalarion(Creature* boss, BossState& state)
    {
        if (!state.first)
            state.first = state.start + 15000;
        if (!Due(state.first))
            return;
        state.first = Now() + 30000;
        Player* healer = Healer(boss);
        if (!healer)
            return;
        boss->TextEmote("A sunken spirit rises near " + healer->GetName() + "!", healer, true);
        Position const pos = OnGround(boss, healer->GetFirstCollisionPosition(8.0f, frand(0.0f, 2.0f * float(M_PI))));
        TempSummon* spirit = SummonMinion(boss, state, NpcSunkenSpirit, pos, 25000, healer);
        if (!spirit)
            return;
        spirit->SetReactState(REACT_PASSIVE);
        spirit->SetSpeed(MOVE_RUN, 0.5f, true);
        spirit->SetSpeed(MOVE_WALK, 0.5f, true);
        Permanent(spirit, spirit, SpellGhostVisual);
        Minions[KeyOf(spirit)].castAt = Now() + 2000;
    }

    void UpdateSunkenSpirit(Creature* spirit, MinionState& minion)
    {
        Creature* boss = OwnerOf(spirit, minion);
        if (!spirit->IsAlive() || !boss || !boss->IsAlive())
        {
            if (spirit->IsAlive())
                spirit->DespawnOrUnsummon();
            minion.done = true;
            return;
        }
        Player* target = ObjectAccessor::GetPlayer(*spirit, minion.target);
        if (!target || !target->IsAlive())
        {
            target = Healer(boss);
            if (!target)
                return;
            minion.target = target->GetGUID();
        }
        if (minion.hitAt)
        {
            if (!Due(minion.hitAt))
                return;
            minion.hitAt = 0;
            if (spirit->IsWithinDistInMap(target, 40.0f) && spirit->IsWithinLOSInMap(target))
            {
                SendCastGo(spirit, SpellDrownedFrostbolt, target, { target });
                Hit(spirit, target, SpellDrownedFrostbolt, 1534, SPELL_SCHOOL_MASK_FROST);
                CastAura(spirit, target, SpellDrowningCurse, 12000);
            }
            spirit->GetMotionMaster()->MoveChase(target, 20.0f);
            return;
        }
        if (spirit->GetVictim() != target && !spirit->isMoving() && spirit->GetExactDist(target) > 22.0f)
            spirit->GetMotionMaster()->MoveChase(target, 20.0f);
        if (!Due(minion.castAt) || !spirit->IsWithinDistInMap(target, 30.0f) || !spirit->IsWithinLOSInMap(target))
            return;
        minion.castAt = Now() + 5000;
        spirit->StopMoving();
        spirit->SetFacingToObject(target);
        SendCastStart(spirit, SpellDrownedFrostbolt, target, 2000);
        minion.hitAt = Now() + 2000;
    }

    void UpdateOgom(Creature* boss, BossState& state)
    {
        if (!state.first)
            state.first = state.start + 8000;
        if (!Due(state.first) || !Ready(boss, state))
            return;
        state.first = Now() + 20000;
        Player* healer = Healer(boss);
        if (!healer)
            return;
        boss->InterruptNonMeleeSpells(false);
        boss->SetFacingToObject(healer);
        boss->TextEmote("Ogom the Wretched siphons the hope out of " + healer->GetName() + "! Interrupt him!", healer,
            true);
        Channel(boss, state, SpellSiphonOfDespair, SpellSiphonOfDespair, healer, 5000, 1000, true,
            [](Creature* boss, BossState&, Unit* target)
        {
            if (!target || !target->IsAlive())
                return false;
            Hit(boss, target, SpellSiphonOfDespair, 824, SPELL_SCHOOL_MASK_SHADOW);
            Drain(target, 2);
            return true;
        });
    }

    void HexEcho(Unit* jammalan, Unit* hexed)
    {
        Creature* boss = jammalan->ToCreature();
        if (!boss || !hexed->IsPlayer())
            return;
        BossState* state = StateOf(boss);
        if (!state || (state->markNext && Now() < state->markNext))
            return;
        state->markNext = Now() + 2000;
        std::vector<Player*> others;
        for (Player* player : PlayersNear(boss))
            if (player != hexed)
                others.push_back(player);
        SendCastGo(hexed, SpellHexEcho, nullptr, AsUnits(others));
        for (Player* player : others)
            Hit(boss, player, SpellHexEcho, 1838, SPELL_SCHOOL_MASK_FIRE);
    }

    void UpdateDreamDragon(Creature* boss, BossState& state)
    {
        if (state.marked)
        {
            Player* target = ObjectAccessor::GetPlayer(*boss, state.marked);
            if (!target || !target->IsAlive() || !target->HasAura(SpellEmeraldNightmare) || Now() >= state.markEnd)
            {
                if (target)
                    target->RemoveAurasDueToSpell(SpellEmeraldNightmare);
                state.marked.Clear();
            }
            else
            {
                if (target->GetHealthPct() < 90.0f)
                    state.twice = true;
                if (state.twice && target->GetHealthPct() >= 90.0f)
                {
                    target->RemoveAurasDueToSpell(SpellEmeraldNightmare);
                    state.marked.Clear();
                }
                else if (Due(state.markNext))
                {
                    state.markNext += 1000;
                    Hit(boss, target, SpellEmeraldNightmare, target->CountPctFromMaxHealth(7), SPELL_SCHOOL_MASK_NATURE,
                        true);
                    if (target->GetHealthPct() < 90.0f)
                        state.twice = true;
                }
            }
        }
        if (!state.first)
            state.first = state.start + 10000;
        if (!Due(state.first) || state.marked || !Ready(boss, state))
            return;
        state.first = Now() + 20000;
        Player* target = RandomDamageDealer(boss);
        if (!target || IsTank(boss, target) || IsHealer(target) || !CastAura(boss, target, SpellEmeraldNightmare, 60000))
            return;
        boss->TextEmote(target->GetName()
            + " is trapped in the Emerald Nightmare! Heal them to 90% health to wake them!", target, true);
        state.marked = target->GetGUID();
        state.markEnd = Now() + 60000;
        state.markNext = Now() + 1000;
        state.twice = target->GetHealthPct() < 90.0f;
    }

    void UpdateEranikus(Creature* boss, BossState& state)
    {
        RunZones(boss, state);
        if (!state.second)
            state.second = state.start + 12000;
        if (Due(state.second))
        {
            state.second = Now() + 15000;
            std::vector<Player*> targets = Shuffled(PlayersNear(boss, 60.0f));
            if (targets.size() > 3)
                targets.resize(3);
            for (Player* target : targets)
                AddZone(boss, state, SpellShadowMiasma, OnGround(boss, target->GetPosition()), 5.0f, 3600000, 824,
                    SpellShadowMiasmaSlow, 2000);
            if (!targets.empty())
                boss->TextEmote("Shadow miasma seeps up beneath your feet!", nullptr, true);
        }
        if (state.castObject)
        {
            Creature* essence = ObjectAccessor::GetCreature(*boss, state.castObject);
            if (essence && essence->IsAlive())
                return;
            state.castObject.Clear();
            state.first = Now() + 15000;
            return;
        }
        if (!state.first)
            state.first = state.start + 8000;
        if (!Due(state.first))
            return;
        state.first = 0;
        Position const pos = OnGround(boss, boss->GetFirstCollisionPosition(10.0f, frand(0.0f, 2.0f * float(M_PI))));
        TempSummon* essence = SummonObject(boss, state, NpcCorruptedEssence, pos, 15000);
        if (!essence)
        {
            state.first = Now() + 15000;
            return;
        }
        essence->SetHealth(essence->CountPctFromMaxHealth(10));
        Permanent(essence, essence, SpellGhostVisual);
        Permanent(essence, essence, SpellEssenceSpotlight);
        state.castObject = essence->GetGUID();
        Minions[KeyOf(essence)].castAt = Now() + 1000;
        boss->TextEmote("A corrupted essence of the dream appears! Heal it to full health to purify it!", nullptr,
            true);
    }

    void UpdateCorruptedEssence(Creature* essence, MinionState& minion)
    {
        Creature* boss = OwnerOf(essence, minion);
        if (!essence->IsAlive() || !boss || !boss->IsAlive())
        {
            if (essence->IsAlive())
                essence->DespawnOrUnsummon();
            minion.done = true;
            return;
        }
        if (essence->GetHealth() >= essence->GetMaxHealth())
        {
            essence->TextEmote("The corrupted essence is purified!", nullptr, true);
            essence->DespawnOrUnsummon();
            minion.done = true;
            return;
        }
        if (!Due(minion.castAt))
            return;
        minion.castAt += 1000;
        std::vector<Player*> players = PlayersNear(boss);
        SendCastGo(essence, SpellCorruptedEssence, nullptr, AsUnits(players));
        for (Player* player : players)
            if (!player->IsImmunedToDamage(SPELL_SCHOOL_MASK_SHADOW))
                Hit(boss, player, SpellCorruptedEssence, 258, SPELL_SCHOOL_MASK_SHADOW);
    }

    void RainOfBlood(Creature* boss, BossState& state, uint32 count)
    {
        boss->InterruptNonMeleeSpells(false);
        boss->TextEmote("The Avatar of Hakkar calls down a rain of corrupted blood! Stop the blood slimes!", nullptr,
            true);
        Channel(boss, state, SpellRainOfBlood, SpellRainOfBlood, nullptr, 5000, 1000, false,
            [](Creature* boss, BossState&, Unit*)
        {
            ShareAll(boss, boss, SpellRainOfBlood, 389, 5.0f, SPELL_SCHOOL_MASK_SHADOW);
            return true;
        });
        for (uint32 i = 0; i < count; ++i)
        {
            float const angle = 2.0f * float(M_PI) * i / count + frand(-0.3f, 0.3f);
            Position const pos = OnGround(boss, boss->GetFirstCollisionPosition(50.0f, angle));
            TempSummon* slime = SummonMinion(boss, state, NpcBloodSlime, pos, 25500, boss);
            if (!slime)
                continue;
            slime->SetReactState(REACT_PASSIVE);
            slime->SetSpeed(MOVE_RUN, 0.4f, true);
            slime->SetSpeed(MOVE_WALK, 0.4f, true);
            slime->GetMotionMaster()->MovePoint(0, boss->GetPosition());
            Minions[KeyOf(slime)].castAt = Now() + 1000;
        }
    }

    void UpdateAvatar(Creature* boss, BossState& state)
    {
        if (!state.once && boss->GetHealthPct() <= 50.0f && !Busy(state))
        {
            state.once = true;
            RainOfBlood(boss, state, 3);
            return;
        }
        if (state.once && !state.twice && boss->GetHealthPct() <= 25.0f && !Busy(state))
        {
            state.twice = true;
            RainOfBlood(boss, state, 5);
        }
    }

    void UpdateBloodSlime(Creature* slime, MinionState& minion)
    {
        Creature* boss = OwnerOf(slime, minion);
        if (!slime->IsAlive() || !boss || !boss->IsAlive())
        {
            if (slime->IsAlive())
                slime->DespawnOrUnsummon();
            minion.done = true;
            return;
        }
        if (slime->GetExactDist2d(boss) <= boss->GetCombatReach() + 2.0f)
        {
            SendCastGo(boss, SpellBloodInfusion, boss, { boss });
            boss->ModifyHealth(int32(boss->CountPctFromMaxHealth(5)));
            std::vector<Player*> players = PlayersNear(boss);
            SendCastGo(boss, SpellBloodNova, nullptr, AsUnits(players));
            for (Player* player : players)
                Hit(boss, player, SpellBloodNova, 934, SPELL_SCHOOL_MASK_SHADOW);
            boss->TextEmote("A blood slime merges with the Avatar of Hakkar and bursts into a blood nova!", nullptr,
                true);
            slime->DespawnOrUnsummon();
            minion.done = true;
            return;
        }
        if (!Due(minion.castAt))
            return;
        minion.castAt = Now() + 1000;
        slime->GetMotionMaster()->MovePoint(0, boss->GetPosition());
    }

    void UpdateTutenkash(Creature* boss, BossState& state)
    {
        RunZones(boss, state);
        if (!state.second)
            state.second = state.start + 6000;
        if (Due(state.second) && Ready(boss, state))
        {
            state.second = Now() + 20000;
            for (Player* target : NonTanks(boss, 2))
            {
                SendCastGo(boss, SpellVenomousSplash, target, { target });
                AddZone(boss, state, SpellVenomousSplash, OnGround(boss, target->GetPosition()), 4.0f, 15000, 0,
                    SpellVenomousPoison, 5000);
            }
            return;
        }
        if (!state.first)
            state.first = state.start + 10000;
        if (!Due(state.first) || !Ready(boss, state))
            return;
        state.first = Now() + 28000;
        Player* target = RandomNonTank(boss);
        if (!target)
            return;
        TempSummon* web = SummonObject(boss, state, NpcCocoonWeb, target->GetPosition(), 30000);
        if (!web)
            return;
        Pin(web);
        CastAura(boss, target, SpellCocoonWrap, 60000);
        MinionState& minion = Minions[KeyOf(web)];
        minion.target = target->GetGUID();
        minion.aura = SpellCocoonWrap;
        minion.castAt = Now() + 1000;
        boss->TextEmote(target->GetName() + " is wrapped in a cocoon! Destroy the web!", target, true);
    }

    void UpdateCocoonWeb(Creature* web, MinionState& minion)
    {
        Player* target = ObjectAccessor::GetPlayer(*web, minion.target);
        if (!web->IsAlive() || !target || !target->IsAlive() || !target->HasAura(SpellCocoonWrap))
        {
            if (target)
                target->RemoveAurasDueToSpell(SpellCocoonWrap);
            if (web->IsAlive())
                web->DespawnOrUnsummon();
            minion.done = true;
            return;
        }
        if (!Due(minion.castAt))
            return;
        minion.castAt += 1000;
        Creature* boss = OwnerOf(web, minion);
        Hit(boss ? static_cast<Unit*>(boss) : web, target, SpellCocoonWrap, target->CountPctFromMaxHealth(6),
            SPELL_SCHOOL_MASK_NATURE, true);
    }

    void UpdateMordresh(Creature* boss, BossState& state)
    {
        RunZones(boss, state);
        if (state.markEnd && Now() >= state.markEnd)
        {
            state.markEnd = 0;
            Player* target = ObjectAccessor::GetPlayer(*boss, state.marked);
            state.marked.Clear();
            Position const pos = target ? OnGround(boss, target->GetPosition()) : state.pendingPos;
            std::vector<Player*> hit = PlayersAround(boss, pos, 5.0f);
            SendCastGo(boss, SpellFlamePillar, nullptr, AsUnits(hit), &pos);
            for (Player* player : hit)
                Hit(boss, player, SpellFlamePillar, 2449, SPELL_SCHOOL_MASK_FIRE);
            AddZone(boss, state, SpellBurningGround, pos, 5.0f, 20000, 631);
        }
        if (!state.once && boss->GetHealthPct() <= 25.0f && !Busy(state))
        {
            state.once = true;
            Player* target = RandomOf(PlayersNear(boss));
            if (!target)
                return;
            boss->InterruptNonMeleeSpells(false);
            state.focus = target->GetGUID();
            boss->SetFacingToObject(target);
            boss->TextEmote("Mordresh fixes his burning eye on " + target->GetName()
                + "! Stand in the gaze to share the burn!", target, true);
            Begin(boss, state, SpellSearingGaze, target, 4000, true, false,
                [](Creature* boss, BossState& state, Unit* target)
            {
                if (!target || !target->IsAlive())
                    return;
                state.focus = target->GetGUID();
                Channel(boss, state, SpellSearingGaze, SpellChainBeam, target, 8000, 1000, false,
                    [](Creature* boss, BossState&, Unit* target)
                {
                    if (!target || !target->IsAlive())
                        return false;
                    boss->SetFacingToObject(target);
                    float const angle = boss->GetAngle(target);
                    float const length = boss->GetExactDist2d(target);
                    std::vector<Player*> inside;
                    for (Player* player : PlayersNear(boss, length + 5.0f))
                        if (player != target && InLine(boss, player, angle, length, 2.0f))
                            inside.push_back(player);
                    if (inside.empty())
                    {
                        Hit(boss, target, SpellSearingGaze, target->GetHealth(), SPELL_SCHOOL_MASK_FIRE, true);
                        return false;
                    }
                    inside.push_back(static_cast<Player*>(target->ToPlayer()));
                    uint32 const share = 3928 / uint32(inside.size());
                    for (Player* player : inside)
                        if (player)
                            Hit(boss, player, SpellSearingGaze, share, SPELL_SCHOOL_MASK_FIRE);
                    return true;
                });
            });
            return;
        }
        if (!state.first)
            state.first = state.start + 8000;
        if (!Due(state.first) || state.markEnd || !Ready(boss, state))
            return;
        state.first = Now() + 15000;
        Player* target = RandomNonTank(boss);
        if (!target)
            return;
        CastAura(boss, target, SpellFuneralPyre, 4000);
        if (TempSummon* pillar = Stalker(boss, state, target->GetPosition(), 4300))
        {
            pillar->GetMotionMaster()->MoveFollow(target, 0.0f, 0.0f);
            SendCastStart(pillar, SpellFlamePillar, nullptr, 4000);
        }
        boss->TextEmote("A funeral pyre is lit beneath " + target->GetName() + "!", target, true);
        state.marked = target->GetGUID();
        state.pendingPos = target->GetPosition();
        state.markEnd = Now() + 4000;
    }

    void UpdateRagglesnout(Creature* boss, BossState& state)
    {
        if (state.marked)
        {
            Player* target = ObjectAccessor::GetPlayer(*boss, state.marked);
            if (!target || !target->IsAlive() || Now() >= state.markEnd)
            {
                if (target)
                    target->RemoveAurasDueToSpell(SpellHexOfTheDead);
                state.marked.Clear();
            }
            else if (Due(state.markNext))
            {
                state.markNext += 1000;
                std::vector<Player*> hit;
                for (Player* player : PlayersAround(boss, *target, 8.0f))
                    if (player != target)
                        hit.push_back(player);
                SendCastGo(target, SpellNecroticPulse, nullptr, AsUnits(hit));
                for (Player* player : hit)
                    Hit(boss, player, SpellNecroticPulse, 886, SPELL_SCHOOL_MASK_SHADOW);
            }
        }
        if (!state.first)
            state.first = state.start + 6000;
        if (!Due(state.first) || state.marked || !Ready(boss, state))
            return;
        state.first = Now() + 12000;
        Player* target = RandomNonTank(boss);
        if (!target || !CastAura(boss, target, SpellHexOfTheDead, 6000))
            return;
        boss->TextEmote(target->GetName() + " is turned into a skeleton! Stay away from them!", target, true);
        state.marked = target->GetGUID();
        state.markEnd = Now() + 6000;
        state.markNext = Now() + 1000;
    }

    void TortureDamage(Unit* attacker, Unit* victim, uint32 damage)
    {
        Player* player = attacker ? attacker->ToPlayer() : nullptr;
        if (!player || !damage || victim == attacker)
            return;
        Aura* mark = player->GetAura(SpellInstrumentOfTorture);
        Unit* caster = mark ? mark->GetCaster() : nullptr;
        BossState* state = caster ? StateOf(caster) : nullptr;
        if (state)
            state->counter += damage;
    }

    void ApplyTorture(Creature* boss, BossState& state)
    {
        if (!state.counter)
            return;
        uint32 amount = state.counter;
        state.counter = 0;
        Player* player = ObjectAccessor::GetPlayer(*boss, state.marked);
        if (!player || !player->IsAlive())
            return;
        uint32 const health = player->GetHealth();
        uint32 const dealt = std::min(amount, health > 1 ? health - 1 : 0u);
        if (dealt)
            Hit(boss, player, SpellInstrumentOfTorture, dealt, SPELL_SCHOOL_MASK_SHADOW, true);
        uint32 const excess = amount - dealt;
        if (!excess)
            return;
        AuraEffect* absorb = player->GetAuraEffect(SpellTortured, EFFECT_0);
        int32 const old = absorb ? std::max(absorb->GetAmount(), 0) : 0;
        if (!absorb)
        {
            CastAura(boss, player, SpellTortured, 6000);
            absorb = player->GetAuraEffect(SpellTortured, EFFECT_0);
            state.tortured = player->GetGUID();
            state.tortureEnd = Now() + 5000;
            boss->TextEmote(player->GetName() + " is tortured! Heal them within 5 seconds!", player, true);
        }
        if (absorb)
            absorb->ChangeAmount(old + int32(excess));
    }

    void ExpireTorture(Creature* boss, BossState& state)
    {
        if (!state.tortureEnd || !Due(state.tortureEnd))
            return;
        state.tortureEnd = 0;
        Player* player = ObjectAccessor::GetPlayer(*boss, state.tortured);
        state.tortured.Clear();
        if (!player || !player->IsAlive())
            return;
        AuraEffect* absorb = player->GetAuraEffect(SpellTortured, EFFECT_0);
        bool const healed = !absorb || absorb->GetAmount() <= 0;
        player->RemoveAurasDueToSpell(SpellTortured);
        if (healed)
            return;
        boss->TextEmote(player->GetName() + " succumbs to the torture!", player, true);
        Hit(boss, player, SpellTortured, player->GetHealth(), SPELL_SCHOOL_MASK_SHADOW, true);
    }

    void UpdateVishas(Creature* boss, BossState& state)
    {
        ApplyTorture(boss, state);
        ExpireTorture(boss, state);
        if (state.markEnd && Now() >= state.markEnd)
        {
            state.markEnd = 0;
            if (Player* player = ObjectAccessor::GetPlayer(*boss, state.marked))
                player->RemoveAurasDueToSpell(SpellInstrumentOfTorture);
            state.marked.Clear();
            state.third = Now() + 5000;
        }
        if (state.tetherEnd)
        {
            if (Now() >= state.tetherEnd)
            {
                state.tetherEnd = 0;
                for (ObjectGuid const& guid : { state.tetherA, state.tetherB })
                    if (Player* player = ObjectAccessor::GetPlayer(*boss, guid))
                        player->RemoveAurasDueToSpell(SpellBrandOfTheHeretic);
                state.tetherA.Clear();
                state.tetherB.Clear();
            }
            else if (Due(state.tetherNext))
            {
                state.tetherNext += 1000;
                Player* a = ObjectAccessor::GetPlayer(*boss, state.tetherA);
                Player* b = ObjectAccessor::GetPlayer(*boss, state.tetherB);
                bool const close = a && b && a->IsAlive() && b->IsAlive() && a->GetExactDist2d(b) <= 5.0f;
                for (Player* brand : { a, b })
                {
                    if (!brand || !brand->IsAlive() || !brand->HasAura(SpellBrandOfTheHeretic))
                        continue;
                    std::vector<Player*> hit = PlayersAround(boss, *brand, 5.0f);
                    SendCastGo(brand, SpellHereticFlame, nullptr, AsUnits(hit));
                    for (Player* player : hit)
                        Hit(boss, player, SpellHereticFlame, close ? 924 : 462, SPELL_SCHOOL_MASK_FIRE);
                    for (Player* player : hit)
                        if (player != brand && player->IsAlive())
                            Knock(player, brand->GetPositionX(), brand->GetPositionY(), 10.0f, 5.0f);
                }
            }
        }
        if (!state.second)
            state.second = state.start + 10000;
        if (Due(state.second) && !state.tetherEnd && !state.markEnd && Now() >= state.third && Ready(boss, state))
        {
            state.second = Now() + 22000;
            std::vector<Player*> picks = NonTanks(boss, 2);
            if (picks.size() == 2)
            {
                for (Player* player : picks)
                    CastAura(boss, player, SpellBrandOfTheHeretic, 5000);
                state.tetherA = picks[0]->GetGUID();
                state.tetherB = picks[1]->GetGUID();
                state.tetherEnd = Now() + 5000;
                state.tetherNext = Now() + 1000;
                boss->TextEmote("Interrogator Vishas brands " + picks[0]->GetName() + " and " + picks[1]->GetName()
                    + " as heretics! Keep them apart!", nullptr, true);
            }
            return;
        }
        if (!state.first)
            state.first = state.start + 6000;
        if (!Due(state.first) || state.markEnd || !Ready(boss, state))
            return;
        state.first = Now() + 18000;
        Player* target = RandomNonTank(boss);
        if (!target || !CastAura(boss, target, SpellInstrumentOfTorture, 3000))
            return;
        boss->TextEmote(target->GetName() + " is put to the instrument of torture! Their damage turns against them!",
            target, true);
        state.marked = target->GetGUID();
        state.markEnd = Now() + 3000;
        state.counter = 0;
    }

    constexpr float OrbSpots[6][3] =
    {
        { 1823.17f, 1416.79f, -7.85f },
        { 1815.83f, 1430.91f, -8.80f },
        { 1804.39f, 1431.33f, -8.80f },
        { 1803.76f, 1415.85f, -8.80f },
        { 1804.58f, 1402.44f, -8.80f },
        { 1816.11f, 1402.61f, -8.80f },
    };

    void AimOrb(Creature* orb, Player* target)
    {
        orb->SetGuidValue(UNIT_FIELD_CHANNEL_OBJECT, target->GetGUID());
        orb->SetUInt32Value(UNIT_CHANNEL_SPELL, SpellRedBeam);
    }

    void UpdateThalnos(Creature* boss, BossState& state)
    {
        RunZones(boss, state);
        if (!state.first)
            state.first = state.start + 10000;
        if (!Due(state.first) || !Ready(boss, state))
            return;
        state.first = Now() + 25000;
        Player* target = RandomNonTank(boss);
        if (!target)
            return;
        float const* spot = OrbSpots[urand(0, 5)];
        Position const pos = OnGround(boss, Position(spot[0], spot[1], spot[2], 0.0f));
        TempSummon* orb = SummonMinion(boss, state, NpcSanguineOrb, pos, 15000, target);
        if (!orb)
            return;
        orb->SetReactState(REACT_PASSIVE);
        orb->SetSpeed(MOVE_RUN, 0.36f, true);
        orb->SetSpeed(MOVE_WALK, 0.36f, true);
        AimOrb(orb, target);
        MinionState& minion = Minions[KeyOf(orb)];
        minion.castAt = Now() + 500;
        minion.endAt = Now() + 3000;
        boss->TextEmote("Bloodmage Thalnos conjures a sanguine orb! It hunts " + target->GetName() + "!", target, true);
    }

    void DetonateOrb(Creature* orb, MinionState& minion)
    {
        Creature* boss = OwnerOf(orb, minion);
        std::vector<Player*> players = PlayersNear(orb);
        SendCastGo(orb, SpellSanguineDetonation, nullptr, AsUnits(players));
        for (Player* player : players)
            SpreadOrHit(boss ? static_cast<Unit*>(boss) : orb, player, SpellSanguineDetonation, 3928,
                SPELL_SCHOOL_MASK_SHADOW);
        if (BossState* state = boss ? StateOf(boss) : nullptr)
            AddZone(boss, *state, SpellSanguinePool, OnGround(boss, orb->GetPosition()), 5.0f, 3600000, 883);
        orb->DespawnOrUnsummon();
        minion.done = true;
    }

    void UpdateSanguineOrb(Creature* orb, MinionState& minion)
    {
        Creature* boss = OwnerOf(orb, minion);
        if (!orb->IsAlive() || !boss || !boss->IsAlive())
        {
            if (orb->IsAlive())
                orb->DespawnOrUnsummon();
            minion.done = true;
            return;
        }
        Player* target = ObjectAccessor::GetPlayer(*orb, minion.target);
        if (!target || !target->IsAlive())
        {
            target = RandomNonTank(boss);
            if (!target)
                return;
            minion.target = target->GetGUID();
            AimOrb(orb, target);
        }
        if (orb->GetExactDist2d(target) <= 2.0f)
        {
            DetonateOrb(orb, minion);
            return;
        }
        if (!Due(minion.castAt))
            return;
        minion.castAt = Now() + 500;
        float const distance = orb->GetExactDist2d(target);
        Position const next = orb->GetFirstCollisionPosition(distance, orb->GetAngle(target) - orb->GetOrientation());
        float const room = orb->GetExactDist2d(&next);
        if (Now() >= minion.endAt && room + 0.5f < distance && room < 1.5f)
        {
            orb->TextEmote("The sanguine orb bursts against the wall!", nullptr, true);
            DetonateOrb(orb, minion);
            return;
        }
        orb->GetMotionMaster()->MovePoint(0, next, FORCED_MOVEMENT_NONE, 0.0f, false);
    }

    void PackFerocity(Creature* dead)
    {
        std::list<Creature*> hounds;
        dead->GetCreatureListWithEntryInGrid(hounds, NpcTrackingHound, 60.0f);
        dead->GetCreatureListWithEntryInGrid(hounds, NpcLokseyHound, 60.0f);
        for (Creature* hound : hounds)
        {
            if (hound == dead || !hound->IsAlive() || !hound->IsInCombat())
                continue;
            std::vector<Player*> hit = PlayersAround(hound, hound->GetPosition(), 10.0f);
            SendCastGo(hound, SpellPackFerocity, nullptr, AsUnits(hit));
            for (Player* player : hit)
                Hit(hound, player, SpellPackFerocity, 1534, SPELL_SCHOOL_MASK_NORMAL);
        }
    }

    void UpdateLoksey(Creature* boss, BossState& state)
    {
        static float const marks[] = { 75.0f, 50.0f, 25.0f };
        while (state.counter < 3 && boss->GetHealthPct() <= marks[state.counter])
        {
            uint32 const count = 2 + state.counter;
            ++state.counter;
            for (uint32 i = 0; i < count; ++i)
            {
                Position const pos = OnGround(boss,
                    boss->GetFirstCollisionPosition(6.0f, float(M_PI) * 2.0f * float(i) / float(count)));
                TempSummon* hound = SummonMinion(boss, state, NpcLokseyHound, pos, 40000, nullptr);
                if (!hound)
                    continue;
                hound->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, true);
                hound->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, true);
                Minions[KeyOf(hound)].castAt = Now();
            }
            boss->TextEmote("Houndmaster Loksey unleashes " + std::to_string(count) + " more hounds!", nullptr, true);
        }
    }

    void FixateNonTank(Creature* hound, MinionState& minion)
    {
        Creature* boss = OwnerOf(hound, minion);
        if (!hound->IsAlive() || !boss)
        {
            minion.done = true;
            return;
        }
        if (!Due(minion.castAt))
            return;
        minion.castAt = Now() + 1000;
        Player* target = ObjectAccessor::GetPlayer(*hound, minion.target);
        if (!target || !target->IsAlive() || IsTank(boss, target))
        {
            std::set<ObjectGuid> taken;
            for (auto const& other : Minions)
                if (&other.second != &minion && other.second.owner == minion.owner && !other.second.done
                    && other.second.target)
                    taken.insert(other.second.target);
            std::vector<Player*> free;
            std::vector<Player*> any;
            for (Player* player : PlayersNear(boss))
            {
                if (IsTank(boss, player))
                    continue;
                any.push_back(player);
                if (!taken.count(player->GetGUID()))
                    free.push_back(player);
            }
            target = RandomOf(free.empty() ? any : free);
            if (!target)
                target = RandomOf(PlayersNear(boss));
            if (!target)
                return;
            minion.target = target->GetGUID();
        }
        if (hound->GetVictim() == target)
            return;
        hound->SetInCombatWith(target);
        hound->AddThreat(target, 10000000.0f);
        if (hound->AI())
            hound->AI()->AttackStart(target);
    }

    void UpdateDoan(Creature* boss, BossState& state)
    {
        if (!state.first)
            state.first = state.start + 6000;
        if (!Due(state.first) || !Ready(boss, state))
            return;
        state.first = Now() + 12000;
        Player* target = RandomNonTank(boss);
        if (!target)
            return;
        Position pos = OnGround(boss, boss->GetFirstCollisionPosition(8.0f, frand(0.0f, 2.0f * float(M_PI))));
        pos.m_positionZ += 2.5f;
        TempSummon* tome = SummonObject(boss, state, NpcArcaneTome, pos, 31000);
        if (!tome)
            return;
        tome->SetDisableGravity(true);
        tome->SetCanFly(true);
        tome->NearTeleportTo(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ(), pos.GetOrientation());
        MinionState& minion = Minions[KeyOf(tome)];
        minion.target = target->GetGUID();
        minion.castAt = Now() + 1500;
        boss->TextEmote("Arcanist Doan animates a tome! It fires at " + target->GetName() + " until destroyed!", target,
            true);
    }

    void UpdateArcaneTome(Creature* tome, MinionState& minion)
    {
        Creature* boss = OwnerOf(tome, minion);
        if (!tome->IsAlive() || !boss || !boss->IsAlive())
        {
            if (tome->IsAlive())
                tome->DespawnOrUnsummon();
            minion.done = true;
            return;
        }
        Player* target = ObjectAccessor::GetPlayer(*tome, minion.target);
        if (!target || !target->IsAlive() || IsTank(boss, target))
        {
            target = RandomNonTank(boss);
            if (!target)
                return;
            minion.target = target->GetGUID();
            minion.aura = 0;
        }
        if (!minion.aura)
        {
            minion.aura = 1;
            tome->SetFacingToObject(target);
            SendChannelStart(tome, SpellTomeMissiles, 5143, target, 600000);
        }
        if (!Due(minion.castAt))
            return;
        minion.castAt += 1000;
        if (!tome->IsWithinLOSInMap(target))
            return;
        SendCastGo(tome, SpellTomeMissiles, target, { target });
        Hit(tome, target, SpellTomeMissiles, 832, SPELL_SCHOOL_MASK_ARCANE);
    }

    bool Whirling(Creature* boss)
    {
        if (boss->HasAura(SpellHerodWhirlwind))
            return true;
        Spell* channel = boss->GetCurrentSpell(CURRENT_CHANNELED_SPELL);
        if (!channel)
            return false;
        std::string const name = channel->GetSpellInfo()->SpellName[0];
        return name == "Whirlwind" || name == "Bladestorm";
    }

    void UpdateHerod(Creature* boss, BossState& state)
    {
        if (!Whirling(boss))
        {
            state.markNext = 0;
            return;
        }
        if (!state.markNext)
            state.markNext = Now() + 1000;
        if (!Due(state.markNext))
            return;
        state.markNext += 1000;
        for (Player* target : Pick(boss, 2))
        {
            SendCastGo(boss, SpellBladestormShrapnel, target, { target });
            Hit(boss, target, SpellBladestormShrapnel, 1184, SPELL_SCHOOL_MASK_NORMAL);
        }
    }

    void UpdateFairbanks(Creature* boss, BossState& state)
    {
        if (state.marked)
        {
            Player* target = ObjectAccessor::GetPlayer(*boss, state.marked);
            if (!target || !target->IsAlive() || Now() >= state.markEnd)
            {
                if (target)
                    target->RemoveAurasDueToSpell(SpellSinfulBurden);
                state.marked.Clear();
            }
            else if (!target->HasAura(SpellSinfulBurden))
            {
                Player* next = RandomOther(boss, target);
                state.marked.Clear();
                if (next)
                {
                    state.stacks = state.stacks * 3 / 2;
                    if (CastAura(boss, next, SpellSinfulBurden, int32(state.stacks)))
                    {
                        boss->TextEmote("The sinful burden passes from " + target->GetName() + " to " + next->GetName()
                            + "!", next, true);
                        state.marked = next->GetGUID();
                        state.markEnd = Now() + state.stacks;
                    }
                }
            }
        }
        if (!state.second)
            state.second = state.start + 5000;
        if (Due(state.second) && Ready(boss, state))
        {
            state.second = Now() + 12000;
            Player* target = RandomOf(PlayersNear(boss));
            if (target)
            {
                boss->SetFacingToObject(target);
                Begin(boss, state, SpellPurgingFlame, target, 3000, true, true,
                    [](Creature* boss, BossState&, Unit* target)
                {
                    if (!target || !target->IsAlive())
                        return;
                    std::vector<Player*> hit = PlayersAround(boss, *target, 5.0f);
                    SendCastGo(boss, SpellPurgingFlame, target, AsUnits(hit));
                    for (Player* player : hit)
                    {
                        if (player == target)
                        {
                            Hit(boss, player, SpellPurgingFlame, 2143, SPELL_SCHOOL_MASK_HOLY);
                            CastAura(boss, player, SpellPurgingFlameBurn, 5000);
                        }
                        else
                            Hit(boss, player, SpellPurgingFlame, 1738, SPELL_SCHOOL_MASK_HOLY);
                    }
                });
            }
            return;
        }
        if (!state.first)
            state.first = state.start + 8000;
        if (!Due(state.first) || state.marked || !Ready(boss, state))
            return;
        state.first = Now() + 18000;
        Player* target = RandomNonTank(boss);
        if (!target || !CastAura(boss, target, SpellSinfulBurden, 8000))
            return;
        boss->TextEmote(target->GetName() + " carries a sinful burden! Dispelling it passes it on!", target, true);
        state.marked = target->GetGUID();
        state.stacks = 8000;
        state.markEnd = Now() + 8000;
    }

    void UpdateMograine(Creature* boss, BossState& state)
    {
        RunZones(boss, state);
        if (state.markEnd && Now() >= state.markEnd)
        {
            state.markEnd = 0;
            Player* target = ObjectAccessor::GetPlayer(*boss, state.marked);
            state.marked.Clear();
            if (target && target->IsAlive())
            {
                SendCastGo(boss, SpellCrusadersJudgement, target, { target });
                Hit(boss, target, SpellCrusadersJudgement, 1738, SPELL_SCHOOL_MASK_HOLY);
                CastAura(boss, target, SpellCrusadersJudgement, 1500);
                AddZone(boss, state, SpellCrusaderConsecration, OnGround(boss, target->GetPosition()), 5.0f, 8000, 824);
            }
        }
        if (!state.first)
            state.first = state.start + 8000;
        if (!Due(state.first) || state.markEnd || !Ready(boss, state))
            return;
        state.first = Now() + 15000;
        Player* target = RandomOf(PlayersNear(boss));
        if (!target || !CastAura(boss, target, SpellCrusadersJudgementMark, 4000))
            return;
        boss->TextEmote("Mograine passes judgement on " + target->GetName() + "!", target, true);
        state.marked = target->GetGUID();
        state.markEnd = Now() + 4000;
    }

    void UpdateWhitemane(Creature* boss, BossState& state)
    {
        if (!state.first)
            state.first = state.start + 12000;
        if (!Due(state.first) || !Ready(boss, state))
            return;
        state.first = Now() + 25000;
        std::vector<Player*> targets = Pick(boss, 3);
        if (targets.empty())
            return;
        std::vector<ObjectGuid> guids;
        for (Player* player : targets)
            guids.push_back(player->GetGUID());
        boss->TextEmote("High Inquisitor Whitemane channels a mass penance!", nullptr, true);
        Channel(boss, state, SpellMassPenance, 47540, targets.front(), 3000, 1000, false,
            [guids](Creature* boss, BossState&, Unit*)
        {
            for (ObjectGuid const& guid : guids)
                if (Player* player = ObjectAccessor::GetPlayer(*boss, guid); player && player->IsAlive())
                {
                    SendCastGo(boss, SpellMassPenance, player, { player });
                    ShareOrHit(boss, player, SpellMassPenance, 1083, 15.0f, SPELL_SCHOOL_MASK_HOLY);
                }
            return true;
        });
    }

    void Prepare(Creature* boss, TempSummon* summon)
    {
        summon->SetFaction(boss->GetFaction());
        summon->SetLevel(boss->GetLevel());
    }

    constexpr float StampedeLanes[3][4] =
    {
        { 1808.93f, 706.37f, 15.71f, 4.746f },
        { 1811.19f, 706.44f, 15.36f, 4.746f },
        { 1814.83f, 706.49f, 15.28f, 4.669f },
    };

    TempSummon* Stalker(Creature* boss, BossState& state, Position const& pos, uint32 duration)
    {
        TempSummon* stalker = boss->SummonCreature(NpcInvisibleStalker, pos.GetPositionX(), pos.GetPositionY(),
            pos.GetPositionZ(), pos.GetOrientation(), TEMPSUMMON_TIMED_DESPAWN, duration);
        if (!stalker)
            return nullptr;
        stalker->SetReactState(REACT_PASSIVE);
        stalker->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        state.summons.push_back(stalker->GetGUID());
        return stalker;
    }

    void Unsummon(Creature* anchor, ObjectGuid const& guid)
    {
        if (Creature* creature = guid ? ObjectAccessor::GetCreature(*anchor, guid) : nullptr)
            creature->DespawnOrUnsummon();
    }

    void HoldGround(Creature* boss, BossState& state)
    {
        if (!Due(state.chaseCheck) && state.chaseCheck)
            return;
        state.chaseCheck = Now() + 500;
        Unit* victim = boss->GetVictim();
        SmartAI* ai = dynamic_cast<SmartAI*>(boss->AI());
        if (!victim || !ai || Busy(state) || boss->HasUnitState(UNIT_STATE_CASTING) || boss->IsWithinMeleeRange(victim))
            return;
        if (victim->HasUnitState(UNIT_STATE_ROOT) || !boss->isMoving())
            ai->SetCurrentRangeMode(false);
    }

    Position const AntusulPot(1810.32f, 673.67f, 16.33f, 0.0f);
    Position const AntusulPotGround(1810.32f, 673.67f, 14.54f, 0.0f);

    constexpr float EscapePools[3][3] =
    {
        { 1805.62f, 715.28f, 14.38f }, { 1811.11f, 715.27f, 14.24f }, { 1818.60f, 713.38f, 14.46f },
    };

    void OverflowPot(Creature* boss, BossState& state)
    {
        Unsummon(boss, state.potMarker);
        Unsummon(boss, state.potRing);
        TempSummon* marker = Stalker(boss, state, AntusulPot, 120000);
        if (!marker)
            return;
        marker->SetDisableGravity(true);
        state.potMarker = marker->GetGUID();
        if (Creature* ring = boss->SummonCreature(NpcSoakRing, AntusulPotGround, TEMPSUMMON_TIMED_DESPAWN, 120000))
        {
            ring->SetDisplayId(DisplaySoakRing);
            ring->SetObjectScale(10.0f / 4.2f);
            state.potRing = ring->GetGUID();
            state.summons.push_back(ring->GetGUID());
        }
        SendCastGo(marker, SpellUnstablePot, nullptr, {});
        state.potNext = Now() + 1000;
        state.potTicks = 0;
        boss->TextEmote("Antu'sul's cauldron boils over! Stay away from it!", nullptr, true);
    }

    void RunPot(Creature* boss, BossState& state)
    {
        if (!state.potNext || !Due(state.potNext))
            return;
        Creature* marker = ObjectAccessor::GetCreature(*boss, state.potMarker);
        if (!marker || state.stampedes.empty())
        {
            Unsummon(boss, state.potMarker);
            Unsummon(boss, state.potRing);
            state.potMarker.Clear();
            state.potRing.Clear();
            state.potNext = 0;
            return;
        }
        state.potNext += 1000;
        if (Creature* ring = ObjectAccessor::GetCreature(*boss, state.potRing))
            SendCastGo(ring, SpellPotThunder, nullptr, {});
        if (++state.potTicks % 2)
            return;
        std::vector<Player*> hit = PlayersAround(boss, AntusulPot, 10.0f);
        SendCastGo(marker, SpellUnstablePot, nullptr, AsUnits(hit));
        for (Player* player : hit)
            Hit(boss, player, SpellUnstablePot, 2761, SPELL_SCHOOL_MASK_NATURE);
    }

    void BlockEscape(Creature* boss, BossState& state)
    {
        boss->SetFacingTo(boss->GetAngle(AntusulPot.GetPositionX(), AntusulPot.GetPositionY()));
        boss->TextEmote("Antu'sul brews a foul concoction to block your escape!", nullptr, true);
        Begin(boss, state, SpellBlockEscape, nullptr, 7500, true, false, [](Creature* boss, BossState& state, Unit*)
        {
            for (float const* pool : EscapePools)
            {
                Position const dest(pool[0], pool[1], pool[2], 0.0f);
                SendCastGo(boss, SpellEscapePotion, nullptr, {}, &dest);
                Strike strike;
                strike.pos = dest;
                strike.at = Now() + uint32(boss->GetExactDist2d(dest.GetPositionX(),
                    dest.GetPositionY()) / 20.0f * 1000.0f);
                state.strikes.push_back(strike);
            }
        });
    }

    void CavernStampede(Creature* boss, BossState& state)
    {
        std::vector<uint32> lanes = { 0, 1, 2 };
        Acore::Containers::RandomShuffle(lanes);
        boss->TextEmote("Antu'sul's roar echoes through the cavern! Basilisks stampede out of the cave!", nullptr,
            true);
        SendCastGo(boss, SpellCavernStampede, nullptr, {});
        OverflowPot(boss, state);
        for (uint32 i = 0; i < lanes.size(); ++i)
        {
            float const* lane = StampedeLanes[lanes[i]];
            Stampede run;
            run.start = Position(lane[0], lane[1], lane[2], lane[3]);
            state.stampedes.push_back(run);
        }
        state.stampedes.front().at = Now();
    }

    bool ShowLane(Creature* boss, BossState& state, Stampede& run)
    {
        uint32 const duration = 12000;
        TempSummon* from = Stalker(boss, state, run.start, duration);
        if (!from)
            return false;
        run.end = OnGround(boss, from->GetFirstCollisionPosition(40.0f, 0.0f));
        run.end.SetOrientation(run.start.GetOrientation());
        TempSummon* to = Stalker(boss, state, run.end, duration);
        if (!to)
        {
            from->DespawnOrUnsummon();
            return false;
        }
        run.from = from->GetGUID();
        run.to = to->GetGUID();
        from->SetFacingTo(run.start.GetOrientation());
        SendCastStart(from, SpellStampedeLaneBrown, nullptr, duration);
        return true;
    }

    void RunStampedes(Creature* boss, BossState& state)
    {
        if (state.stampedes.empty())
            return;
        Stampede& run = state.stampedes.front();
        bool next = false;
        if (!run.shown)
        {
            if (!Due(run.at))
                return;
            run.shown = true;
            run.at = Now() + 1500;
            next = !ShowLane(boss, state, run);
        }
        else if (!run.runner)
        {
            if (!Due(run.at))
                return;
            TempSummon* runner = SummonMinion(boss, state, NpcStampede, run.start, 10000, nullptr);
            if (!runner)
            {
                Unsummon(boss, run.from);
                Unsummon(boss, run.to);
                next = true;
            }
            else
            {
                Prepare(boss, runner);
                runner->SetReactState(REACT_PASSIVE);
                runner->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
                runner->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
                runner->SetFacingTo(run.start.GetOrientation());
                runner->SetWalk(false);
                runner->SetSpeed(MOVE_RUN, 1.0f, true);
                MinionState& minion = Minions[KeyOf(runner)];
                minion.dest = run.end;
                minion.from = run.from;
                minion.to = run.to;
                minion.endAt = Now() + 8000;
                runner->GetMotionMaster()->MovePoint(0, run.end, FORCED_MOVEMENT_RUN, 0.0f, false);
                run.runner = runner->GetGUID();
            }
        }
        else
        {
            Creature* runner = ObjectAccessor::GetCreature(*boss, run.runner);
            next = !runner || !runner->IsAlive();
        }
        if (!next)
            return;
        state.stampedes.erase(state.stampedes.begin());
        if (!state.stampedes.empty())
            state.stampedes.front().at = Now() + 500;
    }

    void UpdateStampede(Creature* runner, MinionState& minion)
    {
        Creature* boss = OwnerOf(runner, minion);
        if (!runner->IsAlive() || !boss || !boss->IsAlive() || Now() >= minion.endAt
            || runner->GetExactDist2d(&minion.dest) <= 1.0f)
        {
            Unsummon(runner, minion.from);
            Unsummon(runner, minion.to);
            if (runner->IsAlive())
                runner->DespawnOrUnsummon();
            minion.done = true;
            return;
        }
        for (Player* player : PlayersAround(boss, runner->GetPosition(), 1.5f))
        {
            if (!minion.struck.insert(player->GetGUID()).second)
                continue;
            SendCastGo(runner, SpellStampedeTrample, player, { player });
            Hit(runner, player, SpellStampedeTrample, 2058, SPELL_SCHOOL_MASK_NORMAL);
        }
    }

    void UpdateAntusul(Creature* boss, BossState& state)
    {
        HoldGround(boss, state);
        RunZones(boss, state);
        RunStrikes(state, [boss, &state](Strike const& strike)
        {
            AddZone(boss, state, SpellEscapePoison, strike.pos, 10.0f, 3600000, 1788, SpellEscapeSlow, 1500);
            state.zones.back().tiled = 0.0f;
            TileZone(boss, state.zones.back());
        });
        RunStampedes(boss, state);
        RunPot(boss, state);
        if (!state.once && Ready(boss, state))
        {
            state.once = true;
            BlockEscape(boss, state);
            return;
        }
        float const hp = boss->GetHealthPct();
        if (state.counter < 2 && hp <= (state.counter ? 30.0f : 60.0f))
        {
            ++state.counter;
            CavernStampede(boss, state);
        }
    }

    void UpdateTheka(Creature* boss, BossState& state)
    {
        RunZones(boss, state);
        RunStrikes(state, [boss](Strike const& strike)
        {
            if (Player* target = ObjectAccessor::GetPlayer(*boss, strike.target); target && target->IsAlive())
            {
                SendCastGo(target, SpellScarabBurst, nullptr, { target });
                Hit(boss, target, SpellScarabBurst, 1838, SPELL_SCHOOL_MASK_NORMAL);
            }
        });
        if (state.once || boss->GetHealthPct() > 50.0f || !Ready(boss, state))
            return;
        state.once = true;
        boss->TextEmote("Theka the Martyr calls down a swarm of scarabs!", nullptr, true);
        Channel(boss, state, SpellSwarmOfTheScarab, SpellSwarmOfTheScarab, nullptr, 10000, 1000, false,
            [](Creature* boss, BossState& state, Unit*)
        {
            if (Player* target = RandomOf(PlayersNear(boss)))
            {
                SendCastGo(boss, SpellScarabSwarm, target, { target });
                Strike strike;
                strike.target = target->GetGUID();
                strike.at = Now() + uint32(boss->GetExactDist(target) / 15.0f * 1000.0f);
                state.strikes.push_back(strike);
            }
            return true;
        });
    }

    void PlagueBurst(Creature* theka, Unit* victim)
    {
        BossState* state = StateOf(theka);
        if (!state || !victim->IsInWorld())
            return;
        Position const pos = OnGround(theka, victim->GetPosition());
        std::vector<Player*> players = PlayersNear(theka);
        SendCastGo(theka, SpellPlagueBurst, nullptr, AsUnits(players), &pos);
        for (Player* player : players)
            ShareOrHit(theka, player, SpellPlagueBurst, 1031, 15.0f, SPELL_SCHOOL_MASK_NATURE);
        AddZone(theka, *state, SpellPlaguePool, pos, 5.0f, 30000, 762);
        theka->TextEmote("The fevered plague on " + victim->GetName() + " bursts!", victim, true);
    }

    void UpdateZumrah(Creature* boss, BossState& state)
    {
        if (state.once || boss->GetHealthPct() > 50.0f || !Ready(boss, state))
            return;
        state.once = true;
        std::list<GameObject*> graves;
        boss->GetGameObjectListWithEntryInGrid(graves, GoShallowGrave, 80.0f);
        boss->GetGameObjectListWithEntryInGrid(graves, GoShallowGraveAlt, 80.0f);
        std::vector<Position> spots;
        for (GameObject* grave : graves)
            spots.push_back(grave->GetPosition());
        Acore::Containers::RandomShuffle(spots);
        while (spots.size() < 5)
            spots.push_back(OnGround(boss,
                boss->GetFirstCollisionPosition(frand(10.0f, 20.0f), frand(0.0f, 2.0f * float(M_PI)))));
        spots.resize(5);
        std::vector<Player*> targets = Shuffled(PlayersNear(boss));
        boss->TextEmote("Witch Doctor Zum'rah tears open the graves! The dead hunt their prey!", nullptr, true);
        for (std::size_t i = 0; i < spots.size(); ++i)
        {
            Position const& pos = spots[i];
            SendCastGo(boss, SpellGraveyardEruption, nullptr, {}, &pos);
            Player* target = targets.empty() ? nullptr : targets[i % targets.size()];
            TempSummon* zombie = SummonMinion(boss, state, NpcGraveZombie, pos, 21000, target);
            if (!zombie)
                continue;
            Prepare(boss, zombie);
            zombie->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, true);
            zombie->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, true);
        }
    }

    void UpdateGraveZombie(Creature* zombie, MinionState& minion)
    {
        Creature* boss = OwnerOf(zombie, minion);
        if (!zombie->IsAlive() || !boss || !boss->IsAlive())
        {
            if (zombie->IsAlive())
                zombie->DespawnOrUnsummon();
            minion.done = true;
            return;
        }
        Player* target = ObjectAccessor::GetPlayer(*zombie, minion.target);
        if (!target || !target->IsAlive() || !target->IsInMap(zombie))
        {
            target = RandomOf(PlayersNear(boss));
            if (!target)
                return;
            minion.target = target->GetGUID();
            minion.aura = 0;
        }
        if (!minion.aura)
        {
            minion.aura = 1;
            zombie->GetThreatMgr().ClearAllThreat();
            SendChannelStart(zombie, SpellRedBeam, SpellRedBeam, target, 600000);
        }
        if (zombie->GetVictim() == target)
            return;
        zombie->SetInCombatWith(target);
        zombie->AddThreat(target, 10000000.0f);
        if (zombie->AI())
            zombie->AI()->AttackStart(target);
    }

    void PutridBurst(Creature* zombie)
    {
        Position const pos = zombie->GetPosition();
        std::vector<Player*> players = PlayersNear(zombie);
        SendChannelStop(zombie);
        SendCastGo(zombie, SpellPutridBurst, nullptr, AsUnits(players), &pos);
        for (Player* player : players)
            ShareOrHit(zombie, player, SpellPutridBurst, 1031, 15.0f, SPELL_SCHOOL_MASK_SHADOW);
        zombie->DespawnOrUnsummon(Milliseconds(500));
    }

    uint32 PartnerOf(uint32 entry)
    {
        return entry == NpcUkorz ? NpcRuuzlu : NpcUkorz;
    }

    void UpdateSandfury(Creature* boss, BossState& state)
    {
        if (state.spirited)
        {
            if (boss->GetHealth() > 1)
                boss->SetHealth(1);
            return;
        }
        if (boss->GetEntry() == NpcRuuzlu)
            if (Creature* ukorz = boss->FindNearestCreature(NpcUkorz, 100.0f, true); ukorz
                && !(StateOf(ukorz) && StateOf(ukorz)->spirited))
                return;
        if (!state.first)
            state.first = state.start + 8000;
        if (!Due(state.first))
            return;
        state.first = Now() + 20000;
        Player* target = RandomNonTank(boss);
        if (!target)
            return;
        Position const pos = OnGround(boss, target->GetFirstCollisionPosition(20.0f, frand(0.0f, 2.0f * float(M_PI))));
        TempSummon* vortex = SummonMinion(boss, state, NpcSandVortex, pos, 18000, target);
        if (!vortex)
            return;
        Prepare(boss, vortex);
        vortex->SetReactState(REACT_PASSIVE);
        vortex->SetSpeed(MOVE_RUN, 0.3f, true);
        vortex->SetSpeed(MOVE_WALK, 0.3f, true);
        vortex->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, true);
        vortex->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, true);
        SendCastGo(vortex, SpellSandstormVortex, nullptr, {});
        MinionState& minion = Minions[KeyOf(vortex)];
        minion.endAt = Now() + 10000;
        minion.castAt = Now();
        boss->TextEmote("A sandstorm vortex rises and chases " + target->GetName() + "!", target, true);
    }

    void UpdateSandVortex(Creature* vortex, MinionState& minion)
    {
        Creature* boss = OwnerOf(vortex, minion);
        Player* target = ObjectAccessor::GetPlayer(*vortex, minion.target);
        if (!vortex->IsAlive() || !boss || !boss->IsAlive() || !target || !target->IsAlive() || Now() >= minion.endAt)
        {
            if (vortex->IsAlive())
                vortex->DespawnOrUnsummon();
            minion.done = true;
            return;
        }
        if (vortex->GetExactDist2d(target) <= 3.0f)
        {
            std::vector<Player*> players = PlayersNear(boss);
            SendCastGo(vortex, SpellSandBlast, nullptr, AsUnits(players));
            for (Player* player : players)
            {
                Hit(vortex, player, SpellSandBlast, 2449, SPELL_SCHOOL_MASK_NATURE);
                CastAura(vortex, player, SpellSandChoked, 4000);
            }
            boss->TextEmote("The sandstorm vortex engulfs " + target->GetName() + "!", target, true);
            vortex->DespawnOrUnsummon();
            minion.done = true;
            return;
        }
        if (!Due(minion.castAt))
            return;
        minion.castAt = Now() + 500;
        vortex->GetMotionMaster()->MovePoint(0, target->GetPosition());
    }

    Creature* PartnerAlive(Creature* boss)
    {
        Creature* partner = boss->FindNearestCreature(PartnerOf(boss->GetEntry()), 100.0f, true);
        return partner && partner->IsInCombat() ? partner : nullptr;
    }

    void TribalFury(Creature* boss, uint32& damage)
    {
        BossState* state = StateOf(boss);
        if (!state || damage < boss->GetHealth())
            return;
        if (state->spirited)
        {
            damage = boss->GetHealth() - 1;
            return;
        }
        Creature* partner = PartnerAlive(boss);
        BossState* other = partner ? StateOf(partner) : nullptr;
        if (!partner || (other && other->spirited))
            return;
        damage = boss->GetHealth() - 1;
        state->spirited = true;
        boss->InterruptNonMeleeSpells(false);
        Permanent(boss, boss, SpellGhostVisual);
        CastAura(boss, boss, SpellTribalFury);
        boss->TextEmote(boss->GetName() + " refuses to fall and fights on as a spirit!", nullptr, true);
    }

    void EndTribalFury(Creature* dead, Unit* killer)
    {
        Creature* partner = dead->FindNearestCreature(PartnerOf(dead->GetEntry()), 100.0f, true);
        BossState* state = partner ? StateOf(partner) : nullptr;
        if (!state || !state->spirited)
            return;
        state->spirited = false;
        Unit::Kill(killer ? killer : dead, partner);
        partner->loot.clear();
        partner->RemoveDynamicFlag(UNIT_DYNFLAG_LOOTABLE);
        if (!dead->loot.empty())
            return;
        Player* looter = dead->GetLootRecipient();
        if (!looter)
            return;
        dead->loot.FillLoot(dead->GetCreatureTemplate()->lootid, LootTemplates_Creature, looter, false, false,
            dead->GetLootMode(), dead);
        dead->loot.generateMoneyLoot(dead->GetCreatureTemplate()->mingold, dead->GetCreatureTemplate()->maxgold);
        if (!dead->loot.empty())
            dead->SetDynamicFlag(UNIT_DYNFLAG_LOOTABLE);
    }

    Unit* Controller(Unit* unit)
    {
        for (AuraType type : { SPELL_AURA_MOD_STUN, SPELL_AURA_MOD_FEAR, SPELL_AURA_MOD_CONFUSE, SPELL_AURA_MOD_SILENCE,
            SPELL_AURA_MOD_PACIFY_SILENCE,
                 SPELL_AURA_MOD_CHARM, SPELL_AURA_MOD_POSSESS })
            for (AuraEffect const* effect : unit->GetAuraEffectsByType(type))
                if (Unit* caster = effect->GetCaster())
                    return caster->GetCharmerOrOwnerOrSelf();
        if (unit->HasAuraWithMechanic((1 << MECHANIC_BANISH) | (1 << MECHANIC_SLEEP) | (1 << MECHANIC_POLYMORPH)
            | (1 << MECHANIC_SAPPED) | (1 << MECHANIC_HORROR)))
            return unit;
        return nullptr;
    }

    void UpdateVelratha(Creature* boss, BossState& state)
    {
        if (state.counter >= 2 || boss->GetHealthPct() > (state.counter ? 30.0f : 75.0f) || Busy(state))
            return;
        ++state.counter;
        boss->TextEmote("Hydromancer Velratha calls upon the tides! "
            "Interrupt or control the elementals to destroy them!", nullptr, true);
        SendCastGo(boss, SpellCallOfTheTides, nullptr, {});
        for (float side : { -1.0f, 1.0f })
        {
            Position const pos = OnGround(boss, boss->GetFirstCollisionPosition(6.0f, side * float(M_PI) / 2.0f));
            TempSummon* elemental = SummonObject(boss, state, NpcTidecaller, pos, 1);
            if (!elemental)
                continue;
            Prepare(boss, elemental);
            elemental->SetInCombatWithZone();
            CastAura(elemental, elemental, SpellTidalBarrier);
            Minions[KeyOf(elemental)].castAt = Now() + 1500;
        }
    }

    void UpdateTidecaller(Creature* elemental, MinionState& minion)
    {
        Creature* boss = OwnerOf(elemental, minion);
        if (!elemental->IsAlive() || !boss || !boss->IsAlive())
        {
            if (elemental->IsAlive())
                elemental->DespawnOrUnsummon();
            minion.done = true;
            return;
        }
        if (Unit* credit = Controller(elemental))
        {
            minion.done = true;
            elemental->TextEmote("The tidecaller elemental collapses into water!", nullptr, false);
            if (minion.hitAt)
                SendCastFailed(elemental, SpellTidalFrostboltVolley);
            Unit::Kill(credit, elemental);
            return;
        }
        if (minion.hitAt)
        {
            if (!Due(minion.hitAt))
                return;
            minion.hitAt = 0;
            minion.castAt = Now() + 2000;
            std::vector<Player*> players = PlayersNear(boss);
            SendCastGo(elemental, SpellTidalFrostboltVolley, nullptr, AsUnits(players));
            for (Player* player : players)
                ShareOrHit(elemental, player, SpellTidalFrostboltVolley, 1066, 15.0f, SPELL_SCHOOL_MASK_FROST);
            return;
        }
        if (!Due(minion.castAt))
            return;
        SendCastStart(elemental, SpellTidalFrostboltVolley, nullptr, 2000);
        minion.hitAt = Now() + 2000;
    }

    std::vector<Player*> Targets(Creature* boss, std::size_t count)
    {
        std::vector<Player*> picks = NonTanks(boss, count);
        return picks.empty() ? Pick(boss, count) : picks;
    }

    void ChargeSpot(Creature* boss, BossState& state, Position const& pos, uint32 kind)
    {
        state.chargeFrom = boss->GetPosition();
        state.pendingPos = pos;
        state.charges = kind;
        boss->GetMotionMaster()->MoveCharge(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ());
        state.landAt = Now() + uint32(boss->GetExactDist(&pos) / SPEED_CHARGE * 1000.0f) + 150;
        state.chaseAt = state.landAt;
    }

    bool Landed(BossState& state)
    {
        if (!Due(state.landAt))
            return false;
        state.landAt = 0;
        state.chaseAt = 0;
        return true;
    }

    void RunStrikes(BossState& state, std::function<void(Strike const&)> const& fire)
    {
        for (Strike& strike : state.strikes)
            if (Due(strike.at))
            {
                strike.at = 0;
                fire(strike);
            }
        state.strikes.erase(std::remove_if(state.strikes.begin(), state.strikes.end(),
            [](Strike const& strike) { return !strike.at; }), state.strikes.end());
    }

    void UpdateOmokk(Creature* boss, BossState& state)
    {
        RunZones(boss, state);
        RunStrikes(state, [boss, &state](Strike const& strike)
        {
            for (Player* player : PlayersAround(boss, strike.pos, 6.0f))
                Hit(boss, player, SpellTantrumBoulder, 1031, SPELL_SCHOOL_MASK_NORMAL);
            AddZone(boss, state, SpellShakingGround, strike.pos, 6.0f, 3600000, 1031);
        });
        if (state.markEnd)
        {
            Player* target = ObjectAccessor::GetPlayer(*boss, state.marked);
            if (target && target->IsAlive() && Due(state.markNext))
            {
                state.markNext += 1500;
                Position const pos = OnGround(boss, target->GetPosition());
                SendCastGo(boss, SpellTantrumBoulder, nullptr, {}, &pos);
                Strike strike;
                strike.pos = pos;
                strike.at = Now() + 300 + uint32(boss->GetExactDist(&pos) / 20.0f * 1000.0f);
                state.strikes.push_back(strike);
            }
            if (!target || !target->IsAlive() || Now() >= state.markEnd)
            {
                if (target)
                    target->RemoveAurasDueToSpell(SpellOgresTantrum);
                state.markEnd = 0;
                state.marked.Clear();
            }
        }
        if (!state.first)
            state.first = state.start + 10000;
        if (!Due(state.first) || !Ready(boss, state))
            return;
        state.first = Now() + 30000;
        Player* target = RandomNonTank(boss);
        if (!target)
            return;
        CastAura(boss, target, SpellOgresTantrum, 6000);
        state.marked = target->GetGUID();
        state.markNext = Now() + 1500;
        state.markEnd = Now() + 6100;
        boss->TextEmote("Highlord Omokk throws a tantrum and hurls boulders at " + target->GetName() + "!", target,
            true);
    }

    void CurseEnds(Creature* boss, BossState& state, Player* player)
    {
        Position const pos = OnGround(boss, player->GetPosition());
        AddZone(boss, state, SpellBloodPool, pos, 5.0f, 3600000, 825);
        std::vector<Player*> others;
        for (Player* other : PlayersNear(boss))
            if (other != player)
                others.push_back(other);
        SendCastGo(player, SpellBloodBurst, nullptr, AsUnits(others));
        for (Player* other : others)
            Hit(boss, other, SpellBloodBurst, 947, SPELL_SCHOOL_MASK_SHADOW);
    }

    void UpdateVoshgajin(Creature* boss, BossState& state)
    {
        RunZones(boss, state);
        std::vector<ObjectGuid> ended;
        for (ObjectGuid const& guid : state.afflicted)
        {
            Player* player = ObjectAccessor::GetPlayer(*boss, guid);
            if (!player || !player->IsAlive() || !player->HasAura(SpellCurseOfBlood))
                ended.push_back(guid);
        }
        for (ObjectGuid const& guid : ended)
        {
            state.afflicted.erase(std::remove(state.afflicted.begin(), state.afflicted.end(), guid),
                state.afflicted.end());
            if (Player* player = ObjectAccessor::GetPlayer(*boss, guid); player && player->IsAlive())
                CurseEnds(boss, state, player);
        }
        if (state.afflicted.empty())
            state.afflictNext = 0;
        if (Due(state.afflictNext))
        {
            state.afflictNext += 1000;
            for (ObjectGuid const& guid : state.afflicted)
                if (Player* player = ObjectAccessor::GetPlayer(*boss, guid))
                {
                    std::vector<Player*> around = PlayersAround(boss, player->GetPosition(), 5.0f);
                    SendCastGo(player, SpellBloodPulse, nullptr, AsUnits(around));
                    for (Player* victim : around)
                        Hit(boss, victim, SpellBloodPulse, 659, SPELL_SCHOOL_MASK_SHADOW);
                }
        }
        if (!state.first)
            state.first = state.start + 8000;
        if (!Due(state.first) || !Ready(boss, state))
            return;
        state.first = Now() + 18000;
        for (Player* target : Targets(boss, 2))
        {
            if (std::find(state.afflicted.begin(), state.afflicted.end(), target->GetGUID()) != state.afflicted.end())
                continue;
            if (CastAura(boss, target, SpellCurseOfBlood, 8000))
                state.afflicted.push_back(target->GetGUID());
        }
        if (!state.afflicted.empty() && !state.afflictNext)
            state.afflictNext = Now() + 1000;
        if (!state.afflicted.empty())
            boss->TextEmote("Shadow Hunter Vosh'gajin curses his enemies with blood!", nullptr, true);
    }

    void UpdateVoone(Creature* boss, BossState& state)
    {
        RunZones(boss, state);
        for (auto& rend : state.rends)
        {
            Player* player = ObjectAccessor::GetPlayer(*boss, rend.first);
            if (!player)
                continue;
            if (player->GetHealthPct() < 90.0f)
                rend.second = 1.0f;
            else if (rend.second > 0.0f)
                player->RemoveAurasDueToSpell(SpellRendingWound);
        }
        state.rends.erase(std::remove_if(state.rends.begin(), state.rends.end(),
            [boss](std::pair<ObjectGuid, float> const& rend)
        {
            Player* player = ObjectAccessor::GetPlayer(*boss, rend.first);
            return !player || !player->IsAlive() || !player->HasAura(SpellRendingWound);
        }), state.rends.end());
        if (Due(state.afflictNext))
        {
            state.afflictNext = state.rends.empty() ? 0 : state.afflictNext + 1000;
            for (auto const& rend : state.rends)
                if (Player* player = ObjectAccessor::GetPlayer(*boss, rend.first))
                    Hit(boss, player, SpellRendingWound, 824, SPELL_SCHOOL_MASK_NORMAL);
        }
        if (Landed(state))
        {
            Position const& spot = state.pendingPos;
            float const angle = std::atan2(spot.GetPositionY() - state.chargeFrom.GetPositionY(),
                spot.GetPositionX() - state.chargeFrom.GetPositionX());
            float const length = state.chargeFrom.GetExactDist2d(spot.GetPositionX(), spot.GetPositionY());
            std::vector<Player*> struck = PlayersAround(boss, spot, 5.0f);
            SendCastGo(boss, SpellAxeCharge, nullptr, AsUnits(struck), &spot);
            for (Player* player : struck)
                Hit(boss, player, SpellAxeCharge, 2143, SPELL_SCHOOL_MASK_NORMAL);
            for (Player* player : PlayersNear(boss))
            {
                float const dx = player->GetPositionX() - state.chargeFrom.GetPositionX();
                float const dy = player->GetPositionY() - state.chargeFrom.GetPositionY();
                float const along = dx * std::cos(angle) + dy * std::sin(angle);
                float const across = std::fabs(-dx * std::sin(angle) + dy * std::cos(angle));
                bool const inPath = along >= 0.0f && along <= length && across <= 2.5f;
                if (inPath || player->GetExactDist2d(spot.GetPositionX(), spot.GetPositionY()) <= 5.0f)
                    Knock(player, spot.GetPositionX(), spot.GetPositionY(), 12.0f, 6.0f);
            }
        }
        RunStrikes(state, [boss, &state](Strike const& strike)
        {
            if (Busy(state))
            {
                Strike later = strike;
                later.at = Now() + 500;
                state.pendingStrikes.push_back(later);
                return;
            }
            boss->TextEmote("War Master Voone charges to his axe!", nullptr, true);
            ChargeSpot(boss, state, strike.pos, 1);
        });
        for (Strike const& strike : state.pendingStrikes)
            state.strikes.push_back(strike);
        state.pendingStrikes.clear();
        if (!state.first)
            state.first = state.start + 6000;
        if (!Due(state.first) || !Ready(boss, state))
            return;
        state.first = Now() + 12000;
        Player* target = RandomNonTank(boss);
        if (!target)
            return;
        Position const pos = OnGround(boss, target->GetPosition());
        SendCastGo(boss, SpellRendingThrow, target, { target });
        CastAura(boss, target, SpellRendingWound);
        state.rends.emplace_back(target->GetGUID(), 0.0f);
        if (!state.afflictNext)
            state.afflictNext = Now() + 1000;
        AddZone(boss, state, SpellSpinningAxe, pos, 6.0f, 11000, 676);
        if (TempSummon* swirl = Stalker(boss, state, pos, 11000))
            Apply(swirl, swirl, SpellAxeSwirl, 11000);
        float const yaw = frand(0.0f, 2.0f * float(M_PI));
        float const tilt = 0.75f * float(M_PI);
        boss->SummonGameObject(GoVooneAxe, pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ() + 0.8f, yaw,
            std::cos(yaw / 2.0f) * std::sin(tilt / 2.0f), std::sin(yaw / 2.0f) * std::sin(tilt / 2.0f),
            std::sin(yaw / 2.0f) * std::cos(tilt / 2.0f), std::cos(yaw / 2.0f) * std::cos(tilt / 2.0f), 11);
        Strike strike;
        strike.pos = pos;
        strike.at = Now() + 10000;
        state.strikes.push_back(strike);
        boss->TextEmote("War Master Voone hurls a spinning axe at " + target->GetName() + "!", target, true);
    }

    void UpdateSmolderweb(Creature* boss, BossState& state)
    {
        if (!state.first)
            state.first = state.start + 10000;
        if (!Due(state.first) || !Ready(boss, state))
            return;
        state.first = Now() + 22000;
        Player* target = RandomNonTank(boss);
        if (!target)
            return;
        TempSummon* web = SummonObject(boss, state, NpcAcidWeb, target->GetPosition(), 50000);
        if (!web)
            return;
        Pin(web);
        CastAura(boss, target, SpellCorrosiveWeb, 9500);
        MinionState& minion = Minions[KeyOf(web)];
        minion.target = target->GetGUID();
        minion.aura = SpellCorrosiveWeb;
        minion.castAt = Now() + 1000;
        minion.endAt = Now() + 9000;
        boss->TextEmote(target->GetName() + " is wrapped in acid-soaked silk! Break the web!", target, true);
    }

    void UpdateAcidWeb(Creature* web, MinionState& minion)
    {
        Player* target = ObjectAccessor::GetPlayer(*web, minion.target);
        Creature* boss = OwnerOf(web, minion);
        bool const burst = Now() >= minion.endAt;
        if (burst || !boss || !web->IsAlive() || !target || !target->IsAlive() || !target->HasAura(SpellCorrosiveWeb))
        {
            if (target)
                target->RemoveAurasDueToSpell(SpellCorrosiveWeb);
            if (burst && boss && web->IsAlive() && target && target->IsAlive())
            {
                std::vector<Player*> players = PlayersNear(boss);
                SendCastGo(web, SpellCorrosiveBurst, nullptr, AsUnits(players));
                for (Player* player : players)
                {
                    Hit(boss, player, SpellCorrosiveBurst, 1838, SPELL_SCHOOL_MASK_NATURE);
                    CastAura(boss, player, SpellCorrosiveVenom, 20000);
                }
            }
            if (web->IsAlive())
                web->DespawnOrUnsummon();
            minion.done = true;
            return;
        }
        if (!Due(minion.castAt))
            return;
        minion.castAt += 1000;
        Hit(boss, target, SpellCorrosiveWeb, 742, SPELL_SCHOOL_MASK_NATURE);
    }

    void IncendiaryVolley(Creature* boss, BossState& state)
    {
        boss->InterruptNonMeleeSpells(false);
        boss->TextEmote("Quartermaster Zigris fires volley after volley of burning arrows! Get out of his sight!",
            nullptr, true);
        Channel(boss, state, SpellIncendiaryVolley, SpellIncendiaryVolley, nullptr, 5000, 1000, false,
            [](Creature* boss, BossState& state, Unit*)
        {
            std::vector<Player*> seen;
            for (Player* player : PlayersNear(boss))
                if (boss->IsWithinLOSInMap(player))
                    seen.push_back(player);
            SendCastGo(boss, SpellIncendiaryVolley, nullptr, AsUnits(seen));
            if (Player* player = RandomOf(PlayersNear(boss)))
            {
                Strike strike;
                strike.pos = OnGround(boss,
                    player->GetFirstCollisionPosition(frand(0.0f, 3.0f), frand(0.0f, 2.0f * float(M_PI))));
                strike.at = Now() + 1000;
                strike.kind = SpellIncendiaryArrow;
                state.strikes.push_back(strike);
                if (TempSummon* swirl = Stalker(boss, state, strike.pos, 2500))
                    Apply(swirl, swirl, SpellIncendiaryMark, 2000);
            }
            if (Now() + 1000 < state.channelEnd)
                return true;
            state.quietUntil = Now() + 10000;
            state.first = std::max(state.first, state.quietUntil);
            for (Player* player : seen)
            {
                Hit(boss, player, SpellIncendiaryVolley, 1184, SPELL_SCHOOL_MASK_FIRE);
                if (CastAura(boss, player, SpellIncendiaryBurn, 7000))
                {
                    AddDot(state, player, SpellIncendiaryBurn, 303, 7);
                    state.dots.back().needAura = SpellIncendiaryBurn;
                    state.dots.back().school = SPELL_SCHOOL_MASK_FIRE;
                }
            }
            return true;
        });
    }

    bool InZone(BossState const& state, Position const& pos)
    {
        return std::any_of(state.zones.begin(), state.zones.end(), [&pos](Zone const& zone)
        {
            return zone.pos.GetExactDist2d(pos.GetPositionX(), pos.GetPositionY()) <= zone.radius + 1.0f;
        });
    }

    void AvoidZones(Creature* boss, BossState& state)
    {
        if ((state.dodgeUntil && !Due(state.dodgeUntil)) || (state.quietUntil && !Due(state.quietUntil)))
            return;
        state.dodgeUntil = 0;
        if (Busy(state) || boss->HasUnitState(UNIT_STATE_CASTING) || !InZone(state, boss->GetPosition()))
            return;
        for (float distance : { 4.0f, 7.0f, 10.0f })
            for (uint32 i = 0; i < 8; ++i)
            {
                Position const spot = OnGround(boss,
                    boss->GetFirstCollisionPosition(distance, float(i) * float(M_PI) / 4.0f));
                if (InZone(state, spot))
                    continue;
                boss->GetMotionMaster()->MovePoint(0, spot, FORCED_MOVEMENT_RUN);
                state.dodgeUntil = Now() + 2500;
                return;
            }
    }

    void UpdateZigris(Creature* boss, BossState& state)
    {
        RunZones(boss, state);
        RunDots(boss, state);
        RunStrikes(state, [boss, &state](Strike const& strike)
        {
            if (strike.kind == SpellIncendiaryArrow)
            {
                SendCastGo(boss, SpellIncendiaryArrow, nullptr, {}, &strike.pos);
                Strike land = strike;
                land.kind = SpellIncendiaryPatch;
                land.at = Now() + uint32(boss->GetExactDist2d(strike.pos.GetPositionX(),
                    strike.pos.GetPositionY()) / 40.0f * 1000.0f);
                state.pendingStrikes.push_back(land);
                return;
            }
            AddZone(boss, state, SpellIncendiaryPatch, strike.pos, 3.0f, 3600000, 834);
        });
        for (Strike const& strike : state.pendingStrikes)
            state.strikes.push_back(strike);
        state.pendingStrikes.clear();
        AvoidZones(boss, state);
        float const hp = boss->GetHealthPct();
        if (state.quietUntil && !Due(state.quietUntil))
        {
            Unit* victim = boss->GetVictim();
            if (victim && !Busy(state)
                && boss->GetMotionMaster()->GetCurrentMovementGeneratorType() != CHASE_MOTION_TYPE)
            {
                Release(boss, state);
                boss->SetCombatMovement(true);
                boss->GetMotionMaster()->MoveChase(victim);
            }
            return;
        }
        if (state.counter < 2 && hp <= (state.counter ? 33.0f : 66.0f) && Ready(boss, state))
        {
            ++state.counter;
            IncendiaryVolley(boss, state);
            return;
        }
        if (!state.first)
            state.first = state.start + 8000;
        if (!Due(state.first) || !Ready(boss, state))
            return;
        state.first = Now() + 20000;
        Player* target = RandomNonTank(boss);
        if (!target)
            return;
        CastAura(boss, target, SpellWeightedNet, 6000);
        state.marked = target->GetGUID();
        state.focus = target->GetGUID();
        boss->SetGuidValue(UNIT_FIELD_CHANNEL_OBJECT, target->GetGUID());
        boss->SetUInt32Value(UNIT_CHANNEL_SPELL, SpellRedBeam);
        boss->TextEmote("Quartermaster Zigris nets " + target->GetName() + " and takes aim! Block the shot!", target,
            true);
        Begin(boss, state, SpellPiercingShot, target, 5000, true, false,
            [](Creature* boss, BossState& state, Unit* target)
        {
            SendChannelStop(boss);
            state.marked.Clear();
            if (!target || !target->IsAlive())
                return;
            target->RemoveAurasDueToSpell(SpellWeightedNet);
            float const angle = boss->GetAngle(target);
            float const length = boss->GetExactDist2d(target);
            Player* blocker = nullptr;
            for (Player* player : PlayersNear(boss))
                if (player != target && InLine(boss, player, angle, length, 1.5f))
                {
                    blocker = player;
                    break;
                }
            if (blocker)
            {
                SendCastGo(boss, SpellPiercingShot, blocker, { blocker });
                Hit(boss, blocker, SpellPiercingShot, 3047, SPELL_SCHOOL_MASK_NORMAL);
                boss->TextEmote(blocker->GetName() + " blocks the shot!", blocker, true);
                return;
            }
            SendCastGo(boss, SpellPiercingShot, target, { target });
            SendCastGo(target, SpellNetExplosion, nullptr, { target });
            Hit(boss, target, SpellNetExplosion, 29199, SPELL_SCHOOL_MASK_FIRE);
        });
    }

    void UpdateWyrmthalak(Creature* boss, BossState& state)
    {
        if (Landed(state))
        {
            std::vector<Player*> soakers = PlayersAround(boss, state.pendingPos, 5.0f);
            SendCastGo(boss, SpellExecutionImpact, nullptr, AsUnits(soakers), &state.pendingPos);
            if (!soakers.empty())
            {
                uint32 const share = 10199 / uint32(soakers.size());
                for (Player* player : soakers)
                    Hit(boss, player, SpellExecutionImpact, share, SPELL_SCHOOL_MASK_NORMAL);
            }
        }
        if (state.tetherEnd)
        {
            Player* a = ObjectAccessor::GetPlayer(*boss, state.tetherA);
            Player* b = ObjectAccessor::GetPlayer(*boss, state.tetherB);
            bool const intact = a && b && a->IsAlive() && b->IsAlive() && a->HasAura(SpellSearingBrand)
                && b->HasAura(SpellSearingBrand);
            if (intact && a->GetExactDist(b) <= 2.5f)
            {
                std::vector<Player*> others;
                for (Player* player : PlayersNear(boss))
                    if (player != a && player != b)
                        others.push_back(player);
                SendCastGo(a, SpellBrandExplosion, nullptr, AsUnits(others));
                for (Player* player : others)
                    Hit(boss, player, SpellBrandExplosion, 1031, SPELL_SCHOOL_MASK_FIRE);
            }
            if (!intact || a->GetExactDist(b) <= 2.5f)
            {
                for (Player* player : { a, b })
                    if (player)
                    {
                        player->RemoveAurasDueToSpell(SpellSearingBrand);
                        player->RemoveAurasDueToSpell(SpellBrandMark);
                    }
                state.tetherEnd = 0;
                state.tetherA.Clear();
                state.tetherB.Clear();
            }
            else if (Due(state.tetherNext))
            {
                state.tetherNext += 1000;
                Hit(boss, a, SpellSearingBrand, 718, SPELL_SCHOOL_MASK_FIRE);
                Hit(boss, b, SpellSearingBrand, 718, SPELL_SCHOOL_MASK_FIRE);
            }
        }
        if (!state.second)
            state.second = state.start + 15000;
        if (Due(state.second) && Ready(boss, state))
        {
            state.second = Now() + 60000;
            if (Player* target = RandomNonTank(boss))
            {
                Position const pos = OnGround(boss, target->GetPosition());
                CastAura(boss, target, SpellCower, 4000);
                if (Creature* ring = boss->SummonCreature(NpcSoakRing, pos, TEMPSUMMON_TIMED_DESPAWN, 4600))
                {
                    ring->SetDisplayId(DisplaySoakRing);
                    ring->SetObjectScale(5.0f / 4.2f);
                    Apply(ring, ring, SpellSoakMarkerRed, 4600);
                }
                state.pendingPos = pos;
                boss->TextEmote("Overlord Wyrmthalak prepares to execute " + target->GetName() + "! Share the impact!",
                    target, true);
                Begin(boss, state, SpellWarlordsExecution, nullptr, 4000, true, false,
                    [](Creature* boss, BossState& state, Unit*)
                {
                    ChargeSpot(boss, state, state.pendingPos, 2);
                }, &pos);
                return;
            }
        }
        if (!state.first)
            state.first = state.start + 8000;
        if (state.tetherEnd || !Due(state.first) || !Ready(boss, state))
            return;
        state.first = Now() + 25000;
        std::vector<Player*> picks = Targets(boss, 2);
        if (picks.size() < 2)
            return;
        for (Player* player : picks)
        {
            CastAura(boss, player, SpellSearingBrand);
            CastAura(boss, player, SpellBrandMark);
        }
        state.tetherA = picks[0]->GetGUID();
        state.tetherB = picks[1]->GetGUID();
        state.tetherEnd = Now() + 600000;
        state.tetherNext = Now() + 1000;
        boss->TextEmote(picks[0]->GetName() + " and " + picks[1]->GetName()
            + " are branded! Touch each other to end it!", nullptr, true);
    }

    void UpdateGerstahn(Creature* boss, BossState& state)
    {
        if (Due(state.markEnd))
        {
            state.markEnd = 0;
            Player* target = ObjectAccessor::GetPlayer(*boss, state.marked);
            state.marked.Clear();
            if (target && target->IsAlive())
            {
                target->RemoveAurasDueToSpell(SpellPsychicBrand);
                target->RemoveAurasDueToSpell(SpellPsychicBrandMark);
                std::vector<Player*> nearby = PlayersAround(boss, target->GetPosition(), 8.0f);
                SendCastGo(target, SpellPsychicDetonation, nullptr, AsUnits(nearby));
                for (Player* player : nearby)
                {
                    Hit(boss, player, SpellPsychicDetonation, 2058, SPELL_SCHOOL_MASK_SHADOW);
                    CastAura(boss, player, SpellPsychicTerror, 3000);
                }
            }
        }
        if (!state.second)
            state.second = state.start + 12000;
        if (Due(state.second) && Ready(boss, state))
        {
            state.second = Now() + 28000;
            if (Unit* tank = boss->GetVictim())
            {
                boss->TextEmote("High Interrogator Gerstahn tortures " + tank->GetName()
                    + " with shadow! Stay away from the tank!", tank, true);
                Channel(boss, state, SpellAgonizingTorment, SpellAgonizingTorment, tank, 4000, 2000, false,
                    [](Creature* boss, BossState&, Unit* tank)
                {
                    if (!tank || !tank->IsAlive())
                        return false;
                    std::vector<Player*> nearby = PlayersAround(boss, tank->GetPosition(), 8.0f);
                    SendCastGo(boss, SpellTormentPulse, tank, AsUnits(nearby));
                    for (Player* player : nearby)
                        Hit(boss, player, SpellTormentPulse, 1534, SPELL_SCHOOL_MASK_SHADOW);
                    return true;
                });
                return;
            }
        }
        if (!state.first)
            state.first = state.start + 6000;
        if (state.markEnd || !Due(state.first) || !Ready(boss, state))
            return;
        state.first = Now() + 18000;
        Player* target = RandomNonTank(boss);
        if (!target)
            return;
        CastAura(boss, target, SpellPsychicBrand, 4000);
        CastAura(boss, target, SpellPsychicBrandMark, 4000);
        state.marked = target->GetGUID();
        state.markEnd = Now() + 4000;
        boss->TextEmote(target->GetName() + " is marked with a psychic brand! Move away from your allies!", target,
            true);
    }

    void UpdateRoccor(Creature* boss, BossState& state)
    {
        if (!state.first)
            state.first = state.start + 10000;
        if (!Due(state.first) || !Ready(boss, state))
            return;
        state.first = Now() + 19000;
        SendCastGo(boss, SpellCrystallineSpires, nullptr, {});
        for (float side : { -1.0f, 1.0f })
        {
            Position const pos = OnGround(boss, boss->GetFirstCollisionPosition(5.0f, side * float(M_PI) / 2.0f));
            TempSummon* crystal = SummonObject(boss, state, NpcMagmaCrystal, pos, 24000);
            if (!crystal)
                continue;
            Prepare(boss, crystal);
            Pin(crystal);
            MinionState& minion = Minions[KeyOf(crystal)];
            minion.castAt = Now() + 300;
            minion.endAt = Now() + 10300;
        }
        boss->TextEmote("Lord Roccor raises unstable magma crystals! Destroy them before they explode!", nullptr, true);
    }

    void UpdateMagmaCrystal(Creature* crystal, MinionState& minion)
    {
        Creature* boss = OwnerOf(crystal, minion);
        if (!boss || !boss->IsAlive() || !crystal->IsAlive())
        {
            if (crystal->IsAlive())
                crystal->DespawnOrUnsummon();
            minion.done = true;
            return;
        }
        if (Due(minion.castAt))
        {
            minion.castAt = 0;
            SendCastStart(crystal, SpellLiquify, nullptr, 10000);
        }
        if (!Due(minion.endAt))
            return;
        std::vector<Player*> players = PlayersNear(boss);
        SendCastGo(crystal, SpellCrystalEruption, nullptr, AsUnits(players));
        for (Player* player : players)
            SpreadOrHit(boss, player, SpellCrystalEruption, 3928, SPELL_SCHOOL_MASK_FIRE);
        crystal->DespawnOrUnsummon();
        minion.done = true;
    }

    void UpdateGrebmar(Creature* boss, BossState& state)
    {
        RunStrikes(state, [boss, &state](Strike const& strike)
        {
            Player* target = ObjectAccessor::GetPlayer(*boss, strike.target);
            if (target && target->IsAlive())
                Hit(boss, target, SpellPackFrenzy, 1534 * (100 + 10 * state.counter) / 100, SPELL_SCHOOL_MASK_NORMAL);
        });
        if (Due(state.markEnd))
        {
            state.markEnd = 0;
            for (ObjectGuid const& guid : state.afflicted)
                if (Player* player = ObjectAccessor::GetPlayer(*boss, guid))
                    player->RemoveAurasDueToSpell(SpellBloodhoundsScent);
            state.afflicted.clear();
        }
        if (!state.first)
            state.first = state.start + 8000;
        if (!Due(state.first) || !Ready(boss, state))
            return;
        state.first = Now() + 20000;
        std::vector<Player*> picks = NonTanks(boss, 2);
        if (picks.empty())
            return;
        if (picks.size() == 1)
            picks.push_back(picks.front());
        for (Player* target : picks)
            if (CastAura(boss, target, SpellBloodhoundsScent, 6000))
                state.afflicted.push_back(target->GetGUID());
        state.markEnd = Now() + 6000;
        float side = -1.0f;
        for (Player* target : picks)
        {
            Position const pos = OnGround(boss, boss->GetFirstCollisionPosition(4.0f, side * float(M_PI) / 2.0f));
            side = -side;
            TempSummon* hound = SummonMinion(boss, state, NpcBloodhound, pos, 21000, target);
            if (!hound)
                continue;
            Prepare(boss, hound);
            hound->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_ATTACK_ME, true);
            hound->ApplySpellImmune(0, IMMUNITY_STATE, SPELL_AURA_MOD_TAUNT, true);
            hound->SetInCombatWith(target);
            hound->AddThreat(target, 10000000.0f);
            if (hound->AI())
                hound->AI()->AttackStart(target);
            hound->GetMotionMaster()->MoveCharge(target->GetPositionX(), target->GetPositionY(),
                target->GetPositionZ());
            Minions[KeyOf(hound)].castAt = Now() + 1000;
        }
        if (picks.front() == picks.back())
            boss->TextEmote("Houndmaster Grebmar sets his bloodhounds on " + picks.front()->GetName() + "!",
                picks.front(), true);
        else
            boss->TextEmote("Houndmaster Grebmar sets his bloodhounds on " + picks.front()->GetName() + " and "
                + picks.back()->GetName() + "!", nullptr, true);
    }

    void PackFrenzy(Creature* hound)
    {
        auto minion = Minions.find(KeyOf(hound));
        if (minion == Minions.end())
            return;
        Creature* boss = OwnerOf(hound, minion->second);
        BossState* state = boss && boss->IsAlive() ? StateOf(boss) : nullptr;
        if (!state)
            return;
        ++state->counter;
        Player* target = RandomOf(PlayersNear(boss));
        if (!target)
            return;
        SendCastGo(boss, SpellPackFrenzy, target, { target });
        Strike strike;
        strike.target = target->GetGUID();
        strike.at = Now() + uint32(boss->GetExactDist(target) / 40.0f * 1000.0f);
        state->strikes.push_back(strike);
        boss->TextEmote("Houndmaster Grebmar avenges his hound!", nullptr, true);
    }

    bool IsRingChampion(uint32 entry)
    {
        return entry == NpcGorosh || entry == NpcGrizzle || entry == NpcEviscerator || entry == NpcOkthor
            || entry == NpcAnubshiah || entry == NpcHedrum || entry == NpcTheldren;
    }

    constexpr uint32 RingEntries[] = { 8925, 8926, 8927, 8928, 8932, 8933, NpcGorosh, NpcGrizzle, NpcEviscerator,
        NpcOkthor, NpcAnubshiah, NpcHedrum,
        NpcTheldren, 16049, 16050, 16051, 16052, 16053, 16054, 16055, 16058 };

    void EndChallenge(Creature* grimstone, BossState& state)
    {
        Player* target = state.marked ? ObjectAccessor::GetPlayer(*grimstone, state.marked) : nullptr;
        for (ObjectGuid const& guid : state.afflicted)
            if (Creature* fighter = ObjectAccessor::GetCreature(*grimstone, guid); fighter && fighter->IsAlive()
                && target)
                Unfixate(fighter, target);
        if (target)
            for (uint32 spell : { SpellChampionsChallenge, SpellChallengeMark })
                target->RemoveAurasDueToSpell(spell);
        state.marked.Clear();
        state.markEnd = 0;
    }

    void ResetRing(Creature* grimstone, BossState& state)
    {
        EndChallenge(grimstone, state);
        Cleanup(grimstone, state);
        state = BossState();
    }

    void UpdateRing(Creature* grimstone, BossState& state)
    {
        if (!state.chaseCheck || Due(state.chaseCheck))
        {
            state.chaseCheck = Now() + 1000;
            state.afflicted.clear();
            state.focus.Clear();
            for (uint32 entry : RingEntries)
            {
                std::list<Creature*> found;
                grimstone->GetCreatureListWithEntryInGrid(found, entry, 150.0f);
                for (Creature* creature : found)
                    if (creature->IsAlive() && creature->IsInCombat())
                    {
                        state.afflicted.push_back(creature->GetGUID());
                        if (IsRingChampion(entry))
                            state.focus = creature->GetGUID();
                    }
            }
            if (state.afflicted.empty())
            {
                if (state.start)
                    ResetRing(grimstone, state);
                return;
            }
            if (!state.start)
                state.start = Now();
        }
        if (!state.start || state.afflicted.empty())
            return;
        Creature* source = ObjectAccessor::GetCreature(*grimstone, state.focus ? state.focus : state.afflicted.front());
        if (!source || !source->IsAlive())
        {
            state.chaseCheck = Now();
            return;
        }
        RunZones(grimstone, state);
        if (Due(state.stackNext) || !state.stackNext)
        {
            state.stackNext = Now() + 1000;
            for (Zone const& zone : state.zones)
                for (Player* player : PlayersAround(grimstone, zone.pos, zone.radius))
                    Hit(source, player, SpellArenaFire, 591, SPELL_SCHOOL_MASK_FIRE);
            if (state.once)
                if (Player* victim = RandomOf(PlayersNear(grimstone, 150.0f)))
                {
                    SendCastGo(grimstone, SpellUnderdog, victim, { victim });
                    Hit(source, victim, SpellUnderdog, 543, SPELL_SCHOOL_MASK_NORMAL);
                }
        }
        RunStrikes(state, [grimstone, &state](Strike const& strike)
        {
            AddZone(grimstone, state, SpellArenaFire, strike.pos, 5.0f, 20000, 0);
        });
        if (!state.once && state.focus && source->GetHealthPct() <= 50.0f)
        {
            state.once = true;
            grimstone->TextEmote("The crowd turns on the challengers! Rocks and rotten tomatoes rain into the arena!",
                nullptr, true);
        }
        if (state.markEnd && Due(state.markEnd))
            EndChallenge(grimstone, state);
        if (!state.first)
            state.first = Now() + 12000;
        if (Due(state.first))
        {
            state.first = Now() + 12000;
            if (Player* target = RandomOf(PlayersNear(grimstone, 150.0f)))
            {
                Position const pos = OnGround(grimstone, target->GetPosition());
                SendCastGo(grimstone, SpellCrowdTorch, nullptr, {}, &pos);
                Strike strike;
                strike.pos = pos;
                strike.at = Now() + uint32(grimstone->GetExactDist(&pos) / 20.0f * 1000.0f);
                state.strikes.push_back(strike);
            }
        }
        if (!state.second)
            state.second = Now() + 15000;
        if (state.markEnd || !Due(state.second))
            return;
        state.second = Now() + 20000;
        Player* target = RandomNonTank(source);
        if (!target)
            return;
        CastAura(source, target, SpellChallengeStun, 1000);
        CastAura(source, target, SpellChampionsChallenge, 5000);
        CastAura(source, target, SpellChallengeMark, 5000);
        state.marked = target->GetGUID();
        state.markEnd = Now() + 5000;
        for (ObjectGuid const& guid : state.afflicted)
            if (Creature* fighter = ObjectAccessor::GetCreature(*grimstone, guid); fighter && fighter->IsAlive())
            {
                Fixate(fighter, target);
                Slow(source, fighter, 20, 5000);
            }
        grimstone->TextEmote("The spotlight falls on " + target->GetName() + "! The whole arena hunts the champion!",
            target, true);
    }

    void UpdateLoregrain(Creature* boss, BossState& state)
    {
        if (Due(state.markEnd))
        {
            state.markEnd = 0;
            Player* target = ObjectAccessor::GetPlayer(*boss, state.marked);
            state.marked.Clear();
            if (target && target->IsAlive() && target->HasAura(SpellBackdraft))
            {
                target->RemoveAurasDueToSpell(SpellBackdraft);
                if (target->IsNonMeleeSpellCast(false))
                {
                    std::vector<Player*> players = PlayersNear(boss);
                    SendCastGo(target, SpellBackdraftNova, nullptr, AsUnits(players));
                    for (Player* player : players)
                        Hit(boss, player, SpellBackdraftNova, 2548, SPELL_SCHOOL_MASK_FIRE);
                    CastAura(boss, target, SpellBackdraftStun, 3000);
                }
            }
        }
        if (!state.second)
            state.second = state.start + 12000;
        if (!state.markEnd && Due(state.second) && Ready(boss, state))
        {
            state.second = Now() + 25000;
            if (Player* healer = Healer(boss))
            {
                CastAura(boss, healer, SpellBackdraft, 5200);
                state.marked = healer->GetGUID();
                state.markEnd = Now() + 5000;
                boss->TextEmote(healer->GetName() + " is afflicted with Backdraft! Do not be casting when it expires!",
                    healer, true);
                return;
            }
        }
        if (!state.first)
            state.first = state.start + 8000;
        if (!Due(state.first) || !Ready(boss, state))
            return;
        state.first = Now() + 20000;
        if (Player* target = RandomNonTank(boss))
        {
            CastAura(boss, target, SpellCauterizingBrand, 30000);
            boss->TextEmote(target->GetName() + " is seared by a cauterizing brand!", target, true);
        }
    }

    void BrandRupture(Unit* loregrain, Unit* victim, int32 remaining)
    {
        Creature* boss = loregrain->ToCreature();
        if (!boss || remaining <= 0)
            return;
        std::vector<Player*> players = PlayersNear(boss);
        SendCastGo(victim, SpellBrandRupture, nullptr, AsUnits(players));
        for (Player* player : players)
            Hit(boss, player, SpellBrandRupture, uint32(remaining), SPELL_SCHOOL_MASK_FIRE);
    }

    void UpdateVerek(Creature* boss, BossState& state)
    {
        if (!state.first)
            state.first = state.start + 6000;
        if (!Due(state.first) || !Ready(boss, state))
            return;
        state.first = Now() + 16000;
        Player* target = RandomOf(PlayersNear(boss, 40.0f));
        if (!target)
            return;
        float const angle = boss->GetAngle(target);
        boss->TextEmote("Verek turns to " + target->GetName() + " and breathes shadowflame!", target, true);
        Channel(boss, state, SpellShadowflameBreath, SpellShadowflameBreath, nullptr, 3000, 1000, false,
            [angle](Creature* boss, BossState&, Unit*)
        {
            boss->SetTarget(ObjectGuid::Empty);
            boss->SetFacingTo(angle);
            std::vector<Player*> burned;
            for (Player* player : PlayersNear(boss, 30.0f))
                if (InCone(boss, player, angle, 20.0f, float(M_PI) / 6.0f))
                    burned.push_back(player);
            SendCastGo(boss, SpellShadowflameBreath, nullptr, AsUnits(burned));
            for (Player* player : burned)
                Hit(boss, player, SpellShadowflameBreath, 762, SPELL_SCHOOL_MASK_SHADOW);
            return true;
        });
        if (Unit* victim = boss->GetVictim())
            state.focus = victim->GetGUID();
        boss->SetTarget(ObjectGuid::Empty);
        boss->SetFacingTo(angle);
    }

    void UpdateStilgiss(Creature* boss, BossState& state)
    {
        if (!state.first)
            state.first = state.start + 15000;
        if (!Due(state.first) || !Ready(boss, state))
            return;
        state.first = Now() + 30000;
        boss->TextEmote("Warder Stilgiss gathers icy cold! Stop casting before it lands!", nullptr, true);
        CastAura(boss, boss, SpellIceboundWard, 4000);
        Begin(boss, state, SpellIceCold, nullptr, 4000, true, false, [](Creature* boss, BossState&, Unit*)
        {
            boss->RemoveAurasDueToSpell(SpellIceboundWard);
            std::vector<Player*> players = PlayersNear(boss);
            SendCastGo(boss, SpellIceCold, nullptr, AsUnits(players));
            for (Player* player : players)
            {
                bool const casting = player->IsNonMeleeSpellCast(false);
                ShareOrHit(boss, player, SpellIceCold, casting ? 2400 : 1200, casting ? 45.0f : 20.0f,
                    SPELL_SCHOOL_MASK_FROST);
                if (casting)
                {
                    player->InterruptNonMeleeSpells(false);
                    CastAura(boss, player, SpellFrozen, 5000);
                }
            }
        });
    }

    void UpdateIncendius(Creature* boss, BossState& state)
    {
        if (!state.first)
            state.first = state.start + 8000;
        if (!Due(state.first) || !Ready(boss, state))
            return;
        state.first = Now() + 30000;
        Player* target = RandomNonTank(boss);
        if (!target)
            return;
        TempSummon* shell = SummonObject(boss, state, NpcMagmaShell, target->GetPosition(), 35000);
        if (!shell)
            return;
        Prepare(boss, shell);
        Pin(shell);
        CastAura(boss, shell, SpellMagmaShellGlow);
        CastAura(boss, target, SpellMagmaBubble);
        MinionState& minion = Minions[KeyOf(shell)];
        minion.target = target->GetGUID();
        minion.aura = SpellMagmaBubble;
        minion.castAt = Now() + 1000;
        boss->TextEmote(target->GetName() + " is trapped in a magma bubble! Break the shell!", target, true);
    }

    void UpdateMagmaShell(Creature* shell, MinionState& minion)
    {
        Player* target = ObjectAccessor::GetPlayer(*shell, minion.target);
        Creature* boss = OwnerOf(shell, minion);
        if (!boss || !boss->IsAlive() || !shell->IsAlive() || !target || !target->IsAlive())
        {
            if (target)
                target->RemoveAurasDueToSpell(SpellMagmaBubble);
            if (boss && boss->IsAlive() && !shell->IsAlive())
            {
                std::vector<Player*> players = PlayersNear(boss);
                SendCastGo(shell, SpellMagmaShellBurst, nullptr, AsUnits(players));
                for (Player* player : players)
                    Hit(boss, player, SpellMagmaShellBurst, 1184, SPELL_SCHOOL_MASK_FIRE);
            }
            if (shell->IsAlive())
                shell->DespawnOrUnsummon();
            minion.done = true;
            return;
        }
        if (!target->HasAura(SpellMagmaBubble))
            CastAura(boss, target, SpellMagmaBubble);
        if (!Due(minion.castAt))
            return;
        minion.castAt += 1000;
        std::vector<Player*> around;
        for (Player* player : PlayersAround(boss, shell->GetPosition(), 8.0f))
            if (player != target)
                around.push_back(player);
        SendCastGo(shell, SpellShellHeat, nullptr, AsUnits(around));
        for (Player* player : around)
            Hit(boss, player, SpellShellHeat, 511, SPELL_SCHOOL_MASK_FIRE);
    }

    void UpdateBaelgar(Creature* boss, BossState& state)
    {
        if (!state.first)
            state.first = state.start + 10000;
        if (!Due(state.first) || !Ready(boss, state))
            return;
        state.first = Now() + 20000;
        boss->TextEmote("Bael'Gar unleashes a seismic roar! Share the damage!", nullptr, true);
        CastAura(boss, boss, SpellSoakMarkerRedLarge, 3000);
        Channel(boss, state, SpellSeismicRoar, SpellSeismicRoar, nullptr, 3000, 1000, false,
            [](Creature* boss, BossState&, Unit*)
        {
            std::vector<Player*> nearby = PlayersAround(boss, boss->GetPosition(), 10.0f + boss->GetCombatReach());
            SendCastGo(boss, SpellSeismicShock, nullptr, AsUnits(nearby));
            if (!nearby.empty())
                for (Player* player : nearby)
                    Hit(boss, player, SpellSeismicShock, 6861 / 3 / uint32(nearby.size()), SPELL_SCHOOL_MASK_NORMAL);
            return true;
        });
    }

    void TacticalMortar(Creature* boss, BossState& state)
    {
        for (Player* player : Pick(boss, 3))
        {
            Position const pos = OnGround(boss, player->GetPosition());
            DynamicObject* dyn = new DynamicObject();
            if (dyn->CreateDynamicObject(boss->GetMap()->GenerateLowGuid<HighGuid::DynamicObject>(), boss,
                SpellMortarMark, pos, 4.0f, DYNAMIC_OBJECT_AREA_SPELL))
            {
                dyn->SetDuration(4500);
                Arm(dyn, boss, SpellMortarMark, 4500);
            }
            else
                delete dyn;
            Strike strike;
            strike.pos = pos;
            strike.at = Now() + 3000;
            state.strikes.push_back(strike);
        }
        boss->TextEmote("General Angerforge calls for a mortar barrage! Get out of the marked spots!", nullptr, true);
    }

    void UpdateAngerforge(Creature* boss, BossState& state)
    {
        RunStrikes(state, [boss, &state](Strike const& strike)
        {
            if (!strike.kind)
            {
                SendCastGo(boss, SpellMortarShell, nullptr, {}, &strike.pos);
                Strike impact = strike;
                impact.kind = 1;
                impact.at = Now() + 1000;
                state.pendingStrikes.push_back(impact);
                return;
            }
            for (Player* player : PlayersAround(boss, strike.pos, 4.0f))
                Hit(boss, player, SpellMortarShell, 6176, SPELL_SCHOOL_MASK_FIRE);
        });
        for (Strike const& strike : state.pendingStrikes)
            state.strikes.push_back(strike);
        state.pendingStrikes.clear();
        if (!state.first)
            state.first = state.start + 15000;
        if (!Due(state.first) || !Ready(boss, state))
            return;
        state.first = Now() + 35000;
        std::vector<Player*> players = PlayersNear(boss, 60.0f);
        if (players.empty())
            return;
        float const facing = boss->GetOrientation();
        float const count = float(players.size());
        std::sort(players.begin(), players.end(), [](Player* a, Player* b) { return a->GetGUID() < b->GetGUID(); });
        for (std::size_t i = 0; i < players.size(); ++i)
        {
            float const offset = (float(i) - (count - 1.0f) / 2.0f) * 2.5f;
            Position const pos = OnGround(boss,
                boss->GetFirstCollisionPosition(std::hypot(5.0f, offset), std::atan2(offset, 5.0f)));
            players[i]->NearTeleportTo(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ() + 0.5f,
                facing + float(M_PI));
            CastAura(boss, players[i], SpellLineStun, 3000);
        }
        Player* middle = players[players.size() / 2];
        boss->Yell("Stand yer ground, everyone! We've got company comin'! Hahaha!", LANG_UNIVERSAL);
        boss->SetFacingToObject(middle);
        boss->HandleEmoteCommand(EMOTE_ONESHOT_POINT);
        boss->TextEmote("General Angerforge drags everyone into line! Hold the line!", nullptr, true);
        Begin(boss, state, SpellHoldTheLine, nullptr, 3000, true, false, [](Creature* boss, BossState& state, Unit*)
        {
            std::vector<Player*> players = PlayersNear(boss, 60.0f);
            SendCastGo(boss, SpellHoldTheLine, nullptr, AsUnits(players));
            for (Player* player : players)
            {
                ShareOrHit(boss, player, SpellHoldTheLine, 2058, 35.0f, SPELL_SCHOOL_MASK_NORMAL);
                CastAura(boss, player, SpellLineSlow, 8000);
            }
            TacticalMortar(boss, state);
        });
    }

    void EndPolarity(Creature* boss, BossState& state)
    {
        for (ObjectGuid const& guid : state.afflicted)
            if (Player* player = ObjectAccessor::GetPlayer(*boss, guid))
                for (uint32 spell : { SpellPositiveCharge, SpellPositiveIcon, SpellNegativeCharge, SpellNegativeIcon })
                    player->RemoveAurasDueToSpell(spell);
        state.afflicted.clear();
        state.markEnd = 0;
    }

    constexpr uint32 ArgelmachInitData = 31;
    constexpr uint32 ArgelmachAddsData = 32;

    void PolarityBlast(Creature* boss, BossState& state)
    {
        std::vector<Player*> positive;
        std::vector<Player*> negative;
        for (std::size_t i = 0; i < state.afflicted.size(); ++i)
            if (Player* player = ObjectAccessor::GetPlayer(*boss, state.afflicted[i]); player && player->IsAlive())
                (i % 2 == 0 ? positive : negative).push_back(player);
        EndPolarity(boss, state);
        auto blast = [boss](std::vector<Player*> const& charged, std::vector<Player*> const& opposite, uint32 nova)
        {
            for (Player* source : charged)
            {
                std::vector<Player*> hit;
                for (Player* other : opposite)
                    if (other->IsAlive() && source->GetExactDist2d(other) <= 8.0f)
                        hit.push_back(other);
                SendCastGo(source, nova, nullptr, AsUnits(hit));
                for (Player* player : hit)
                    Hit(boss, player, SpellPolarityBlast, 2911, SPELL_SCHOOL_MASK_NATURE);
            }
        };
        blast(positive, negative, SpellPolarityNovaPositive);
        blast(negative, positive, SpellPolarityNovaNegative);
    }

    void UpdateArgelmach(Creature* boss, BossState& state)
    {
        if (!state.golemsCalled)
        {
            state.golemsCalled = true;
            InstanceScript* instance = boss->GetInstanceScript();
            if (instance && boss->GetReactState() == REACT_PASSIVE && boss->AI())
            {
                boss->AI()->SetData(ArgelmachInitData, DONE);
                boss->StopMoving();
                boss->GetMotionMaster()->Clear();
                instance->SetData(ArgelmachAddsData, IN_PROGRESS);
            }
        }
        if (state.markEnd)
        {
            if (state.afflictNext && Due(state.afflictNext) && !Busy(state))
            {
                state.afflictNext = 0;
                boss->InterruptNonMeleeSpells(false);
                uint32 const left = state.markEnd > Now() ? state.markEnd - Now() : 0;
                boss->TextEmote("Golem Lord Argelmach unleashes Polarity Blast!", nullptr, true);
                Begin(boss, state, SpellPolarityBlast, nullptr, std::max<uint32>(left, 500), true, false,
                    [](Creature* boss, BossState& state, Unit*)
                {
                    PolarityBlast(boss, state);
                });
            }
            else if (Due(state.markEnd) && !state.castEnd)
                PolarityBlast(boss, state);
            return;
        }
        if (!state.first)
            state.first = state.start + 10000;
        if (!Due(state.first) || !Ready(boss, state))
            return;
        state.first = Now() + 24000;
        std::vector<Player*> picks = NonTanks(boss, 4);
        if (picks.size() < 2)
            return;
        for (std::size_t i = 0; i < picks.size(); ++i)
        {
            bool const plus = i % 2 == 0;
            CastAura(boss, picks[i], plus ? SpellPositiveCharge : SpellNegativeCharge, 8000);
            CastAura(boss, picks[i], plus ? SpellPositiveIcon : SpellNegativeIcon, 8000);
            state.afflicted.push_back(picks[i]->GetGUID());
        }
        state.markEnd = Now() + 8000;
        state.afflictNext = Now() + 6000;
        boss->TextEmote("Golem Lord Argelmach charges his enemies with static polarity! Keep opposite charges apart!",
            nullptr, true);
    }

    void UpdateHurley(Creature* boss, BossState& state)
    {
        RunZones(boss, state);
        RunDots(boss, state);
        RunStrikes(state, [boss, &state](Strike const& strike)
        {
            Player* target = ObjectAccessor::GetPlayer(*boss, strike.target);
            if (!target || !target->IsAlive())
                return;
            Position const pos = OnGround(boss, target->GetPosition());
            Hit(boss, target, SpellSpilledAle, 1738, SPELL_SCHOOL_MASK_NORMAL);
            AddZone(boss, state, SpellAlePuddle, pos, 3.0f, 6000, 0);
            state.marked = target->GetGUID();
            state.pendingPos = pos;
            state.markEnd = Now() + 6000;
        });
        if (state.markEnd)
        {
            Player* target = ObjectAccessor::GetPlayer(*boss, state.marked);
            if (!target || !target->IsAlive() || Due(state.markEnd))
            {
                state.markEnd = 0;
                state.marked.Clear();
            }
            else if (target->GetExactDist2d(state.pendingPos.GetPositionX(), state.pendingPos.GetPositionY()) > 1.0f)
            {
                CastAura(boss, target, SpellSlipped, 1500);
                if (CastAura(boss, target, SpellHangover, 12000))
                {
                    AddDot(state, target, SpellHangover, 217, 12);
                    state.dots.back().needAura = SpellHangover;
                    state.dots.back().school = SPELL_SCHOOL_MASK_NATURE;
                }
                boss->TextEmote(target->GetName() + " slips in the spilled ale!", target, true);
                state.markEnd = 0;
                state.marked.Clear();
            }
        }
        if (!state.first)
            state.first = state.start + 6000;
        if (!Due(state.first) || !Ready(boss, state))
            return;
        state.first = Now() + 12000;
        Player* target = RandomNonTank(boss);
        if (!target)
            return;
        SendCastGo(boss, SpellSpilledAle, target, { target });
        Strike strike;
        strike.target = target->GetGUID();
        strike.at = Now() + uint32(boss->GetExactDist(target) / 20.0f * 1000.0f);
        state.strikes.push_back(strike);
        boss->TextEmote("Hurley Blackbreath splashes ale at " + target->GetName() + "! Don't move!", target, true);
    }

    void UpdateSpazzring(Creature* boss, BossState& state)
    {
        RunZones(boss, state);
        RunStrikes(state, [boss, &state](Strike const& strike)
        {
            static uint32 const puddles[] = { SpellPoisonPuddle, SpellFirePuddle, SpellShadowPuddle };
            static uint32 const spills[] = { SpellToxicSpill, SpellBurningSpill, SpellDarkSpill };
            AddZone(boss, state, puddles[strike.kind], strike.pos, 3.0f, 3600000, 0, spills[strike.kind], 6000);
        });
        if (!state.once)
        {
            if (boss->GetHealthPct() > 40.0f)
                return;
            state.once = true;
            state.first = Now();
            boss->TextEmote("Plugger Spazzring starts hurling his alchemy vials!", nullptr, true);
        }
        if (!Due(state.first))
            return;
        state.first = Now() + 2000;
        Player* target = RandomOf(PlayersNear(boss));
        if (!target)
            return;
        static uint32 const vials[] = { SpellVialPoison, SpellVialFire, SpellVialShadow };
        uint32 const kind = urand(0, 2);
        float const angle = frand(0.0f, 2.0f * float(M_PI));
        float const distance = frand(0.0f, 4.0f);
        Position pos(target->GetPositionX() + std::cos(angle) * distance,
            target->GetPositionY() + std::sin(angle) * distance, target->GetPositionZ());
        pos = OnGround(boss, pos);
        SendCastGo(boss, vials[kind], nullptr, {}, &pos);
        Strike strike;
        strike.pos = pos;
        strike.kind = kind;
        strike.at = Now() + uint32(boss->GetExactDist(&pos) / 20.0f * 1000.0f);
        state.strikes.push_back(strike);
    }

    void UpdateScrewspigot(Creature* boss, BossState& state)
    {
        if (Due(state.markEnd))
        {
            state.markEnd = 0;
            Player* target = ObjectAccessor::GetPlayer(*boss, state.marked);
            state.marked.Clear();
            if (target && target->IsAlive())
            {
                target->RemoveAurasDueToSpell(SpellSapperCharge);
                std::vector<Player*> nearby = PlayersAround(boss, target->GetPosition(), 12.0f);
                SendCastGo(target, SpellSapperBlast, nullptr, AsUnits(nearby));
                for (Player* player : nearby)
                    Hit(boss, player, SpellSapperBlast, 2911, SPELL_SCHOOL_MASK_FIRE);
            }
        }
        if (!state.first)
            state.first = state.start + 8000;
        if (state.markEnd || !Due(state.first) || !Ready(boss, state))
            return;
        state.first = Now() + 20000;
        Player* target = RandomNonTank(boss);
        if (!target)
            return;
        CastAura(boss, target, SpellSapperCharge, 5000);
        state.marked = target->GetGUID();
        state.markEnd = Now() + 5000;
        boss->TextEmote("Ribbly Screwspigot straps a sapper charge to " + target->GetName()
            + "! Get away from the group!", target, true);
    }

    constexpr float CrossLength = 30.0f;

    float SwirlSide(uint32 lane, uint32 step)
    {
        static constexpr float Sides[5] = { -0.6f, 0.3f, -0.2f, 0.6f, -0.4f };
        return Sides[(step + lane * 2) % 5];
    }

    Position LanePoint(Creature* boss, Position const& origin, float angle, float along, float side)
    {
        return OnGround(boss,
            Position(origin.GetPositionX() + std::cos(angle) * along - std::sin(angle) * side,
            origin.GetPositionY() + std::sin(angle) * along + std::cos(angle) * side, origin.GetPositionZ(), angle));
    }

    void SpawnSwirl(Creature* boss, BossState& state, Strike const& strike)
    {
        uint32 const life = strike.until > Now() ? strike.until - Now() : 100;
        if (TempSummon* swirl = Stalker(boss, state, strike.pos, life + 300))
            Apply(swirl, swirl, strike.kind, int32(life));
    }

    constexpr uint32 SwirlSteps = 10;
    constexpr float SwirlSpacing = 3.0f;
    constexpr uint32 SwirlDelay = 100;

    void MarkCross(Creature* boss, BossState& state)
    {
        float const quarter = float(M_PI) / 2.0f;
        float angle = frand(0.0f, quarter);
        if (state.lastAngle >= 0.0f && std::fabs(std::remainder(angle - state.lastAngle, quarter)) < 0.35f)
            angle = std::fmod(angle + quarter / 2.0f, quarter);
        state.lastAngle = angle;
        Position const origin = boss->GetPosition();
        for (uint32 i = 0; i < 4; ++i)
        {
            float const ray = angle + float(i) * quarter;
            Roll roll;
            roll.start = origin;
            roll.angle = ray;
            roll.length = CrossLength;
            roll.at = Now() + 2500;
            roll.lane = i;
            state.rolls.push_back(roll);
            for (uint32 step = 0; step < SwirlSteps; ++step)
            {
                Strike strike;
                strike.pos = LanePoint(boss, origin, ray, SwirlSpacing * float(step + 1), SwirlSide(i, step));
                strike.at = Now() + step * SwirlDelay;
                strike.until = roll.at;
                strike.kind = SpellMagmaSwirl;
                state.strikes.push_back(strike);
            }
        }
    }

    bool OnRay(Player* player, Roll const& roll, float halfWidth)
    {
        float const dx = player->GetPositionX() - roll.start.GetPositionX();
        float const dy = player->GetPositionY() - roll.start.GetPositionY();
        float const along = dx * std::cos(roll.angle) + dy * std::sin(roll.angle);
        float const across = std::fabs(-dx * std::sin(roll.angle) + dy * std::cos(roll.angle));
        return along >= -halfWidth && along <= roll.length && across <= halfWidth + player->GetCombatReach();
    }

    void EruptCross(Creature* boss, BossState& state)
    {
        std::set<Player*> struck;
        bool erupted = false;
        for (Roll& roll : state.rolls)
        {
            if (!Due(roll.at))
                continue;
            erupted = true;
            for (uint32 step = 0; step < SwirlSteps; ++step)
                if (TempSummon* spot = Stalker(boss, state,
                    LanePoint(boss, roll.start, roll.angle, SwirlSpacing * float(step + 1), SwirlSide(roll.lane, step)),
                    2000))
                    SendCastGo(spot, SpellMagmaEruption, nullptr, {});
            for (Player* player : PlayersNear(boss))
                if (OnRay(player, roll, 2.0f))
                    struck.insert(player);
            roll.at = 0;
        }
        if (!erupted)
            return;
        for (Player* player : struck)
        {
            SendCastGo(boss, SpellMagmaEruption, player, { player });
            Hit(boss, player, SpellMagmaEruption, 2455, SPELL_SCHOOL_MASK_FIRE);
        }
        state.rolls.erase(std::remove_if(state.rolls.begin(), state.rolls.end(),
            [](Roll const& roll) { return !roll.at; }), state.rolls.end());
    }

    void UpdateMagmus(Creature* boss, BossState& state)
    {
        if (state.thrice)
        {
            RunStrikes(state, [boss, &state](Strike const& strike) { SpawnSwirl(boss, state, strike); });
            EruptCross(boss, state);
            if (Due(state.third) && !Busy(state))
            {
                state.third = Now() + 7000;
                MarkCross(boss, state);
            }
            return;
        }
        if (boss->GetHealthPct() <= 50.0f && !Busy(state))
        {
            state.thrice = true;
            for (ObjectGuid const& guid : state.afflicted)
                if (Player* player = ObjectAccessor::GetPlayer(*boss, guid))
                    player->RemoveAurasDueToSpell(SpellOverheatedCore);
            state.afflicted.clear();
            state.third = Now() + 1000;
            boss->TextEmote("Magmus splits the ground! Fire surges through the cracks!", nullptr, true);
            return;
        }
        if (!state.afflicted.empty() && Due(state.afflictNext))
        {
            state.afflictNext = Now() + 1000;
            std::vector<ObjectGuid> keep;
            for (ObjectGuid const& guid : state.afflicted)
            {
                Player* core = ObjectAccessor::GetPlayer(*boss, guid);
                if (!core || !core->IsAlive() || !core->HasAura(SpellOverheatedCore))
                    continue;
                keep.push_back(guid);
                std::vector<Player*> group = PlayersAround(boss, core->GetPosition(), 6.0f);
                if (group.empty())
                    continue;
                SendCastGo(core, SpellCorePulse, nullptr, AsUnits(group));
                for (Player* player : group)
                    Hit(boss, player, SpellCorePulse, 2069 / uint32(group.size()), SPELL_SCHOOL_MASK_FIRE);
            }
            state.afflicted = keep;
        }
        if (!state.second)
            state.second = state.start + 20000;
        if (Due(state.second) && Ready(boss, state))
        {
            state.second = Now() + 35000;
            boss->TextEmote("Magmus gathers molten fury in his fists! Stop casting!", nullptr, true);
            Begin(boss, state, SpellAnvilResonance, nullptr, 3000, true, false, [](Creature* boss, BossState&, Unit*)
            {
                std::vector<Player*> players = PlayersNear(boss);
                bool interrupted = false;
                for (Player* player : players)
                    if (player->IsNonMeleeSpellCast(false))
                    {
                        player->InterruptNonMeleeSpells(false);
                        interrupted = true;
                    }
                SendCastGo(boss, SpellResonanceWave, nullptr, AsUnits(players));
                if (!interrupted)
                    return;
                for (Player* player : players)
                    Hit(boss, player, SpellResonanceWave, 2058, SPELL_SCHOOL_MASK_FIRE);
            });
            return;
        }
        if (!state.first)
            state.first = state.start + 8000;
        if (!Due(state.first) || !Ready(boss, state))
            return;
        state.first = Now() + 20000;
        Unit* victim = boss->GetVictim();
        Player* tank = victim ? victim->ToPlayer() : nullptr;
        if (tank && CastAura(boss, tank, SpellOverheatedCore, 6000))
        {
            state.afflicted.push_back(tank->GetGUID());
            state.afflictNext = Now() + 1000;
            boss->TextEmote("Magmus overheats " + tank->GetName() + "! Stand with them to share the heat!", tank, true);
        }
    }

    void UpdateKirtonos(Creature* boss, BossState& state)
    {
        if (Due(state.pendingAt))
        {
            state.pendingAt = 0;
            std::vector<Player*> inside = PlayersAround(boss, state.pendingPos, 3.5f);
            SendCastGo(boss, SpellSwoopCrash, nullptr, AsUnits(inside), &state.pendingPos);
            if (inside.empty())
            {
                CastAura(boss, boss, SpellSwoopStun, 5000);
                CastAura(boss, boss, SpellSwoopExposed, 5000);
                boss->TextEmote("Kirtonos the Herald crashes into empty stone and is stunned!", nullptr, true);
            }
            else
                for (Player* player : inside)
                    Hit(boss, player, SpellSwoopCrash, 5091, SPELL_SCHOOL_MASK_NORMAL);
        }
        if (state.pendingAt)
            return;
        if (!state.second)
            state.second = state.start + 15000;
        if (Due(state.second) && Ready(boss, state))
        {
            state.second = Now() + 25000;
            if (Player* target = RandomNonTank(boss))
            {
                Position const pos = OnGround(boss, target->GetPosition());
                state.pendingPos = pos;
                if (TempSummon* mark = Stalker(boss, state, pos, 7000))
                    CastAura(boss, mark, SpellSwoopMark, 6000);
                boss->TextEmote("Kirtonos the Herald takes to the air and fixes on " + target->GetName()
                    + "'s position!", target, true);
                Begin(boss, state, SpellGargoyleSwoop, nullptr, 4000, true, false,
                    [](Creature* boss, BossState& state, Unit*)
                {
                    float const dist = boss->GetExactDist2d(state.pendingPos.GetPositionX(),
                        state.pendingPos.GetPositionY());
                    boss->GetMotionMaster()->MoveJump(state.pendingPos, 30.0f, 8.0f);
                    state.pendingAt = Now() + std::max<uint32>(400, uint32(dist / 30.0f * 1000.0f) + 150);
                }, &pos);
                return;
            }
        }
        if (!state.first)
            state.first = state.start + 8000;
        if (!Due(state.first) || !Ready(boss, state))
            return;
        state.first = Now() + 18000;
        std::vector<Player*> nearby = PlayersAround(boss, boss->GetPosition(), 10.0f + boss->GetCombatReach());
        SendCastGo(boss, SpellSanguineClaws, nullptr, AsUnits(nearby));
        for (Player* player : nearby)
        {
            Hit(boss, player, SpellSanguineClaws, 1838, SPELL_SCHOOL_MASK_SHADOW);
            CastAura(boss, player, SpellSanguineWounds, 9000);
        }
    }

    void UpdateJandice(Creature* boss, BossState& state)
    {
        if (!boss->IsVisible())
        {
            if (state.castEnd)
            {
                SendCastFailed(boss, state.castSpell);
                state.castEnd = 0;
                state.castFinish = nullptr;
                Release(boss, state);
            }
            state.first = Now() + 12000;
            return;
        }
        if (!state.first)
            state.first = state.start + 12000;
        if (!Due(state.first) || !Ready(boss, state))
            return;
        state.first = Now() + 12000;
        Begin(boss, state, SpellJandiceVolley, nullptr, 2000, true, false, [](Creature* boss, BossState&, Unit*)
        {
            if (!boss->IsVisible())
                return;
            std::vector<Player*> players = PlayersNear(boss);
            SendCastGo(boss, SpellJandiceVolley, nullptr, AsUnits(players));
            for (Player* player : players)
                Hit(boss, player, SpellJandiceVolley, 1700, SPELL_SCHOOL_MASK_SHADOW);
        });
    }

    void UpdateRattlegore(Creature* boss, BossState& state)
    {
        RunStrikes(state, [boss, &state](Strike const& strike)
        {
            if (TempSummon* spike = Stalker(boss, state, strike.pos, 2500))
                CastAura(boss, spike, SpellBoneSpike, 2500);
            for (Player* player : PlayersAround(boss, strike.pos, 2.0f))
            {
                if (std::find(state.afflicted.begin(), state.afflicted.end(),
                    player->GetGUID()) != state.afflicted.end())
                    continue;
                state.afflicted.push_back(player->GetGUID());
                SendCastGo(boss, SpellBoneSpikes, player, { player });
                Knock(player, boss->GetPositionX(), boss->GetPositionY(), 12.0f, 7.0f);
                CastAura(boss, player, SpellImpaled, 10000);
            }
        });
        if (!state.first)
            state.first = state.start + 10000;
        if (!Due(state.first) || !Ready(boss, state))
            return;
        state.first = Now() + 18000;
        std::vector<Player*> targets = Pick(boss, 3);
        if (targets.empty())
            return;
        state.afflicted.clear();
        for (Player* target : targets)
        {
            float const angle = boss->GetAngle(target);
            Position const wall = boss->GetFirstCollisionPosition(60.0f, boss->GetRelativeAngle(target));
            float const reach = boss->GetExactDist2d(wall.GetPositionX(), wall.GetPositionY()) - 0.5f;
            uint32 step = 0;
            for (float dist = 3.0f; dist <= reach; dist += 3.5f, ++step)
            {
                Position const pos = OnGround(boss,
                    Position(boss->GetPositionX() + dist * std::cos(angle),
                    boss->GetPositionY() + dist * std::sin(angle), boss->GetPositionZ(), angle));
                if (TempSummon* mark = Stalker(boss, state, pos, 2000 + step * 100))
                    CastAura(boss, mark, SpellSwoopMark, 2000 + step * 100);
                Strike strike;
                strike.pos = pos;
                strike.at = Now() + 2000 + step * 100;
                state.strikes.push_back(strike);
            }
        }
        boss->SetFacingTo(boss->GetAngle(targets[0]));
        boss->TextEmote("Rattlegore slams the floor! Bone spikes tear across the room!", nullptr, true);
        Begin(boss, state, SpellBoneSpikes, targets[0], 2000, true, false, nullptr);
    }

    void UpdateMalicia(Creature* boss, BossState& state)
    {
        RunDots(boss, state);
        if (state.counter == 1 && !Busy(state))
        {
            state.counter = 0;
            Begin(boss, state, SpellMaliciaVolley, nullptr, 3000, true, false,
                [](Creature* boss, BossState& state, Unit*)
            {
                std::vector<Player*> players = PlayersNear(boss);
                SendCastGo(boss, SpellMaliciaVolley, nullptr, AsUnits(players));
                for (Player* player : players)
                {
                    ShareOrHit(boss, player, SpellMaliciaVolley, 2062, 35.0f, SPELL_SCHOOL_MASK_SHADOW);
                    if (!DungeonSpellDamage::BossSpellHealthScaling())
                    {
                        CastAura(boss, player, SpellMaliciaVolleyDot, 4000);
                        continue;
                    }
                    Mark(boss, player, SpellMaliciaVolleyDot, 4500);
                    SpellInfo const* dot = sSpellMgr->GetSpellInfo(SpellMaliciaVolleyDot);
                    AddDot(state, player, SpellMaliciaVolleyDot,
                        dot ? uint32(std::max(dot->Effects[EFFECT_0].CalcValue(boss), 0)) : 0, 4);
                    state.dots.back().share = 5.0f;
                    state.dots.back().needAura = SpellMaliciaVolleyDot;
                    state.dots.back().school = SPELL_SCHOOL_MASK_SHADOW;
                }
            });
            return;
        }
        if (!state.second)
            state.second = state.start + 5000;
        if (Due(state.second) && Ready(boss, state))
        {
            state.second = Now() + 25000;
            if (Player* target = RandomOf(PlayersNear(boss)))
            {
                state.stacks = 0;
                CastAura(boss, target, SpellUnendingCorruption, 24000);
                boss->TextEmote("Instructor Malicia afflicts " + target->GetName() + " with unending corruption!",
                    target, true);
            }
        }
        if (!state.first)
            state.first = state.start + 8000;
        if (!Due(state.first) || !Ready(boss, state))
            return;
        state.first = Now() + 18000;
        Player* target = RandomNonTank(boss);
        if (!target)
            return;
        boss->TextEmote("Instructor Malicia lashes " + target->GetName() + " with agony! Interrupt her!", target, true);
        state.counter = 1;
        Channel(boss, state, SpellAgonizingLash, SpellAgonizingLash, target, 4000, 1000, true,
            [](Creature* boss, BossState&, Unit* target)
        {
            if (!target || !target->IsAlive())
                return false;
            Hit(boss, target, SpellAgonizingLash, 1031, SPELL_SCHOOL_MASK_SHADOW);
            Powers const power = target->getPowerType();
            if (power == POWER_MANA)
                Drain(target, 8);
            else if (power == POWER_RAGE)
                target->ModifyPower(POWER_RAGE, -std::min<int32>(200, int32(target->GetPower(POWER_RAGE))));
            else if (power == POWER_ENERGY)
                target->ModifyPower(POWER_ENERGY, -std::min<int32>(25, int32(target->GetPower(POWER_ENERGY))));
            return true;
        });
    }

    void CorruptionJump(Unit* malicia, Unit* from, int32 duration)
    {
        Creature* boss = malicia->ToCreature();
        BossState* state = boss ? StateOf(boss) : nullptr;
        if (!state || state->stacks >= 2)
            return;
        std::vector<Player*> others;
        for (Player* player : PlayersNear(boss))
            if (player != from && player->IsAlive() && !player->HasAura(SpellUnendingCorruption))
                others.push_back(player);
        Player* next = RandomOf(others);
        if (!next)
            return;
        ++state->stacks;
        CastAura(boss, next, SpellUnendingCorruption, duration * 3 / 2);
        boss->TextEmote("The corruption jumps to " + next->GetName() + "!", next, true);
    }

    void UpdatePolkelt(Creature* boss, BossState& state)
    {
        if (Due(state.markEnd))
        {
            state.markEnd = 0;
            Player* target = ObjectAccessor::GetPlayer(*boss, state.marked);
            state.marked.Clear();
            if (target && target->IsAlive())
            {
                target->RemoveAurasDueToSpell(SpellVolatileFormula);
                std::vector<Player*> nearby = PlayersAround(boss, target->GetPosition(), 8.0f);
                SendCastGo(target, SpellFormulaBurst, nullptr, AsUnits(nearby));
                for (Player* player : nearby)
                    CastAura(boss, player, SpellFormulaToxin, 10000);
            }
        }
        if (!state.first)
            state.first = state.start + 8000;
        if (state.markEnd || !Due(state.first) || !Ready(boss, state))
            return;
        state.first = Now() + 20000;
        Player* target = RandomNonTank(boss);
        if (!target)
            return;
        CastAura(boss, target, SpellVolatileFormula, 5000);
        state.marked = target->GetGUID();
        state.markEnd = Now() + 5000;
        boss->TextEmote("Lorekeeper Polkelt tosses a volatile formula onto " + target->GetName()
            + "! Move away from your allies!", target, true);
    }

    void UpdateUnforgiven(Creature* boss, BossState& state)
    {
        if (!state.first)
            state.first = state.start + 6000;
        if (!Due(state.first) || !Ready(boss, state))
            return;
        state.first = Now() + 10000;
        Player* target = RandomOf(PlayersNear(boss, 40.0f));
        if (!target)
            return;
        state.focus = target->GetGUID();
        boss->SetFacingToObject(target);
        boss->TextEmote("The Unforgiven turns to " + target->GetName() + " and begins to wail! Interrupt it!", target,
            true);
        Begin(boss, state, SpellWailingCone, target, 3000, true, true, [](Creature* boss, BossState&, Unit* target)
        {
            float const angle = target ? boss->GetAngle(target) : boss->GetOrientation();
            boss->SetFacingTo(angle);
            std::vector<Player*> hit;
            for (Player* player : PlayersNear(boss, 30.0f))
                if (InCone(boss, player, angle, 25.0f, float(M_PI) / 6.0f))
                    hit.push_back(player);
            SendCastGo(boss, SpellWailingCone, nullptr, AsUnits(hit));
            for (Player* player : hit)
                Hit(boss, player, SpellWailingCone, 2449, SPELL_SCHOOL_MASK_SHADOW);
        });
    }

    void UpdateForresten(Creature* boss, BossState& state)
    {
        if (!state.first)
            state.first = state.start + 10000;
        if (!Due(state.first) || !Ready(boss, state))
            return;
        state.first = Now() + 20000;
        Player* target = RandomNonTank(boss);
        if (!target)
            return;
        for (uint32 aura : { SpellSoloMark, SpellSoloWaves, SpellSoloMarch, SpellSoakMarkerWhite })
            CastAura(boss, target, aura, 8000);
        state.marked = target->GetGUID();
        boss->TextEmote("Hearthsinger Forresten tunes up a piercing solo for " + target->GetName()
            + "! Share the sound!", target, true);
        Begin(boss, state, SpellSoloPrelude, target, 3000, true, false,
            [](Creature* boss, BossState& state, Unit* target)
        {
            if (!target || !target->IsAlive())
                return;
            CastAura(boss, target, SpellSoloStun, 5000);
            Channel(boss, state, SpellPiercingSolo, SpellPiercingSolo, target, 5000, 1000, false,
                [](Creature* boss, BossState&, Unit* target)
            {
                if (!target || !target->IsAlive())
                    return false;
                std::vector<Player*> group = PlayersAround(boss, target->GetPosition(), 4.0f);
                if (group.empty())
                    return true;
                SendCastGo(target, SpellSoloResonance, nullptr, AsUnits(group));
                for (Player* player : group)
                    Hit(boss, player, SpellSoloResonance, 2183 / uint32(group.size()), SPELL_SCHOOL_MASK_NATURE);
                return true;
            });
        });
    }

    void UpdateTimmy(Creature* boss, BossState& state)
    {
        RunStrikes(state, [boss, &state](Strike const& strike)
        {
            Player* target = ObjectAccessor::GetPlayer(*boss, strike.target);
            if (!target || !target->IsAlive())
                return;
            ShareOrHit(boss, target, SpellRavenousPounce, 3191, 45.0f, SPELL_SCHOOL_MASK_NORMAL);
            CastAura(boss, target, SpellPounceKnockdown, 1000);
            if (CastAura(boss, target, SpellMauled))
                state.afflicted.push_back(target->GetGUID());
        });
        if (Due(state.afflictNext) || !state.afflictNext)
        {
            state.afflictNext = Now() + 500;
            std::vector<ObjectGuid> keep;
            for (ObjectGuid const& guid : state.afflicted)
                if (Player* player = ObjectAccessor::GetPlayer(*boss, guid); player && player->HasAura(SpellMauled))
                {
                    if (!player->IsAlive() || player->GetHealthPct() >= 90.0f)
                        player->RemoveAurasDueToSpell(SpellMauled);
                    else
                        keep.push_back(guid);
                }
            state.afflicted = keep;
        }
        if (!state.second)
            state.second = state.start + 10000;
        if (Due(state.second) && Ready(boss, state))
        {
            state.second = Now() + 18000;
            Begin(boss, state, SpellTantrumSlam, nullptr, 2000, true, false, [](Creature* boss, BossState&, Unit*)
            {
                boss->Yell(urand(0, 1) ? "TIMMY! TIMMY!" : "AAARGHH!", LANG_UNIVERSAL);
                std::vector<Player*> nearby = PlayersAround(boss, boss->GetPosition(), 10.0f + boss->GetCombatReach());
                SendCastGo(boss, SpellTantrumSlam, nullptr, AsUnits(nearby));
                for (Player* player : nearby)
                {
                    Knock(player, boss->GetPositionX(), boss->GetPositionY(), 15.0f, 7.0f);
                    CastAura(boss, player, SpellTantrum, 6000);
                }
            });
            return;
        }
        if (!state.first)
            state.first = state.start + 6000;
        if (!Due(state.first) || !Ready(boss, state))
            return;
        state.first = Now() + 15000;
        Player* furthest = nullptr;
        for (Player* player : PlayersNear(boss, 40.0f))
            if (player->IsAlive() && !IsTank(boss, player)
                && (!furthest || boss->GetExactDist(player) > boss->GetExactDist(furthest)))
                furthest = player;
        if (!furthest)
            return;
        boss->TextEmote("Timmy the Cruel crouches and eyes " + furthest->GetName() + "!", furthest, true);
        Begin(boss, state, SpellRavenousPounce, furthest, 2000, true, false,
            [](Creature* boss, BossState& state, Unit* target)
        {
            if (!target || !target->IsAlive())
                return;
            float const dist = boss->GetExactDist2d(target);
            SendCastGo(boss, SpellRavenousPounce, target, { target });
            boss->GetMotionMaster()->MoveJump(target->GetPosition(), 30.0f, 8.0f);
            Strike strike;
            strike.target = target->GetGUID();
            strike.at = Now() + std::max<uint32>(300, uint32(dist / 30.0f * 1000.0f) + 100);
            state.strikes.push_back(strike);
        });
    }

    void UpdateWilley(Creature* boss, BossState& state)
    {
        RunStrikes(state, [boss](Strike const& strike)
        {
            if (Player* target = ObjectAccessor::GetPlayer(*boss, strike.target); target && target->IsAlive())
                Hit(boss, target, SpellCannonball, 2058, SPELL_SCHOOL_MASK_FIRE);
        });
        if (!state.second)
            state.second = state.start + 15000;
        if (Due(state.second) && Ready(boss, state))
        {
            state.second = Now() + 18000;
            if (Player* target = RandomNonTank(boss))
            {
                boss->TextEmote("Cannon Master Willey takes aim at " + target->GetName() + "! Break line of sight!",
                    target, true);
                Channel(boss, state, SpellSnipersAim, SpellSnipersAim, target, 3500, 3500, false,
                    [](Creature* boss, BossState&, Unit* target)
                {
                    if (!target || !target->IsAlive())
                        return false;
                    if (!boss->IsWithinLOSInMap(target))
                    {
                        boss->TextEmote("Cannon Master Willey loses sight of " + target->GetName() + ".", nullptr,
                            true);
                        return true;
                    }
                    SendCastGo(boss, SpellSniperShot, target, { target });
                    Hit(boss, target, SpellSniperShot, 5091, SPELL_SCHOOL_MASK_NORMAL);
                    return true;
                });
                return;
            }
        }
        if (!state.first)
            state.first = state.start + 10000;
        if (!Due(state.first) || !Ready(boss, state))
            return;
        state.first = Now() + 24000;
        Player* target = RandomNonTank(boss);
        if (!target)
            return;
        boss->TextEmote("Cannon Master Willey turns his cannons on " + target->GetName() + "!", target, true);
        Channel(boss, state, SpellCannonBarrage, SpellCannonBarrage, target, 8000, 2500, false,
            [](Creature* boss, BossState& state, Unit* target)
        {
            if (!target || !target->IsAlive())
                return false;
            SendCastGo(boss, SpellCannonball, target, { target });
            float const angle = boss->GetAngle(target);
            float const length = boss->GetExactDist2d(target);
            for (Player* player : PlayersNear(boss, length + 2.0f))
            {
                if (player == target)
                    continue;
                float const dx = player->GetPositionX() - boss->GetPositionX();
                float const dy = player->GetPositionY() - boss->GetPositionY();
                float const along = dx * std::cos(angle) + dy * std::sin(angle);
                float const across = -dx * std::sin(angle) + dy * std::cos(angle);
                if (along < 2.0f || along > length - 1.0f || std::fabs(across) > 2.5f)
                    continue;
                Knock(player, boss->GetPositionX() + along * std::cos(angle),
                    boss->GetPositionY() + along * std::sin(angle), 12.0f, 6.0f);
            }
            Strike strike;
            strike.target = target->GetGUID();
            strike.at = Now() + uint32(length / 25.0f * 1000.0f);
            state.strikes.push_back(strike);
            return true;
        });
    }

    void EndChains(Creature* boss, BossState& state)
    {
        for (ObjectGuid const& guid : { state.tetherA, state.tetherB })
            if (Player* player = ObjectAccessor::GetPlayer(*boss, guid))
                player->RemoveAurasDueToSpell(SpellSearingChains);
        Unsummon(boss, state.castObject);
        state.castObject.Clear();
        state.tetherEnd = 0;
        state.tetherA.Clear();
        state.tetherB.Clear();
    }

    void UpdateGalford(Creature* boss, BossState& state)
    {
        if (state.tetherEnd)
        {
            Player* a = ObjectAccessor::GetPlayer(*boss, state.tetherA);
            Player* b = ObjectAccessor::GetPlayer(*boss, state.tetherB);
            if (!a || !b || !a->IsAlive() || !b->IsAlive() || !a->HasAura(SpellSearingChains)
                || !b->HasAura(SpellSearingChains) || a->GetExactDist2d(b) >= 10.0f)
            {
                if (a && b && a->IsAlive() && b->IsAlive())
                    boss->TextEmote("The searing chains snap!", nullptr, true);
                EndChains(boss, state);
            }
            else if (Due(state.tetherNext))
            {
                state.tetherNext += 1000;
                Hit(boss, a, SpellSearingChains, 824, SPELL_SCHOOL_MASK_FIRE);
                Hit(boss, b, SpellSearingChains, 824, SPELL_SCHOOL_MASK_FIRE);
            }
        }
        if (!state.first)
            state.first = state.start + 8000;
        if (state.tetherEnd || !Due(state.first) || !Ready(boss, state))
            return;
        state.first = Now() + 17000;
        std::vector<Player*> picks = ClosestPair(boss);
        if (picks.size() < 2)
            return;
        CastAura(boss, picks[0], SpellSearingChains);
        CastAura(boss, picks[1], SpellSearingChains);
        state.tetherA = picks[0]->GetGUID();
        state.tetherB = picks[1]->GetGUID();
        state.tetherEnd = 1;
        state.tetherNext = Now() + 1000;
        if (TempSummon* beam = Stalker(boss, state, picks[0]->GetPosition(), 120000))
        {
            beam->GetMotionMaster()->MoveFollow(picks[0], 0.0f, 0.0f);
            SendChannelStart(beam, SpellChainBeam, SpellChainBeam, picks[1], 120000);
            state.castObject = beam->GetGUID();
        }
        boss->TextEmote("Archivist Galford binds " + picks[0]->GetName() + " and " + picks[1]->GetName()
            + " with searing chains! Run apart!", nullptr, true);
    }

    void UpdateNoxxion(Creature* boss, BossState& state)
    {
        if (Due(state.afflictNext) || !state.afflictNext)
        {
            state.afflictNext = Now() + 500;
            std::list<Creature*> spawns;
            boss->GetCreatureListWithEntryInGrid(spawns, NpcNoxxionSpawn, 80.0f);
            std::vector<Lunge> keep;
            for (Lunge const& lunge : state.lunges)
                if (Creature* spawn = ObjectAccessor::GetCreature(*boss, lunge.add); spawn && spawn->IsAlive())
                    if (Player* target = ObjectAccessor::GetPlayer(*boss, lunge.target); target && target->IsAlive())
                        keep.push_back(lunge);
            state.lunges = keep;
            std::vector<Player*> free = NonTanks(boss, 10);
            for (Creature* spawn : spawns)
            {
                if (!spawn->IsAlive() || !spawn->IsInCombat())
                    continue;
                if (std::any_of(state.lunges.begin(), state.lunges.end(),
                    [spawn](Lunge const& lunge) { return lunge.add == spawn->GetGUID(); }))
                    continue;
                Player* pick = nullptr;
                for (Player* player : free)
                    if (std::none_of(state.lunges.begin(), state.lunges.end(),
                        [player](Lunge const& lunge) { return lunge.target == player->GetGUID(); }))
                    {
                        pick = player;
                        break;
                    }
                if (!pick)
                    pick = RandomOf(free);
                if (!pick)
                    continue;
                Fixate(spawn, pick);
                if (spawn->AI())
                    spawn->AI()->AttackStart(pick);
                Lunge lunge;
                lunge.add = spawn->GetGUID();
                lunge.target = pick->GetGUID();
                state.lunges.push_back(lunge);
            }
        }
        if (boss->HasUnitFlag(UNIT_FLAG_NOT_SELECTABLE))
            return;
        if (!state.first)
            state.first = state.start + 8000;
        if (!Due(state.first) || !Ready(boss, state))
            return;
        state.first = Now() + 20000;
        std::vector<Player*> players = PlayersNear(boss);
        SendCastGo(boss, SpellCausticVapor, nullptr, AsUnits(players));
        for (Player* player : players)
        {
            player->InterruptNonMeleeSpells(false);
            ShareOrHit(boss, player, SpellCausticVapor, 1564, 25.0f, SPELL_SCHOOL_MASK_NATURE);
        }
        boss->TextEmote("Noxxion releases a burst of caustic vapor!", nullptr, true);
    }

    void UpdateRazorlash(Creature* boss, BossState& state)
    {
        RunStrikes(state, [boss](Strike const& strike)
        {
            if (Player* target = ObjectAccessor::GetPlayer(*boss, strike.target); target && target->IsAlive())
                Hit(boss, target, SpellRazorThorn, 962, SPELL_SCHOOL_MASK_NORMAL);
        });
        if (state.counter == 1 && !Busy(state))
        {
            state.counter = 0;
            std::vector<Player*> lashed;
            for (Player* player : PlayersNear(boss))
                if (!IsTank(boss, player))
                    lashed.push_back(player);
            SendCastGo(boss, SpellRazorLash, nullptr, AsUnits(lashed));
            for (Player* player : lashed)
                CastAura(boss, player, SpellRazorRend, 9000);
            boss->TextEmote("Razorlash whips through the room!", nullptr, true);
        }
        bool const volley = (!state.once && boss->GetHealthPct() <= 66.0f)
            || (!state.twice && boss->GetHealthPct() <= 20.0f);
        if (volley && Ready(boss, state))
        {
            bool& done = state.once ? state.twice : state.once;
            done = true;
            boss->TextEmote("Razorlash bristles with thorns!", nullptr, true);
            Begin(boss, state, SpellRazorlashVolley, nullptr, 2000, true, false,
                [](Creature* boss, BossState& state, Unit*)
            {
                state.counter = 1;
                Channel(boss, state, SpellRazorlashBarrage, SpellRazorlashBarrage, nullptr, 10000, 1000, false,
                    [](Creature* boss, BossState& state, Unit*)
                {
                    std::vector<Player*> targets = Shuffled(PlayersNear(boss, 60.0f));
                    if (targets.size() > 3)
                        targets.resize(3);
                    for (Player* target : targets)
                    {
                        SendCastGo(boss, SpellRazorThorn, target, { target });
                        Strike strike;
                        strike.target = target->GetGUID();
                        strike.at = Now() + uint32(boss->GetExactDist(target) / 30.0f * 1000.0f);
                        state.strikes.push_back(strike);
                    }
                    return true;
                });
            });
            return;
        }
        if (!state.first)
            state.first = state.start + 6000;
        if (!Due(state.first) || !Ready(boss, state))
            return;
        state.first = Now() + 12000;
        std::vector<Player*> ranged;
        for (Player* player : PlayersNear(boss, 40.0f))
            if (player->IsAlive() && !IsTank(boss, player) && boss->GetExactDist2d(player) > 8.0f)
                ranged.push_back(player);
        Player* target = RandomOf(ranged);
        if (!target)
            return;
        float const dist = boss->GetExactDist2d(target) - boss->GetCombatReach() - 1.0f;
        SendCastGo(boss, SpellThornyWhip, target, { target });
        Knock(target, boss->GetPositionX(), boss->GetPositionY(), -std::max(2.0f, dist / (2.0f * 6.0f / 19.29f)), 6.0f);
        CastAura(boss, target, SpellThornLaceration, 8000);
        boss->TextEmote("Razorlash yanks " + target->GetName() + " in with a thorny whip!", target, true);
    }

    void DetonateVenom(Creature* boss, Unit* target)
    {
        std::vector<Player*> nearby = PlayersAround(boss, target->GetPosition(), 8.0f);
        SendCastGo(target, SpellVenomBurst, nullptr, AsUnits(nearby));
        for (Player* player : nearby)
            Hit(boss, player, SpellVenomBurst, 1955, SPELL_SCHOOL_MASK_NATURE);
    }

    void Shadowstep(Creature* boss, BossState& state)
    {
        state.queue.clear();
        for (Player* player : NonTanks(boss, 3))
            state.queue.push_back(player->GetGUID());
        state.phaseEnd = Now() + 200;
    }

    void RunShadowstep(Creature* boss, BossState& state)
    {
        if (state.queue.empty() || !Due(state.phaseEnd))
            return;
        ObjectGuid const guid = state.queue.front();
        state.queue.erase(state.queue.begin());
        state.phaseEnd = Now() + 400;
        Player* target = ObjectAccessor::GetPlayer(*boss, guid);
        if (!target || !target->IsAlive() || !boss->IsWithinDistInMap(target, 100.0f))
            return;
        float const behind = target->GetOrientation() + float(M_PI);
        Position const spot = OnGround(boss,
            Position(target->GetPositionX() + std::cos(behind) * 2.0f, target->GetPositionY() + std::sin(behind) * 2.0f,
            target->GetPositionZ(), target->GetOrientation()));
        SendCastGo(boss, SpellVyleShadowstep, nullptr, {});
        boss->NearTeleportTo(spot.GetPositionX(), spot.GetPositionY(), spot.GetPositionZ(), target->GetOrientation());
        SendCastGo(boss, SpellShadowstepBurst, target, { target });
        Hit(boss, target, SpellShadowstepBurst, 1323, SPELL_SCHOOL_MASK_SHADOW);
    }

    void UpdateVyletongue(Creature* boss, BossState& state)
    {
        RunShadowstep(boss, state);
        if (Due(state.markEnd))
        {
            state.markEnd = 0;
            state.afflicted.clear();
        }
        if (!state.first)
            state.first = state.start + 8000;
        if (state.markEnd || !Due(state.first) || !Ready(boss, state))
            return;
        state.first = Now() + 20000;
        for (Player* player : NonTanks(boss, 2))
            if (CastAura(boss, player, SpellCursedVenom, 5000))
                state.afflicted.push_back(player->GetGUID());
        if (state.afflicted.empty())
            return;
        state.markEnd = Now() + 5000;
        boss->TextEmote("Lord Vyletongue afflicts his enemies with cursed venom! Spread out!", nullptr, true);
    }

    void UpdateBaelgarSpawn(Creature* spawn)
    {
        auto it = Minions.find(KeyOf(spawn));
        if (!spawn->IsAlive())
        {
            if (it != Minions.end())
                Minions.erase(it);
            return;
        }
        if (it == Minions.end())
        {
            spawn->SetMaxHealth(25000);
            spawn->SetFullHealth();
            it = Minions.emplace(KeyOf(spawn), MinionState()).first;
            if (TempSummon* summon = spawn->ToTempSummon())
                if (Unit* owner = summon->GetSummonerUnit())
                    it->second.owner = KeyOf(owner);
        }
        if (!spawn->IsInCombat())
            return;
        MinionState& minion = it->second;
        if (!minion.castAt)
            minion.castAt = Now() + 1000;
        if (!Due(minion.castAt))
            return;
        minion.castAt += 1000;
        std::vector<Player*> players = PlayersNear(spawn);
        SendCastGo(spawn, SpellSpawnHeat, nullptr, AsUnits(players));
        for (Player* player : players)
            Hit(spawn, player, SpellSpawnHeat, 824, SPELL_SCHOOL_MASK_FIRE);
    }

    BossState* StateOf(Unit const* unit);

    void ResolveTroggSpell(Creature* boss, BossState& state, Creature* trogg, MinionState& minion)
    {
        if (minion.spell == SpellTroggFireNova)
        {
            ShareAll(trogg, boss, SpellTroggFireNova, 2207, 40.0f, SPELL_SCHOOL_MASK_FIRE);
            return;
        }
        Player* target = minion.target ? ObjectAccessor::GetPlayer(*trogg, minion.target) : nullptr;
        if (!target || !target->IsAlive())
            return;
        if (minion.spell == SpellTroggChainLightning)
        {
            std::vector<Unit*> chain = ChainFrom(boss, target, 3);
            SendCastGo(trogg, SpellTroggChainLightning, target, chain);
            for (Unit* unit : chain)
                Hit(trogg, unit, SpellTroggChainLightning, 1423, SPELL_SCHOOL_MASK_NATURE);
            return;
        }
        SendCastGo(trogg, SpellTroggEarthquake, target, { target });
        AddZone(boss, state, SpellTroggQuakeZone, target->GetPosition(), 8.0f, 8000, 1239);
    }

    void Anchor(Creature* creature)
    {
        creature->StopMoving();
        creature->SetControlled(true, UNIT_STATE_ROOT);
        for (SpellEffects effect : { SPELL_EFFECT_KNOCK_BACK, SPELL_EFFECT_KNOCK_BACK_DEST, SPELL_EFFECT_PULL_TOWARDS,
            SPELL_EFFECT_PULL_TOWARDS_DEST, SPELL_EFFECT_JUMP, SPELL_EFFECT_JUMP_DEST, SPELL_EFFECT_LEAP_BACK,
            SPELL_EFFECT_CHARGE_DEST })
            creature->ApplySpellImmune(0, IMMUNITY_EFFECT, effect, true);
    }

    void UpdateOggleFollower(Creature* trogg, MinionState& minion)
    {
        Creature* boss = OwnerOf(trogg, minion);
        auto owner = Bosses.find(minion.owner);
        if (!trogg->IsAlive() || !boss || !boss->IsAlive() || owner == Bosses.end())
        {
            if (trogg->IsAlive())
                trogg->DespawnOrUnsummon();
            minion.done = true;
            return;
        }
        if (minion.hitAt)
        {
            if (!Due(minion.hitAt))
                return;
            minion.hitAt = 0;
            trogg->ClearUnitState(UNIT_STATE_CASTING);
            ResolveTroggSpell(boss, owner->second, trogg, minion);
            if (++minion.casts >= 2)
            {
                trogg->DespawnOrUnsummon();
                minion.done = true;
                return;
            }
            minion.castAt = Now() + 4000;
            return;
        }
        if (!Due(minion.castAt))
            return;
        Player* target = nullptr;
        if (minion.spell == SpellTroggChainLightning)
            target = RandomOf(PlayersNear(boss, 60.0f));
        else if (minion.spell == SpellTroggEarthquake)
            target = RandomNonTank(boss);
        if (minion.spell != SpellTroggFireNova && !target)
            return;
        minion.target = target ? target->GetGUID() : ObjectGuid::Empty;
        trogg->AddUnitState(UNIT_STATE_CASTING);
        SendCastStart(trogg, minion.spell, target, 5000);
        minion.hitAt = Now() + 5000;
    }

    void UpdateOggleflint(Creature* boss, BossState& state)
    {
        if (!state.stacks)
        {
            state.stacks = boss->GetMaxHealth();
            float const pct = boss->GetHealthPct();
            boss->SetMaxHealth(state.stacks * 5 / 4);
            boss->SetHealth(uint32(boss->GetMaxHealth() * pct / 100.0f));
        }
        RunZones(boss, state);
        if (state.once || boss->GetHealthPct() > 50.0f)
            return;
        state.once = true;
        std::vector<uint32> calls = { SpellTroggChainLightning, SpellTroggFireNova, SpellTroggEarthquake };
        Acore::Containers::RandomShuffle(calls);
        uint32 const chosen = urand(0, 2);
        for (uint32 i = 0; i < 3; ++i)
        {
            Position const pos = OnGround(boss,
                Ahead(boss, boss->GetOrientation() + float(i) * 2.0f * float(M_PI) / 3.0f, 9.0f));
            TempSummon* trogg = SummonMinion(boss, state, NpcOggleFollower, pos, 35000, nullptr);
            if (!trogg)
                continue;
            Prepare(boss, trogg);
            Anchor(trogg);
            MinionState& minion = Minions[KeyOf(trogg)];
            minion.spell = calls[i];
            minion.castAt = Now() + 2000 + i * 1500;
            minion.flag = i == chosen;
            if (minion.flag)
            {
                Permanent(trogg, trogg, SpellChosenIcon);
                Permanent(trogg, trogg, SpellChosenRage);
            }
            trogg->SetInCombatWithZone();
        }
        boss->TextEmote("Oggleflint calls his followers! One of them is his Chosen!", nullptr, true);
    }

    void FollowerDied(Creature* trogg)
    {
        auto it = Minions.find(KeyOf(trogg));
        if (it == Minions.end())
            return;
        Creature* boss = OwnerOf(trogg, it->second);
        auto owner = Bosses.find(it->second.owner);
        if (!boss || !boss->IsAlive() || owner == Bosses.end())
            return;
        if (it->second.flag)
        {
            SpreadAll(boss, SpellOggleflintFury, 3236, SPELL_SCHOOL_MASK_NORMAL);
            boss->TextEmote("Oggleflint is enraged by the death of his Chosen!", nullptr, true);
            return;
        }
        if (++owner->second.counter == 2)
        {
            Permanent(boss, boss, SpellExposedChieftain);
            boss->TextEmote("Oggleflint's followers have fallen! He is left exposed!", nullptr, true);
        }
    }

    void UpdateTaragaman(Creature* boss, BossState& state)
    {
        RunZones(boss, state);
        if (state.counter != 2 || !Due(state.pendingAt) || !Ready(boss, state))
            return;
        state.counter = 0;
        state.pendingAt = 0;
        boss->TextEmote("Taragaman hungers! Blood pools beneath him!", nullptr, true);
        Begin(boss, state, SpellConsumingHunger, nullptr, 3000, true, false, [](Creature* boss, BossState& state, Unit*)
        {
            AddZone(boss, state, SpellHungerPool, boss->GetPosition(), 5.0f, 3600000, 718);
            Channel(boss, state, SpellHungerChannel, 0, nullptr, 10000, 1000, false,
                [](Creature* boss, BossState&, Unit*)
            {
                std::vector<Player*> players = PlayersNear(boss, 80.0f);
                SendCastGo(boss, SpellHungerDrain, nullptr, AsUnits(players));
                for (Player* player : players)
                {
                    ShareOrHit(boss, player, SpellHungerDrain, 762, 10.0f, SPELL_SCHOOL_MASK_SHADOW);
                    Drag(player, boss->GetPosition(), 4.0f);
                }
                return true;
            });
        });
    }

    std::vector<Creature*> FelEyes(Creature* boss, BossState& state)
    {
        std::vector<Creature*> eyes;
        for (ObjectGuid const& guid : state.adds)
            if (Creature* eye = ObjectAccessor::GetCreature(*boss, guid); eye && eye->IsAlive())
                eyes.push_back(eye);
        return eyes;
    }

    constexpr float FelEyeSpots[10][3] =
    {
        { -361.57f, 180.00f, -22.35f },
        { -357.17f, 188.72f, -22.38f },
        { -353.08f, 196.81f, -22.38f },
        { -356.71f, 206.32f, -22.18f },
        { -365.93f, 208.79f, -21.88f },
        { -376.39f, 196.11f, -21.88f },
        { -375.24f, 187.59f, -21.87f },
        { -375.05f, 176.75f, -21.76f },
        { -376.59f, 166.54f, -21.36f },
        { -363.45f, 165.49f, -21.07f },
    };

    void SpawnFelEye(Creature* boss, BossState& state)
    {
        if (!state.counter)
        {
            state.phase = urand(0, 9);
            state.step = 3 + urand(0, 1);
        }
        uint32 const offsets[3] = { 0, state.step, 7 };
        float const* spot = FelEyeSpots[(state.phase + offsets[std::min<uint32>(state.counter, 2)]) % 10];
        TempSummon* eye = SummonObject(boss, state, NpcFelEye,
            OnGround(boss, Position(spot[0], spot[1], spot[2], 0.0f)), 1000);
        if (!eye)
            return;
        Prepare(boss, eye);
        eye->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        eye->SetUnitFlag(UNIT_FLAG_NON_ATTACKABLE);
        Permanent(eye, eye, SpellFelEyeGlow);
        state.adds.push_back(eye->GetGUID());
        AddZone(boss, state, SpellFelFlamestrike, eye->GetPosition(), 3.0f, 3600000, 0);
    }

    void LinkEyes(Creature* boss, BossState& state)
    {
        std::vector<Creature*> eyes = FelEyes(boss, state);
        if (eyes.size() < 2)
            return;
        std::vector<TempSummon*> anchors;
        for (Creature* eye : eyes)
        {
            Position const center(eye->GetPositionX(), eye->GetPositionY(),
                eye->GetPositionZ() + eye->GetCollisionHeight() * 0.2f, 0.0f);
            TempSummon* anchor = Stalker(boss, state, center, 600000);
            if (!anchor)
                return;
            anchor->SetDisableGravity(true);
            anchors.push_back(anchor);
            state.queue.push_back(anchor->GetGUID());
        }
        for (std::size_t i = 0; i < anchors.size(); ++i)
            SendChannelStart(anchors[i], SpellFelLink, SpellFelLink, anchors[(i + 1) % anchors.size()], 600000);
    }

    constexpr float FelNovaSpeed = 8.0f;
    constexpr float FelNovaRange = 45.0f;

    void FelNova(Creature* boss, BossState& state)
    {
        for (Creature* eye : FelEyes(boss, state))
        {
            Roll roll;
            roll.start = eye->GetPosition();
            roll.length = FelNovaRange;
            roll.at = Now();
            state.rolls.push_back(roll);
            SendCastGo(eye, SpellFelNova, nullptr, {});
            uint32 const travel = uint32(FelNovaRange / FelNovaSpeed * 1000.0f);
            for (uint32 i = 0; i < 12; ++i)
            {
                float const angle = float(i) * float(M_PI) / 6.0f;
                TempSummon* wave = Stalker(boss, state, roll.start, travel + 500);
                if (!wave)
                    continue;
                Apply(wave, wave, SpellFelWave, int32(travel + 500));
                wave->SetWalk(false);
                wave->SetSpeed(MOVE_RUN, FelNovaSpeed / 7.0f, true);
                Position const dest(roll.start.GetPositionX() + std::cos(angle) * FelNovaRange,
                    roll.start.GetPositionY() + std::sin(angle) * FelNovaRange, roll.start.GetPositionZ(), angle);
                wave->GetMotionMaster()->MovePoint(0, dest, FORCED_MOVEMENT_RUN, 0.0f, false);
            }
            eye->DespawnOrUnsummon();
        }
        state.adds.clear();
        for (ObjectGuid const& guid : state.queue)
            Unsummon(boss, guid);
        state.queue.clear();
        DropZones(boss, state, SpellFelFlamestrike);
        for (ObjectGuid const& guid : state.queue)
            if (Creature* anchor = ObjectAccessor::GetCreature(*boss, guid))
            {
                SendChannelStop(anchor);
                anchor->DespawnOrUnsummon();
            }
        state.queue.clear();
    }

    bool Airborne(Creature* boss, Player* player)
    {
        if (player->IsFalling())
            return true;
        float const ground = boss->GetMapHeight(player->GetPositionX(), player->GetPositionY(),
            player->GetPositionZ() + 2.0f);
        return ground > INVALID_HEIGHT && player->GetPositionZ() > ground + 0.8f;
    }

    void RunFelNova(Creature* boss, BossState& state)
    {
        if (state.rolls.empty())
            return;
        std::vector<Player*> players = PlayersNear(boss);
        for (Roll& roll : state.rolls)
        {
            float const front = float(Now() - roll.at) / 1000.0f * FelNovaSpeed;
            for (Player* player : players)
            {
                if (std::find(roll.hit.begin(), roll.hit.end(), player->GetGUID()) != roll.hit.end())
                    continue;
                if (std::fabs(player->GetExactDist2d(roll.start.GetPositionX(),
                    roll.start.GetPositionY()) - front) > 1.5f || Airborne(boss, player))
                    continue;
                roll.hit.push_back(player->GetGUID());
                Hit(boss, player, SpellFelNova, 1031, SPELL_SCHOOL_MASK_FIRE);
            }
        }
        state.rolls.erase(std::remove_if(state.rolls.begin(), state.rolls.end(), [](Roll const& roll)
        {
            return float(Now() - roll.at) / 1000.0f * FelNovaSpeed > roll.length + 2.0f;
        }), state.rolls.end());
    }

    float SegmentDistance(Position const& point, Position const& a, Position const& b)
    {
        float const dx = b.GetPositionX() - a.GetPositionX();
        float const dy = b.GetPositionY() - a.GetPositionY();
        float const length = dx * dx + dy * dy;
        float t = length > 0.0f ? ((point.GetPositionX() - a.GetPositionX()) * dx
            + (point.GetPositionY() - a.GetPositionY()) * dy) / length : 0.0f;
        t = std::clamp(t, 0.0f, 1.0f);
        return point.GetExactDist2d(a.GetPositionX() + t * dx, a.GetPositionY() + t * dy);
    }

    void BurnLinks(Creature* boss, BossState& state)
    {
        std::vector<Creature*> anchors;
        for (ObjectGuid const& guid : state.queue)
            if (Creature* anchor = ObjectAccessor::GetCreature(*boss, guid))
                anchors.push_back(anchor);
        if (anchors.size() < 2)
            return;
        for (Player* player : PlayersNear(boss))
        {
            uint32& next = state.touched[player->GetGUID()];
            if (next && !Due(next))
                continue;
            for (std::size_t i = 0; i < anchors.size(); ++i)
                if (SegmentDistance(player->GetPosition(), anchors[i]->GetPosition(),
                    anchors[(i + 1) % anchors.size()]->GetPosition()) <= 1.0f)
                {
                    Hit(boss, player, SpellNetworkBurn, 2037, SPELL_SCHOOL_MASK_FIRE);
                    next = Now() + 1000;
                    break;
                }
        }
    }

    void UpdateJergosh(Creature* boss, BossState& state)
    {
        RunFelNova(boss, state);
        BurnLinks(boss, state);
        if (state.thrice)
            return;
        if (boss->GetHealthPct() <= 20.0f)
        {
            state.thrice = true;
            boss->TextEmote("The fel eyes burst into a barrage of fel fireballs! Dodge them!", nullptr, true);
            FelNova(boss, state);
            return;
        }
        float const thresholds[3] = { 90.0f, 70.0f, 50.0f };
        if (state.counter < 3 && boss->GetHealthPct() <= thresholds[state.counter])
        {
            SpawnFelEye(boss, state);
            ++state.counter;
            if (!state.first)
                state.first = Now() + 1000;
            if (state.counter == 3)
            {
                LinkEyes(boss, state);
                boss->TextEmote("Jergosh links his fel eyes into a demonic network!", nullptr, true);
            }
            else
                boss->TextEmote("Jergosh opens a fel eye!", nullptr, true);
        }
        if (!Due(state.first))
            return;
        state.first = Now() + (state.counter >= 3 ? 500 : 1000);
        for (Creature* eye : FelEyes(boss, state))
            for (Player* player : PlayersAround(boss, eye->GetPosition(), 5.0f))
                Hit(boss, player, SpellFelPulse, 824, SPELL_SCHOOL_MASK_FIRE);
    }

    bool InToxicTrail(Creature* boss, BossState const& state)
    {
        for (Zone const& zone : state.zones)
            if (zone.spell == SpellToxicTrail
                && boss->GetExactDist2d(zone.pos.GetPositionX(), zone.pos.GetPositionY()) <= zone.radius)
                return true;
        return false;
    }

    void UpdateBazzalan(Creature* boss, BossState& state)
    {
        RunZones(boss, state);
        if (state.pendingAt && Due(state.pendingAt))
        {
            state.pendingAt = 0;
            std::vector<Player*> hit = PlayersAround(boss, state.pendingPos, 5.0f);
            if (!hit.empty())
            {
                SendCastGo(boss, SpellDeadlyAmbush, nullptr, AsUnits(hit));
                uint32 const share = 10199 / uint32(hit.size());
                bool const toxic = InToxicTrail(boss, state);
                for (Player* player : hit)
                {
                    Hit(boss, player, SpellDeadlyAmbush, share, SPELL_SCHOOL_MASK_NORMAL);
                    if (toxic)
                        Hit(boss, player, SpellToxicInstinct, 511, SPELL_SCHOOL_MASK_NATURE);
                }
            }
        }
        if (!state.trailed)
        {
            state.trail = boss->GetPosition();
            state.trailed = true;
        }
        else if (!boss->movespline->Finalized() && state.zones.size() < 40
            && boss->GetExactDist2d(state.trail.GetPositionX(), state.trail.GetPositionY()) >= 5.0f)
        {
            float const heading = state.trail.GetAngle(boss->GetPositionX(), boss->GetPositionY());
            Position const behind(boss->GetPositionX() - std::cos(heading) * 1.5f,
                boss->GetPositionY() - std::sin(heading) * 1.5f, boss->GetPositionZ(), heading);
            AddZone(boss, state, SpellToxicTrail, OnGround(boss, behind), 3.0f, 3600000, 0);
            state.trail = boss->GetPosition();
        }
        if (!state.first)
            state.first = state.start + 10000;
        if (!Due(state.first) || !Ready(boss, state))
            return;
        Player* target = RandomNonTank(boss);
        if (!target)
            return;
        state.first = Now() + 30000;
        state.marked = target->GetGUID();
        CastAura(boss, target, SpellDeadlyMark, 5000);
        CastAura(boss, target, SpellSoakMarkerGreen, 5000);
        boss->TextEmote("Bazzalan marks " + target->GetName() + " for death! Share the ambush!", target, true);
        Begin(boss, state, SpellDeadlyAmbush, target, 5000, true, false,
            [](Creature* boss, BossState& state, Unit* target)
        {
            state.marked.Clear();
            if (!target || !target->IsAlive())
                return;
            state.pendingPos = target->GetPosition();
            state.trailed = false;
            boss->GetMotionMaster()->MoveJump(target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(),
                25.0f, 10.0f);
            state.pendingAt = Now() + uint32(boss->GetExactDist2d(target) / 25.0f * 1000.0f) + 200;
        });
    }

    void UpdatePusillin(Creature* boss, BossState& state)
    {
        if (state.pendingAt && Due(state.pendingAt))
        {
            state.pendingAt = 0;
            ShareAll(boss, boss, SpellImpishNova, 2062, 35.0f, SPELL_SCHOOL_MASK_FIRE);
        }
        if (!state.first)
            state.first = state.start + 8000;
        if (!Due(state.first) || !Ready(boss, state))
            return;
        std::vector<Player*> ranged;
        for (Player* player : PlayersNear(boss, 50.0f))
            if (!IsTank(boss, player) && boss->GetExactDist2d(player) > 8.0f)
                ranged.push_back(player);
        Player* target = ranged.empty() ? RandomNonTank(boss) : RandomOf(ranged);
        if (!target || IsTank(boss, target))
            return;
        state.first = Now() + 14000;
        Position const from = boss->GetPosition();
        Position const to = target->GetPosition();
        SendCastGo(boss, SpellImpishSwap, target, { target });
        target->NearTeleportTo(from.GetPositionX(), from.GetPositionY(), from.GetPositionZ(), target->GetOrientation());
        boss->NearTeleportTo(to.GetPositionX(), to.GetPositionY(), to.GetPositionZ(), boss->GetOrientation());
        state.pendingAt = Now() + 300;
        boss->TextEmote("Pusillin swaps places with " + target->GetName() + "!", target, true);
    }

    constexpr float AltarRuneSpots[3][3] =
    {
        { -25.69f, -441.25f, -37.96f },
        { -25.98f, -454.53f, -37.96f },
        { -20.09f, -448.31f, -37.96f },
    };

    void EndZoneAt(BossState& state, Position const& pos)
    {
        for (Zone& zone : state.zones)
            if (zone.end && zone.pos.GetExactDist2d(&pos) < 0.1f)
                zone.end = Now();
    }

    void AltarRunes(Creature* boss, BossState& state)
    {
        if (!state.runes.empty())
            return;
        for (float const* spot : AltarRuneSpots)
        {
            Rune rune;
            rune.pos = OnGround(boss, Position(spot[0], spot[1], spot[2], 0.0f));
            rune.end = Now() + 8000;
            rune.next = Now() + 1000;
            AddZone(boss, state, SpellAltarRune, rune.pos, 3.0f, 8000, 0);
            state.runes.push_back(rune);
        }
        boss->TextEmote("Shadow runes flare up around the altar! Stand on them to break them!", nullptr, true);
    }

    void UpdateZevrim(Creature* boss, BossState& state)
    {
        RunZones(boss, state);
        for (Rune& rune : state.runes)
        {
            if (PlayersAround(boss, rune.pos, 3.0f).empty())
                rune.since = 0;
            else if (!rune.since)
                rune.since = Now();
            if (rune.since && Now() >= rune.since + 1000)
            {
                EndZoneAt(state, rune.pos);
                rune.end = 0;
                continue;
            }
            if (Now() >= rune.end)
            {
                EndZoneAt(state, rune.pos);
                rune.end = 0;
                HitAll(boss, boss, SpellRuneBurst, 1838, SPELL_SCHOOL_MASK_SHADOW);
                continue;
            }
            if (Due(rune.next))
            {
                rune.next += 1000;
                for (Player* player : PlayersNear(boss))
                    Hit(boss, player, SpellRunePulse, 258, SPELL_SCHOOL_MASK_SHADOW);
            }
        }
        state.runes.erase(std::remove_if(state.runes.begin(), state.runes.end(),
            [](Rune const& rune) { return !rune.end; }), state.runes.end());
    }

    constexpr float HotSpring[12][2] =
    {
        { 15.27f, -410.88f }, { 15.26f, -415.31f }, { 7.28f, -415.10f }, { 7.29f, -437.53f },
        { 11.07f, -437.57f }, { 11.10f, -442.53f }, { -43.39f, -442.55f }, { -43.37f, -437.62f },
        { -38.59f, -437.68f }, { -38.42f, -415.46f }, { -46.58f, -415.26f }, { -46.49f, -410.88f },
    };

    bool InHotSpring(Player* player)
    {
        float const x = player->GetPositionX();
        float const y = player->GetPositionY();
        bool inside = false;
        for (std::size_t i = 0, j = 11; i < 12; j = i++)
        {
            float const xi = HotSpring[i][0], yi = HotSpring[i][1], xj = HotSpring[j][0], yj = HotSpring[j][1];
            if ((yi > y) != (yj > y) && x < (xj - xi) * (y - yi) / (yj - yi) + xi)
                inside = !inside;
        }
        return inside && player->GetPositionZ() < -57.0f;
    }

    void AddHeat(Creature* boss, Player* player, int32 delta)
    {
        if (player->HasAura(SpellOverheated))
            return;
        Aura* aura = player->GetAura(SpellHot);
        int32 const stacks = (aura ? int32(aura->GetStackAmount()) : 0) + delta;
        if (stacks <= 0)
        {
            if (aura)
                player->RemoveAurasDueToSpell(SpellHot);
            return;
        }
        if (stacks >= 100)
        {
            player->RemoveAurasDueToSpell(SpellHot);
            CastAura(boss, player, SpellOverheated, 5000);
            return;
        }
        if (!aura)
            aura = Permanent(boss, player, SpellHot);
        if (!aura)
            return;
        aura->SetStackAmount(uint8(stacks));
        if (AuraEffect* effect = aura->GetEffect(EFFECT_0))
            effect->ChangeAmount(stacks / 10 * 2);
    }

    void HydrolingCollapse(Creature* hydroling)
    {
        Creature* boss = hydroling->FindNearestCreature(NpcHydrospawn, 150.0f);
        if (!boss || !boss->IsInCombat())
            return;
        std::vector<Player*> players = PlayersNear(boss);
        SendCastGo(hydroling, SpellHydrolingCollapse, nullptr, AsUnits(players));
        for (Player* player : players)
            ShareOrHit(boss, player, SpellHydrolingCollapse, 812, 10.0f, SPELL_SCHOOL_MASK_FROST);
    }

    std::map<Key, std::pair<ObjectGuid, uint32>>& HydrolingFocus()
    {
        static std::map<Key, std::pair<ObjectGuid, uint32>> focus;
        return focus;
    }

    void FocusHydroling(Creature* hydroling)
    {
        auto& focus = HydrolingFocus();
        auto it = focus.find(KeyOf(hydroling));
        if (!hydroling->IsAlive())
        {
            if (it != focus.end())
                focus.erase(it);
            return;
        }
        if (it == focus.end())
        {
            if (!hydroling->IsInCombat())
                return;
            Creature* boss = hydroling->FindNearestCreature(NpcHydrospawn, 150.0f);
            Unit* tank = boss ? boss->GetVictim() : nullptr;
            if (!tank)
                return;
            Fixate(hydroling, tank);
            if (hydroling->IsAIEnabled)
                hydroling->AI()->AttackStart(tank);
            focus[KeyOf(hydroling)] = { tank->GetGUID(), Now() + 1000 };
            return;
        }
        if (!it->second.second || !Due(it->second.second))
            return;
        it->second.second = 0;
        if (Unit* tank = ObjectAccessor::GetUnit(*hydroling, it->second.first))
            hydroling->AddThreat(tank, -1000000.0f);
    }

    void UpdateHydrospawn(Creature* boss, BossState& state)
    {
        RunZones(boss, state);
        RunStrikes(state, [boss, &state](Strike const& strike)
        {
            if (TempSummon* spot = Stalker(boss, state, strike.pos, 3000))
                SendCastGo(spot, SpellGeyserSplash, nullptr, {});
            for (Player* player : PlayersAround(boss, strike.pos, 3.0f))
            {
                Hit(boss, player, SpellScaldingGeyser, 734, SPELL_SCHOOL_MASK_FIRE);
                AddHeat(boss, player, 18);
            }
        });
        if (!state.afflictNext || Due(state.afflictNext))
        {
            state.afflictNext = Now() + 1000;
            for (Player* player : PlayersNear(boss))
                AddHeat(boss, player, InHotSpring(player) ? 2 : -2);
        }
        if (!state.first)
            state.first = state.start + 5000;
        if (!Due(state.first))
            return;
        state.first = Now() + 3000;
        Player* target = RandomOf(PlayersNear(boss, 60.0f));
        if (!target)
            return;
        Strike strike;
        strike.pos = OnGround(boss, target->GetPosition());
        strike.at = Now() + 3000;
        state.strikes.push_back(strike);
        if (TempSummon* mark = Stalker(boss, state, strike.pos, 3300))
            Apply(mark, mark, SpellGeyserMark, 3000);
    }

    void UpdateLethtendris(Creature* boss, BossState& state)
    {
        if (state.once || boss->GetHealthPct() > 50.0f || !Ready(boss, state))
            return;
        state.once = true;
        boss->TextEmote("Lethtendris tears open a dark portal!", nullptr, true);
        Begin(boss, state, SpellSummoningRitual, nullptr, 4000, true, false, [](Creature* boss, BossState& state, Unit*)
        {
            Position const pos = OnGround(boss, Ahead(boss, boss->GetOrientation() + float(M_PI) / 2.0f, 5.0f));
            if (TempSummon* portal = Stalker(boss, state, pos, 3600000))
                Permanent(portal, portal, SpellDarkPortal);
            uint32 const pets[3] = { NpcLethVoidwalker, NpcLethSuccubus, NpcLethFelhunter };
            uint32 const health[3] = { 200000, 140000, 146000 };
            uint32 const pick = urand(0, 2);
            TempSummon* pet = SummonMinion(boss, state, pets[pick], pos, health[pick], nullptr);
            if (!pet)
                return;
            Prepare(boss, pet);
            MinionState& minion = Minions[KeyOf(pet)];
            minion.castAt = Now() + 6000;
            minion.endAt = Now() + 10000;
            pet->SetInCombatWithZone();
            if (Unit* victim = boss->GetVictim())
                pet->AI()->AttackStart(victim);
            boss->TextEmote("A demon steps out of the portal!", nullptr, true);
        });
    }

    void EndTorture(Creature* pet, MinionState& minion)
    {
        minion.spell = 0;
        SendChannelStop(pet);
        pet->SetControlled(false, UNIT_STATE_ROOT);
        pet->ClearUnitState(UNIT_STATE_CASTING);
    }

    void UpdateLethVoidwalker(Creature* pet, Creature* boss, MinionState& minion)
    {
        if (minion.spell == SpellVoidSacrifice)
        {
            if (!Due(minion.hitAt))
                return;
            Permanent(boss, boss, SpellVoidShield);
            boss->TextEmote("The voidwalker sacrifices itself to shield Lethtendris!", nullptr, true);
            minion.done = true;
            pet->DespawnOrUnsummon();
            return;
        }
        if (minion.spell == SpellTorture)
        {
            if (!Due(minion.hitAt))
                return;
            minion.hitAt = Now() + 1000;
            if (Player* target = ObjectAccessor::GetPlayer(*pet, minion.target); target && target->IsAlive())
                Hit(pet, target, SpellTorture, 1031, SPELL_SCHOOL_MASK_SHADOW);
            if (--minion.casts == 0)
                EndTorture(pet, minion);
            return;
        }
        if (!minion.flag && pet->GetHealthPct() <= 30.0f)
        {
            minion.flag = true;
            minion.spell = SpellVoidSacrifice;
            minion.hitAt = Now() + 3000;
            pet->StopMoving();
            pet->SetControlled(true, UNIT_STATE_ROOT);
            pet->AddUnitState(UNIT_STATE_CASTING);
            SendCastStart(pet, SpellVoidSacrifice, nullptr, 3000);
            pet->TextEmote("The voidwalker begins to sacrifice itself!", nullptr, true);
            return;
        }
        if (!Due(minion.castAt))
            return;
        minion.castAt = Now() + 8000;
        Player* target = RandomNonTank(boss);
        if (!target)
            return;
        minion.spell = SpellTorture;
        minion.target = target->GetGUID();
        minion.casts = 2;
        minion.hitAt = Now() + 1000;
        CastAura(pet, target, SpellTortureHold, 2000);
        pet->StopMoving();
        pet->SetControlled(true, UNIT_STATE_ROOT);
        pet->AddUnitState(UNIT_STATE_CASTING);
        SendChannelStart(pet, SpellTorture, SpellTorture, target, 2000);
    }

    void UpdateLethSuccubus(Creature* pet, Creature* boss, MinionState& minion)
    {
        if (!Due(minion.castAt))
            return;
        minion.castAt = Now() + 8000;
        Unit* tank = pet->GetVictim();
        if (!tank)
            return;
        std::vector<Player*> others;
        for (Player* player : PlayersNear(boss))
            if (player != tank)
                others.push_back(player);
        std::sort(others.begin(), others.end(),
            [tank](Player* a, Player* b) { return tank->GetExactDist2d(a) < tank->GetExactDist2d(b); });
        std::vector<Unit*> hits { tank };
        for (std::size_t i = 0; i < others.size() && i < 2; ++i)
            hits.push_back(others[i]);
        SendCastGo(pet, SpellShadowLeash, tank, hits);
        for (Unit* unit : hits)
            Hit(pet, unit, SpellShadowLeash, 1738, SPELL_SCHOOL_MASK_SHADOW);
    }

    void UpdateLethFelhunter(Creature* pet, Creature* boss, MinionState& minion)
    {
        if (minion.hitAt && Due(minion.hitAt))
        {
            minion.hitAt = 0;
            if (Player* target = ObjectAccessor::GetPlayer(*pet, minion.target); target && target->IsAlive())
            {
                SendCastGo(pet, SpellNatureOfTheFel, target, { target });
                CastAura(pet, target, SpellFelKnockdown, 1000);
                CastAura(pet, target, SpellFelSilence, 3000);
            }
        }
        if (Due(minion.castAt))
        {
            minion.castAt = Now() + 12000;
            if (Player* healer = Healer(boss))
            {
                SendCastGo(pet, SpellShadowBite, healer, { healer });
                Hit(pet, healer, SpellShadowBite, 1184, SPELL_SCHOOL_MASK_SHADOW);
                if (Aura* aura = CastAura(pet, healer, SpellShadowBiteAbsorb, 30000))
                    if (AuraEffect* effect = aura->GetEffect(EFFECT_0))
                        effect->ChangeAmount(int32(healer->GetMaxHealth() * 3 / 4));
                pet->ModifyHealth(int32(pet->GetMaxHealth() * 12 / 100));
            }
            return;
        }
        if (minion.hitAt || !Due(minion.endAt))
            return;
        minion.endAt = Now() + 15000;
        Player* target = RandomNonTank(boss);
        if (!target)
            return;
        minion.target = target->GetGUID();
        pet->GetMotionMaster()->MoveCharge(target->GetPositionX(), target->GetPositionY(), target->GetPositionZ());
        minion.hitAt = Now() + uint32(pet->GetExactDist(target) / SPEED_CHARGE * 1000.0f) + 150;
    }

    void UpdateLethPet(Creature* pet, MinionState& minion)
    {
        Creature* boss = OwnerOf(pet, minion);
        if (!pet->IsAlive() || !boss || !boss->IsAlive())
        {
            if (pet->IsAlive())
                pet->DespawnOrUnsummon();
            minion.done = true;
            return;
        }
        if (pet->GetEntry() == NpcLethVoidwalker)
            UpdateLethVoidwalker(pet, boss, minion);
        else if (pet->GetEntry() == NpcLethSuccubus)
            UpdateLethSuccubus(pet, boss, minion);
        else
            UpdateLethFelhunter(pet, boss, minion);
    }

    constexpr float BrambleLength = 30.0f;
    constexpr float BrambleSpeed = 30.0f;
    constexpr uint32 BrambleLife = 1000;
    constexpr uint32 BrambleLinger = uint32(BrambleLength / BrambleSpeed * 1000.0f) + BrambleLife;

    void RunBrambles(Creature* boss, BossState& state)
    {
        RunStrikes(state, [boss, &state](Strike const& strike)
        {
            if (strike.kind)
            {
                SpawnSwirl(boss, state, strike);
                return;
            }
            if (TempSummon* thorn = Stalker(boss, state, strike.pos, BrambleLife + 500))
                SendCastGo(thorn, SpellBrambleThorns, nullptr, {});
        });
        if (state.rolls.empty())
            return;
        std::vector<Player*> players = PlayersNear(boss);
        for (Roll& roll : state.rolls)
            for (Player* player : players)
            {
                if (std::find(roll.hit.begin(), roll.hit.end(), player->GetGUID()) != roll.hit.end()
                    || !OnRay(player, roll, 2.0f))
                    continue;
                float const along = (player->GetPositionX() - roll.start.GetPositionX()) * std::cos(roll.angle)
                    + (player->GetPositionY() - roll.start.GetPositionY()) * std::sin(roll.angle);
                uint32 const reach = roll.at + uint32(std::max(0.0f, along) / BrambleSpeed * 1000.0f);
                if (Now() + 150 < reach || Now() > reach + BrambleLife)
                    continue;
                roll.hit.push_back(player->GetGUID());
                SendCastGo(boss, SpellCreepingBramble, player, { player });
                Hit(boss, player, SpellCreepingBramble, 1961, SPELL_SCHOOL_MASK_NATURE);
                CastAura(boss, player, SpellBrambleRoot, 3000);
            }
        state.rolls.erase(std::remove_if(state.rolls.begin(), state.rolls.end(),
            [](Roll const& roll) { return Now() >= roll.at + BrambleLinger; }), state.rolls.end());
    }

    void UpdateTendris(Creature* boss, BossState& state)
    {
        RunBrambles(boss, state);
        if (state.once && boss->HasAura(SpellLivingBark))
        {
            bool alive = false;
            for (ObjectGuid const& guid : state.adds)
                if (Creature* root = ObjectAccessor::GetCreature(*boss, guid); root && root->IsAlive())
                    alive = true;
            if (!alive)
            {
                boss->RemoveAurasDueToSpell(SpellLivingBark);
                boss->RemoveAurasDueToSpell(SpellLivingRoots);
                boss->TextEmote("Tendris' living bark crumbles!", nullptr, true);
            }
        }
        if (!state.once && boss->GetHealthPct() <= 33.0f)
        {
            state.once = true;
            Permanent(boss, boss, SpellLivingBark);
            Permanent(boss, boss, SpellLivingRoots);
            for (uint32 i = 0; i < 3; ++i)
            {
                Position const pos = OnGround(boss,
                    Ahead(boss, boss->GetOrientation() + float(M_PI) / 3.0f + float(i) * 2.0f * float(M_PI) / 3.0f,
                    boss->GetCombatReach() + 1.5f));
                if (TempSummon* root = SummonObject(boss, state, NpcLivingRoot, pos, 30000))
                {
                    Prepare(boss, root);
                    Anchor(root);
                    state.adds.push_back(root->GetGUID());
                }
            }
            boss->TextEmote("Tendris is encased in living bark! Destroy the Living Roots!", nullptr, true);
            return;
        }
        if (!state.first)
            state.first = state.start + 8000;
        if (!Due(state.first) || !Ready(boss, state))
            return;
        std::vector<Player*> picks = Pick(boss, 3);
        if (picks.empty())
            return;
        state.first = Now() + 12000;
        std::vector<float> angles;
        Position const origin = boss->GetPosition();
        for (Player* player : picks)
        {
            float const angle = boss->GetAngle(player);
            uint32 const lane = uint32(angles.size());
            angles.push_back(angle);
            for (uint32 step = 0; step < SwirlSteps; ++step)
            {
                float const along = SwirlSpacing * float(step + 1);
                Strike strike;
                strike.pos = LanePoint(boss, origin, angle, along, SwirlSide(lane, step));
                strike.at = Now() + step * SwirlDelay;
                strike.until = Now() + 2000 + uint32(along / BrambleSpeed * 1000.0f);
                strike.kind = SpellBrambleSwirl;
                state.strikes.push_back(strike);
            }
        }
        boss->TextEmote("Brambles creep through the ground!", nullptr, true);
        Begin(boss, state, SpellCreepingBramble, nullptr, 2000, true, false,
            [angles, origin](Creature* boss, BossState& state, Unit*)
        {
            for (uint32 lane = 0; lane < angles.size(); ++lane)
            {
                Roll roll;
                roll.start = origin;
                roll.angle = angles[lane];
                roll.length = BrambleLength;
                roll.at = Now();
                roll.lane = lane;
                state.rolls.push_back(roll);
                for (uint32 step = 0; step < SwirlSteps; ++step)
                {
                    float const along = SwirlSpacing * float(step + 1);
                    Strike strike;
                    strike.pos = LanePoint(boss, origin, angles[lane], along, SwirlSide(lane, step));
                    strike.at = Now() + uint32(along / BrambleSpeed * 1000.0f) + 1;
                    state.strikes.push_back(strike);
                }
            }
        });
    }

    void BarkThorns(Creature* boss, Unit* attacker)
    {
        BossState* state = StateOf(boss);
        if (!state)
            return;
        uint32& last = state->recent[attacker->GetGUID()];
        if (last && Now() < last + 1000)
            return;
        last = Now();
        Hit(boss, attacker, SpellBarkThorns, 638, SPELL_SCHOOL_MASK_NATURE);
    }

    constexpr uint32 PhaseGnawCharge = 1;
    constexpr uint32 PhaseGnaw = 2;
    constexpr uint32 PhaseThroat = 3;
    constexpr uint32 PhaseRampage = 4;
    constexpr uint32 PhaseRevenge = 9;

    Creature* Companion(Creature* boss, BossState& state)
    {
        if (!state.companion)
            if (Creature* ferra = boss->FindNearestCreature(NpcFerra, 80.0f, true))
                state.companion = ferra->GetGUID();
        Creature* ferra = state.companion ? ObjectAccessor::GetCreature(*boss, state.companion) : nullptr;
        return ferra && ferra->IsAlive() ? ferra : nullptr;
    }

    void EndCompanion(Creature* boss, BossState& state, Creature* ferra)
    {
        if (ferra)
        {
            ferra->RemoveAurasDueToSpell(SpellThroatHunt);
            ferra->SetControlled(false, UNIT_STATE_ROOT);
            ferra->ClearUnitState(UNIT_STATE_CASTING);
            SendChannelStop(ferra);
            if (Player* target = state.marked ? ObjectAccessor::GetPlayer(*boss, state.marked) : nullptr)
                Unfixate(ferra, target);
            if (Unit* victim = boss->GetVictim())
                ferra->AI()->AttackStart(victim);
        }
        state.phase = 0;
        state.marked.Clear();
        state.queue.clear();
    }

    void RunCompanion(Creature* boss, BossState& state, Creature* ferra)
    {
        Player* target = state.marked ? ObjectAccessor::GetPlayer(*boss, state.marked) : nullptr;
        switch (state.phase)
        {
            case PhaseGnawCharge:
                if (!Due(state.step))
                    return;
                if (!target || !target->IsAlive())
                {
                    EndCompanion(boss, state, ferra);
                    return;
                }
                state.phase = PhaseGnaw;
                state.step = Now() + 2000;
                ferra->StopMoving();
                ferra->SetControlled(true, UNIT_STATE_ROOT);
                ferra->AddUnitState(UNIT_STATE_CASTING);
                CastAura(ferra, target, SpellGnawKnockdown, 2000);
                SendChannelStart(ferra, SpellGnaw, SpellGnaw, target, 2000);
                Hit(ferra, target, SpellGnaw, 1612, SPELL_SCHOOL_MASK_NORMAL);
                CastAura(ferra, target, SpellGnawBleed, 8000);
                return;
            case PhaseGnaw:
                if (Due(state.step))
                    EndCompanion(boss, state, ferra);
                return;
            case PhaseThroat:
                if (!target || !target->IsAlive() || Due(state.phaseEnd))
                {
                    EndCompanion(boss, state, ferra);
                    return;
                }
                if (ferra->IsWithinMeleeRange(target))
                {
                    SendCastGo(ferra, SpellGoForTheThroat, target, { target });
                    Hit(ferra, target, SpellGoForTheThroat, 2911, SPELL_SCHOOL_MASK_NORMAL);
                    CastAura(ferra, target, SpellThroatSilence, 5000);
                    EndCompanion(boss, state, ferra);
                }
                return;
            case PhaseRampage:
            {
                if (!Due(state.step))
                    return;
                if (target && target->IsAlive() && ferra->GetExactDist2d(target) <= 6.0f)
                {
                    SendCastGo(ferra, SpellRampage, target, { target });
                    Hit(ferra, target, SpellRampage, 1184, SPELL_SCHOOL_MASK_NORMAL);
                    CastAura(ferra, target, SpellFreshWounds, 15000);
                }
                if (state.queue.empty())
                {
                    EndCompanion(boss, state, ferra);
                    return;
                }
                Player* next = ObjectAccessor::GetPlayer(*boss, state.queue.front());
                state.queue.erase(state.queue.begin());
                if (!next || !next->IsAlive())
                {
                    state.marked.Clear();
                    state.step = Now();
                    return;
                }
                state.marked = next->GetGUID();
                ferra->GetMotionMaster()->MoveCharge(next->GetPositionX(), next->GetPositionY(), next->GetPositionZ());
                state.step = Now() + uint32(ferra->GetExactDist(next) / SPEED_CHARGE * 1000.0f) + 250;
                return;
            }
            default:
                EndCompanion(boss, state, ferra);
                return;
        }
    }

    void RunRevenge(Creature* boss, BossState& state)
    {
        if (state.pendingAt)
        {
            if (!Due(state.pendingAt))
                return;
            state.pendingAt = 0;
            ResetRunRate(boss, state);
            boss->StopMoving();
            boss->SetStandState(UNIT_STAND_STATE_KNEEL);
            boss->Say("No... Not you...", LANG_UNIVERSAL);
            state.phaseEnd = Now() + 3000;
            return;
        }
        if (!Due(state.phaseEnd))
            return;
        state.phase = 0;
        state.phaseEnd = 0;
        boss->SetStandState(UNIT_STAND_STATE_STAND);
        boss->SetReactState(REACT_AGGRESSIVE);
        Permanent(boss, boss, SpellIllyannaGrief);
        boss->TextEmote("Illyanna is consumed by grief and rage!", nullptr, true);
        if (Unit* victim = boss->SelectVictim())
            boss->AI()->AttackStart(victim);
    }

    void IllyannaRevenge(Creature* ferra)
    {
        Creature* boss = ferra->FindNearestCreature(NpcIllyanna, 80.0f, true);
        BossState* state = boss ? StateOf(boss) : nullptr;
        if (!state || state->twice)
            return;
        state->twice = true;
        state->phase = PhaseRevenge;
        state->marked.Clear();
        state->queue.clear();
        std::vector<Player*> players = PlayersNear(boss, 80.0f);
        SendCastGo(boss, SpellIllyannaScream, nullptr, AsUnits(players));
        state->afflicted.clear();
        for (Player* player : players)
        {
            CastAura(boss, player, SpellIllyannaScream, 4000);
            player->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_STATE_COWER);
            state->afflicted.push_back(player->GetGUID());
        }
        state->markEnd = Now() + 4000;
        boss->InterruptNonMeleeSpells(false);
        boss->AttackStop();
        boss->SetReactState(REACT_PASSIVE);
        SetRunRate(boss, *state, 2.0f);
        boss->GetMotionMaster()->Clear();
        boss->GetMotionMaster()->MovePoint(0, ferra->GetPosition(), FORCED_MOVEMENT_RUN);
        state->pendingAt = Now() + uint32(boss->GetExactDist2d(ferra) / 14.0f * 1000.0f) + 300;
    }

    void StopCowering(Creature* boss, BossState& state)
    {
        for (ObjectGuid const& guid : state.afflicted)
            if (Player* player = ObjectAccessor::GetPlayer(*boss, guid))
            {
                player->RemoveAurasDueToSpell(SpellIllyannaScream);
                if (player->GetUInt32Value(UNIT_NPC_EMOTESTATE) == EMOTE_STATE_COWER)
                    player->SetUInt32Value(UNIT_NPC_EMOTESTATE, EMOTE_ONESHOT_NONE);
            }
        state.afflicted.clear();
        state.markEnd = 0;
    }

    void ScaleHealth(Creature* creature, float factor)
    {
        float const pct = creature->GetHealthPct();
        creature->SetStatPctModifier(UNIT_MOD_HEALTH, TOTAL_PCT, factor);
        creature->UpdateMaxHealth();
        creature->SetHealth(std::max<uint32>(1, uint32(creature->GetMaxHealth() * pct / 100.0f)));
    }

    void UpdateIllyanna(Creature* boss, BossState& state)
    {
        if (!state.baseHealth)
        {
            state.baseHealth = 1;
            ScaleHealth(boss, 1.12f);
        }
        if (Due(state.markEnd))
            StopCowering(boss, state);
        if (!state.companionHealth)
            if (Creature* ferra = Companion(boss, state))
            {
                state.companionHealth = 1;
                ScaleHealth(ferra, 1.5f);
            }
        if (state.phase == PhaseRevenge)
        {
            RunRevenge(boss, state);
            return;
        }
        Creature* ferra = Companion(boss, state);
        if (!ferra)
        {
            state.phase = 0;
            return;
        }
        if (state.phase)
        {
            RunCompanion(boss, state, ferra);
            return;
        }
        if (!state.first)
            state.first = state.start + 10000;
        if (!Due(state.first))
            return;
        Player* target = RandomOf(PlayersNear(boss, 60.0f));
        if (!target)
            return;
        state.first = Now() + 20000;
        state.marked = target->GetGUID();
        state.phaseEnd = Now() + 10000;
        SendCastGo(boss, SpellCallOfTheCompanion, target, { target });
        switch (urand(0, 2))
        {
            case 0:
                state.phase = PhaseGnawCharge;
                ferra->GetMotionMaster()->MoveCharge(target->GetPositionX(), target->GetPositionY(),
                    target->GetPositionZ());
                state.step = Now() + uint32(ferra->GetExactDist(target) / SPEED_CHARGE * 1000.0f) + 150;
                boss->TextEmote("Illyanna sends Ferra to maul " + target->GetName() + "!", target, true);
                break;
            case 1:
                state.phase = PhaseThroat;
                Fixate(ferra, target);
                ferra->AI()->AttackStart(target);
                Apply(ferra, ferra, SpellThroatHunt, 10000);
                SendChannelStart(ferra, SpellGoForTheThroat, SpellGoForTheThroat, target, 10000);
                boss->TextEmote("Ferra goes for " + target->GetName() + "'s throat! Run!", target, true);
                break;
            default:
                state.phase = PhaseRampage;
                state.marked.Clear();
                state.queue.clear();
                for (Player* player : Shuffled(PlayersNear(boss, 60.0f)))
                    state.queue.push_back(player->GetGUID());
                state.step = Now();
                boss->TextEmote("Ferra goes on a rampage!", nullptr, true);
                break;
        }
    }

    constexpr float ShadowWaveSpeed = 12.0f;
    constexpr float ShadowWaveLength = 30.0f;

    void UpdatePhantasmalClone(Creature* clone, MinionState& minion)
    {
        Creature* boss = OwnerOf(clone, minion);
        auto owner = Bosses.find(minion.owner);
        if (!clone->IsAlive() || !boss || !boss->IsAlive() || owner == Bosses.end() || Now() >= minion.endAt)
        {
            if (clone->IsAlive())
                clone->DespawnOrUnsummon();
            minion.done = true;
            return;
        }
        if (minion.hitAt)
        {
            if (!Due(minion.hitAt))
                return;
            minion.hitAt = 0;
            Roll roll;
            roll.start = minion.dest;
            roll.angle = minion.dest.GetOrientation();
            roll.length = ShadowWaveLength;
            roll.at = Now();
            Position const end(roll.start.GetPositionX() + std::cos(roll.angle) * roll.length,
                roll.start.GetPositionY() + std::sin(roll.angle) * roll.length, roll.start.GetPositionZ(), roll.angle);
            SendCastGo(clone, SpellShadowWave, nullptr, {}, &end);
            owner->second.rolls.push_back(roll);
            return;
        }
        if (!Due(minion.castAt))
            return;
        Player* target = RandomOf(PlayersNear(boss, 60.0f));
        if (!target)
            return;
        minion.castAt = Now() + 6000;
        float const angle = clone->GetAngle(target);
        minion.dest = Position(clone->GetPositionX(), clone->GetPositionY(), clone->GetPositionZ(), angle);
        clone->SetFacingTo(angle);
        if (TempSummon* from = Stalker(boss, owner->second, minion.dest, 2500))
        {
            from->SetFacingTo(angle);
            SendCastStart(from, SpellShadowWaveMark, nullptr, 2000);
        }
        clone->SetTarget(target->GetGUID());
        clone->CastSpell(clone, SpellShadowWaveCast, TriggerCastFlags(TRIGGERED_IGNORE_GCD
            | TRIGGERED_IGNORE_SPELL_AND_CATEGORY_CD | TRIGGERED_IGNORE_POWER_AND_REAGENT_COST));
        minion.hitAt = Now() + 2000;
    }

    void RunShadowWaves(Creature* boss, BossState& state)
    {
        if (state.rolls.empty())
            return;
        std::vector<Player*> players = PlayersNear(boss);
        for (Roll& roll : state.rolls)
        {
            float const front = float(Now() - roll.at) / 1000.0f * ShadowWaveSpeed;
            for (Player* player : players)
            {
                if (std::find(roll.hit.begin(), roll.hit.end(), player->GetGUID()) != roll.hit.end()
                    || !OnRay(player, roll, 2.0f))
                    continue;
                float const along = (player->GetPositionX() - roll.start.GetPositionX()) * std::cos(roll.angle)
                    + (player->GetPositionY() - roll.start.GetPositionY()) * std::sin(roll.angle);
                if (along > front || along < front - 3.0f)
                    continue;
                roll.hit.push_back(player->GetGUID());
                Hit(boss, player, SpellShadowWave, 1838, SPELL_SCHOOL_MASK_SHADOW);
                Knock(player, player->GetPositionX() - std::cos(roll.angle),
                    player->GetPositionY() - std::sin(roll.angle), 12.0f, 5.0f);
            }
        }
        state.rolls.erase(std::remove_if(state.rolls.begin(), state.rolls.end(), [](Roll const& roll)
        {
            return float(Now() - roll.at) / 1000.0f * ShadowWaveSpeed > roll.length + 3.0f;
        }), state.rolls.end());
    }

    void UpdateKalendris(Creature* boss, BossState& state)
    {
        RunShadowWaves(boss, state);
        if (!state.first)
            state.first = state.start + 10000;
        if (!Due(state.first) || !Ready(boss, state))
            return;
        state.first = Now() + 25000;
        boss->TextEmote("Kalendris projects phantasmal clones!", nullptr, true);
        Begin(boss, state, SpellPhantasmalShockwave, nullptr, 2000, true, false,
            [](Creature* boss, BossState& state, Unit*)
        {
            for (uint32 i = 0; i < 3; ++i)
            {
                float const angle = frand(0.0f, 2.0f * float(M_PI));
                Position pos = Ahead(boss, angle, frand(10.0f, 16.0f));
                if (!boss->IsWithinLOS(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ() + 2.0f))
                    pos = Ahead(boss, angle, 5.0f);
                TempSummon* clone = SummonObject(boss, state, NpcPhantasmalClone, OnGround(boss, pos), 27000);
                if (!clone)
                    continue;
                Prepare(boss, clone);
                Permanent(clone, clone, SpellPhantasmalForm);
                MinionState& minion = Minions[KeyOf(clone)];
                minion.castAt = Now() + 1000 + i * 1500;
                minion.endAt = Now() + 18500;
            }
        });
    }

    constexpr float StompThresholds[3] = { 90.0f, 60.0f, 30.0f };

    void ArcaneOverload(Creature* boss, BossState& state)
    {
        state.once = true;
        boss->InterruptNonMeleeSpells(false);
        Apply(boss, boss, SpellArcaneOverload, 15000);
        Channel(boss, state, SpellArcaneOverloadChannel, SpellArcaneOverloadChannel, nullptr, 15000, 1000, false,
            [](Creature*, BossState&, Unit*) { return true; });
        state.pendingAt = Now() + 15000;
        for (Player* player : PlayersNear(boss))
            for (uint32 i = 0; i < 5; ++i)
            {
                float const angle = frand(0.0f, 2.0f * float(M_PI));
                float distance = frand(5.0f, 20.0f);
                Position pos(player->GetPositionX() + std::cos(angle) * distance,
                    player->GetPositionY() + std::sin(angle) * distance, player->GetPositionZ());
                if (!player->IsWithinLOS(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ() + 2.0f))
                {
                    distance = 5.0f;
                    pos = Position(player->GetPositionX() + std::cos(angle) * distance,
                        player->GetPositionY() + std::sin(angle) * distance, player->GetPositionZ());
                }
                pos = OnGround(boss, pos);
                pos.m_positionZ += 1.0f;
                TempSummon* orb = SummonObject(boss, state, NpcArcaneOrb, pos, 1);
                if (!orb)
                    continue;
                Prepare(boss, orb);
                orb->SetDisableGravity(true);
                Minions[KeyOf(orb)].endAt = Now() + 15000;
            }
        boss->TextEmote("Immol'thar overloads with arcane energy! "
            "Gather the arcane orbs to shield yourself from the blast!", nullptr, true);
    }

    void UpdateImmolthar(Creature* boss, BossState& state)
    {
        if (Due(state.pendingAt))
        {
            state.pendingAt = 0;
            boss->RemoveAurasDueToSpell(SpellArcaneOverload);
            boss->TextEmote("Immol'thar's arcane shield explodes!", nullptr, true);
            SpreadAll(boss, SpellOverloadBlast, 5332, SPELL_SCHOOL_MASK_SHADOW);
        }
        if (!state.once && boss->GetHealthPct() <= 50.0f && Ready(boss, state))
        {
            ArcaneOverload(boss, state);
            return;
        }
        if (state.counter >= 3 || boss->GetHealthPct() > StompThresholds[state.counter] || !Ready(boss, state))
            return;
        ++state.counter;
        boss->TextEmote("Immol'thar prepares an Unstable Stomp! Interrupt him!", nullptr, true);
        Begin(boss, state, SpellUnstableStomp, nullptr, 3000, true, true, [](Creature* boss, BossState& state, Unit*)
        {
            Channel(boss, state, SpellUnstableStompChannel, SpellUnstableStompChannel, nullptr, 5000, 1000, false,
                [](Creature* boss, BossState&, Unit*)
            {
                std::vector<Player*> players = PlayersNear(boss);
                SendCastGo(boss, SpellStompQuake, nullptr, AsUnits(players));
                for (Player* player : players)
                {
                    ShareOrHit(boss, player, SpellStompQuake, 913, 15.0f, SPELL_SCHOOL_MASK_NORMAL);
                    CastAura(boss, player, SpellShaken, 15000);
                }
                return true;
            });
        });
    }

    void UpdateArcaneOrb(Creature* orb, MinionState& minion)
    {
        Creature* boss = OwnerOf(orb, minion);
        if (!orb->IsAlive() || !boss || !boss->IsAlive() || Now() >= minion.endAt)
        {
            if (orb->IsAlive())
                orb->DespawnOrUnsummon();
            minion.done = true;
            return;
        }
        std::vector<Player*> nearby = PlayersAround(orb, orb->GetPosition(), 3.0f);
        if (nearby.empty())
            return;
        Player* player = nearby.front();
        if (Aura* ward = player->GetAura(SpellArcaneWard))
            ward->ModStackAmount(1);
        else
            Apply(player, player, SpellArcaneWard, 15000);
        orb->DespawnOrUnsummon();
        minion.done = true;
    }

    void CloseBook(Creature* book, MinionState& minion, Unit* credit)
    {
        minion.done = true;
        SendChannelStop(book);
        Unsummon(book, minion.from);
        if (Player* target = minion.target ? ObjectAccessor::GetPlayer(*book, minion.target) : nullptr)
        {
            target->RemoveAurasDueToSpell(SpellBookSilence);
            target->RemoveAurasDueToSpell(SpellDecayWither);
        }
        if (book->GetEntry() == NpcBookOfDecay)
            if (Creature* boss = OwnerOf(book, minion))
                boss->RemoveAurasDueToSpell(SpellDecayEmpower);
        if (!book->IsAlive())
        {
            book->DespawnOrUnsummon(Milliseconds(3000));
            return;
        }
        if (credit)
        {
            book->TextEmote(credit->GetName() + " slams the " + book->GetName() + " shut!", credit, false);
            Unit::Kill(credit, book);
            book->DespawnOrUnsummon(Milliseconds(3000));
            return;
        }
        book->DespawnOrUnsummon();
    }

    Player* SilenceTarget(Creature* boss)
    {
        std::vector<Player*> casters;
        for (Player* player : PlayersNear(boss))
            if (!IsTank(boss, player) && player->GetMaxPower(POWER_MANA) > 0)
                casters.push_back(player);
        return casters.empty() ? RandomNonTank(boss) : RandomOf(casters);
    }

    void OpenBook(Creature* boss, BossState& state, TempSummon* book, MinionState& minion)
    {
        switch (book->GetEntry())
        {
            case NpcBookOfFlames:
                SendChannelStart(book, SpellBookOfFlames, SpellBookOfFlames, nullptr, 20000);
                break;
            case NpcBookOfSilence:
                if (Player* target = SilenceTarget(boss))
                {
                    minion.target = target->GetGUID();
                    CastAura(book, target, SpellBookSilence, 20000);
                    SendChannelStart(book, SpellBookOfSilence, SpellSilenceBeam, target, 20000);
                }
                break;
            default:
                if (Player* healer = Healer(boss))
                {
                    minion.target = healer->GetGUID();
                    CastAura(book, healer, SpellDecayWither, 20000);
                    SendChannelStart(book, SpellBookOfDecay, SpellDecayBeam, healer, 20000);
                }
                Apply(book, boss, SpellDecayEmpower, 20000);
                if (TempSummon* link = Stalker(boss, state, book->GetPosition(), 20000))
                {
                    link->SetDisableGravity(true);
                    SendChannelStart(link, SpellBookOfDecay, SpellDecayBeam, boss, 20000);
                    minion.from = link->GetGUID();
                }
                break;
        }
    }

    void UpdateTortheldrin(Creature* boss, BossState& state)
    {
        if (!state.first)
            state.first = state.start + 15000;
        if (!Due(state.first) || !Ready(boss, state))
            return;
        std::vector<Player*> picks = Pick(boss, 3);
        if (picks.empty())
            return;
        state.first = Now() + 45000;
        SendCastGo(boss, SpellForbiddenKnowledge, nullptr, {});
        boss->TextEmote("Prince Tortheldrin opens his forbidden books! Interrupt or control them to close them!",
            nullptr, true);
        std::vector<uint32> books = { NpcBookOfFlames, NpcBookOfSilence, NpcBookOfDecay };
        Acore::Containers::RandomShuffle(books);
        for (std::size_t i = 0; i < books.size(); ++i)
        {
            Player* anchor = picks[i % picks.size()];
            Position pos = OnGround(boss, anchor->GetFirstCollisionPosition(5.0f, float(M_PI)));
            pos.m_positionZ += 2.5f;
            TempSummon* book = SummonObject(boss, state, books[i], pos, 30000);
            if (!book)
                continue;
            Prepare(boss, book);
            book->SetDisableGravity(true);
            book->SetFacingToObject(anchor);
            book->SetInCombatWithZone();
            MinionState& minion = Minions[KeyOf(book)];
            minion.endAt = Now() + 20000;
            minion.castAt = Now() + 1000;
            OpenBook(boss, state, book, minion);
        }
    }

    void UpdateBook(Creature* book, MinionState& minion)
    {
        Creature* boss = OwnerOf(book, minion);
        if (Unit* credit = book->IsAlive() ? Controller(book) : nullptr)
        {
            CloseBook(book, minion, credit);
            return;
        }
        if (!book->IsAlive() || !boss || !boss->IsAlive() || Now() >= minion.endAt)
        {
            CloseBook(book, minion, nullptr);
            return;
        }
        if (book->GetEntry() != NpcBookOfFlames || !Due(minion.castAt))
            return;
        minion.castAt += 1000;
        std::vector<Player*> players = PlayersNear(boss);
        SendCastGo(book, SpellFlamePulse, nullptr, AsUnits(players));
        for (Player* player : players)
            ShareOrHit(book, player, SpellFlamePulse, 737, 10.0f, SPELL_SCHOOL_MASK_FIRE);
    }

    constexpr float ChallengeThresholds[2] = { 66.0f, 33.0f };
    constexpr float GroundbreakerSpeed = 20.0f;
    constexpr float GroundbreakerLength = 30.0f;

    bool StartChallenge(Creature* boss, Player* a, Player* b)
    {
        if (a->duel || b->duel)
            return false;
        Map* map = boss->GetMap();
        GameObject* flag = new GameObject();
        G3D::Quat const rotation = G3D::Quat::fromAxisAngleRotation(G3D::Vector3::unitZ(), a->GetOrientation());
        if (!flag->Create(map->GenerateLowGuid<HighGuid::GameObject>(), 21680, map, a->GetPhaseMask(),
                (a->GetPositionX() + b->GetPositionX()) / 2.0f, (a->GetPositionY() + b->GetPositionY()) / 2.0f,
                    a->GetPositionZ(),
                a->GetOrientation(), rotation, 0, GO_STATE_READY))
        {
            delete flag;
            return false;
        }
        flag->SetUInt32Value(GAMEOBJECT_FACTION, a->GetFaction());
        flag->SetUInt32Value(GAMEOBJECT_LEVEL, a->GetLevel() + 1);
        flag->SetRespawnTime(0);
        flag->SetSpellId(7266);
        a->AddGameObject(flag);
        map->AddToMap(flag, true);
        a->duel = std::make_unique<DuelInfo>(b, a, false);
        b->duel = std::make_unique<DuelInfo>(a, a, false);
        a->SetGuidValue(PLAYER_DUEL_ARBITER, flag->GetGUID());
        b->SetGuidValue(PLAYER_DUEL_ARBITER, flag->GetGUID());
        time_t const now = GameTime::GetGameTime().count();
        for (Player* player : { a, b })
        {
            player->duel->StartTime = now + 3;
            player->duel->State = DUEL_STATE_COUNTDOWN;
            player->SendDuelCountdown(3000);
        }
        return true;
    }

    void EndOgreChallenge(Creature* boss, BossState& state)
    {
        for (ObjectGuid const& guid : { state.tetherA, state.tetherB })
            if (Player* player = guid ? ObjectAccessor::GetPlayer(*boss, guid) : nullptr)
            {
                player->RemoveAurasDueToSpell(SpellOgreDuel);
                if (player->duel && player->duel->State != DUEL_STATE_COMPLETED)
                    player->DuelComplete(DUEL_INTERRUPTED);
            }
        state.tetherA.Clear();
        state.tetherB.Clear();
        state.markEnd = 0;
        boss->ForceValuesUpdateAtIndex(UNIT_FIELD_FLAGS);
    }

    bool DuelBlocked(Unit* attacker, Unit* victim)
    {
        if (!attacker || !victim || attacker == victim)
            return false;
        Player* fighter = attacker->GetCharmerOrOwnerPlayerOrPlayerItself();
        if (!fighter || !fighter->HasAura(SpellOgreDuel) || !IsMythicClassic(fighter))
            return false;
        Player* opponent = fighter->duel ? fighter->duel->Opponent : nullptr;
        return !opponent || victim->GetCharmerOrOwnerPlayerOrPlayerItself() != opponent;
    }

    void RunChallenge(Creature* boss, BossState& state)
    {
        if (!state.tetherA)
            return;
        Player* a = ObjectAccessor::GetPlayer(*boss, state.tetherA);
        Player* b = ObjectAccessor::GetPlayer(*boss, state.tetherB);
        bool const alive = a && b && a->IsAlive() && b->IsAlive();
        bool const running = alive && a->duel && b->duel && a->duel->Opponent == b
            && a->duel->State != DUEL_STATE_COMPLETED;
        Player* loser = nullptr;
        if (alive && (!running || a->duel->State == DUEL_STATE_IN_PROGRESS))
        {
            if (a->GetHealthPct() <= 10.0f && a->GetHealthPct() <= b->GetHealthPct())
                loser = a;
            else if (b->GetHealthPct() <= 10.0f)
                loser = b;
        }
        if (running && !loser && !Due(state.markEnd))
        {
            for (Player* fighter : { a, b })
                if (Unit* victim = fighter->GetVictim(); victim && DuelBlocked(fighter, victim))
                    fighter->AttackStop();
            return;
        }
        EndOgreChallenge(boss, state);
        if (!loser)
            return;
        Player* winner = loser == a ? b : a;
        CastAura(boss, loser, SpellChallengeLost, 3000);
        Apply(winner, winner, SpellChallengeWon, 30000);
        boss->TextEmote(winner->GetName() + " wins Mol'dar's challenge!", winner, true);
    }

    void RunGroundWaves(Creature* boss, BossState& state)
    {
        if (state.rolls.empty())
            return;
        std::vector<Player*> players = PlayersNear(boss);
        for (Roll& roll : state.rolls)
        {
            float const front = float(Now() - roll.at) / 1000.0f * GroundbreakerSpeed;
            for (Player* player : players)
            {
                if (std::find(roll.hit.begin(), roll.hit.end(), player->GetGUID()) != roll.hit.end()
                    || !OnRay(player, roll, 2.5f))
                    continue;
                float const along = (player->GetPositionX() - roll.start.GetPositionX()) * std::cos(roll.angle)
                    + (player->GetPositionY() - roll.start.GetPositionY()) * std::sin(roll.angle);
                if (along > front || along < front - 4.0f)
                    continue;
                roll.hit.push_back(player->GetGUID());
                Hit(boss, player, SpellGroundbreaker, 2437, SPELL_SCHOOL_MASK_NORMAL);
                Knock(player, player->GetPositionX() - std::cos(roll.angle),
                    player->GetPositionY() - std::sin(roll.angle), 6.0f, 6.0f);
            }
        }
        state.rolls.erase(std::remove_if(state.rolls.begin(), state.rolls.end(), [](Roll const& roll)
        {
            return float(Now() - roll.at) / 1000.0f * GroundbreakerSpeed > roll.length + 4.0f;
        }), state.rolls.end());
    }

    void UpdateMoldar(Creature* boss, BossState& state)
    {
        RunChallenge(boss, state);
        RunGroundWaves(boss, state);
        if (state.counter < 2 && !state.tetherA && boss->GetHealthPct() <= ChallengeThresholds[state.counter])
        {
            ++state.counter;
            Player* healer = Healer(boss);
            std::vector<Player*> fighters;
            for (Player* player : Shuffled(PlayersNear(boss, 60.0f)))
                if (fighters.size() < 2 && !IsTank(boss, player) && player != healer && !player->duel)
                    fighters.push_back(player);
            if (fighters.size() == 2 && StartChallenge(boss, fighters[0], fighters[1]))
            {
                state.tetherA = fighters[0]->GetGUID();
                state.tetherB = fighters[1]->GetGUID();
                state.markEnd = Now() + 60000;
                for (Player* fighter : fighters)
                    CastAura(boss, fighter, SpellOgreDuel, 60000);
                boss->ForceValuesUpdateAtIndex(UNIT_FIELD_FLAGS);
                SendCastGo(boss, SpellOgresChallenge, nullptr, AsUnits(fighters));
                boss->TextEmote("Mol'dar demands a contest! " + fighters[0]->GetName() + " and "
                    + fighters[1]->GetName() + " must fight each other!", nullptr, true);
            }
        }
        if (!state.second)
            state.second = state.start + 10000;
        if (!Due(state.second) || !Ready(boss, state))
            return;
        std::vector<Player*> targets = Pick(boss, 2);
        if (targets.empty())
            return;
        state.second = Now() + 20000;
        std::vector<float> angles;
        Position const origin = boss->GetPosition();
        for (Player* target : targets)
        {
            float const angle = boss->GetAngle(target);
            uint32 const lane = uint32(angles.size());
            angles.push_back(angle);
            for (uint32 step = 0; step < SwirlSteps; ++step)
            {
                float const along = SwirlSpacing * float(step + 1);
                Strike strike;
                strike.pos = LanePoint(boss, origin, angle, along, SwirlSide(lane, step));
                strike.until = Now() + 2000 + uint32(along / GroundbreakerSpeed * 1000.0f);
                strike.kind = SpellGroundbreakerLane;
                SpawnSwirl(boss, state, strike);
            }
        }
        boss->TextEmote("Mol'dar raises his fists to break the ground!", nullptr, true);
        Begin(boss, state, SpellGroundbreaker, nullptr, 2000, true, false,
            [angles](Creature* boss, BossState& state, Unit*)
        {
            for (float angle : angles)
            {
                Roll roll;
                roll.start = boss->GetPosition();
                roll.angle = angle;
                roll.length = GroundbreakerLength;
                roll.at = Now();
                Position const end(roll.start.GetPositionX() + std::cos(angle) * roll.length,
                    roll.start.GetPositionY() + std::sin(angle) * roll.length, roll.start.GetPositionZ(), angle);
                SendCastGo(boss, SpellGroundbreaker, nullptr, {}, &end);
                state.rolls.push_back(roll);
            }
        });
    }

    uint32 BrewOf(uint32 entry)
    {
        switch (entry)
        {
            case NpcRedBrew: return SpellRedBrew;
            case NpcGreenBrew: return SpellGreenBrew;
            default: return SpellBlueBrew;
        }
    }

    uint32 TossOf(uint32 entry)
    {
        switch (entry)
        {
            case NpcRedBrew: return SpellRedBrewToss;
            case NpcGreenBrew: return SpellGreenBrewToss;
            default: return SpellBlueBrewToss;
        }
    }

    void RunBrews(Creature* boss, BossState& state)
    {
        for (Brew& brew : state.brews)
        {
            Player* player = ObjectAccessor::GetPlayer(*boss, brew.player);
            if (!player || !player->IsAlive())
            {
                brew.end = 0;
                continue;
            }
            if (brew.spell == SpellGreenBrew && Due(brew.next))
            {
                brew.next += 8000;
                AddZone(boss, state, SpellGreenBrewPuddle, player->GetPosition(), 5.0f, 600000, 812);
            }
            if (!Due(brew.end))
                continue;
            brew.end = 0;
            if (brew.spell == SpellRedBrew)
            {
                CastAura(boss, player, SpellRedBrewHangover, 5000);
                std::vector<Player*> players = PlayersNear(boss);
                SendCastGo(player, SpellRedBrewNova, nullptr, AsUnits(players));
                for (Player* target : players)
                    Hit(boss, target, SpellRedBrewNova, 3046, SPELL_SCHOOL_MASK_FIRE);
            }
            else if (brew.spell == SpellBlueBrew)
            {
                CastAura(boss, player, SpellBlueBrewFrozen, 10000);
                CastAura(boss, player, SpellBlueBrewChill, 7000);
            }
        }
        state.brews.erase(std::remove_if(state.brews.begin(), state.brews.end(),
            [](Brew const& brew) { return !brew.end; }), state.brews.end());
    }

    void UpdateKreeg(Creature* boss, BossState& state)
    {
        RunZones(boss, state);
        if (Due(state.markEnd))
        {
            state.markEnd = 0;
            boss->SetControlled(false, UNIT_STATE_STUNNED);
        }
        RunStrikes(state, [boss, &state](Strike const& strike)
        {
            TempSummon* bottle = SummonObject(boss, state, strike.kind, strike.pos, 2000);
            if (!bottle)
                return;
            Prepare(boss, bottle);
            Permanent(bottle, bottle, SpellBrewCircle);
        });
        RunBrews(boss, state);
        if (!state.first)
            state.first = state.start + 12000;
        if (!Due(state.first) || !Ready(boss, state))
            return;
        state.first = Now() + 30000;
        std::vector<uint32> kinds = { NpcRedBrew, NpcGreenBrew, NpcBlueBrew };
        Acore::Containers::RandomShuffle(kinds);
        for (uint32 i = 0; i < 2; ++i)
        {
            float const angle = frand(0.0f, 2.0f * float(M_PI));
            Position pos = Ahead(boss, angle, frand(8.0f, 15.0f));
            if (!boss->IsWithinLOS(pos.GetPositionX(), pos.GetPositionY(), pos.GetPositionZ() + 2.0f))
                pos = Ahead(boss, angle, 5.0f);
            pos = OnGround(boss, pos);
            SendCastGo(boss, TossOf(kinds[i]), nullptr, {}, &pos);
            Strike strike;
            strike.pos = pos;
            strike.at = Now() + uint32(boss->GetExactDist2d(pos.GetPositionX(),
                pos.GetPositionY()) / 15.0f * 1000.0f) + 100;
            strike.kind = kinds[i];
            state.strikes.push_back(strike);
        }
        boss->TextEmote("Kreeg tosses his brews around! Drink them or smash them!", nullptr, true);
    }

    void UpdateBrewBottle(Creature* bottle, MinionState& minion)
    {
        Creature* boss = OwnerOf(bottle, minion);
        BossState* state = boss ? StateOf(boss) : nullptr;
        if (!bottle->IsAlive() || !boss || !boss->IsAlive() || !state)
        {
            if (bottle->IsAlive())
                bottle->DespawnOrUnsummon();
            else
            {
                SendCastGo(bottle, SpellBrewShatter, nullptr, {});
                bottle->DespawnOrUnsummon(Milliseconds(1000));
            }
            minion.done = true;
            return;
        }
        std::vector<Player*> nearby = PlayersAround(bottle, bottle->GetPosition(), 2.5f);
        if (nearby.empty())
            return;
        uint32 const spell = BrewOf(bottle->GetEntry());
        Player* drinker = nullptr;
        for (Player* player : nearby)
            if (Apply(player, player, spell, 15000))
            {
                drinker = player;
                break;
            }
        if (!drinker)
            return;
        state->brews.erase(std::remove_if(state->brews.begin(), state->brews.end(), [drinker, spell](Brew const& brew)
        {
            return brew.player == drinker->GetGUID() && brew.spell == spell;
        }), state->brews.end());
        Brew brew;
        brew.player = drinker->GetGUID();
        brew.spell = spell;
        brew.end = Now() + 15000;
        brew.next = Now();
        state->brews.push_back(brew);
        boss->TextEmote(drinker->GetName() + " drinks the " + bottle->GetName() + "!", nullptr, true);
        bottle->DespawnOrUnsummon();
        minion.done = true;
    }

    void BrewProc(Creature* boss, Player* player)
    {
        static bool active = false;
        if (active)
            return;
        active = true;
        if (player->HasAura(SpellRedBrew) && roll_chance_i(7))
        {
            std::vector<Player*> hit = PlayersAround(boss, boss->GetPosition(), 8.0f);
            SendCastGo(boss, SpellRedBrewBlast, nullptr, AsUnits(hit));
            Hit(player, boss, SpellRedBrewBlast, 1219, SPELL_SCHOOL_MASK_FIRE);
            for (Player* target : hit)
            {
                Hit(boss, target, SpellRedBrewBlast, 1219, SPELL_SCHOOL_MASK_FIRE);
                Knock(target, boss->GetPositionX(), boss->GetPositionY(), 10.0f, 6.0f);
            }
        }
        if (boss->IsAlive() && player->HasAura(SpellGreenBrew) && !boss->HasAura(SpellGreenBrewPoison)
            && roll_chance_i(7))
        {
            Apply(player, boss, SpellGreenBrewPoison, 0);
            boss->TextEmote("Kreeg is poisoned by the green brew!", nullptr, true);
        }
        if (boss->IsAlive() && player->HasAura(SpellBlueBrew) && !boss->HasAura(SpellBlueBrewFreeze)
            && roll_chance_i(7))
            if (BossState* state = StateOf(boss))
            {
                Apply(player, boss, SpellBlueBrewFreeze, 3000);
                boss->SetControlled(true, UNIT_STATE_STUNNED);
                state->markEnd = Now() + 3000;
                boss->TextEmote("Kreeg is frozen solid by the blue brew!", nullptr, true);
            }
        active = false;
    }

    void UpdateFengus(Creature* boss, BossState& state)
    {
        RunStrikes(state, [boss](Strike const& strike)
        {
            std::vector<Player*> hit = PlayersAround(boss, strike.pos, 5.0f);
            if (Player* thrown = ObjectAccessor::GetPlayer(*boss, strike.target); thrown && thrown->IsAlive()
                && std::find(hit.begin(), hit.end(), thrown) == hit.end())
                hit.push_back(thrown);
            SendCastGo(boss, SpellOgreTossImpact, nullptr, AsUnits(hit), &strike.pos);
            uint32 const share = 12187 / uint32(std::max<std::size_t>(hit.size(), 1));
            for (Player* player : hit)
                Hit(boss, player, SpellOgreTossImpact, share, SPELL_SCHOOL_MASK_NORMAL);
        });
        if (Unit* target = Arrived(boss, state))
        {
            Player* victim = target->ToPlayer();
            if (!victim)
                return;
            Player* other = RandomOther(boss, victim);
            Position land = other ? other->GetPosition() : Ahead(boss, boss->GetOrientation(), 15.0f);
            float const offset = frand(0.0f, 2.0f * float(M_PI));
            land = OnGround(boss,
                Position(land.GetPositionX() + std::cos(offset) * 2.0f, land.GetPositionY() + std::sin(offset) * 2.0f,
                land.GetPositionZ()));
            state.pendingPos = land;
            CastAura(boss, victim, SpellOgreGrab, 7000);
            Position const hold = Ahead(boss, boss->GetOrientation(), 1.5f);
            victim->NearTeleportTo(hold.GetPositionX(), hold.GetPositionY(), boss->GetPositionZ() + 1.0f,
                victim->GetOrientation());
            if (TempSummon* mark = Stalker(boss, state, land, 7000))
                Apply(mark, mark, SpellSoakMarkerBrown, 7000);
            boss->TextEmote("Fengus grabs " + victim->GetName()
                + (other ? " and prepares to hurl them at " + other->GetName() + "!" : " and prepares to hurl them!"),
                victim, true);
            Begin(boss, state, SpellOgreToss, victim, 5000, true, false, [](Creature*, BossState& state, Unit* target)
            {
                Player* victim = target ? target->ToPlayer() : nullptr;
                if (!victim || !victim->IsAlive())
                    return;
                victim->RemoveAurasDueToSpell(SpellOgreGrab);
                Position const land = state.pendingPos;
                float const dx = land.GetPositionX() - victim->GetPositionX();
                float const dy = land.GetPositionY() - victim->GetPositionY();
                float const speedZ = 12.0f;
                float const flight = 2.0f * speedZ / 19.29f;
                float const speedXY = std::max(std::sqrt(dx * dx + dy * dy) / flight, 1.0f);
                float const angle = std::atan2(dy, dx);
                Knock(victim, victim->GetPositionX() - std::cos(angle), victim->GetPositionY() - std::sin(angle),
                    speedXY, speedZ);
                Strike strike;
                strike.pos = land;
                strike.at = Now() + uint32(flight * 1000.0f) + 200;
                strike.target = victim->GetGUID();
                state.strikes.push_back(strike);
            });
            return;
        }
        if (state.chaseAt)
            return;
        if (!state.first)
            state.first = state.start + 15000;
        if (!Due(state.first) || !Ready(boss, state))
            return;
        Player* target = RandomNonTank(boss);
        if (!target)
            return;
        state.first = Now() + 28000;
        ChargeTo(boss, state, target);
    }

    bool Crossing(Position const& a1, Position const& a2, Position const& b1, Position const& b2, Position& at)
    {
        float const rx = a2.GetPositionX() - a1.GetPositionX();
        float const ry = a2.GetPositionY() - a1.GetPositionY();
        float const sx = b2.GetPositionX() - b1.GetPositionX();
        float const sy = b2.GetPositionY() - b1.GetPositionY();
        float const denom = rx * sy - ry * sx;
        if (std::fabs(denom) < 0.0001f)
            return false;
        float const qx = b1.GetPositionX() - a1.GetPositionX();
        float const qy = b1.GetPositionY() - a1.GetPositionY();
        float const t = (qx * sy - qy * sx) / denom;
        float const u = (qx * ry - qy * rx) / denom;
        if (t < 0.0f || t > 1.0f || u < 0.0f || u > 1.0f)
            return false;
        at = Position(a1.GetPositionX() + t * rx, a1.GetPositionY() + t * ry, a1.GetPositionZ());
        return true;
    }

    constexpr float ExecutionLength = 30.0f;
    constexpr float ExecutionReach = 5.0f;

    Position LaneEnd(Unit* from, Unit* to)
    {
        float const angle = from->GetAngle(to);
        return Position(from->GetPositionX() + std::cos(angle) * ExecutionLength,
            from->GetPositionY() + std::sin(angle) * ExecutionLength, from->GetPositionZ());
    }

    void ClearExecutionLanes(Creature* boss, BossState& state)
    {
        for (ObjectGuid const& guid : state.adds)
            if (Creature* lane = ObjectAccessor::GetCreature(*boss, guid))
                lane->DespawnOrUnsummon();
        state.adds.clear();
    }

    void AimExecutionLanes(Creature* boss, BossState& state)
    {
        for (std::size_t i = 0; i < state.adds.size() && i < state.afflicted.size(); ++i)
        {
            Creature* lane = ObjectAccessor::GetCreature(*boss, state.adds[i]);
            Player* player = ObjectAccessor::GetPlayer(*boss, state.afflicted[i]);
            if (!lane || !player)
                continue;
            float const angle = lane->GetAngle(player);
            if (std::fabs(std::remainder(angle - lane->GetOrientation(), 2.0f * float(M_PI))) > 0.05f)
                lane->SetFacingTo(angle);
        }
    }

    void CollideExecutioners(Creature* boss, BossState& state)
    {
        if (state.queue.size() != 2)
            return;
        Creature* a = ObjectAccessor::GetCreature(*boss, state.queue[0]);
        Creature* b = ObjectAccessor::GetCreature(*boss, state.queue[1]);
        if (!a || !b || !a->IsAlive() || !b->IsAlive() || a->GetExactDist2d(b) > ExecutionReach)
            return;
        state.strikes.erase(std::remove_if(state.strikes.begin(), state.strikes.end(),
            [](Strike const& strike) { return strike.kind == 2; }), state.strikes.end());
        for (Creature* guard : { a, b })
        {
            SendCastGo(guard, SpellExecutionCharge, nullptr, {});
            Unit::Kill(boss, guard);
            guard->DespawnOrUnsummon(Milliseconds(3000));
        }
        boss->TextEmote("The executioners crash into each other!", nullptr, true);
    }

    void ReleaseExecutioners(Creature* boss, BossState& state)
    {
        ClearExecutionLanes(boss, state);
        std::vector<Creature*> guards;
        std::vector<Player*> players;
        for (std::size_t i = 0; i < state.queue.size() && i < state.afflicted.size(); ++i)
        {
            Creature* guard = ObjectAccessor::GetCreature(*boss, state.queue[i]);
            Player* player = ObjectAccessor::GetPlayer(*boss, state.afflicted[i]);
            if (player)
                player->RemoveAurasDueToSpell(SpellExecuteOrder);
            if (!guard || !guard->IsAlive())
                continue;
            SendChannelStop(guard);
            guard->SetControlled(false, UNIT_STATE_ROOT);
            guards.push_back(guard);
            players.push_back(player && player->IsAlive() ? player : nullptr);
        }
        Position cross;
        if (guards.size() == 2 && players[0] && players[1]
            && Crossing(guards[0]->GetPosition(), LaneEnd(guards[0], players[0]), guards[1]->GetPosition(),
            LaneEnd(guards[1], players[1]), cross))
        {
            uint32 travel = 0;
            for (Creature* guard : guards)
            {
                guard->GetMotionMaster()->MoveCharge(cross.GetPositionX(), cross.GetPositionY(), guard->GetPositionZ());
                travel = std::max(travel,
                    uint32(guard->GetExactDist2d(cross.GetPositionX(), cross.GetPositionY()) / SPEED_CHARGE * 1000.0f));
            }
            Strike strike;
            strike.pos = cross;
            strike.at = Now() + travel + 150;
            strike.kind = 1;
            state.strikes.push_back(strike);
            boss->TextEmote("The executioners' paths cross! They charge straight into each other!", nullptr, true);
            return;
        }
        for (std::size_t i = 0; i < guards.size(); ++i)
        {
            Player* player = players[i];
            if (!player)
            {
                guards[i]->DespawnOrUnsummon();
                continue;
            }
            guards[i]->GetMotionMaster()->MoveCharge(player->GetPositionX(), player->GetPositionY(),
                player->GetPositionZ());
            Strike strike;
            strike.pos = player->GetPosition();
            strike.at = Now() + uint32(guards[i]->GetExactDist(player) / SPEED_CHARGE * 1000.0f) + 150;
            strike.target = player->GetGUID();
            strike.kind = 2;
            state.strikes.push_back(strike);
        }
    }

    void UpdateKromcrush(Creature* boss, BossState& state)
    {
        RunStrikes(state, [boss, &state](Strike const& strike)
        {
            if (strike.kind == 1)
            {
                for (ObjectGuid const& guid : state.queue)
                    if (Creature* guard = ObjectAccessor::GetCreature(*boss, guid); guard && guard->IsAlive())
                    {
                        SendCastGo(guard, SpellExecutionCharge, nullptr, {});
                        Unit::Kill(boss, guard);
                        guard->DespawnOrUnsummon(Milliseconds(3000));
                    }
                return;
            }
            Player* player = ObjectAccessor::GetPlayer(*boss, strike.target);
            for (std::size_t i = 0; i < state.afflicted.size() && i < state.queue.size(); ++i)
                if (state.afflicted[i] == strike.target)
                    Unsummon(boss, state.queue[i]);
            if (!player || !player->IsAlive())
                return;
            SendCastGo(boss, SpellExecutionCharge, player, { player });
            Hit(boss, player, SpellExecutionCharge, 7812, SPELL_SCHOOL_MASK_NORMAL);
            Knock(player, strike.pos.GetPositionX() - 1.0f, strike.pos.GetPositionY(), 8.0f, 7.0f);
        });
        if (state.markEnd)
            AimExecutionLanes(boss, state);
        else
            CollideExecutioners(boss, state);
        if (Due(state.markEnd))
        {
            state.markEnd = 0;
            ReleaseExecutioners(boss, state);
        }
        if (!state.first)
            state.first = state.start + 12000;
        if (state.markEnd || !Due(state.first) || !Ready(boss, state))
            return;
        state.first = Now() + 32000;
        std::vector<Player*> picks = Targets(boss, 2);
        if (picks.size() < 2)
            return;
        state.queue.clear();
        state.afflicted.clear();
        ClearExecutionLanes(boss, state);
        std::vector<TempSummon*> guards;
        for (std::size_t i = 0; i < 2; ++i)
        {
            float const angle = boss->GetOrientation() + (i ? -1.0f : 1.0f) * float(M_PI) / 2.0f;
            TempSummon* guard = SummonObject(boss, state, NpcGordokExecutioner,
                OnGround(boss, Ahead(boss, angle, 8.0f)), 100000);
            if (!guard)
                break;
            guards.push_back(guard);
        }
        if (guards.size() < 2)
        {
            for (TempSummon* guard : guards)
                guard->DespawnOrUnsummon();
            return;
        }
        for (std::size_t i = 0; i < 2; ++i)
        {
            TempSummon* guard = guards[i];
            Prepare(boss, guard);
            guard->SetFacingToObject(picks[i]);
            guard->SetObjectScale(1.6f);
            SendCastStart(guard, SpellExecuteOrder, picks[i], 6000);
            Apply(boss, picks[i], SpellExecuteOrder, 8000);
            float const aim = guard->GetAngle(picks[i]);
            TempSummon* lane = Stalker(boss, state,
                Position(guard->GetPositionX(), guard->GetPositionY(), guard->GetPositionZ(), aim), 6500);
            if (lane)
            {
                lane->SetFacingTo(aim);
                SendCastStart(lane, SpellExecutionLane, nullptr, 6000);
            }
            state.adds.push_back(lane ? lane->GetGUID() : ObjectGuid::Empty);
            state.queue.push_back(guard->GetGUID());
            state.afflicted.push_back(picks[i]->GetGUID());
        }
        state.markEnd = Now() + 6000;
        SendCastGo(boss, SpellExecuteOrder, nullptr, AsUnits(picks));
        boss->TextEmote("Kromcrush orders his executioners to crush " + picks[0]->GetName() + " and "
            + picks[1]->GetName() + "! Cross their paths!", nullptr, true);
    }

    void RaiseAddHealth(Creature* creature)
    {
        if (!creature->IsAlive() || creature->GetMaxHealth() >= 12000 || creature->GetMapId() != MapRagefireChasm
            || !IsMythicClassic(creature))
            return;
        creature->SetCreateHealth(12000);
        creature->SetStatFlatModifier(UNIT_MOD_HEALTH, BASE_VALUE, 12000.0f);
        creature->SetMaxHealth(12000);
        creature->SetFullHealth();
    }

    bool IsClassicBoss(uint32 entry)
    {
        switch (entry)
        {
            case NpcTargorr: case NpcKamDeepfury: case NpcBazil: case NpcRhahkZor: case NpcShredder: case NpcGilnid:
            case NpcSmite: case NpcGreenskin: case NpcAnacondra: case NpcCobrahn: case NpcKresh: case NpcPythas:
            case NpcSerpentis: case NpcVerdan: case NpcRoogug: case NpcAggem: case NpcJargba: case NpcRamtusk:
            case NpcHalmgar: case NpcAgathelos: case NpcBlindHunter: case NpcGhamoora: case NpcSarevess:
            case NpcGelihast: case NpcLorgus: case NpcKelris: case NpcSerrakis: case NpcAkumai:
            case NpcRevelosh: case NpcIronaya: case NpcObsidianSentinel: case NpcStoneKeeper: case NpcGalgann:
            case NpcGrimlok:
            case NpcGrubbis: case NpcFallout: case NpcElectrocutioner: case NpcPummeler: case NpcThermaplugg:
            case NpcAtalalarion: case NpcJammalan: case NpcOgom: case NpcMorphaz: case NpcWeaver: case NpcDreamscythe:
            case NpcHazzas:
            case NpcEranikus: case NpcAvatar: case NpcTutenkash: case NpcMordresh: case NpcRagglesnout: case NpcVishas:
            case NpcThalnos:
            case NpcLoksey: case NpcDoan: case NpcHerod: case NpcFairbanks: case NpcMograine: case NpcWhitemane:
            case NpcAntusul: case NpcTheka: case NpcZumrah: case NpcUkorz: case NpcRuuzlu: case NpcVelratha:
            case NpcOmokk: case NpcVoshgajin: case NpcVoone: case NpcSmolderweb: case NpcZigris: case NpcWyrmthalak:
            case NpcGerstahn: case NpcRoccor: case NpcGrebmar: case NpcLoregrain: case NpcStilgiss: case NpcVerek:
            case NpcIncendius:
            case NpcBaelgar: case NpcAngerforge: case NpcArgelmach: case NpcHurley: case NpcSpazzring:
            case NpcScrewspigot: case NpcMagmus:
            case NpcKirtonos: case NpcJandice: case NpcRattlegore: case NpcMalicia: case NpcPolkelt: case NpcUnforgiven:
            case NpcForresten:
            case NpcTimmy: case NpcWilley: case NpcGalford: case NpcNoxxion: case NpcRazorlash: case NpcVyletongue:
            case NpcOggleflint: case NpcTaragaman: case NpcJergosh: case NpcBazzalan: case NpcPusillin: case NpcZevrim:
            case NpcHydrospawn: case NpcLethtendris: case NpcTendris: case NpcIllyanna: case NpcKalendris:
            case NpcImmolthar: case NpcTortheldrin: case NpcMoldar: case NpcKreeg: case NpcFengus: case NpcKromcrush:
                return true;
            default:
                return false;
        }
    }

    std::vector<uint32> DebugCredits(Map* map)
    {
        std::vector<uint32> credits;
        for (Difficulty difficulty : { Difficulty(map->GetDifficulty()), Difficulty(map->GetSpawnMode()),
            DUNGEON_DIFFICULTY_NORMAL, DUNGEON_DIFFICULTY_HEROIC })
            if (DungeonEncounterList const* encounters = sObjectMgr->GetDungeonEncounterList(map->GetId(), difficulty))
                for (DungeonEncounter const* encounter : *encounters)
                    if (encounter->creditType == ENCOUNTER_CREDIT_KILL_CREATURE)
                        credits.push_back(encounter->creditEntry);
        return credits;
    }

    bool DebugIsBoss(Creature* creature, std::vector<uint32> const& credits)
    {
        return creature->IsDungeonBoss() || IsClassicBoss(creature->GetEntry())
            || std::find(credits.begin(), credits.end(), creature->GetEntry()) != credits.end();
    }

    bool UsesBusyGuard(uint32 entry)
    {
        switch (entry)
        {
            case NpcGerstahn: case NpcRoccor: case NpcGrebmar: case NpcLoregrain: case NpcStilgiss: case NpcVerek:
            case NpcIncendius:
            case NpcBaelgar: case NpcAngerforge: case NpcArgelmach: case NpcHurley: case NpcSpazzring:
            case NpcScrewspigot: case NpcMagmus:
            case NpcKirtonos: case NpcJandice: case NpcRattlegore: case NpcMalicia: case NpcPolkelt: case NpcUnforgiven:
            case NpcForresten:
            case NpcTimmy: case NpcWilley: case NpcGalford: case NpcNoxxion: case NpcRazorlash: case NpcVyletongue:
            case NpcOggleflint: case NpcTaragaman: case NpcJergosh: case NpcBazzalan: case NpcPusillin: case NpcZevrim:
            case NpcHydrospawn: case NpcLethtendris: case NpcTendris: case NpcIllyanna: case NpcKalendris:
            case NpcImmolthar: case NpcTortheldrin: case NpcMoldar: case NpcKreeg: case NpcFengus: case NpcKromcrush:
                return true;
            default:
                return false;
        }
    }

    BossState* StateOf(Unit const* unit)
    {
        if (!unit)
            return nullptr;
        auto it = Bosses.find(KeyOf(unit));
        return it == Bosses.end() ? nullptr : &it->second;
    }
}

class CoAMythicClassicDungeonsCreatures final : public AllCreatureScript
{
public:
    CoAMythicClassicDungeonsCreatures() : AllCreatureScript("CoAMythicClassicDungeonsCreatures") { }

    void OnAllCreatureUpdate(Creature* creature, uint32) override
    {
        if (!InMythicDungeon(creature))
            return;
        uint32 const entry = creature->GetEntry();
        float (*source)(Map*) = HealthFactorSource;
        float const healthFactor = entry == NpcGhamoora && source ? source(creature->GetMap()) : 1.0f;
        std::lock_guard<std::recursive_mutex> guard(CoAMythicExtrasLock());
        GhamooraHealthFactor = healthFactor;
        if (entry == NpcVoidwalkerMinion || entry == NpcSummonedMagmaTotem)
        {
            RaiseAddHealth(creature);
            return;
        }
        if (entry == NpcHydroling)
        {
            if (IsMythicClassic(creature))
                FocusHydroling(creature);
            return;
        }
        if (entry == NpcWalkingBomb)
        {
            if (!creature->IsAlive())
                SeenBombs().erase(KeyOf(creature));
            else if (IsMythicClassic(creature))
                HandleBomb(creature);
            return;
        }
        if (entry == NpcParrot || entry == NpcRioter || entry == NpcScreechBat || entry == NpcGraspRoot
            || entry == NpcTidalMurloc || entry == NpcLightningTotem
            || entry == NpcTroggSpirit || entry == NpcFireKeg || entry == NpcFrenzyTotem || entry == NpcCapacitor
            || entry == NpcSunkenSpirit || entry == NpcBloodSlime || entry == NpcCorruptedEssence
                || entry == NpcCocoonWeb || entry == NpcSanguineOrb || entry == NpcArcaneTome || entry == NpcLokseyHound
            || entry == NpcBroodHatchling || entry == NpcGraveZombie || entry == NpcSandVortex
            || entry == NpcStampede || entry == NpcTidecaller || entry == NpcAcidWeb
            || entry == NpcMagmaCrystal || entry == NpcBloodhound || entry == NpcMagmaShell
                || entry == NpcRollingBoulder
            || entry == NpcOggleFollower || entry == NpcLethVoidwalker || entry == NpcLethSuccubus
                || entry == NpcLethFelhunter || entry == NpcPhantasmalClone
            || entry == NpcArcaneOrb || entry == NpcBookOfFlames || entry == NpcBookOfSilence || entry == NpcBookOfDecay
                || entry == NpcRedBrew || entry == NpcGreenBrew || entry == NpcBlueBrew)
        {
            if (!IsMythicClassic(creature))
                return;
            auto it = Minions.find(KeyOf(creature));
            if (it == Minions.end())
            {
                if (creature->IsAlive())
                    creature->DespawnOrUnsummon();
                return;
            }
            if (!it->second.done)
            {
                switch (entry)
                {
                    case NpcGraspRoot: UpdateGraspRoot(creature, it->second); break;
                    case NpcRioter: UpdateRioter(creature, it->second); break;
                    case NpcScreechBat: UpdateScreechBat(creature, it->second); break;
                    case NpcTidalMurloc: UpdateTidalMurloc(creature, it->second); break;
                    case NpcLightningTotem: UpdateLightningTotem(creature, it->second); break;
                    case NpcTroggSpirit: UpdateTroggSpirit(creature, it->second); break;
                    case NpcFireKeg: UpdateFireKeg(creature, it->second); break;
                    case NpcFrenzyTotem: UpdateFrenzyTotem(creature, it->second); break;
                    case NpcCapacitor: UpdateCapacitor(creature, it->second); break;
                    case NpcSunkenSpirit: UpdateSunkenSpirit(creature, it->second); break;
                    case NpcBloodSlime: UpdateBloodSlime(creature, it->second); break;
                    case NpcCorruptedEssence: UpdateCorruptedEssence(creature, it->second); break;
                    case NpcCocoonWeb: UpdateCocoonWeb(creature, it->second); break;
                    case NpcSanguineOrb: UpdateSanguineOrb(creature, it->second); break;
                    case NpcArcaneTome: UpdateArcaneTome(creature, it->second); break;
                    case NpcLokseyHound: case NpcBroodHatchling:
                    case NpcBloodhound: FixateNonTank(creature, it->second); break;
                    case NpcMagmaCrystal: UpdateMagmaCrystal(creature, it->second); break;
                    case NpcMagmaShell: UpdateMagmaShell(creature, it->second); break;
                    case NpcOggleFollower: UpdateOggleFollower(creature, it->second); break;
                    case NpcLethVoidwalker: case NpcLethSuccubus:
                    case NpcLethFelhunter: UpdateLethPet(creature, it->second); break;
                    case NpcPhantasmalClone: UpdatePhantasmalClone(creature, it->second); break;
                    case NpcArcaneOrb: UpdateArcaneOrb(creature, it->second); break;
                    case NpcBookOfFlames: case NpcBookOfSilence:
                    case NpcBookOfDecay: UpdateBook(creature, it->second); break;
                    case NpcRedBrew: case NpcGreenBrew: case NpcBlueBrew: UpdateBrewBottle(creature, it->second); break;
                    case NpcGraveZombie: UpdateGraveZombie(creature, it->second); break;
                    case NpcSandVortex: UpdateSandVortex(creature, it->second); break;
                    case NpcStampede: UpdateStampede(creature, it->second); break;
                    case NpcTidecaller: UpdateTidecaller(creature, it->second); break;
                    case NpcAcidWeb: UpdateAcidWeb(creature, it->second); break;
                    default: break;
                }
            }
            if (it->second.done)
                Minions.erase(it);
            return;
        }
        if (entry == NpcSpawnOfBaelgar)
        {
            if (IsMythicClassic(creature))
                UpdateBaelgarSpawn(creature);
            return;
        }
        if (entry == NpcGrimstone)
        {
            if (creature->IsAlive() && IsMythicClassic(creature))
            {
                auto ring = Bosses.find(KeyOf(creature));
                if (ring == Bosses.end())
                    ring = Bosses.emplace(KeyOf(creature), BossState()).first;
                UpdateRing(creature, ring->second);
            }
            return;
        }
        if (!IsClassicBoss(entry))
            return;
        auto it = Bosses.find(KeyOf(creature));
        if (!IsMythicClassic(creature) || !creature->IsAlive() || !creature->IsInCombat())
        {
            if (it != Bosses.end())
            {
                Cleanup(creature, it->second);
                Bosses.erase(it);
            }
            return;
        }
        if (it == Bosses.end())
        {
            it = Bosses.emplace(KeyOf(creature), BossState()).first;
            it->second.start = Now();
            if (SmartAI* ai = dynamic_cast<SmartAI*>(creature->AI()))
                ai->SetCurrentRangeMode(false);
        }
        BossState& state = it->second;
        Guard(creature, state, CastingGuarded(creature));
        RunCast(creature, state);
        switch (entry)
        {
            case NpcTargorr: UpdateTargorr(creature, state); break;
            case NpcKamDeepfury: UpdateKam(creature, state); break;
            case NpcBazil: UpdateBazil(creature, state); break;
            case NpcRhahkZor: UpdateRhahkZor(creature, state); break;
            case NpcGilnid: UpdateGilnid(creature, state); break;
            case NpcSmite: UpdateSmite(creature, state); break;
            case NpcGreenskin: UpdateGreenskin(creature, state); break;
            case NpcAnacondra: UpdateAnacondra(creature, state); break;
            case NpcCobrahn: UpdateCobrahn(creature, state); break;
            case NpcKresh: UpdateKresh(creature, state); break;
            case NpcPythas: UpdatePythas(creature, state); break;
            case NpcSerpentis: UpdateSerpentis(creature, state); break;
            case NpcVerdan: UpdateVerdan(creature, state); break;
            case NpcRoogug: UpdateRoogug(creature, state); break;
            case NpcAggem: UpdateAggem(creature, state); break;
            case NpcJargba: UpdateJargba(creature, state); break;
            case NpcRamtusk: UpdateRamtusk(creature, state); break;
            case NpcHalmgar: UpdateHalmgar(creature, state); break;
            case NpcAgathelos: UpdateAgathelos(creature, state); break;
            case NpcBlindHunter: UpdateBlindHunter(creature, state); break;
            case NpcGhamoora: UpdateGhamoora(creature, state); break;
            case NpcSarevess: UpdateSarevess(creature, state); break;
            case NpcGelihast: UpdateGelihast(creature, state); break;
            case NpcLorgus: UpdateLorgus(creature, state); break;
            case NpcKelris: UpdateKelris(creature, state); break;
            case NpcSerrakis: UpdateSerrakis(creature, state); break;
            case NpcAkumai: UpdateAkumai(creature, state); break;
            case NpcRevelosh: UpdateRevelosh(creature, state); break;
            case NpcIronaya: UpdateIronaya(creature, state); break;
            case NpcObsidianSentinel: UpdateObsidianSentinel(creature, state); break;
            case NpcStoneKeeper: UpdateStoneKeeper(creature, state); break;
            case NpcGalgann: UpdateGalgann(creature, state); break;
            case NpcGrimlok: UpdateGrimlok(creature, state); break;
            case NpcGrubbis: UpdateGrubbis(creature, state); break;
            case NpcFallout: UpdateFallout(creature, state); break;
            case NpcElectrocutioner: UpdateElectrocutioner(creature, state); break;
            case NpcPummeler: UpdatePummeler(creature, state); break;
            case NpcThermaplugg: UpdateThermaplugg(creature, state); break;
            case NpcAtalalarion: UpdateAtalalarion(creature, state); break;
            case NpcOgom: UpdateOgom(creature, state); break;
            case NpcMorphaz: case NpcWeaver: case NpcDreamscythe:
            case NpcHazzas: UpdateDreamDragon(creature, state); break;
            case NpcEranikus: UpdateEranikus(creature, state); break;
            case NpcAvatar: UpdateAvatar(creature, state); break;
            case NpcTutenkash: UpdateTutenkash(creature, state); break;
            case NpcMordresh: UpdateMordresh(creature, state); break;
            case NpcRagglesnout: UpdateRagglesnout(creature, state); break;
            case NpcVishas: UpdateVishas(creature, state); break;
            case NpcThalnos: UpdateThalnos(creature, state); break;
            case NpcLoksey: UpdateLoksey(creature, state); break;
            case NpcDoan: UpdateDoan(creature, state); break;
            case NpcHerod: UpdateHerod(creature, state); break;
            case NpcFairbanks: UpdateFairbanks(creature, state); break;
            case NpcMograine: UpdateMograine(creature, state); break;
            case NpcWhitemane: UpdateWhitemane(creature, state); break;
            case NpcAntusul: UpdateAntusul(creature, state); break;
            case NpcTheka: UpdateTheka(creature, state); break;
            case NpcZumrah: UpdateZumrah(creature, state); break;
            case NpcUkorz: case NpcRuuzlu: UpdateSandfury(creature, state); break;
            case NpcVelratha: UpdateVelratha(creature, state); break;
            case NpcOmokk: UpdateOmokk(creature, state); break;
            case NpcVoshgajin: UpdateVoshgajin(creature, state); break;
            case NpcVoone: UpdateVoone(creature, state); break;
            case NpcSmolderweb: UpdateSmolderweb(creature, state); break;
            case NpcZigris: UpdateZigris(creature, state); break;
            case NpcWyrmthalak: UpdateWyrmthalak(creature, state); break;
            case NpcGerstahn: UpdateGerstahn(creature, state); break;
            case NpcRoccor: UpdateRoccor(creature, state); break;
            case NpcGrebmar: UpdateGrebmar(creature, state); break;
            case NpcLoregrain: UpdateLoregrain(creature, state); break;
            case NpcStilgiss: UpdateStilgiss(creature, state); break;
            case NpcVerek: UpdateVerek(creature, state); break;
            case NpcIncendius: UpdateIncendius(creature, state); break;
            case NpcBaelgar: UpdateBaelgar(creature, state); break;
            case NpcAngerforge: UpdateAngerforge(creature, state); break;
            case NpcArgelmach: UpdateArgelmach(creature, state); break;
            case NpcHurley: UpdateHurley(creature, state); break;
            case NpcSpazzring: UpdateSpazzring(creature, state); break;
            case NpcScrewspigot: UpdateScrewspigot(creature, state); break;
            case NpcMagmus: UpdateMagmus(creature, state); break;
            case NpcKirtonos: UpdateKirtonos(creature, state); break;
            case NpcJandice: UpdateJandice(creature, state); break;
            case NpcRattlegore: UpdateRattlegore(creature, state); break;
            case NpcMalicia: UpdateMalicia(creature, state); break;
            case NpcPolkelt: UpdatePolkelt(creature, state); break;
            case NpcUnforgiven: UpdateUnforgiven(creature, state); break;
            case NpcForresten: UpdateForresten(creature, state); break;
            case NpcTimmy: UpdateTimmy(creature, state); break;
            case NpcWilley: UpdateWilley(creature, state); break;
            case NpcGalford: UpdateGalford(creature, state); break;
            case NpcNoxxion: UpdateNoxxion(creature, state); break;
            case NpcRazorlash: UpdateRazorlash(creature, state); break;
            case NpcVyletongue: UpdateVyletongue(creature, state); break;
            case NpcOggleflint: UpdateOggleflint(creature, state); break;
            case NpcTaragaman: UpdateTaragaman(creature, state); break;
            case NpcJergosh: UpdateJergosh(creature, state); break;
            case NpcBazzalan: UpdateBazzalan(creature, state); break;
            case NpcPusillin: UpdatePusillin(creature, state); break;
            case NpcZevrim: UpdateZevrim(creature, state); break;
            case NpcHydrospawn: UpdateHydrospawn(creature, state); break;
            case NpcLethtendris: UpdateLethtendris(creature, state); break;
            case NpcTendris: UpdateTendris(creature, state); break;
            case NpcIllyanna: UpdateIllyanna(creature, state); break;
            case NpcKalendris: UpdateKalendris(creature, state); break;
            case NpcImmolthar: UpdateImmolthar(creature, state); break;
            case NpcTortheldrin: UpdateTortheldrin(creature, state); break;
            case NpcMoldar: UpdateMoldar(creature, state); break;
            case NpcKreeg: UpdateKreeg(creature, state); break;
            case NpcFengus: UpdateFengus(creature, state); break;
            case NpcKromcrush: UpdateKromcrush(creature, state); break;
            default: break;
        }
    }
};

class CoAMythicClassicDungeonsUnits final : public UnitScript
{
public:
    CoAMythicClassicDungeonsUnits() : UnitScript("CoAMythicClassicDungeonsUnits", true,
        { UNITHOOK_MODIFY_MELEE_DAMAGE, UNITHOOK_MODIFY_SPELL_DAMAGE_TAKEN, UNITHOOK_ON_UNIT_DEATH, UNITHOOK_ON_DAMAGE,
        UNITHOOK_MODIFY_PERIODIC_DAMAGE_AURAS_TICK, UNITHOOK_ON_AURA_REMOVE, UNITHOOK_MODIFY_HEAL_RECEIVED,
        UNITHOOK_ON_PATCH_VALUES_UPDATE }) { }

    void OnPatchValuesUpdate(Unit const* unit, ByteBuffer& data, BuildValuesCachePosPointers& pos,
        Player* target) override
    {
        if (!unit || !target || pos.UnitFieldFlagsPos < 0 || unit->GetEntry() != NpcMoldar
            || !target->HasAura(SpellOgreDuel) || !IsMythicClassic(unit))
            return;
        std::lock_guard<std::recursive_mutex> guard(CoAMythicExtrasLock());
        BossState const* state = StateOf(unit);
        if (!state || (state->tetherA != target->GetGUID() && state->tetherB != target->GetGUID()))
            return;
        data.put(pos.UnitFieldFlagsPos, data.read<uint32>(pos.UnitFieldFlagsPos) | UNIT_FLAG_NOT_SELECTABLE);
    }

    void OnAuraRemove(Unit* unit, AuraApplication* aurApp, AuraRemoveMode mode) override
    {
        if (!InMythicDungeon(unit))
            return;
        std::lock_guard<std::recursive_mutex> guard(CoAMythicExtrasLock());
        if (unit && aurApp && aurApp->GetBase()->GetId() == SpellOgreDuel)
        {
            if (Creature* boss = unit->FindNearestCreature(NpcMoldar, 250.0f, false))
                boss->ForceValuesUpdateAtIndex(UNIT_FIELD_FLAGS);
            return;
        }
        if (mode == AURA_REMOVE_BY_EXPIRE && unit && unit->IsPlayer() && aurApp
            && aurApp->GetBase()->GetId() == SpellCursedVenom)
        {
            Unit* caster = aurApp->GetBase()->GetCaster();
            if (caster && caster->GetEntry() == NpcVyletongue && caster->ToCreature() && caster->IsAlive()
                && IsMythicClassic(caster))
                DetonateVenom(caster->ToCreature(), unit);
            return;
        }
        if (mode != AURA_REMOVE_BY_ENEMY_SPELL || !unit || !unit->IsPlayer() || !aurApp)
            return;
        uint32 const id = aurApp->GetBase()->GetId();
        if (id == SpellCauterizingBrand)
        {
            Unit* caster = aurApp->GetBase()->GetCaster();
            AuraEffect const* absorb = aurApp->GetBase()->GetEffect(EFFECT_0);
            if (caster && caster->GetEntry() == NpcLoregrain && caster->IsAlive() && absorb && IsMythicClassic(caster))
                BrandRupture(caster, unit, absorb->GetAmount());
            return;
        }
        if (id == SpellUnendingCorruption)
        {
            Unit* caster = aurApp->GetBase()->GetCaster();
            if (caster && caster->GetEntry() == NpcMalicia && caster->IsAlive() && IsMythicClassic(caster))
                CorruptionJump(caster, unit, aurApp->GetBase()->GetMaxDuration());
            return;
        }
        if (id != SpellFeveredPlague && id != SpellFeveredPlagueKit)
            return;
        Unit* caster = aurApp->GetBase()->GetCaster();
        if (caster && caster->GetEntry() == NpcTheka && caster->ToCreature() && caster->IsAlive()
            && IsMythicClassic(caster))
            PlagueBurst(caster->ToCreature(), unit);
    }

    void OnUnitDeath(Unit* unit, Unit* killer) override
    {
        if (!InMythicDungeon(unit))
            return;
        std::lock_guard<std::recursive_mutex> guard(CoAMythicExtrasLock());
        Creature* creature = unit ? unit->ToCreature() : nullptr;
        if (!creature || !creature->GetMap() || !creature->GetMap()->IsDungeon())
            return;
        if (creature->GetEntry() == NpcTidalMurloc && IsMythicClassic(creature))
        {
            MurlocGeyser(creature);
            return;
        }
        if ((creature->GetEntry() == NpcChomper || creature->GetEntry() == NpcGrubbis) && IsMythicClassic(creature))
            BloodBond(creature);
        if ((creature->GetEntry() == NpcTrackingHound || creature->GetEntry() == NpcLokseyHound)
            && IsMythicClassic(creature))
            PackFerocity(creature);
        if (creature->GetEntry() == NpcBloodhound && IsMythicClassic(creature))
            PackFrenzy(creature);
        if (creature->GetEntry() == NpcGraveZombie && IsMythicClassic(creature))
            PutridBurst(creature);
        if ((creature->GetEntry() == NpcUkorz || creature->GetEntry() == NpcRuuzlu) && IsMythicClassic(creature))
            EndTribalFury(creature, killer);
        if (creature->GetEntry() == NpcOggleFollower && IsMythicClassic(creature))
            FollowerDied(creature);
        if (creature->GetEntry() == NpcFerra && IsMythicClassic(creature))
            IllyannaRevenge(creature);
        if (creature->GetEntry() == NpcHydroling && IsMythicClassic(creature))
            HydrolingCollapse(creature);
        Map* map = creature->GetMap();
        if (DebugHidden().find(map->GetInstanceId()) == DebugHidden().end()
            || !DebugIsBoss(creature, DebugCredits(map)))
            return;
        for (MapReference const& ref : map->GetPlayers())
        {
            Player* player = ref.GetSource();
            if (!player || !player->IsAlive() || player->IsInCombat())
                continue;
            if (Aura* aura = Apply(player, player, SpellDebugSpeed, 180000))
                if (AuraEffect* effect = aura->GetEffect(EFFECT_0))
                    effect->ChangeAmount(200);
        }
    }

    void ModifyHealReceivedFor(Unit* recipient, Unit*, Unit*, uint32& heal, SpellInfo const*) override
    {
        if (!InMythicDungeon(recipient))
            return;
        std::lock_guard<std::recursive_mutex> guard(CoAMythicExtrasLock());
        if (recipient && heal && recipient->HasAura(SpellOgreDuel) && IsMythicClassic(recipient))
            heal = 0;
    }

    void ModifyMeleeDamage(Unit* target, Unit* attacker, uint32& damage) override
    {
        if (!InMythicDungeon(attacker))
            return;
        std::lock_guard<std::recursive_mutex> guard(CoAMythicExtrasLock());
        if (DuelBlocked(attacker, target))
        {
            damage = 0;
            return;
        }
        if (!attacker || !damage || !attacker->ToCreature() || !IsMythicClassic(attacker))
            return;
        uint32 const entry = attacker->GetEntry();
        if (IsDireMaulNorthBoss(attacker))
            damage = damage * 85 / 100;
        if (entry == NpcFengus)
        {
            damage = damage * 4 / 5;
            return;
        }
        if (entry == NpcNoxxionSpawn)
        {
            damage = urand(400, 600);
            return;
        }
        if (entry == NpcBazzalan)
        {
            if (BossState* state = StateOf(attacker); state && target && InToxicTrail(attacker->ToCreature(), *state))
                Hit(attacker, target, SpellToxicInstinct, 511, SPELL_SCHOOL_MASK_NATURE);
            return;
        }
        if (entry == NpcIllyanna)
        {
            if (target && attacker->HasAura(SpellIllyannaGrief))
                for (Player* player : PlayersAround(attacker, target->GetPosition(), 8.0f))
                    if (player != target)
                        Hit(attacker, player, SpellGriefSplash, damage / 5, SPELL_SCHOOL_MASK_NORMAL, true);
            return;
        }
        if (attacker->HasAura(SpellTotemFrenzy))
            TotemSplash(attacker, target, damage);
        if (entry == NpcPummeler)
        {
            PummelerShake(attacker->ToCreature());
            return;
        }
        if (entry == NpcHalmgar)
        {
            if (BossState* state = StateOf(attacker); state && state->morphed)
                HalmgarStrike(attacker->ToCreature(), target);
            return;
        }
        if (entry == NpcAgathelos)
        {
            if (attacker->HasAura(SpellFeastShield))
            {
                std::vector<Player*> others;
                for (Player* player : PlayersNear(attacker))
                    if (player != target)
                        others.push_back(player);
                if (!others.empty())
                    SendCastGo(attacker, SpellBloodSplash, nullptr, AsUnits(others));
                for (Player* player : others)
                    Hit(attacker, player, SpellBloodSplash, 886, SPELL_SCHOOL_MASK_NORMAL);
            }
            return;
        }
        if (entry == NpcShredder)
        {
            if (BossState* state = StateOf(attacker))
                Spark(attacker->ToCreature(), *state);
            return;
        }
        if (entry == NpcGreenskin)
        {
            if (BossState* state = StateOf(attacker))
                damage = damage * (100 + 5 * state->stacks) / 100;
            return;
        }
        if (entry == NpcTidalMurloc)
        {
            damage = 511;
            return;
        }
        if (entry == NpcLokseyHound)
        {
            damage = 886;
            return;
        }
        if (entry == NpcGraveZombie)
        {
            damage = 824;
            return;
        }
        if (entry == NpcBloodhound)
        {
            damage = 303;
            if (target)
                CastAura(attacker, target, SpellLaceratingBite, 6000);
            return;
        }
        if (entry == NpcRioter)
        {
            auto minion = Minions.find(KeyOf(attacker));
            if (minion == Minions.end())
                return;
            auto owner = Bosses.find(minion->second.owner);
            if (owner != Bosses.end())
                damage = damage * (100 + 10 * owner->second.stacks) / 100;
        }
    }

    void OnDamage(Unit* attacker, Unit* victim, uint32& damage) override
    {
        if (!InMythicDungeon(victim ? static_cast<WorldObject const*>(victim) : attacker))
            return;
        std::lock_guard<std::recursive_mutex> guard(CoAMythicExtrasLock());
        if (damage && DuelBlocked(attacker, victim))
        {
            damage = 0;
            return;
        }
        if (victim && damage && (victim->GetEntry() == NpcUkorz || victim->GetEntry() == NpcRuuzlu)
            && victim->ToCreature() && IsMythicClassic(victim))
            TribalFury(victim->ToCreature(), damage);
        if (victim && damage && victim->IsPlayer() && damage >= victim->GetHealth() && victim->HasAura(SpellTortured)
            && IsMythicClassic(victim))
            damage = victim->GetHealth() > 1 ? victim->GetHealth() - 1 : 0;
        if (attacker && damage && attacker->IsPlayer() && attacker->HasAura(SpellInstrumentOfTorture)
            && IsMythicClassic(attacker))
            TortureDamage(attacker, victim, damage);
        if (attacker && victim && damage && attacker->IsPlayer() && victim->GetEntry() == NpcTendris
            && victim->ToCreature() && victim->HasAura(SpellLivingBark) && IsMythicClassic(victim))
            BarkThorns(victim->ToCreature(), attacker);
        if (attacker && victim && damage && victim->GetEntry() == NpcFerra && attacker->HasAura(SpellFreshWounds)
            && IsMythicClassic(victim))
            damage = damage * 110 / 100;
        if (attacker && victim && damage && attacker->IsPlayer() && victim->GetEntry() == NpcKreeg
            && victim->ToCreature() && IsMythicClassic(victim))
            BrewProc(victim->ToCreature(), attacker->ToPlayer());
    }

    void ModifyPeriodicDamageAurasTick(Unit* target, Unit* attacker, uint32& damage,
        SpellInfo const* spellInfo) override
    {
        if (!InMythicDungeon(attacker))
            return;
        std::lock_guard<std::recursive_mutex> guard(CoAMythicExtrasLock());
        if (!(spellInfo && spellInfo->IsPositive()) && DuelBlocked(attacker, target))
        {
            damage = 0;
            return;
        }
        if (damage && IsPhysical(spellInfo) && IsDireMaulNorthBoss(attacker))
            damage = damage * 85 / 100;
        if (attacker && damage && spellInfo && spellInfo->Id == SpellTutenkashDrainLife
            && attacker->GetEntry() == NpcTutenkash && IsMythicClassic(attacker))
            damage = damage * 7 / 10;
        if (attacker && damage && attacker->GetEntry() == NpcElectrocutioner && spellInfo
            && spellInfo->GetSchoolMask() != SPELL_SCHOOL_MASK_NORMAL && IsMythicClassic(attacker))
            damage = damage * 4 / 5;
    }

    void ModifySpellDamageTaken(Unit* target, Unit* attacker, int32& damage, SpellInfo const* spellInfo) override
    {
        if (!InMythicDungeon(attacker ? static_cast<WorldObject const*>(attacker) : target))
            return;
        std::lock_guard<std::recursive_mutex> guard(CoAMythicExtrasLock());
        if (damage > 0 && DuelBlocked(attacker, target))
        {
            damage = 0;
            return;
        }
        if (damage > 0 && IsPhysical(spellInfo) && IsDireMaulNorthBoss(attacker))
            damage = damage * 85 / 100;
        if (attacker && damage > 0 && spellInfo && spellInfo->Id == SpellRamtuskThunderClap
            && attacker->GetEntry() == NpcRamtusk && IsMythicClassic(attacker))
        {
            damage = damage * 13 / 10;
            return;
        }
        if (attacker && damage > 0 && spellInfo && attacker->GetEntry() == NpcKirtonos && IsMythicClassic(attacker))
        {
            std::string const name = spellInfo->SpellName[0];
            if (name == "Shadow Bolt Volley")
                damage = 1564;
            else if (name == "Shadow Bolt")
                damage = 2058;
            return;
        }
        if (attacker && damage > 0 && attacker->GetEntry() == NpcElectrocutioner && spellInfo
            && spellInfo->GetSchoolMask() != SPELL_SCHOOL_MASK_NORMAL && IsMythicClassic(attacker))
        {
            damage = damage * 4 / 5;
            return;
        }
        if (target && attacker && damage > 0 && target->GetEntry() == NpcObsidianSentinel && target->ToCreature()
            && IsMythicClassic(target))
        {
            ReflectCarapace(target, attacker, damage);
            return;
        }
        if (!attacker || damage <= 0 || attacker->GetEntry() != NpcGreenskin || !attacker->ToCreature()
            || !IsMythicClassic(attacker))
            return;
        if (BossState* state = StateOf(attacker))
            damage = damage * int32(100 + 5 * std::min<uint32>(state->stacks, 4)) / 100;
    }
};

class CoAMythicClassicDungeonsSpells final : public AllSpellScript
{
public:
    CoAMythicClassicDungeonsSpells() : AllSpellScript("CoAMythicClassicDungeonsSpells",
        { ALLSPELLHOOK_CAN_PREPARE, ALLSPELLHOOK_ON_HIT_RESULT, ALLSPELLHOOK_ON_CAST }) { }

    void OnSpellCast(Spell* spell, Unit* caster, SpellInfo const* spellInfo, bool) override
    {
        if (!spell || !caster || !spellInfo)
            return;
        if (caster->GetCharmerOrOwnerOrSelf() && caster->GetCharmerOrOwnerOrSelf()->IsPlayer())
            return;
        if (!InMythicDungeon(caster))
            return;
        std::lock_guard<std::recursive_mutex> guard(CoAMythicExtrasLock());
        if ((spellInfo->Id == SpellZevrimSacrifice || spellInfo->Id == SpellZevrimSacrificeKit)
            && caster->GetEntry() == NpcZevrim && caster->ToCreature() && IsMythicClassic(caster))
            if (BossState* state = StateOf(caster))
                AltarRunes(caster->ToCreature(), *state);
        if ((spellInfo->Id == SpellMassiveFireNova || spellInfo->Id == SpellMassiveFireNovaMythic)
            && caster->GetEntry() == NpcTaragaman && IsMythicClassic(caster))
            if (BossState* state = StateOf(caster))
            {
                state->counter = 2;
                state->pendingAt = Now() + 2000;
            }
        if (spellInfo->Id == SpellVyleSmokeBomb && caster->GetEntry() == NpcVyletongue && caster->ToCreature()
            && IsMythicClassic(caster))
            if (BossState* state = StateOf(caster))
                Shadowstep(caster->ToCreature(), *state);
        if (spellInfo->Id == SpellLightningStrikeCast && caster->GetEntry() == NpcSerpentis && IsMythicClassic(caster))
            if (BossState* state = StateOf(caster))
                if (Unit* target = spell->m_targets.GetUnitTarget(); state->counter && target
                    && target->GetGUID() == state->marked)
                {
                    state->counter = 0;
                    state->marked.Clear();
                    SerpentisStrike(caster->ToCreature(), target);
                }
    }

    static void TryInterrupt(Spell* spell, Unit* target)
    {
        if (!spell || !target || Bosses.empty() || !spell->GetSpellInfo()->HasEffect(SPELL_EFFECT_INTERRUPT_CAST))
            return;
        Creature* boss = target->ToCreature();
        if (!boss || !IsMythicClassic(boss))
            return;
        Unit* caster = spell->GetCaster();
        Unit* credit = caster ? caster->GetCharmerOrOwnerOrSelf() : nullptr;
        if (!credit || !credit->IsPlayer())
            return;
        if (boss->GetEntry() == NpcTroggSpirit || boss->GetEntry() == NpcCapacitor || boss->GetEntry() == NpcTidecaller
            || boss->GetEntry() == NpcBookOfFlames || boss->GetEntry() == NpcBookOfSilence
                || boss->GetEntry() == NpcBookOfDecay)
        {
            InterruptMinion(boss, credit);
            return;
        }
        if (BossState* state = StateOf(boss))
        {
            bool const cauterize = boss->GetEntry() == NpcGalgann && state->channelEnd
                && state->channelSpell == SpellCauterize;
            if (Interrupt(boss, *state))
            {
                boss->TextEmote(credit->GetName() + " interrupts " + boss->GetName() + "!", credit, false);
                if (cauterize)
                    ExposeGalgann(boss);
            }
        }
    }

    void OnSpellHitResult(Spell* spell, Unit* target, uint8 missInfo, uint32, uint32, bool) override
    {
        if (!InMythicDungeon(target))
            return;
        std::lock_guard<std::recursive_mutex> guard(CoAMythicExtrasLock());
        if (spell && target && missInfo == SPELL_MISS_NONE)
        {
            Unit* caster = spell->GetCaster();
            uint32 const id = spell->GetSpellInfo()->Id;
            if (caster && caster->GetEntry() == NpcJammalan
                && (id == SpellHexOfJammalan || id == SpellHexOfJammalanCharm) && IsMythicClassic(caster))
                HexEcho(caster, target);
            else if (caster && caster->GetEntry() == NpcForresten && target->IsPlayer() && IsMythicClassic(caster)
                && std::string(spell->GetSpellInfo()->SpellName[0]) == "Multi-Shot")
                Knock(target, caster->GetPositionX(), caster->GetPositionY(), 8.0f, 4.0f);
        }
        if (missInfo == SPELL_MISS_NONE || missInfo == SPELL_MISS_IMMUNE || missInfo == SPELL_MISS_IMMUNE2)
            TryInterrupt(spell, target);
    }

    bool CanPrepare(Spell* spell, SpellCastTargets const*, AuraEffect const*) override
    {
        if (!spell)
            return true;
        if (!InMythicDungeon(spell->GetCaster()))
            return true;
        std::lock_guard<std::recursive_mutex> guard(CoAMythicExtrasLock());
        if (OwnAuraCasts)
            return true;
        Unit* caster = spell->GetCaster();
        if (caster && caster->IsPlayer() && !spell->IsTriggered())
            if (Unit* target = spell->m_targets.GetUnitTarget(); target && !spell->GetSpellInfo()->IsPositive()
                && DuelBlocked(caster, target))
                return false;
        if (caster && caster->GetEntry() == NpcAlzzin && spell->GetSpellInfo()->Id == SpellAlzzinWrath
            && (caster->HasAura(SpellAlzzinWolfForm) || caster->HasAura(SpellAlzzinTreeForm))
                && IsMythicClassic(caster))
            return false;
        if (caster && !spell->IsTriggered() && (caster->GetEntry() == NpcUkorz || caster->GetEntry() == NpcRuuzlu)
            && IsMythicClassic(caster))
            if (BossState* state = StateOf(caster); state && state->spirited)
                return false;
        if (caster && !spell->IsTriggered() && caster->ToCreature() && IsMythicClassic(caster))
            if (uint32 const guarded = GuardedSpell(caster->GetEntry()); guarded && spell->GetSpellInfo()->Id != guarded
                && Casting(caster, guarded))
                return false;
        if (caster
            && (caster->GetEntry() == NpcHalmgar || caster->GetEntry() == NpcKelris || caster->GetEntry() == NpcGhamoora
            || caster->GetEntry() == NpcAgathelos || caster->GetEntry() == NpcGelihast
            || caster->GetEntry() == NpcGalgann
            || caster->GetEntry() == NpcGrimlok || caster->GetEntry() == NpcElectrocutioner
                || caster->GetEntry() == NpcPummeler
            || caster->GetEntry() == NpcOgom || caster->GetEntry() == NpcMordresh || caster->GetEntry() == NpcTheka
            || caster->GetEntry() == NpcOmokk || caster->GetEntry() == NpcVoshgajin || caster->GetEntry() == NpcVoone
                || caster->GetEntry() == NpcSmolderweb
            || caster->GetEntry() == NpcZigris || caster->GetEntry() == NpcWyrmthalak
                || UsesBusyGuard(caster->GetEntry())) && IsMythicClassic(caster))
        {
            BossState* state = StateOf(caster);
            if (!state)
                return true;
            uint32 const id = spell->GetSpellInfo()->Id;
            switch (caster->GetEntry())
            {
                case NpcHalmgar: return !state->morphed;
                case NpcKelris: return !(state->castEnd && state->castSpell == SpellVoidCollapse);
                case NpcAgathelos: return !state->once || id == SpellAgathelosEnrage;
                case NpcGhamoora: return id == SpellTorrent ? spell->IsTriggered() : !Busy(*state);
                case NpcGelihast: return !Busy(*state);
                case NpcGalgann: return !state->channelEnd;
                case NpcGrimlok: return !caster->HasAura(SpellTotemFrenzy);
                case NpcElectrocutioner: return !state->castObject;
                case NpcPummeler: return !state->once;
                case NpcOgom: case NpcMordresh: case NpcOmokk: case NpcVoshgajin: case NpcVoone:
                case NpcSmolderweb: return !Busy(*state);
                case NpcZigris: return !Busy(*state) && (!state->quietUntil || Now() >= state->quietUntil);
                case NpcWyrmthalak: return id != SpellWyrmthalakKnockAway && id != SpellWyrmthalakBlastKnock
                && !Busy(*state);
                case NpcMagmus: return !Busy(*state) && !state->thrice;
                case NpcJandice: return id != SpellSummonIllusions && !Busy(*state);
                case NpcUnforgiven: return id != SpellUnforgivenStealth && !Busy(*state);
                case NpcRazorlash: return id != SpellRazorlashThrash && !Busy(*state);
                case NpcIllyanna: return !Busy(*state) && state->phase != PhaseRevenge;
                case NpcKirtonos: return spell->IsTriggered() || (!Busy(*state) && !state->pendingAt);
                case NpcTheka: return !Busy(*state) || id == SpellThekaTransform;
                default: return UsesBusyGuard(caster->GetEntry()) ? !Busy(*state) : (id != SpellTorrent
                    || !state->once);
            }
        }
        if (caster && !spell->IsTriggered() && caster->ToCreature() && IsClassicBoss(caster->GetEntry())
            && IsMythicClassic(caster))
            if (BossState* state = StateOf(caster); state && Busy(*state))
                return false;
        if (spell->GetSpellInfo()->Id != SpellAnacondraSleep)
            return true;
        if (!caster || caster->GetEntry() != NpcAnacondra || !IsMythicClassic(caster))
            return true;
        if (BossState* state = StateOf(caster))
            state->sporesPending = true;
        return false;
    }
};

using namespace Acore::ChatCommands;

class CoAMythicDebugCommand final : public CommandScript
{
public:
    CoAMythicDebugCommand() : CommandScript("CoAMythicDebugCommand") { }

    ChatCommandTable GetCommands() const override
    {
        static ChatCommandTable table =
        {
            { "mdebug", HandleDebug, SEC_GAMEMASTER, Console::No },
            { "mground", HandleGround, SEC_GAMEMASTER, Console::No },
            { "mbeam", HandleBeam, SEC_GAMEMASTER, Console::No },
            { "mline", HandleLine, SEC_GAMEMASTER, Console::No },
        };
        return table;
    }

    static bool HandleGround(ChatHandler* handler, uint32 spellId, Optional<float> radius)
    {
        std::lock_guard<std::recursive_mutex> guard(CoAMythicExtrasLock());
        Player* player = handler->GetSession() ? handler->GetSession()->GetPlayer() : nullptr;
        if (!player || !sSpellMgr->GetSpellInfo(spellId))
        {
            handler->PSendSysMessage("mground: spell {} not found.", spellId);
            return true;
        }
        float const size = radius ? *radius : 5.0f;
        DynamicObject* dyn = new DynamicObject();
        if (!dyn->CreateDynamicObject(player->GetMap()->GenerateLowGuid<HighGuid::DynamicObject>(), player, spellId,
            player->GetPosition(), size, DYNAMIC_OBJECT_AREA_SPELL))
        {
            delete dyn;
            handler->SendSysMessage("mground: could not place the ground effect.");
            return true;
        }
        dyn->SetDuration(15000);
        handler->PSendSysMessage("mground: ground effect of spell {} with radius {} for 15 sec.", spellId, size);
        return true;
    }

    static bool HandleLine(ChatHandler* handler, uint32 spellId)
    {
        std::lock_guard<std::recursive_mutex> guard(CoAMythicExtrasLock());
        Player* player = handler->GetSession() ? handler->GetSession()->GetPlayer() : nullptr;
        if (!player || !sSpellMgr->GetSpellInfo(spellId))
        {
            handler->PSendSysMessage("mline: spell {} not found.", spellId);
            return true;
        }
        Position const pos = player->GetFirstCollisionPosition(2.0f, 0.0f);
        TempSummon* stalker = player->SummonCreature(NpcInvisibleStalker, pos.GetPositionX(), pos.GetPositionY(),
            pos.GetPositionZ(), player->GetOrientation(), TEMPSUMMON_TIMED_DESPAWN, 15000);
        if (!stalker)
        {
            handler->SendSysMessage("mline: could not place the line.");
            return true;
        }
        stalker->SetReactState(REACT_PASSIVE);
        stalker->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        stalker->SetFacingTo(player->GetOrientation());
        SendCastStart(stalker, spellId, nullptr, 15000);
        handler->PSendSysMessage("mline: precast of spell {} for 15 sec in front of you.", spellId);
        return true;
    }

    static bool HandleBeam(ChatHandler* handler, uint32 spellId)
    {
        std::lock_guard<std::recursive_mutex> guard(CoAMythicExtrasLock());
        Player* player = handler->GetSession() ? handler->GetSession()->GetPlayer() : nullptr;
        if (!player || !sSpellMgr->GetSpellInfo(spellId))
        {
            handler->PSendSysMessage("mbeam: spell {} not found.", spellId);
            return true;
        }
        Position const from = player->GetFirstCollisionPosition(3.0f, 0.0f);
        Position const to = player->GetFirstCollisionPosition(20.0f, 0.0f);
        TempSummon* a = player->SummonCreature(NpcInvisibleStalker, from.GetPositionX(), from.GetPositionY(),
            from.GetPositionZ(), 0.0f, TEMPSUMMON_TIMED_DESPAWN, 15000);
        TempSummon* b = player->SummonCreature(NpcInvisibleStalker, to.GetPositionX(), to.GetPositionY(),
            to.GetPositionZ(), 0.0f, TEMPSUMMON_TIMED_DESPAWN, 15000);
        if (!a || !b)
        {
            handler->SendSysMessage("mbeam: could not place the beam.");
            return true;
        }
        for (TempSummon* stalker : { a, b })
        {
            stalker->SetReactState(REACT_PASSIVE);
            stalker->SetUnitFlag(UNIT_FLAG_NOT_SELECTABLE);
        }
        SendChannelStart(a, spellId, spellId, b, 15000);
        handler->PSendSysMessage("mbeam: beam of spell {} for 15 sec.", spellId);
        return true;
    }

    static bool HandleDebug(ChatHandler* handler)
    {
        std::lock_guard<std::recursive_mutex> guard(CoAMythicExtrasLock());
        Player* player = handler->GetSession() ? handler->GetSession()->GetPlayer() : nullptr;
        Map* map = player ? player->GetMap() : nullptr;
        if (!map || !map->IsDungeon())
        {
            handler->SendSysMessage("mdebug: only works inside a dungeon instance.");
            return true;
        }
        auto& hidden = DebugHidden();
        auto found = hidden.find(map->GetInstanceId());
        if (found != hidden.end())
        {
            uint32 shown = 0;
            for (auto const& [guid, phase] : found->second)
                if (Creature* creature = map->GetCreature(guid))
                {
                    creature->SetPhaseMask(phase, true);
                    ++shown;
                }
            hidden.erase(found);
            handler->PSendSysMessage("mdebug: {} creatures visible again.", shown);
            return true;
        }
        std::vector<uint32> const credits = DebugCredits(map);
        std::vector<Creature*> all;
        std::vector<Creature*> bosses;
        for (auto const& [spawnId, creature] : map->GetCreatureBySpawnIdStore())
        {
            if (!creature || !creature->IsInWorld())
                continue;
            all.push_back(creature);
            if (DebugIsBoss(creature, credits))
                bosses.push_back(creature);
        }
        std::vector<std::pair<ObjectGuid, uint32>> list;
        for (Creature* creature : all)
        {
            if (DebugIsBoss(creature, credits))
                continue;
            bool nearBoss = false;
            for (Creature* boss : bosses)
                if (creature->GetExactDist(boss) <= 10.0f)
                    nearBoss = true;
            if (nearBoss)
                continue;
            list.emplace_back(creature->GetGUID(), creature->GetPhaseMask());
            creature->SetPhaseMask(0x40000000, true);
        }
        handler->PSendSysMessage("mdebug: {} creatures hidden, {} bosses kept. Use .mdebug again to show them.",
            uint32(list.size()), uint32(bosses.size()));
        hidden[map->GetInstanceId()] = std::move(list);
        return true;
    }
};

class CoAMythicDebugSpeed final : public PlayerScript
{
public:
    CoAMythicDebugSpeed() : PlayerScript("CoAMythicDebugSpeed", { PLAYERHOOK_ON_PLAYER_ENTER_COMBAT }) { }

    void OnPlayerEnterCombat(Player* player, Unit*) override
    {
        if (player && player->HasAura(SpellDebugSpeed))
            player->RemoveAurasDueToSpell(SpellDebugSpeed);
    }
};

namespace
{
    std::atomic<bool> MythicExtrasEnabled{ false };
}

bool CoAMythicExtrasEnabled()
{
    return MythicExtrasEnabled;
}

std::recursive_mutex& CoAMythicExtrasLock()
{
    static std::recursive_mutex lock;
    return lock;
}

void CoAMythicExtrasSetHealthFactorSource(float (*source)(Map*))
{
    HealthFactorSource = source;
}

class aura_coa_burden_of_stone : public AuraScript
{
    PrepareAuraScript(aura_coa_burden_of_stone);

    void RemoveAllStacks(DispelInfo* dispelInfo)
    {
        dispelInfo->SetRemovedCharges(GetStackAmount());
    }

    void Register() override
    {
        OnDispel += AuraDispelFn(aura_coa_burden_of_stone::RemoveAllStacks);
    }
};

class CoAMythicExtrasConfig final : public WorldScript
{
public:
    CoAMythicExtrasConfig() : WorldScript("CoAMythicExtrasConfig", { WORLDHOOK_ON_AFTER_CONFIG_LOAD }) { }

    void OnAfterConfigLoad(bool) override
    {
        MythicExtrasEnabled = sConfigMgr->GetOption<bool>("CoA.Mythic.ExtraAbilities.Enable", false);
    }
};

class spell_coa_dm_call_of_the_grave : public AuraScript
{
    PrepareAuraScript(spell_coa_dm_call_of_the_grave);

    void HandleTick(AuraEffect const*)
    {
        Unit* target = GetTarget();
        if (!target || !DungeonSpellDamage::BossSpellHealthScaling()
            || target->GetMap()->GetSpawnMode() != DungeonMode::SpawnModeMythic)
            return;
        PreventDefaultAction();
        Unit* caster = GetCaster();
        CoADamage::Share(caster ? caster : target, target, GetId(), 15.0f);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(
            spell_coa_dm_call_of_the_grave::HandleTick, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
    }
};

namespace
{
    constexpr uint32 NpcRivendare = 10440;
    constexpr uint32 NpcRazorclaw = 3886;
    constexpr uint32 NpcBalnazzar = 10813;
    constexpr uint32 NpcLandslide = 12203;
    constexpr uint32 NpcBarthilas = 10435;

    struct HealthShare
    {
        uint32 entry;
        uint32 spell;
        float percent;
        float jumpFactor;
        bool sparesVictim;
        bool grows = true;
    };

    constexpr HealthShare HealthShares[] =
    {
        { NpcAntusul, 2100080, 50.0f, 0.7f, false, false },
        { NpcZumrah, 2090114, 40.0f, 1.0f, false },
        { NpcVelratha, 2102544, 35.0f, 1.0f, false },
        { NpcFallout, 2102617, 35.0f, 1.0f, false },
        { NpcForresten, 49048, 40.0f, 1.0f, true },
        { NpcRivendare, 17393, 45.0f, 1.0f, true },
        { NpcTortheldrin, 2100050, 45.0f, 1.0f, true },
        { NpcZevrim, 2100059, 40.0f, 0.7f, true },
        { NpcRazorclaw, 2102653, 40.0f, 1.0f, false },
        { NpcFairbanks, 2100702, 35.0f, 1.0f, false },
        { NpcVoone, 385035, 35.0f, 1.0f, false },
        { NpcSerpentis, 2102617, 35.0f, 1.0f, false },
        { NpcIllyanna, 22940, 35.0f, 1.0f, false },
        { NpcIllyanna, 2100050, 35.0f, 1.0f, false },
        { NpcBalnazzar, 17399, 35.0f, 1.0f, false },
        { NpcLandslide, 2100734, 35.0f, 1.0f, false },
        { NpcGrimlok, 377712, 35.0f, 0.7f, false },
        { NpcVelratha, 2090114, 30.0f, 1.0f, false },
        { NpcElectrocutioner, 380502, 25.0f, 1.0f, false },
        { NpcElectrocutioner, 2102791, 25.0f, 1.0f, false },
        { NpcElectrocutioner, 380505, 25.0f, 1.0f, false },
        { NpcRoccor, 383148, 35.0f, 1.0f, false },
        { NpcAgathelos, 377705, 40.0f, 1.0f, true },
        { NpcRattlegore, 16727, 40.0f, 1.0f, true },
        { NpcGhamoora, 2102619, 40.0f, 1.0f, true },
        { NpcBarthilas, 380307, 40.0f, 1.0f, true },
        { NpcPummeler, 380307, 40.0f, 1.0f, true },
        { NpcTsuzee, 2100169, 15.0f, 1.0f, false }
    };
}

class spell_coa_mythic_boss_health_share : public SpellScript
{
    PrepareSpellScript(spell_coa_mythic_boss_health_share);

    void HandleHit()
    {
        Unit* caster = GetCaster();
        Unit* target = GetHitUnit();
        if (!caster || !target || GetHitDamage() <= 0 || !DungeonSpellDamage::BossSpellHealthScaling()
            || caster->GetMap()->GetSpawnMode() != DungeonMode::SpawnModeMythic)
            return;
        SpellInfo const* info = GetSpellInfo();
        for (HealthShare const& share : HealthShares)
        {
            if (share.entry != caster->GetEntry() || share.spell != info->Id)
                continue;
            float const percent = share.percent * _falloff;
            _falloff *= share.jumpFactor;
            if (share.sparesVictim && target == caster->GetVictim())
                return;
            SetHitDamage(0);
            CoADamage::Share(caster, target, info->Id, percent, SPELL_SCHOOL_MASK_NONE, share.grows);
            return;
        }
    }

    float _falloff = 1.0f;

    void Register() override
    {
        OnHit += SpellHitFn(spell_coa_mythic_boss_health_share::HandleHit);
    }
};

void AddCoAMythicClassicDungeonsScripts()
{
    RegisterSpellScript(spell_coa_mythic_boss_health_share);
    RegisterSpellScript(spell_coa_dm_call_of_the_grave);
    new CoAMythicExtrasConfig();
    new CoAMythicDebugSpeed();
    new CoAMythicDebugCommand();
    new CoAMythicClassicDungeonsCreatures();
    new CoAMythicClassicDungeonsUnits();
    new CoAMythicClassicDungeonsSpells();
    RegisterSpellScript(aura_coa_burden_of_stone);
}
