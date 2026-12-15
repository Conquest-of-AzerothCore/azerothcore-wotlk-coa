#include "CombatLogEligibility.h"
#include "CombatLogEvents.h"
#include "Player.h"
#include "SharedDefines.h"

#include "gtest/gtest.h"

#include <string>

using namespace CoaCombatLog;

namespace
{
    Config EnabledConfig()
    {
        Config cfg;
        cfg.enabled = true;
        return cfg;
    }

    std::string Line(int64 timeMs, CombatLogPayload payload)
    {
        return FormatJsonLine(CombatLogEvent{ timeMs, std::move(payload) });
    }
}

TEST(CombatLogEligibility, DisabledByDefault)
{
    Config const cfg;
    EXPECT_FALSE(cfg.enabled);
    EXPECT_FALSE(IsEligibleMap(409, true, false, 0, cfg));
    EXPECT_FALSE(IsEligibleMap(884, false, false, 0, cfg));
    EXPECT_FALSE(IsEligibleMap(36, false, true, 2, cfg));
}

TEST(CombatLogEligibility, NormalDungeonIsNotLogged)
{
    EXPECT_FALSE(IsEligibleMap(36, false, true, 0, EnabledConfig()));
}

TEST(CombatLogEligibility, HeroicMythicZeroAndMythicPlusDungeonsAreLogged)
{
    Config const cfg = EnabledConfig();
    EXPECT_TRUE(IsEligibleMap(36, false, true, 1, cfg));
    EXPECT_TRUE(IsEligibleMap(230, false, true, 2, cfg));
}

TEST(CombatLogEligibility, ListedRaidsAreLogged)
{
    Config const cfg = EnabledConfig();
    for (uint32 mapId : { 249u, 309u, 409u, 469u, 509u, 531u, 533u })
        EXPECT_TRUE(IsEligibleMap(mapId, true, false, 0, cfg)) << mapId;
    EXPECT_FALSE(IsEligibleMap(603, true, false, 0, cfg));
}

TEST(CombatLogEligibility, EmptyRaidListLogsEveryRaid)
{
    Config cfg = EnabledConfig();
    cfg.raidMapIds.clear();
    EXPECT_TRUE(IsEligibleMap(603, true, false, 0, cfg));
}

TEST(CombatLogEligibility, WorldBossMapIsLoggedWhateverItsMapType)
{
    Config const cfg = EnabledConfig();
    EXPECT_TRUE(IsEligibleMap(884, false, false, 0, cfg));
    for (uint32 mapId : { 880u, 881u, 882u, 883u, 889u, 890u, 892u })
        EXPECT_TRUE(IsEligibleMap(mapId, true, false, 0, cfg)) << mapId;
    EXPECT_EQ(ClassifyMap(884, false, cfg), InstanceKind::WorldBoss);
    EXPECT_EQ(ClassifyMap(880, true, cfg), InstanceKind::WorldBoss);
    EXPECT_EQ(ClassifyMap(892, false, cfg), InstanceKind::WorldBoss);
    EXPECT_EQ(ClassifyMap(409, true, cfg), InstanceKind::Raid);
    EXPECT_EQ(ClassifyMap(36, false, cfg), InstanceKind::Dungeon);
}

TEST(CombatLogEligibility, OpenWorldEncounterEligibilityAndSpatialScope)
{
    Config cfg = EnabledConfig();
    EXPECT_TRUE(IsOpenWorldEncounterEligible(892, cfg));
    EXPECT_FALSE(IsOpenWorldEncounterEligible(1, cfg));

    cfg.logRaids = false;
    cfg.logDungeons = false;
    EXPECT_TRUE(IsOpenWorldEncounterEligible(892, cfg));

    cfg.logWorldBosses = false;
    EXPECT_FALSE(IsOpenWorldEncounterEligible(892, cfg));

    cfg = EnabledConfig();
    cfg.worldBossMapIds.erase(892);
    EXPECT_FALSE(IsOpenWorldEncounterEligible(892, cfg));

    cfg.enabled = false;
    cfg.worldBossMapIds.insert(892);
    EXPECT_FALSE(IsOpenWorldEncounterEligible(892, cfg));

    SpatialScope const scope = MakeSpatialScope(100.0f, -200.0f, 50.0f, 1u);
    EXPECT_TRUE(IsInSpatialScope(scope, 100.0f, -200.0f, 1u));
    EXPECT_TRUE(IsInSpatialScope(scope, 150.0f, -200.0f, 1u));
    EXPECT_TRUE(IsInSpatialScope(scope, 130.0f, -160.0f, 3u));
    EXPECT_FALSE(IsInSpatialScope(scope, 151.0f, -200.0f, 1u));
    EXPECT_FALSE(IsInSpatialScope(scope, 100.0f, -200.0f, 2u));

    SpatialScope const wildcardPhase = MakeSpatialScope(0.0f, 0.0f, -10.0f, 0u);
    EXPECT_TRUE(IsInSpatialScope(wildcardPhase, 0.0f, 0.0f, 4u));
    EXPECT_FALSE(IsInSpatialScope(wildcardPhase, 1.0f, 0.0f, 4u));
}

