from pathlib import Path
import struct
import tempfile
import unittest

import coa_proc_audit as audit

WORLDFORGED_CLEARED_LIST = ', '.join(str(x) for x in sorted(audit.WORLDFORGED_CLEARED_AURAS))
WORLDFORGED_SUPPRESSED_LIST = ', '.join(str(x) for x in sorted(audit.WORLDFORGED_SUPPRESSED_PAYLOADS))
WILDCARD_CLEARED_LIST = sorted(audit.WILDCARD_CLEARED_AURAS)
WILDCARD_SUPPRESSED_LIST = sorted(audit.WILDCARD_SUPPRESSED_PAYLOADS)


def make_clean_root(tmp: Path) -> None:
    coa = tmp / 'src' / 'server' / 'coa'
    sql = tmp / 'data' / 'sql' / 'updates' / 'pending_db_world'
    coa.mkdir(parents=True, exist_ok=True)
    sql.mkdir(parents=True, exist_ok=True)

    (coa / 'AscensionWitchDoctorCompletion.cpp').write_text(
        'void f(SpellInfo* info){ if (id == CrystalShield) { info->AscensionInheritsPowerScaling = true; info->Effects[0].BonusMultiplier = 0.0f; } }\n',
        encoding='utf-8',
    )
    (coa / 'AscensionDummyFixDeathKnight.cpp').write_text(
        'void f(SpellInfo* spellInfo){ switch(id){ case SPELL_BLOOD_SHIELD_ABSORB: spellInfo->AscensionInheritsPowerScaling = true; spellInfo->Effects[0].BonusMultiplier = 0.0f; break; } }\n',
        encoding='utf-8',
    )
    (coa / 'AscensionStarcallerEvents.cpp').write_text(
        'bool c(){ case 805439: return e.GetProcSpell()->GetTriggeredByAuraSpellInfo() != GetSpellInfo(); break; }\n'
        'void p(){ case 805439: player->CastSpell(target, 805508, TRIGGERED_FULL_MASK, nullptr, GetEffect(EFFECT_2)); break; }\n',
        encoding='utf-8',
    )
    (coa / 'AscensionNecromancerEvents.cpp').write_text(
        'void p(){\n'
        'bool const passiveMinionPulse = info && (info->Id == 504022 || info->Id == 802353);\n'
        'if (actor->GetEntry() == 50385 && !passiveMinionPulse) Cast(actor, actor, 504022);\n'
        'if (!passiveMinionPulse && Chance(player, 707001)) Cast(actor, target, 707002);\n'
        'if (!passiveMinionPulse && MinionChance(player, actor, 802986)) Cast(actor, actor, 807653);\n'
        '}\n',
        encoding='utf-8',
    )
    (coa / 'AscensionBloodmageTalents.cpp').write_text(
        'class aura_ascension_bloodmage_blood_scent { void Proc(AuraEffect const* effect, ProcEventInfo& event){ GetTarget()->CastCustomSpell(SPELL_BLOOD_SCENT_LEECH, SPELLVALUE_BASE_POINT0, 1, target, TRIGGERED_FULL_MASK, nullptr, effect); } void Register(){} };\n'
        'void a(){ if (info->Id == SPELL_BLOOD_SCENT_LEECH) { info->AscensionInheritsPowerScaling = true; info->AttributesEx3 |= SPELL_ATTR3_SUPPRESS_CASTER_PROCS; } }\n',
        encoding='utf-8',
    )
    (coa / 'AscensionCultistEvents.cpp').write_text(
        'constexpr uint32 DespoiledGround = 805180;\n'
        'void p(){ AscensionAreaPool::PreparePool(player, target->GetPosition(), DespoiledGround, 8, 2.5f, 1200); }\n',
        encoding='utf-8',
    )
    (coa / 'AscensionVenomancerEvents.cpp').write_text(
        'void p(){ AscensionAreaPool::PreparePool(player, target->GetPosition(), 704347, 8, 2.5f, 1200); }\n',
        encoding='utf-8',
    )
    (coa / 'AscensionPrimalistSecondary.cpp').write_text(
        'constexpr uint32 SPELL_RAGING_EARTH = 681089;\n'
        'void c(){ AscensionAreaPool::PreparePool(caster, caster->GetPosition(), SPELL_RAGING_EARTH, 4, 2.5f, 1200); }\n',
        encoding='utf-8',
    )
    (coa / 'AscensionWorldforgedItemProcs.cpp').write_text(
        f'constexpr std::array<uint32, {len(audit.WORLDFORGED_CLEARED_AURAS)}> ProcFromProcsClearedAuras = {{{WORLDFORGED_CLEARED_LIST}}};\n'
        f'constexpr std::array<uint32, {len(audit.WORLDFORGED_SUPPRESSED_PAYLOADS)}> ProcSuppressCasterPayloads = {{{WORLDFORGED_SUPPRESSED_LIST}}};\n'
        'void ApplyWorldforgedProcAttrGuards(SpellInfo* spellInfo) {\n'
        '    if (std::ranges::find(ProcFromProcsClearedAuras, spellInfo->Id) != ProcFromProcsClearedAuras.end())\n'
        '        spellInfo->AttributesEx3 &= ~SPELL_ATTR3_CAN_PROC_FROM_PROCS;\n'
        '    if (std::ranges::find(ProcSuppressCasterPayloads, spellInfo->Id) != ProcSuppressCasterPayloads.end()) {\n'
        '        spellInfo->AttributesEx3 &= ~SPELL_ATTR3_CAN_PROC_FROM_PROCS;\n'
        '        spellInfo->AttributesEx3 |= SPELL_ATTR3_SUPPRESS_CASTER_PROCS;\n'
        '    }\n'
        '}\n'
        'void OnLoadSpellCustomAttr(SpellInfo* spellInfo) { ApplyWorldforgedProcAttrGuards(spellInfo); }\n',
        encoding='utf-8',
    )
    (coa / 'AscensionWildcardReconstruction.cpp').write_text(
        'void x(SpellInfo* info) {\n'
        + ''.join(f'if (info->Id == {sid}) info->AttributesEx3 &= ~SPELL_ATTR3_CAN_PROC_FROM_PROCS;\n' for sid in WILDCARD_CLEARED_LIST)
        + ''.join(f'if (info->Id == {sid}) info->AttributesEx3 |= SPELL_ATTR3_SUPPRESS_CASTER_PROCS;\n' for sid in WILDCARD_SUPPRESSED_LIST)
        + '}\n',
        encoding='utf-8',
    )