TEST(CombatLogEligibility, OpenWorldAndUnlistedMapsAreNotLogged)
{
    Config const cfg = EnabledConfig();
    EXPECT_FALSE(IsEligibleMap(0, false, false, 0, cfg));
    EXPECT_FALSE(IsEligibleMap(885, false, false, 0, cfg));
}

TEST(CombatLogEligibility, CategoryTogglesAreIndependent)
{
    Config cfg = EnabledConfig();
    cfg.logDungeons = false;
    EXPECT_FALSE(IsEligibleMap(36, false, true, 2, cfg));
    EXPECT_TRUE(IsEligibleMap(409, true, false, 0, cfg));
    EXPECT_TRUE(IsEligibleMap(884, false, false, 0, cfg));

    cfg = EnabledConfig();
    cfg.logRaids = false;
    EXPECT_FALSE(IsEligibleMap(409, true, false, 0, cfg));
    EXPECT_TRUE(IsEligibleMap(880, true, false, 0, cfg));
    EXPECT_TRUE(IsEligibleMap(36, false, true, 1, cfg));

    cfg = EnabledConfig();
    cfg.logWorldBosses = false;
    EXPECT_FALSE(IsEligibleMap(884, false, false, 0, cfg));
    EXPECT_FALSE(IsEligibleMap(880, true, false, 0, cfg));
    EXPECT_TRUE(IsEligibleMap(409, true, false, 0, cfg));
}

TEST(CombatLogEligibility, DungeonMinSpawnModeIsConfigurable)
{
    Config cfg = EnabledConfig();
    cfg.dungeonMinSpawnMode = 2;
    EXPECT_FALSE(IsEligibleMap(36, false, true, 1, cfg));
    EXPECT_TRUE(IsEligibleMap(36, false, true, 2, cfg));
    cfg.dungeonMinSpawnMode = 0;
    EXPECT_TRUE(IsEligibleMap(36, false, true, 0, cfg));
}

TEST(CombatLogEligibility, MapIdListsIgnoreInvalidTokens)
{
    EXPECT_EQ(ParseMapIdList("880, 881,,abc,882 \t883"), (std::set<uint32>{ 880, 881, 882, 883 }));
    EXPECT_TRUE(ParseMapIdList("").empty());
    EXPECT_EQ(ParseMapIdList("-1,4294967296,12x,7"), (std::set<uint32>{ 7 }));
}

TEST(CombatLogEligibility, ConfiguredMapIdListsDistinguishBlankFromMalformed)
{
    auto const blank = ParseConfiguredMapIdList(" \t");
    ASSERT_TRUE(blank.has_value());
    EXPECT_TRUE(blank->empty());
    EXPECT_FALSE(ParseConfiguredMapIdList("abc").has_value());
    EXPECT_FALSE(ParseConfiguredMapIdList(" , ").has_value());
    EXPECT_EQ(ParseConfiguredMapIdList("abc,409"), std::set<uint32>{ 409 });
}

TEST(CombatLogEligibility, RealmSlugKeepsAsciiLettersAndDigits)
{
    EXPECT_EQ(MakeRealmSlug("Conquest of Azeroth"), "conquest-of-azeroth");
    EXPECT_EQ(MakeRealmSlug("Area 52's \xC3\x89t\xC3\xA9 Realm"), "area-52-s-t-realm");
    EXPECT_EQ(MakeRealmSlug("  --Kel'Thuzad--  "), "kel-thuzad");
    EXPECT_EQ(MakeRealmSlug(""), "realm");
    EXPECT_EQ(MakeRealmSlug("\xC3\x89\xC3\xA9 ..."), "realm");
    EXPECT_EQ(MakeRealmSlug(std::string(40, 'a') + " b"), std::string(32, 'a'));
    EXPECT_EQ(MakeRealmSlug(std::string(31, 'a') + " bcd"), std::string(31, 'a'));
}

TEST(CombatLogEligibility, InstanceUidFollowsTheIngestContract)
{
    std::string const realm = "Area 52's \xC3\x89t\xC3\xA9 Realm";
    std::string const uid = BuildInstanceUid(realm, "0123456789abcdef", 884, 7, 1765200000000ULL);
    EXPECT_EQ(uid, "area-52-s-t-realm-0123456789abcdef-884-7-1765200000000");
    EXPECT_TRUE(IsValidInstanceUid(uid));

    std::string const longest = BuildInstanceUid(std::string(300, 'x'), std::string(64, 'F'), 4294967295u,
        4294967295u, 18446744073709551615ULL);
    EXPECT_TRUE(IsValidInstanceUid(longest));
    EXPECT_LE(longest.size(), INSTANCE_UID_MAX_LENGTH);
    EXPECT_EQ(longest.substr(0, 33), std::string(32, 'x') + "-");

    EXPECT_EQ(BuildInstanceUid("..", "../x", 1, 2, 3), "realm-x-1-2-3");
    EXPECT_TRUE(IsValidInstanceUid(BuildInstanceUid("..", "../x", 1, 2, 3)));
}

TEST(CombatLogEligibility, InstanceUidValidationMatchesTheWorker)
{
    EXPECT_TRUE(IsValidInstanceUid("a.b_c-D9"));
    EXPECT_FALSE(IsValidInstanceUid(""));
    EXPECT_FALSE(IsValidInstanceUid("."));
    EXPECT_FALSE(IsValidInstanceUid("a..b"));
    EXPECT_FALSE(IsValidInstanceUid("a/b"));
    EXPECT_FALSE(IsValidInstanceUid("caf\xC3\xA9"));
    EXPECT_FALSE(IsValidInstanceUid(std::string(129, 'a')));
    EXPECT_TRUE(IsValidInstanceUid(std::string(128, 'a')));
}

TEST(CombatLogEligibility, MetaLineKeepsTheDisplayRealm)
{
    MetaEvent meta;
    meta.realm = "Area 52's \xC3\x89t\xC3\xA9 Realm";
    meta.boot = "0123456789abcdef";
    meta.mapId = 884;
    meta.instanceId = 7;
    meta.uid = BuildInstanceUid(meta.realm, meta.boot, meta.mapId, meta.instanceId, 1765200000000ULL);
    meta.kind = InstanceKind::WorldBoss;
    EXPECT_EQ(Line(1765200000000LL, meta),
        "{\"v\":1,\"e\":\"meta\",\"t\":1765200000000,"
        "\"uid\":\"area-52-s-t-realm-0123456789abcdef-884-7-1765200000000\","
        "\"realm\":\"Area 52's \xC3\x89t\xC3\xA9 Realm\",\"boot\":\"0123456789abcdef\",\"map\":884,\"inst\":7,"
        "\"diff\":0,\"kind\":\"world_boss\",\"mp\":false,\"ks\":null}");

    meta.kind = InstanceKind::Dungeon;
    meta.difficulty = 2;
    meta.mythicPlus = true;
    meta.keystoneLevel = 12;
    std::string const line = Line(5, meta);
    EXPECT_NE(line.find("\"diff\":2,\"kind\":\"dungeon\",\"mp\":true,\"ks\":12}"), std::string::npos) << line;
}

TEST(CombatLogEligibility, GearSlotsAreOneBased)
{
    EXPECT_EQ(GearSlotNumber(EQUIPMENT_SLOT_HEAD), 1);
    EXPECT_EQ(GearSlotNumber(EQUIPMENT_SLOT_MAINHAND), 16);
    EXPECT_EQ(GearSlotNumber(EQUIPMENT_SLOT_TABARD), 19);
    EXPECT_EQ(GearSlotNumber(EQUIPMENT_SLOT_END - 1), 19);
}