def write_test_spell_dbc(dbc_dir: Path, rows: list[dict]) -> None:
    dbc_dir.mkdir(parents=True, exist_ok=True)
    strings = bytearray(b'\x00')
    record_bytes = bytearray()
    col_offset = {name: col for name, col, _ in audit.SPELL_STRUCT_FIELDS}

    for row in rows:
        buf = bytearray(audit.SPELL_FIELD_COUNT * 4)
        name_text = row.get('name', '').encode('utf-8')
        name_off = len(strings)
        strings.extend(name_text + b'\x00')
        values = {
            'id': row['id'],
            'attr0': row.get('attr0', 0),
            'attr3': row.get('attr3', 0),
            'rec': row.get('rec', 0),
            'cat_rec': row.get('cat_rec', 0),
            'proc_flags': row.get('proc_flags', 0),
            'proc_chance': row.get('proc_chance', 0),
            'proc_charges': row.get('proc_charges', 0),
            'e0': row.get('e0', 0),
            'e1': row.get('e1', 0),
            'e2': row.get('e2', 0),
            'a0': row.get('a0', 0),
            'a1': row.get('a1', 0),
            'a2': row.get('a2', 0),
            't0': row.get('t0', 0),
            't1': row.get('t1', 0),
            't2': row.get('t2', 0),
            'name_off': name_off,
            'family': row.get('family', 30),
        }
        for key, val in values.items():
            struct.pack_into('<I', buf, col_offset[key] * 4, int(val))
        record_bytes.extend(buf)

    header = struct.pack('<4s4I', b'WDBC', len(rows), audit.SPELL_FIELD_COUNT, audit.SPELL_FIELD_COUNT * 4, len(strings))
    (dbc_dir / 'Spell.dbc').write_bytes(header + record_bytes + strings)