TEST(CombatLogEligibility, RosterLineEscapesNamesAndUsesOneBasedGear)
{
    RosterEvent roster;
    roster.guid = 0x42;
    roster.name = "Br\xC3\xBBl \"Fang\"\\\t\x01";
    roster.classId = 12;
    roster.specialization = 9;
    roster.role = Role::Tank;
    roster.level = 60;
    roster.itemLevel = 63.5f;
    roster.guild = GuildInfo{ 7, "Les \"Gardiens\"", "Horde" };
    roster.talents = { { 101, 3 }, { 202, 1 } };
    roster.gear = {
        { GearSlotNumber(EQUIPMENT_SLOT_HEAD), 19019, 2564, { 0, 0, 0 } },
        { GearSlotNumber(EQUIPMENT_SLOT_MAINHAND), 18832, 0, { 3312, 0, 0 } },
        { GearSlotNumber(EQUIPMENT_SLOT_TABARD), 5976, 0, { 0, 0, 0 } },
    };
    EXPECT_EQ(Line(10, roster),
        "{\"e\":\"roster\",\"t\":10,\"g\":\"0x0000000000000042\",\"n\":\"Br\xC3\xBBl \\\"Fang\\\"\\\\\\t\\u0001\","
        "\"cls\":12,\"spec\":9,\"role\":\"tank\",\"lvl\":60,\"ilvl\":63.50,"
        "\"gld\":{\"id\":7,\"n\":\"Les \\\"Gardiens\\\"\",\"f\":\"Horde\"},\"tal\":[[101,3],[202,1]],"
        "\"gear\":[[1,19019,2564,[0,0,0]],[16,18832,0,[3312,0,0]],[19,5976,0,[0,0,0]]]}");

    RosterEvent unguilded;
    unguilded.guid = 0x43;
    unguilded.name = "Solo";
    unguilded.specialization = 6;
    unguilded.role = Role::Healer;
    EXPECT_EQ(Line(11, unguilded),
        "{\"e\":\"roster\",\"t\":11,\"g\":\"0x0000000000000043\",\"n\":\"Solo\",\"cls\":0,\"spec\":6,"
        "\"role\":\"healer\",\"lvl\":0,\"ilvl\":0.00,\"gld\":null,\"tal\":[],\"gear\":[]}");
}

TEST(CombatLogEligibility, StringsStayValidJson)
{
    UnitEvent unit;
    unit.guid = 0xF1300000000000AAULL;
    unit.entry = 1;
    unit.name = std::string("a\x1F\b\f\n\r") + "\xFF" + "\x80" + "\xC0\xAF" + "\xED\xA0\x80" + "\xF0\x9F\x98\x80" +
        std::string(1, '\0');
    EXPECT_EQ(Line(1, unit),
        "{\"e\":\"unit\",\"t\":1,\"g\":\"0xF1300000000000AA\",\"ent\":1,"
        "\"n\":\"a\\u001f\\b\\f\\n\\r\\ufffd\\ufffd\\ufffd\\ufffd\\ufffd\\ufffd\\ufffd\xF0\x9F\x98\x80\\u0000\","
        "\"own\":null,\"pet\":false,\"boss\":false}");
}

TEST(CombatLogEligibility, UnitLineCarriesOwnerAndBossFlags)
{
    EXPECT_EQ(Line(3, UnitEvent{ 0xF130002CEE000010ULL, 11502, "Ragnaros", 0, false, true }),
        "{\"e\":\"unit\",\"t\":3,\"g\":\"0xF130002CEE000010\",\"ent\":11502,\"n\":\"Ragnaros\",\"own\":null,"
        "\"pet\":false,\"boss\":true}");
    EXPECT_EQ(Line(4, UnitEvent{ 0xF140000001000002ULL, 416, "Imp", 0x7, true, false }),
        "{\"e\":\"unit\",\"t\":4,\"g\":\"0xF140000001000002\",\"ent\":416,\"n\":\"Imp\","
        "\"own\":\"0x0000000000000007\",\"pet\":true,\"boss\":false}");
}

TEST(CombatLogEligibility, DamageFromDepartedSourceKeepsItsGuid)
{
    DamageEvent damage{ 0x7, 0xF13000BEEF000123ULL, 133, 4, CombatLogDamageKind::Periodic, 1200, 200, 50, 0, 0, true };
    EXPECT_EQ(Line(1765200001234LL, damage),
        "{\"e\":\"dmg\",\"t\":1765200001234,\"s\":\"0x0000000000000007\",\"d\":\"0xF13000BEEF000123\",\"sp\":133,"
        "\"sch\":4,\"k\":\"dot\",\"amt\":1200,\"ok\":200,\"abs\":50,\"res\":0,\"blk\":0,\"crit\":1}");

    DamageEvent environment{ 0, 0x7, 0, 32, CombatLogDamageKind::Environment, 300, 0, 0, 0, 0, false };
    EXPECT_EQ(Line(2, environment),
        "{\"e\":\"dmg\",\"t\":2,\"s\":null,\"d\":\"0x0000000000000007\",\"sp\":0,\"sch\":32,\"k\":\"env\","
        "\"amt\":300,\"ok\":0,\"abs\":0,\"res\":0,\"blk\":0,\"crit\":0}");

    EXPECT_NE(Line(3, DamageEvent{ 0x7, 0x8, 0, 1, CombatLogDamageKind::Swing }).find("\"k\":\"swing\""),
        std::string::npos);
    EXPECT_NE(Line(3, DamageEvent{ 0x7, 0x8, 0, 1, CombatLogDamageKind::Shield }).find("\"k\":\"shield\""),
        std::string::npos);
    EXPECT_NE(Line(3, DamageEvent{ 0x7, 0x8, 1, 1, CombatLogDamageKind::Spell }).find("\"k\":\"spell\""),
        std::string::npos);
}

TEST(CombatLogEligibility, MissTypesFollowTheContract)
{
    EXPECT_EQ(Line(1, MissEvent{ 0x7, 0x8, 116, true, SPELL_MISS_IMMUNE2, 0 }),
        "{\"e\":\"miss\",\"t\":1,\"s\":\"0x0000000000000007\",\"d\":\"0x0000000000000008\",\"sp\":116,"
        "\"k\":\"spell\",\"mt\":\"IMMUNE\",\"amt\":0}");
    EXPECT_EQ(Line(2, MissEvent{ 0, 0x8, 0, false, SPELL_MISS_ABSORB, 77 }),
        "{\"e\":\"miss\",\"t\":2,\"s\":null,\"d\":\"0x0000000000000008\",\"sp\":0,\"k\":\"swing\","
        "\"mt\":\"ABSORB\",\"amt\":77}");

    EXPECT_STREQ(MissTypeName(SPELL_MISS_MISS), "MISS");
    EXPECT_STREQ(MissTypeName(SPELL_MISS_RESIST), "RESIST");
    EXPECT_STREQ(MissTypeName(SPELL_MISS_DODGE), "DODGE");
    EXPECT_STREQ(MissTypeName(SPELL_MISS_PARRY), "PARRY");
    EXPECT_STREQ(MissTypeName(SPELL_MISS_BLOCK), "BLOCK");
    EXPECT_STREQ(MissTypeName(SPELL_MISS_EVADE), "EVADE");
    EXPECT_STREQ(MissTypeName(SPELL_MISS_IMMUNE), "IMMUNE");
    EXPECT_STREQ(MissTypeName(SPELL_MISS_IMMUNE2), "IMMUNE");
    EXPECT_STREQ(MissTypeName(SPELL_MISS_DEFLECT), "DEFLECT");
    EXPECT_STREQ(MissTypeName(SPELL_MISS_ABSORB), "ABSORB");
    EXPECT_STREQ(MissTypeName(SPELL_MISS_REFLECT), "REFLECT");
}

TEST(CombatLogEligibility, EncounterLinesNeverUseZeroOrNullName)
{
    EXPECT_EQ(Line(5, EncounterStartEvent{ 3, std::nullopt, "" }),
        "{\"e\":\"enc_start\",\"t\":5,\"id\":3,\"ent\":null,\"n\":\"\"}");
    EXPECT_EQ(Line(6, EncounterEndEvent{ 3, std::nullopt, "", false }),
        "{\"e\":\"enc_end\",\"t\":6,\"id\":3,\"ent\":null,\"n\":\"\",\"kill\":false}");
    EXPECT_EQ(Line(7, EncounterStartEvent{ 978080, 978080u, "Kaldros Depthbreaker" }),
        "{\"e\":\"enc_start\",\"t\":7,\"id\":978080,\"ent\":978080,\"n\":\"Kaldros Depthbreaker\"}");
    EXPECT_EQ(Line(8, EncounterEndEvent{ 9, 11502u, "Ragnaros", true }),
        "{\"e\":\"enc_end\",\"t\":8,\"id\":9,\"ent\":11502,\"n\":\"Ragnaros\",\"kill\":true}");
}