class ProcAuditSourceTests(unittest.TestCase):
    def test_real_repository_has_zero_critical_source_findings(self):
        findings = audit.audit_source(audit.ROOT)
        critical = [item for item in findings if item.severity == 'critical']
        self.assertEqual(critical, [])

    def test_synthetic_clean_root_passes_and_seeded_regressions_fail(self):
        with tempfile.TemporaryDirectory() as raw:
            root = Path(raw)
            make_clean_root(root)
            self.assertEqual([item for item in audit.audit_source(root) if item.severity == 'critical'], [])

            (root / 'src/server/coa/AscensionDummyFixDeathKnight.cpp').write_text(
                'void f(){ switch(id){ case SPELL_BLOOD_SHIELD_ABSORB: break; } }\n',
                encoding='utf-8',
            )
            self.assertTrue(any(item.heuristic == 'H5' and item.spell_id == 288805 for item in audit.audit_source(root)))

            make_clean_root(root)
            (root / 'src/server/coa/AscensionStarcallerEvents.cpp').write_text(
                'bool c(){ case 805439: return true; }\nvoid p(){ case 805439: Cast(player, target, 805508); }\n',
                encoding='utf-8',
            )
            self.assertTrue(any(item.heuristic == 'H2' and item.spell_id == 805439 for item in audit.audit_source(root)))

            make_clean_root(root)
            (root / 'src/server/coa/AscensionNecromancerEvents.cpp').write_text(
                'void p(){ if (actor->GetEntry() == 50385) Cast(actor, actor, 504022); }\n',
                encoding='utf-8',
            )
            self.assertTrue(any(item.heuristic == 'H6' and item.spell_id == 802986 for item in audit.audit_source(root)))

            make_clean_root(root)
            (root / 'src/server/coa/AscensionCultistEvents.cpp').write_text('void p(){}\n', encoding='utf-8')
            self.assertTrue(any(item.heuristic == 'H3' and item.spell_id == 805180 for item in audit.audit_source(root)))

            make_clean_root(root)
            (root / 'src/server/coa/AscensionWorldforgedItemProcs.cpp').write_text('void x(){}\n', encoding='utf-8')
            self.assertTrue(any(item.heuristic == 'H1' and item.spell_id == 312855 for item in audit.audit_source(root)))

            make_clean_root(root)
            (root / 'src/server/coa/AscensionWildcardReconstruction.cpp').write_text('void x(){}\n', encoding='utf-8')
            self.assertTrue(any(item.heuristic == 'H1' and item.spell_id == 280221 for item in audit.audit_source(root)))

            make_clean_root(root)
            (root / 'src/server/coa/AscensionWorldforgedItemProcs.cpp').write_text(
                f'constexpr std::array<uint32, {len(audit.WORLDFORGED_CLEARED_AURAS)}> ProcFromProcsClearedAuras = {{{WORLDFORGED_CLEARED_LIST}}};\n'
                f'constexpr std::array<uint32, {len(audit.WORLDFORGED_SUPPRESSED_PAYLOADS)}> ProcSuppressCasterPayloads = {{{WORLDFORGED_SUPPRESSED_LIST}}};\n'
                'void ApplyWorldforgedProcAttrGuards(SpellInfo* spellInfo) {}\n'
                'void OnLoadSpellCustomAttr(SpellInfo* spellInfo) { ApplyWorldforgedProcAttrGuards(spellInfo); }\n',
                encoding='utf-8',
            )
            self.assertTrue(any(item.heuristic == 'H1' and item.spell_id == 312855 for item in audit.audit_source(root)))

            make_clean_root(root)
            (root / 'src/server/coa/AscensionTestEvents.cpp').write_text(
                'bool Check(ProcEventInfo& e) {\n'
                '    if (id == 990081) return outgoing && damage;\n'
                '    if (State(player).event) return false;\n'
                '    return false;\n'
                '}\n',
                encoding='utf-8',
            )
            self.assertTrue(any(item.heuristic == 'H8' and item.spell_id == 990081 for item in audit.audit_source(root)))

    def test_override_parser_rejects_adjacent_window_and_negated_suppress(self):
        sources = {
            'AscensionWildcardReconstruction.cpp': (
                'void OnLoadSpellCustomAttr(SpellInfo* info) override {\n'
                '    if (info->Id == 288985) info->Effects[0].SpellClassMask[2] |= 0x40000000;\n'
                '    if (info->Id == 275097) info->Effects[0].TargetA = SpellImplicitTargetInfo(1);\n'
                '    if (info->Id == 280221) {\n'
                '        info->Effects[0].TargetA = SpellImplicitTargetInfo(1);\n'
                '        info->AttributesEx3 |= SPELL_ATTR3_SUPPRESS_CASTER_PROCS;\n'
                '    }\n'
                '    if (info->Id == 276069 || info->Id == 270272)\n'
                '        info->AttributesEx3 &= ~SPELL_ATTR3_CAN_PROC_FROM_PROCS;\n'
                '    if (info->Id == 271315) info->AttributesEx3 &= ~SPELL_ATTR3_SUPPRESS_CASTER_PROCS;\n'
                '    if (info->Id == 271329) info->Effects[0].ApplyAuraName = SPELL_AURA_MOD_HEALING_RECEIVED;\n'
                '}\n'
            ),
        }
        cleared_can, suppressed, _ = audit.collect_cpp_attr_overrides(sources)
        self.assertEqual(cleared_can, {276069, 270272})
        self.assertEqual(suppressed, {280221})

    def test_h5_detects_unscaled_shield_readback_in_custom_file(self):
        with tempfile.TemporaryDirectory() as raw:
            root = Path(raw)
            make_clean_root(root)
            (root / 'src/server/coa/AscensionExampleShield.cpp').write_text(
                'void f() {\n'
                '    uint32 amount = 100;\n'
                '    if (AuraEffect* old = target->GetAuraEffect(NewShield, EFFECT_0))\n'
                '        amount += old->GetAmount();\n'
                '    caster->CastCustomSpell(NewShield, SPELLVALUE_BASE_POINT0, amount, target, true);\n'
                '}\n',
                encoding='utf-8',
            )
            critical = [item for item in audit.audit_source(root) if item.severity == 'critical']
            self.assertTrue(any(item.heuristic == 'H5' and 'NewShield' in item.detail for item in critical))

    def test_s3_flags_broad_unscripted_sql_spell_proc_until_guarded(self):
        with tempfile.TemporaryDirectory() as raw:
            root = Path(raw)
            make_clean_root(root)
            sql_file = root / 'data/sql/updates/pending_db_world/rev_99999999_01_test.sql'
            sql_file.write_text(
                'DELETE FROM `spell_proc` WHERE `SpellId` = 999111;\n'
                'INSERT INTO `spell_proc` VALUES (999111, 0, 0, 0, 0, 0, 1048575, 0, 0, 0, 2, 0, 0, 100, 0, 0);\n',
                encoding='utf-8',
            )
            findings = [item for item in audit.audit_source(root) if item.spell_id == 999111]
            self.assertEqual(len(findings), 1)
            self.assertEqual(findings[0].severity, 'critical')

            sql_file.write_text(
                'DELETE FROM `spell_proc` WHERE `SpellId` = 999111;\n'
                'INSERT INTO `spell_proc` VALUES (999111, 0, 0, 0, 0, 0, 1048575, 0, 0, 0, 2, 0, 0, 100, 0, 0);\n'
                "INSERT INTO `spell_script_names` VALUES (999111, 'aura_test_script');\n",
                encoding='utf-8',
            )
            findings = [item for item in audit.audit_source(root) if item.spell_id == 999111]
            self.assertEqual(len(findings), 1)

            (root / 'src/server/coa/AscensionTestGuard.cpp').write_text(
                'class aura_guarded_script : public AuraScript { void Register() override { DoCheckProc += AuraCheckProcFn(aura_guarded_script::Check); } };\n',
                encoding='utf-8',
            )
            sql_file.write_text(
                'DELETE FROM `spell_proc` WHERE `SpellId` = 999111;\n'
                'INSERT INTO `spell_proc` VALUES (999111, 0, 0, 0, 0, 0, 1048575, 0, 0, 0, 2, 0, 0, 100, 0, 0);\n'
                "INSERT INTO `spell_script_names` VALUES (999111, 'aura_guarded_script');\n",
                encoding='utf-8',
            )
            findings = [item for item in audit.audit_source(root) if item.spell_id == 999111]
            self.assertEqual(len(findings), 1)

            (root / 'src/server/coa/AscensionTestGuard.cpp').write_text(
                'class aura_guarded_script : public AuraScript {\n'
                '    bool Check(ProcEventInfo& e);\n'
                '    void Register() override { DoCheckProc += AuraCheckProcFn(aura_guarded_script::Check); }\n'
                '};\n'
                'void AddSC() { RegisterSpellScript(aura_guarded_script); }\n',
                encoding='utf-8',
            )
            findings = [item for item in audit.audit_source(root) if item.spell_id == 999111]
            self.assertEqual(len(findings), 1)

            (root / 'src/server/coa/AscensionTestGuard.cpp').write_text(
                'class aura_guarded_script : public AuraScript {\n'
                '    bool Check(ProcEventInfo& e) { return e.GetSpellInfo() != nullptr; }\n'
                '    void Register() override { DoCheckProc += AuraCheckProcFn(aura_guarded_script::Check); }\n'
                '};\n'
                'void AddSC() { RegisterSpellScript(aura_guarded_script); }\n',
                encoding='utf-8',
            )
            findings = [item for item in audit.audit_source(root) if item.spell_id == 999111]
            self.assertEqual(findings, [])

    def test_nested_coa_events_scanned_and_data_headers_excluded(self):
        with tempfile.TemporaryDirectory() as raw:
            root = Path(raw)
            make_clean_root(root)
            nested = root / 'src/server/coa/nested'
            nested.mkdir(parents=True, exist_ok=True)
            (nested / 'AscensionNestedEvents.cpp').write_text(
                'bool Check() {\n'
                '    if (id == 990082) return outgoing && damage;\n'
                '    if (State(player).event) return false;\n'
                '    return false;\n'
                '}\n',
                encoding='utf-8',
            )
            findings = audit.audit_source(root)
            self.assertTrue(any(
                f.heuristic == 'H8' and f.spell_id == 990082
                and f.file == 'src/server/coa/nested/AscensionNestedEvents.cpp'
                for f in findings
            ))

    def test_sql_replay_or_disjuncts_default_null_and_where_predicates(self):
        with tempfile.TemporaryDirectory() as raw:
            root = Path(raw)
            make_clean_root(root)
            sql_file = root / 'data/sql/updates/pending_db_world/rev_99999999_03_sql.sql'
            sql_file.write_text(
                'SET @disabled := 0;\n'
                'SET @enabled := 1;\n'
                "INSERT INTO `spell_script_names` VALUES (999111, 'a'), (999111, 'b'), (999112, 'a'), (999112, 'b');\n"
                "DELETE FROM `spell_script_names` WHERE (spell_id=999111 AND ScriptName='a') OR (spell_id=999112 AND ScriptName='b');\n"
                'INSERT INTO `spell_proc` (`SpellId`, `Cooldown`) VALUES (999111, DEFAULT), (999112, NULL);\n'
                'UPDATE `spell_proc` SET `Cooldown` = 1000 WHERE `SpellId` = 999111 AND `Cooldown` = 500;\n'
                'UPDATE `spell_proc` SET `Cooldown` = 1000 WHERE `SpellId` = 999111 AND @disabled;\n'
                'UPDATE `spell_proc` SET `Cooldown` = 1000 WHERE `SpellId` = 999111 AND @unset_var;\n'
                'UPDATE `spell_proc` SET `Cooldown` = 2000 WHERE `SpellId` = 999112 AND `Cooldown` = 0 AND @enabled;\n',
                encoding='utf-8',
            )
            procs, scripts = audit.replay_proc_and_scripts(root)
            self.assertEqual(scripts.get(999111), {'b'})
            self.assertEqual(scripts.get(999112), {'a'})
            self.assertEqual(procs[999111]['Cooldown'], 0)
            self.assertEqual(procs[999112]['Cooldown'], 2000)

    def test_h5_extract_contract_block_does_not_bleed_into_adjacent_case(self):
        with tempfile.TemporaryDirectory() as raw:
            root = Path(raw)
            make_clean_root(root)
            (root / 'src/server/coa/AscensionDummyFixDeathKnight.cpp').write_text(
                'void f(SpellInfo* spellInfo) {\n'
                '    switch (id) {\n'
                '    case SPELL_BLOOD_SHIELD_ABSORB: break;\n'
                '    case 999999:\n'
                '        spellInfo->AscensionInheritsPowerScaling = true;\n'
                '        spellInfo->Effects[0].BonusMultiplier = 0.0f;\n'
                '        break;\n'
                '    }\n'
                '}\n',
                encoding='utf-8',
            )
            findings = audit.audit_source(root)
            self.assertTrue(any(f.heuristic == 'H5' and f.spell_id == 288805 and f.severity == 'critical' for f in findings))