TEST(CombatLogEligibility, RemainingLinesMatchTheContract)
{
    EXPECT_EQ(Line(1, HealEvent{ 0x7, 0x7, 48068, true, 900, 300, 25, false }),
        "{\"e\":\"heal\",\"t\":1,\"s\":\"0x0000000000000007\",\"d\":\"0x0000000000000007\",\"sp\":48068,"
        "\"k\":\"hot\",\"amt\":900,\"oh\":300,\"abs\":25,\"crit\":0}");
    EXPECT_EQ(Line(2, AuraEvent{ 0, 0x8, 25218, CombatLogAuraOp::Dose, 3, true }),
        "{\"e\":\"aura\",\"t\":2,\"s\":null,\"d\":\"0x0000000000000008\",\"sp\":25218,\"op\":\"dose\",\"stk\":3,"
        "\"debuff\":1}");
    EXPECT_EQ(Line(3, CastEvent{ 0x7, 0, 2061, false }),
        "{\"e\":\"cast\",\"t\":3,\"s\":\"0x0000000000000007\",\"d\":null,\"sp\":2061,\"op\":\"start\"}");
    EXPECT_EQ(Line(4, DispelEvent{ 0x7, 0x8, 2139, 118, CombatLogDispelOp::Interrupt }),
        "{\"e\":\"dispel\",\"t\":4,\"s\":\"0x0000000000000007\",\"d\":\"0x0000000000000008\",\"sp\":2139,"
        "\"xsp\":118,\"op\":\"int\"}");
    EXPECT_EQ(Line(5, PowerEvent{ 0, 0x7, 29166, 0, 2000 }),
        "{\"e\":\"pwr\",\"t\":5,\"s\":null,\"d\":\"0x0000000000000007\",\"sp\":29166,\"pt\":0,\"amt\":2000}");
    EXPECT_EQ(Line(6, DeathEvent{ 0x8, 0 }), "{\"e\":\"death\",\"t\":6,\"d\":\"0x0000000000000008\",\"k\":null}");
    EXPECT_EQ(Line(7, MythicPlusStartEvent{ 1, 15, { 9, 10 }, 1800000, 260 }),
        "{\"e\":\"mp_start\",\"t\":7,\"lfg\":1,\"lvl\":15,\"aff\":[9,10],\"limit_ms\":1800000,\"forces_req\":260}");
    EXPECT_EQ(Line(8, MythicPlusEndEvent{ true, false, 1900000, 270, 260 }),
        "{\"e\":\"mp_end\",\"t\":8,\"ok\":true,\"timed\":false,\"elapsed_ms\":1900000,\"forces\":270,"
        "\"forces_req\":260}");
    EXPECT_EQ(Line(9, EndEvent{ EndReason::CrashRecovery, 12, 3 }),
        "{\"e\":\"end\",\"t\":9,\"reason\":\"crash_recovery\",\"events\":12,\"dropped\":3}");
}

TEST(CombatLogEligibility, OneWorldBossPullWindowPerMapIgnoresFlaggedAdds)
{
    WorldBossPullTracker tracker;
    EXPECT_FALSE(tracker.IsOpen());
    EXPECT_TRUE(tracker.TryStart(0xB055, 978080, "Kaldros Depthbreaker"));
    EXPECT_TRUE(tracker.IsOpen());
    EXPECT_FALSE(tracker.TryStart(0xB055, 978080, "Kaldros Depthbreaker"));

    // An add carrying the boss flag engages and dies while the main boss window is open.
    EXPECT_FALSE(tracker.TryStart(0xADD, 978081, "Flagged Add"));
    EXPECT_FALSE(tracker.End(0xADD).has_value());
    EXPECT_TRUE(tracker.IsOpen());

    std::optional<ActiveWorldBossPull> const closed = tracker.End(0xB055);
    ASSERT_TRUE(closed.has_value());
    EXPECT_EQ(closed->guid, 0xB055u);
    EXPECT_EQ(closed->entry, 978080u);
    EXPECT_EQ(closed->name, "Kaldros Depthbreaker");
    EXPECT_FALSE(tracker.IsOpen());
    EXPECT_FALSE(tracker.End(0xB055).has_value());

    EXPECT_TRUE(tracker.TryStart(0x5EC0, 978090, "Second Boss"));
    std::optional<ActiveWorldBossPull> const second = tracker.End(0x5EC0);
    ASSERT_TRUE(second.has_value());
    EXPECT_EQ(second->entry, 978090u);
}

TEST(CombatLogEligibility, WorldBossDetectionAcceptsTypeFlagOrRankThree)
{
    // Kaldros Depthbreaker has rank 3 (CREATURE_ELITE_WORLDBOSS) with type_flags 0.
    EXPECT_TRUE(IsWorldBossTemplate(false, 0, CREATURE_ELITE_WORLDBOSS));
    // Standard CoA world bosses have both type_flags 44 (includes CREATURE_TYPE_FLAG_BOSS_MOB) and rank 3.
    EXPECT_TRUE(IsWorldBossTemplate(false, 44, CREATURE_ELITE_WORLDBOSS));
    EXPECT_TRUE(IsWorldBossTemplate(false, CREATURE_TYPE_FLAG_BOSS_MOB, 0));

    // Adds and elites without boss flag or worldboss rank are ignored.
    EXPECT_FALSE(IsWorldBossTemplate(false, 0, CREATURE_ELITE_NORMAL));
    EXPECT_FALSE(IsWorldBossTemplate(false, 0, CREATURE_ELITE_ELITE));

    // Player pets are never treated as world bosses even with spoofed template flags.
    EXPECT_FALSE(IsWorldBossTemplate(true, 44, CREATURE_ELITE_WORLDBOSS));
}

TEST(CombatLogEligibility, AbsorbLineMatchesServerNdjsonContract)
{
    AbsorbEvent const spellAbsorb{ 0x7, 0x8, 48066, 1250, 0xF130002CEE000010ULL, 20475 };
    EXPECT_EQ(Line(10, spellAbsorb),
        "{\"e\":\"abs\",\"t\":10,\"s\":\"0x0000000000000007\",\"d\":\"0x0000000000000008\",\"sp\":48066,"
        "\"amt\":1250,\"src\":\"0xF130002CEE000010\",\"asp\":20475}");

    AbsorbEvent const meleeAbsorb{ 0, 0x8, 17, 410, 0, 0 };
    EXPECT_EQ(Line(11, meleeAbsorb),
        "{\"e\":\"abs\",\"t\":11,\"s\":null,\"d\":\"0x0000000000000008\",\"sp\":17,\"amt\":410,\"src\":null,"
        "\"asp\":0}");
}

TEST(CombatLogEligibility, UnitStateLineListsHealthAndEveryGivenPower)
{
    UnitStateEvent necromancer;
    necromancer.guid = 0x7;
    necromancer.health = 18250;
    necromancer.maxHealth = 21400;
    necromancer.powers[0] = PowerValue{ POWER_MANA, 9120, 12000 };
    necromancer.powers[1] = PowerValue{ POWER_RUNIC_POWER, 350, 1000 };
    necromancer.powerCount = 2;
    EXPECT_EQ(Line(12, necromancer),
        "{\"e\":\"state\",\"t\":12,\"g\":\"0x0000000000000007\",\"hp\":18250,\"mhp\":21400,"
        "\"pw\":[[0,9120,12000],[6,350,1000]]}");

    UnitStateEvent boss;
    boss.guid = 0xF130003863000001ULL;
    boss.health = 0;
    boss.maxHealth = 1665500;
    EXPECT_EQ(Line(13, boss),
        "{\"e\":\"state\",\"t\":13,\"g\":\"0xF130003863000001\",\"hp\":0,\"mhp\":1665500,\"pw\":[]}");
}

TEST(CombatLogEligibility, UnitStateTrackerEmitsFullFirstLineThenOnlyChanges)
{
    UnitStateTracker tracker;
    uint64 const guid = 0x7;
    UnitStateSample sample;
    sample.health = 21400;
    sample.maxHealth = 21400;
    sample.AddPower(POWER_MANA, 12000, 12000);
    sample.AddPower(POWER_RAGE, 0, 1000);
    sample.AddPower(POWER_RUNIC_POWER, 0, 1000);

    EXPECT_FALSE(tracker.Knows(guid));
    std::optional<UnitStateEvent> first = tracker.Diff(guid, sample);
    ASSERT_TRUE(first);
    EXPECT_EQ(first->guid, guid);
    EXPECT_EQ(first->health, 21400u);
    EXPECT_EQ(first->maxHealth, 21400u);
    ASSERT_EQ(first->powerCount, 3);
    EXPECT_EQ(first->powers[2], (PowerValue{ POWER_RUNIC_POWER, 0, 1000 }));

    // Do not mark emitted on Push failure: the next sample is a full line again.
    ASSERT_TRUE(tracker.Diff(guid, sample));
    EXPECT_EQ(tracker.Diff(guid, sample)->powerCount, 3);

    tracker.MarkEmitted(guid, sample);
    EXPECT_TRUE(tracker.Knows(guid));
    EXPECT_FALSE(tracker.Diff(guid, sample));

    UnitStateSample spent = sample;
    spent.powers[0].current = 11400;
    spent.powers[2].current = 150;
    std::optional<UnitStateEvent> changed = tracker.Diff(guid, spent);
    ASSERT_TRUE(changed);
    EXPECT_EQ(changed->health, 21400u);
    ASSERT_EQ(changed->powerCount, 2);
    EXPECT_EQ(changed->powers[0], (PowerValue{ POWER_MANA, 11400, 12000 }));
    EXPECT_EQ(changed->powers[1], (PowerValue{ POWER_RUNIC_POWER, 150, 1000 }));
    tracker.MarkEmitted(guid, spent);

    UnitStateSample hit = spent;
    hit.health = 15000;
    std::optional<UnitStateEvent> damaged = tracker.Diff(guid, hit);
    ASSERT_TRUE(damaged);
    EXPECT_EQ(damaged->health, 15000u);
    EXPECT_EQ(damaged->powerCount, 0);
    tracker.MarkEmitted(guid, hit);

    UnitStateSample buffed = hit;
    buffed.maxHealth = 23000;
    buffed.powers[0].maximum = 13000;
    std::optional<UnitStateEvent> raised = tracker.Diff(guid, buffed);
    ASSERT_TRUE(raised);
    EXPECT_EQ(raised->maxHealth, 23000u);
    ASSERT_EQ(raised->powerCount, 1);
    EXPECT_EQ(raised->powers[0], (PowerValue{ POWER_MANA, 11400, 13000 }));

    tracker.Clear();
    EXPECT_FALSE(tracker.Knows(guid));
    EXPECT_EQ(tracker.Diff(guid, hit)->powerCount, 3);
}