class ProcAuditDbcTests(unittest.TestCase):
    def test_dbc_heuristics_h1_through_h8_catch_synthetic_defects(self):
        with tempfile.TemporaryDirectory() as raw:
            root = Path(raw)
            dbc_dir = root / 'dbc'
            make_clean_root(root)
            (root / 'src/server/coa/AscensionTestEvents.cpp').write_text(
                'bool Check(ProcEventInfo& e) {\n'
                '    if (id == 990081) return outgoing && damage;\n'
                '    if (State(player).event) return false;\n'
                '    return false;\n'
                '}\n',
                encoding='utf-8',
            )
            (root / 'src/server/coa/AscensionPvpPower.cpp').write_text(
                'void ModifySpellDamageTaken(Unit* target, Unit* attacker, int32& amount, SpellInfo const*) {}\n',
                encoding='utf-8',
            )
            (root / 'src/server/coa/AscensionVenomancerEvents.cpp').write_text(
                'bool c(){ switch(id){ case 804963: return true; } }\n',
                encoding='utf-8',
            )
            (root / 'src/server/coa/AscensionFelswornEvents.cpp').write_text(
                'void p(){ case 92087: Cast(player, enemy, 800598); break; }\n',
                encoding='utf-8',
            )
            write_test_spell_dbc(dbc_dir, [
                {
                    'id': 990001, 'name': 'Test Unbounded Proc', 'family': 30,
                    'attr3': audit.ATTR3_CAN_PROC_FROM_PROCS, 'proc_flags': 0x10,
                    'e0': 6, 'a0': 42, 't0': 990002,
                },
                {'id': 990002, 'name': 'Test Damage Payload', 'family': 30, 'e0': 2},
                {'id': 990011, 'name': 'Cycle A', 'family': 30, 'proc_flags': 0x10, 'e0': 6, 'a0': 42, 't0': 990012},
                {'id': 990012, 'name': 'Cycle B', 'family': 30, 'proc_flags': 0x10, 'e0': 6, 'a0': 42, 't0': 990011},
                {'id': 990021, 'name': 'Pool Aura', 'family': 30, 'proc_flags': 0x10, 'e0': 6, 'a0': 42, 't0': 990022},
                {'id': 990022, 'name': 'Pool Dyn', 'family': 30, 'e0': audit.PERSISTENT_AREA_AURA_EFFECT},
                {'id': 990031, 'name': 'Summon Aura', 'family': 30, 'proc_flags': 0x10, 'e0': 6, 'a0': 42, 't0': 990032},
                {'id': 990032, 'name': 'Summon Add', 'family': 30, 'e0': audit.SUMMON_EFFECT},
                {'id': 804963, 'name': 'Lifeblood', 'family': 35, 'proc_flags': 0x10},
                {'id': 92087, 'name': 'Dancing Blades', 'family': 20, 'proc_flags': 0x10},
                {'id': 800598, 'name': 'Dancing Blades Hit', 'family': 20, 'e0': 2},
            ])
            findings = audit.audit_dbc(root, dbc_dir)
            by_id = {(f.heuristic, f.spell_id): f for f in findings}
            self.assertIn(('H1', 990001), by_id)
            self.assertIn(('H2', 990011), by_id)
            self.assertIn(('H3', 990021), by_id)
            self.assertIn(('H4', 990031), by_id)
            self.assertIn(('H5', 0), by_id)
            self.assertIn(('H6', 804963), by_id)
            self.assertIn(('H7', 92087), by_id)
            self.assertIn(('H8', 990081), by_id)

            write_test_spell_dbc(dbc_dir, [
                {
                    'id': 990001, 'name': 'Test Unbounded Proc', 'family': 30,
                    'attr3': audit.ATTR3_CAN_PROC_FROM_PROCS, 'proc_flags': 0x10,
                    'e0': 6, 'a0': 42, 't0': 990002,
                },
                {
                    'id': 990002, 'name': 'Test Damage Payload', 'family': 30,
                    'attr3': audit.ATTR3_SUPPRESS_CASTER_PROCS, 'e0': 2,
                },
            ])
            fixed = [f for f in audit.audit_dbc(root, dbc_dir) if f.heuristic == 'H1' and f.spell_id == 990001]
            self.assertEqual(fixed, [])

    def test_dbc_h3_pool_args_h1_cleared_payload_fam_below_18_and_h7_fix(self):
        with tempfile.TemporaryDirectory() as raw:
            root = Path(raw)
            dbc_dir = root / 'dbc'
            make_clean_root(root)
            (root / 'src/server/coa/AscensionCultistEvents.cpp').write_text(
                'constexpr uint32 DespoiledGround = 805180;\n'
                'void p(){\n'
                '    uint32 other = 990022;\n'
                '    AscensionAreaPool::PreparePool(player, target->GetPosition(), DespoiledGround, 8, 2.5f, 1200);\n'
                '}\n',
                encoding='utf-8',
            )
            (root / 'data/sql/updates/pending_db_world/rev_99999999_02_test.sql').write_text(
                'DELETE FROM `spell_proc` WHERE `SpellId` = 990041;\n'
                'INSERT INTO `spell_proc` VALUES (990041, 0, 0, 0, 0, 0, 0x11154, 1, 2, 0, 0, 0, 0, 0, 0, 0);\n',
                encoding='utf-8',
            )
            write_test_spell_dbc(dbc_dir, [
                {'id': 990021, 'name': 'Pool Aura', 'family': 30, 'proc_flags': 0x10, 'e0': 6, 'a0': 42, 't0': 990022},
                {'id': 990022, 'name': 'Pool Dyn', 'family': 30, 'e0': audit.PERSISTENT_AREA_AURA_EFFECT},
                {'id': 990041, 'name': 'Fam0 Item Proc', 'family': 0, 'attr3': audit.ATTR3_CAN_PROC_FROM_PROCS, 'e0': 6, 'a0': 42, 't0': 990042},
                {'id': 990042, 'name': 'Fam0 Payload', 'family': 0, 'e0': 2},
                {'id': 201168, 'name': 'Cleared Aura', 'family': 11, 'attr3': audit.ATTR3_CAN_PROC_FROM_PROCS, 'proc_flags': 0x44, 'e0': 6, 'a0': 42, 't0': 990052},
                {'id': 990052, 'name': 'Cleared Unsuppressed Payload', 'family': 6, 'e0': 2},
            ])
            findings = audit.audit_dbc(root, dbc_dir)
            by_id = {(f.heuristic, f.spell_id): f for f in findings}
            self.assertIn(('H3', 990021), by_id)
            self.assertIn(('H1', 990041), by_id)
            self.assertIn(('H1', 201168), by_id)

            (root / 'src/server/coa/AscensionFelsworn.h').write_text('struct FelswornState { uint32 meleeCooldown; };\n', encoding='utf-8')
            (root / 'src/server/coa/AscensionFelswornEvents.cpp').write_text(
                'void p(){ case 92087: Cast(player, enemy, 800598); break; }\n',
                encoding='utf-8',
            )
            (root / 'src/server/coa/AscensionFelswornContracts.cpp').write_text(
                'void c(SpellInfo* info){ if (info->Id == 800598) info->AttributesEx3 |= SPELL_ATTR3_SUPPRESS_CASTER_PROCS; }\n',
                encoding='utf-8',
            )
            (root / 'src/server/coa/AscensionPvpPower.cpp').write_text('', encoding='utf-8')
            (root / 'src/server/coa/AscensionVenomancerEvents.cpp').write_text(
                'bool c(){ switch(id){ case 804963: return event.GetActor() != player; } }\n'
                'void p(){ AscensionAreaPool::PreparePool(player, target->GetPosition(), 704347, 8, 2.5f, 1200); }\n',
                encoding='utf-8',
            )
            write_test_spell_dbc(dbc_dir, [
                {'id': 92087, 'name': 'Dancing Blades', 'family': 20, 'proc_flags': 0x10},
                {'id': 800598, 'name': 'Dancing Blades Hit', 'family': 20, 'e0': 2},
            ])
            h7_before_gate = [f for f in audit.audit_dbc(root, dbc_dir) if f.heuristic == 'H7']
            self.assertEqual(len(h7_before_gate), 1)

            (root / 'src/server/coa/AscensionFelswornEvents.cpp').write_text(
                'bool c(){ switch(id){ case 92087: if (state.timers.HasTimeUntilEvent(OtherCooldown)) return false; return true; } }\n'
                'void p(){ switch(id){ case 92087: state.timers.ScheduleEvent(DancingBladesCooldown, 500); Cast(player, enemy, 800598); break; } }\n',
                encoding='utf-8',
            )
            h7_mismatched = [f for f in audit.audit_dbc(root, dbc_dir) if f.heuristic == 'H7']
            self.assertEqual(len(h7_mismatched), 1)

            (root / 'src/server/coa/AscensionFelswornEvents.cpp').write_text(
                'bool c(){ switch(id){ case 92087: uint32 x = DancingBladesCooldown; return true; } }\n'
                'void p(){ switch(id){ case 92087: uint32 y = DancingBladesCooldown; Cast(player, enemy, 800598); break; } }\n',
                encoding='utf-8',
            )
            h7_uncalled = [f for f in audit.audit_dbc(root, dbc_dir) if f.heuristic == 'H7']
            self.assertEqual(len(h7_uncalled), 1)

            (root / 'src/server/coa/AscensionFelswornEvents.cpp').write_text(
                'bool c(){ switch(id){ case 92087: state.timers.HasTimeUntilEvent(DancingBladesCooldown); return true; } }\n'
                'void p(){ switch(id){ case 92087: state.timers.ScheduleEvent(DancingBladesCooldown, 500); Cast(player, enemy, 800598); break; } }\n',
                encoding='utf-8',
            )
            h7_discarded = [f for f in audit.audit_dbc(root, dbc_dir) if f.heuristic == 'H7']
            self.assertEqual(len(h7_discarded), 1)

            (root / 'src/server/coa/AscensionFelswornEvents.cpp').write_text(
                'bool c(){ int count = 0; switch(id){ case 92087: if (state.timers.HasTimeUntilEvent(DancingBladesCooldown)) count++; return count > 0 || true; } }\n'
                'void p(){ switch(id){ case 92087: state.timers.ScheduleEvent(DancingBladesCooldown, 500); Cast(player, enemy, 800598); break; } }\n',
                encoding='utf-8',
            )
            h7_no_return_branch = [f for f in audit.audit_dbc(root, dbc_dir) if f.heuristic == 'H7']
            self.assertEqual(len(h7_no_return_branch), 1)

            (root / 'src/server/coa/AscensionFelswornEvents.cpp').write_text(
                'bool c(){ switch(id){ case 92087: if (state.timers.HasTimeUntilEvent(DancingBladesCooldown)) return false; return true; } }\n'
                'void p(){ switch(id){ case 92087: state.timers.ScheduleEvent(DancingBladesCooldown, 500); Cast(player, enemy, 800598); break; } }\n',
                encoding='utf-8',
            )
            h7_after_fix = [f for f in audit.audit_dbc(root, dbc_dir) if f.heuristic == 'H7']
            self.assertEqual(h7_after_fix, [])

            (root / 'src/server/coa/AscensionFelswornEvents.cpp').write_text(
                'bool c(){ switch(id){ case 92087: return !state.timers.HasTimeUntilEvent(DancingBladesCooldown); } }\n'
                'void p(){ switch(id){ case 92087: state.timers.ScheduleEvent(DancingBladesCooldown, 500); Cast(player, enemy, 800598); break; } }\n',
                encoding='utf-8',
            )
            h7_direct_return = [f for f in audit.audit_dbc(root, dbc_dir) if f.heuristic == 'H7']
            self.assertEqual(h7_direct_return, [])

    def test_load_dbc_spells_independent_layout_fixture(self):
        with tempfile.TemporaryDirectory() as raw:
            dbc_dir = Path(raw) / 'dbc'
            dbc_dir.mkdir(parents=True, exist_ok=True)
            strings = bytearray(b'\x00')
            name_off = len(strings)
            strings.extend(b'Independent Layout Spell\x00')
            buf = bytearray(234 * 4)
            col_values = {
                0: 999501,
                4: 0x11,
                7: 0x22,
                29: 1500,
                30: 2500,
                34: 0x44,
                35: 35,
                36: 3,
                71: 6,
                72: 2,
                73: 3,
                95: 42,
                96: 69,
                97: 4,
                116: 999502,
                117: 999503,
                118: 999504,
                136: name_off,
                208: 47,
            }
            for col, val in col_values.items():
                struct.pack_into('<I', buf, col * 4, val)
            header = struct.pack('<4s4I', b'WDBC', 1, 234, 234 * 4, len(strings))
            (dbc_dir / 'Spell.dbc').write_bytes(header + buf + strings)

            spells = audit.load_dbc_spells(dbc_dir)
            self.assertEqual(spells[999501], (
                999501, 0x11, 0x22, 1500, 2500, 0x44, 35, 3,
                6, 2, 3, 42, 69, 4, 999502, 999503, 999504,
                'Independent Layout Spell', 47,
            ))

    def test_h8_allows_explicit_false_and_h6_requires_actor_self_guard(self):
        with tempfile.TemporaryDirectory() as raw:
            root = Path(raw)
            dbc_dir = root / 'dbc'
            make_clean_root(root)
            (root / 'src/server/coa/AscensionTestEvents.cpp').write_text(
                'bool Check(ProcEventInfo& e) {\n'
                '    if (id == 990081) return false;\n'
                '    if (id == 990082) return outgoing && damage;\n'
                '    if (State(player).event) return false;\n'
                '    return false;\n'
                '}\n',
                encoding='utf-8',
            )
            (root / 'src/server/coa/AscensionVenomancerEvents.cpp').write_text(
                'bool c(){ switch(id){ case 804963: return x != y; } }\n'
                'void p(){ AscensionAreaPool::PreparePool(player, target->GetPosition(), 704347, 8, 2.5f, 1200); }\n',
                encoding='utf-8',
            )
            write_test_spell_dbc(dbc_dir, [
                {'id': 804963, 'name': 'Lifeblood', 'family': 35, 'proc_flags': 0x10},
            ])
            findings = audit.audit_dbc(root, dbc_dir)
            self.assertFalse(any(f.heuristic == 'H8' and f.spell_id == 990081 for f in findings))
            self.assertTrue(any(f.heuristic == 'H8' and f.spell_id == 990082 for f in findings))
            self.assertTrue(any(f.heuristic == 'H6' and f.spell_id == 804963 for f in findings))

            (root / 'src/server/coa/AscensionVenomancerEvents.cpp').write_text(
                'bool c(){ switch(id){ case 804963: return event.GetActor() != player; } }\n'
                'void p(){ AscensionAreaPool::PreparePool(player, target->GetPosition(), 704347, 8, 2.5f, 1200); }\n',
                encoding='utf-8',
            )
            self.assertFalse(any(f.heuristic == 'H6' for f in audit.audit_dbc(root, dbc_dir)))

    def test_h3_flags_partial_unguarded_pool_cast_across_cases(self):
        with tempfile.TemporaryDirectory() as raw:
            root = Path(raw)
            dbc_dir = root / 'dbc'
            make_clean_root(root)
            (root / 'src/server/coa/AscensionVenomancerEvents.cpp').write_text(
                'void p() {\n'
                '    switch (id) {\n'
                '    case 705998:\n'
                '        if (AscensionAreaPool::PreparePool(player, actor->GetPosition(), 704347, 8, 2.5f, 1200))\n'
                '            Cast(player, actor, 704347);\n'
                '        break;\n'
                '    case 706001:\n'
                '        player->CastSpell(target, 704347, true);\n'
                '        break;\n'
                '    }\n'
                '}\n',
                encoding='utf-8',
            )
            write_test_spell_dbc(dbc_dir, [
                {'id': 705998, 'name': 'Pool Proc', 'family': 30, 'proc_flags': 0x10, 'e0': 6, 'a0': 42, 't0': 704347},
                {'id': 704347, 'name': 'Beetle Slime', 'family': 30, 'e0': audit.PERSISTENT_AREA_AURA_EFFECT},
            ])
            src_findings = audit.audit_source(root)
            dbc_findings = audit.audit_dbc(root, dbc_dir)
            self.assertTrue(any(f.heuristic == 'H3' and f.spell_id == 704347 for f in src_findings))
            self.assertTrue(any(f.heuristic == 'H3' and f.trigger_id == 704347 for f in dbc_findings))

            (root / 'src/server/coa/AscensionVenomancerEvents.cpp').write_text(
                'void p() {\n'
                '    if (AscensionAreaPool::PreparePool(player, actor->GetPosition(), 704347, 8, 2.5f, 1200))\n'
                '        DoSomethingElse();\n'
                '    Cast(player, actor, 704347);\n'
                '}\n',
                encoding='utf-8',
            )
            self.assertTrue(any(f.heuristic == 'H3' and f.spell_id == 704347 for f in audit.audit_source(root)))
            self.assertTrue(any(f.heuristic == 'H3' and f.trigger_id == 704347 for f in audit.audit_dbc(root, dbc_dir)))

    def test_h4_distinguishes_capped_summon_loop_from_single_despawn(self):
        with tempfile.TemporaryDirectory() as raw:
            root = Path(raw)
            dbc_dir = root / 'dbc'
            make_clean_root(root)
            (root / 'src/server/coa/AscensionTestSummon.cpp').write_text(
                'void Collect(Creature* orb) { uint32 id = 990032; orb->DespawnOrUnsummon(); }\n',
                encoding='utf-8',
            )
            write_test_spell_dbc(dbc_dir, [
                {'id': 990031, 'name': 'Summon Aura', 'family': 30, 'proc_flags': 0x10, 'e0': 6, 'a0': 42, 't0': 990032},
                {'id': 990032, 'name': 'Summon Add', 'family': 30, 'e0': audit.SUMMON_EFFECT},
            ])
            unverified = [f for f in audit.audit_dbc(root, dbc_dir) if f.heuristic == 'H4' and f.spell_id == 990031]
            self.assertEqual(len(unverified), 1)
            self.assertIn('without verified active summon cap', unverified[0].detail)

            (root / 'src/server/coa/AscensionTestSummon.cpp').write_text(
                'void EnforceCap() { uint32 id = 990032; while (active.size() > MaxTest) active.front()->DespawnOrUnsummon(); }\n',
                encoding='utf-8',
            )
            self.assertFalse(any(f.heuristic == 'H4' and f.spell_id == 990031 for f in audit.audit_dbc(root, dbc_dir)))

            (root / 'src/server/coa/AscensionTestSummon.cpp').write_text(
                'void CheckCap(SpellEffIndex effIndex) { uint32 id = 990032; if (active.size() >= MaxTest) { PreventDefaultEffect(effIndex); return; } }\n',
                encoding='utf-8',
            )
            self.assertFalse(any(f.heuristic == 'H4' and f.spell_id == 990031 for f in audit.audit_dbc(root, dbc_dir)))

    def test_h1_h2_disable_effects_mask_spell_ranks_and_recovery_cd(self):
        with tempfile.TemporaryDirectory() as raw:
            root = Path(raw)
            dbc_dir = root / 'dbc'
            make_clean_root(root)
            sql_file = root / 'data/sql/updates/pending_db_world/rev_99999999_04_ranks.sql'
            sql_file.write_text(
                'INSERT INTO `spell_ranks` VALUES (990061, 990061, 1), (990061, 990062, 2);\n'
                'INSERT INTO `spell_proc` (`SpellId`, `ProcFlags`, `AttributesMask`, `DisableEffectsMask`) VALUES (-990061, 16, 2, 0);\n'
                'INSERT INTO `spell_proc` (`SpellId`, `ProcFlags`, `DisableEffectsMask`) VALUES (990011, 16, 1), (990012, 16, 1);\n',
                encoding='utf-8',
            )
            write_test_spell_dbc(dbc_dir, [
                {'id': 990011, 'name': 'Cycle A', 'family': 30, 'proc_flags': 0x10, 'e0': 6, 'a0': 42, 't0': 990012},
                {'id': 990012, 'name': 'Cycle B', 'family': 30, 'proc_flags': 0x10, 'e0': 6, 'a0': 42, 't0': 990011},
                {'id': 990061, 'name': 'Ranked Proc 1', 'family': 30, 'proc_flags': 0x10, 'e0': 6, 'a0': 42, 't0': 990063},
                {'id': 990062, 'name': 'Ranked Proc 2', 'family': 30, 'proc_flags': 0x10, 'e0': 6, 'a0': 42, 't0': 990063},
                {'id': 990063, 'name': 'Ranked Payload', 'family': 30, 'e0': 2},
                {
                    'id': 990071, 'name': 'Recovery Not Proc CD', 'family': 30,
                    'attr3': audit.ATTR3_CAN_PROC_FROM_PROCS, 'rec': 1000, 'cat_rec': 1000,
                    'proc_flags': 0x10, 'e0': 6, 'a0': 42, 't0': 990072,
                },
                {'id': 990072, 'name': 'Recovery Payload', 'family': 30, 'e0': 2},
            ])
            findings = audit.audit_dbc(root, dbc_dir)
            self.assertFalse(any(f.heuristic == 'H2' and f.spell_id in (990011, 990012) for f in findings))
            self.assertTrue(any(f.heuristic == 'H1' and f.spell_id == 990062 for f in findings))
            self.assertTrue(any(f.heuristic == 'H1' and f.spell_id == 990071 for f in findings))

            sql_file.write_text(
                'INSERT INTO `spell_proc` (`SpellId`, `ProcFlags`, `DisableEffectsMask`) VALUES (990011, 16, 0), (990012, 16, 0);\n',
                encoding='utf-8',
            )
            self.assertTrue(any(f.heuristic == 'H2' and f.spell_id == 990011 for f in audit.audit_dbc(root, dbc_dir)))

    def test_explicit_missing_dbc_exits_two(self):
        with tempfile.TemporaryDirectory() as raw:
            root = Path(raw)
            make_clean_root(root)
            code = audit.main(['--root', str(root), '--dbc', str(root / 'missing_dbc')])
            self.assertEqual(code, 2)


if __name__ == '__main__':
    unittest.main()