TEST(CombatLogEligibility, UnitStateTrackerReportsALostPowerTypeOnce)
{
    UnitStateTracker tracker;
    uint64 const guid = 0x9;
    UnitStateSample spider;
    spider.health = 9000;
    spider.maxHealth = 9000;
    spider.AddPower(POWER_MANA, 5000, 5000);
    spider.AddPower(POWER_ENERGY, 80, 100);
    tracker.MarkEmitted(guid, spider);

    UnitStateSample caster;
    caster.health = 9000;
    caster.maxHealth = 9000;
    caster.AddPower(POWER_MANA, 5000, 5000);
    std::optional<UnitStateEvent> lost = tracker.Diff(guid, caster);
    ASSERT_TRUE(lost);
    ASSERT_EQ(lost->powerCount, 1);
    EXPECT_EQ(lost->powers[0], (PowerValue{ POWER_ENERGY, 0, 0 }));

    tracker.MarkEmitted(guid, caster);
    EXPECT_FALSE(tracker.Diff(guid, caster));
}

TEST(CombatLogEligibility, UnitStateSampleKeepsAtMostEveryPowerSlot)
{
    UnitStateSample sample;
    for (uint8 power = 0; power < UNIT_STATE_MAX_POWERS + 2; ++power)
        sample.AddPower(power, 1, 2);
    EXPECT_EQ(sample.powerCount, UNIT_STATE_MAX_POWERS);
    EXPECT_EQ(std::size_t(MAX_POWERS), UNIT_STATE_MAX_POWERS);
}

TEST(CombatLogEligibility, StateSampleIntervalIsOffOrAtLeastTheMinimum)
{
    EXPECT_EQ(Config().stateSampleIntervalMs, 500u);
    EXPECT_EQ(NormalizeStateSampleIntervalMs(0), 0u);
    EXPECT_EQ(NormalizeStateSampleIntervalMs(1), STATE_SAMPLE_MIN_INTERVAL_MS);
    EXPECT_EQ(NormalizeStateSampleIntervalMs(99), STATE_SAMPLE_MIN_INTERVAL_MS);
    EXPECT_EQ(NormalizeStateSampleIntervalMs(100), 100u);
    EXPECT_EQ(NormalizeStateSampleIntervalMs(250), 250u);
}

TEST(CombatLogEligibility, UnitRegistryEmitsOnFirstSightAndIdentityChange)
{
    UnitRegistry registry;
    uint64 const guid = 0xF130002A3C000001ULL;
    UnitSnapshot const dathrohan{ 10812, 0, false, true };
    EXPECT_TRUE(registry.NeedsEmit(guid, dathrohan));

    // Do not mark emitted on Push failure: the next attempt retries.
    EXPECT_TRUE(registry.NeedsEmit(guid, dathrohan));

    registry.MarkEmitted(guid, dathrohan);
    EXPECT_FALSE(registry.NeedsEmit(guid, dathrohan));

    UnitSnapshot const balnazzar{ 10813, 0, false, true };
    EXPECT_TRUE(registry.NeedsEmit(guid, balnazzar));
    registry.MarkEmitted(guid, balnazzar);
    EXPECT_FALSE(registry.NeedsEmit(guid, balnazzar));

    uint64 const summonGuid = 0xF13000019E000002ULL;
    UnitSnapshot const wildSummon{ 416, 0, false, false };
    registry.MarkEmitted(summonGuid, wildSummon);
    EXPECT_FALSE(registry.NeedsEmit(summonGuid, wildSummon));

    UnitSnapshot const ownedSummon{ 416, 0x7, false, false };
    EXPECT_TRUE(registry.NeedsEmit(summonGuid, ownedSummon));
    registry.MarkEmitted(summonGuid, ownedSummon);
    EXPECT_FALSE(registry.NeedsEmit(summonGuid, ownedSummon));

    UnitSnapshot const petSummon{ 416, 0x7, true, false };
    EXPECT_TRUE(registry.NeedsEmit(summonGuid, petSummon));
    registry.MarkEmitted(summonGuid, petSummon);

    registry.Clear();
    EXPECT_TRUE(registry.NeedsEmit(guid, balnazzar));
    EXPECT_TRUE(registry.NeedsEmit(summonGuid, petSummon));
}
