CLI_DESCRIPTION = """Audit Conquest of Azeroth spell procs, area pools, summons, and shield scaling."""

import argparse
from dataclasses import asdict, dataclass
import json
from pathlib import Path
import re
import struct
import sys

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_DBC_DIR = Path('/srv/coa/server-data/dbc')
DBC_TOOLS = ROOT / 'apps' / 'coa-dbc'
CONFORMANCE_DIR = ROOT / 'apps' / 'coa-gameplay-test' / 'conformance'
if str(DBC_TOOLS) not in sys.path:
    sys.path.insert(0, str(DBC_TOOLS))
if str(CONFORMANCE_DIR) not in sys.path:
    sys.path.insert(0, str(CONFORMANCE_DIR))

import client_dbc  # noqa: E402
import streamed  # noqa: E402

SPELL_PROC_COLUMNS = (
    'SpellId', 'SchoolMask', 'SpellFamilyName', 'SpellFamilyMask0', 'SpellFamilyMask1', 'SpellFamilyMask2',
    'ProcFlags', 'SpellTypeMask', 'SpellPhaseMask', 'HitMask', 'AttributesMask', 'DisableEffectsMask',
    'ProcsPerMinute', 'Chance', 'Cooldown', 'Charges',
)

ATTR3_SUPPRESS_CASTER_PROCS = 0x00010000
ATTR3_CAN_PROC_FROM_PROCS = 0x04000000
PROC_ATTR_TRIGGERED_CAN_PROC = 0x00000002
PROC_FLAG_BROAD_ALL = 1048575
PROC_FLAG_DONE_DIRECT = 0x00015554
PROC_FLAG_PERIODIC_ANY = 0x000C0000

PROC_AURA_TYPES = frozenset({42, 43, 231})
ACTIVE_EFFECT_TYPES = frozenset({2, 8, 9, 10, 17, 27, 28, 31, 58, 136})
ACTIVE_AURA_TYPES = frozenset({3, 8, 53, 89})
ABSORB_AURA_TYPES = frozenset({69, 97})
PERSISTENT_AREA_AURA_EFFECT = 27
SUMMON_EFFECT = 28
SPELL_FIELD_COUNT = 234

SPELL_STRUCT_FIELDS = (
    ('id', 0, 'I'),
    ('attr0', 4, 'I'),
    ('attr3', 7, 'I'),
    ('rec', 29, 'I'),
    ('cat_rec', 30, 'I'),
    ('proc_flags', 34, 'I'),
    ('proc_chance', 35, 'I'),
    ('proc_charges', 36, 'I'),
    ('e0', 71, 'I'),
    ('e1', 72, 'I'),
    ('e2', 73, 'I'),
    ('a0', 95, 'I'),
    ('a1', 96, 'I'),
    ('a2', 97, 'I'),
    ('t0', 116, 'I'),
    ('t1', 117, 'I'),
    ('t2', 118, 'I'),
    ('name_off', 136, 'I'),
    ('family', 208, 'I'),
)

WORLDFORGED_CLEARED_AURAS = frozenset({
    303052, 312855, 316855, 320855,
    201007, 312227, 316227, 320227,
    304075, 313109, 317109, 321109,
    201174, 312475, 316475, 320475,
    201168, 312464, 316464, 320464,
    304222, 313414, 317414, 321414,
    201178, 312480, 316480, 320480,
    355105, 802514, 802515,
    312915, 316915, 320915, 21747,
})
WORLDFORGED_SUPPRESSED_PAYLOADS = frozenset({
    303001, 312856, 316856, 320856,
    304074, 313110, 317110, 321110,
    304223, 313415, 317415, 321415,
    312465, 316465, 320465,
    312916, 316916, 320916, 21403,
})
WILDCARD_CLEARED_AURAS = frozenset({276069, 270272})
WILDCARD_SUPPRESSED_PAYLOADS = frozenset({280221, 277787, 276075, 270279, 270280, 270281})

PURE_DATA_COA_FILES = frozenset({
    'AscensionStockCoefficientData.h',
    'AscensionScalingBaseData.h',
    'AscensionSpellProgressionData.h',
    'AscensionCustomClassData.h',
    'AscensionTaughtAbilityData.h',
    'AscensionLiveBaselineData.h',
    'AscensionCustomResourceData.h',
    'AscensionManastormCheckpoints.h',
    'AscensionCollectionModelData.h',
})

LEARNED_DATA_COA_FILES = frozenset({
    'AscensionCustomClassData.h',
    'AscensionSpellProgressionData.h',
    'AscensionTaughtAbilityData.h',
})

LIVE_VERIFIED_ALLOWLIST = {
    300513: 'Templar Crusader\'s Brand -> 573020 verified 12x in 8ms in live log 83; payload has SUPPRESS_CASTER_PROCS',
    804963: 'Venomancer Lifeblood -> 630869 Rejuvenating Venom 0-ICD chain live-log verified across 47 windows',
    560729: 'Necromancer Parasites terminal 1-hop proc live-log verified with SUPPRESS_CASTER_PROCS',
    560607: 'Necromancer Vampiric Aura terminal 1-hop proc live-log verified with SUPPRESS_CASTER_PROCS',
    800027: 'Necromancer Putrid Aura terminal 1-hop proc live-log verified',
    560798: 'Necromancer Pandemic terminal 1-hop proc live-log verified',
    807400: 'Pyromancer Aspect of Earth consumes aura on first trigger in AscensionPyromancerEvents.cpp',
    570173: 'Stormbringer Thorim\'s Gift SQL spell_proc limits trigger strictly to Arm of Thorim',
    560510: 'Primalist Journey To The Core SQL spell_proc limits trigger by SpellFamilyMask',
    270424: 'Wildcard Heat Burst bounded by SQL 1000ms Cooldown',
    273121: 'Wildcard Righteous Zealot bounded by SQL 4500ms Cooldown',
    280040: 'Wildcard Envenomed Weapons passive RE has 5% proc chance and 120s RecoveryTime in DBC',
    280365: 'Wildcard Apotheosis handled by SPELL_AURA_ASCENSION_PROC_PERCENT_EVENT in SpellAuraEffects.cpp',
    289261: 'Wildcard Vampiric Tonic handled by SPELL_AURA_ASCENSION_PROC_PERCENT_EVENT in SpellAuraEffects.cpp',
    500580: 'Stormbringer Storm Bond SQL proc sits on summoned Air Elemental single attack',
    584238: 'Stormbringer Comforting Winds pet bond buff proc',
    704209: 'Stormbringer Comforting Winds ally pet buff',
    803349: 'Primalist Bestial Wrath pet proc bounded on summoned beast',
    555723: 'Primalist Earthmother\'s Precision restricted by SpellFamilyMask in SQL',
    706208: 'Primalist Rupturer restricted by SpellFamilyMask in SQL',
    807558: 'Primalist Douse restricted by SpellFamilyMask in SQL',
    705054: 'Ranger Elven Enchantments restricted by SpellFamilyMask in SQL',
    500294: 'Primalist Torn to Shreds restricted by SpellFamilyMask and SuppressCasterProcs payload',
    504292: 'Bloodmage Mortal Wounds restricted to direct crits triggering periodic-only bleed 504291',
    653232: 'Tinker Aether Augmentation restricted to Aether family abilities',
    653235: 'Tinker Piercing Augmentation restricted by SQL SpellFamilyMask',
    653246: 'Tinker Tracer Augmentation applies debuff',
    680745: 'Bloodmage Agonizing Pain restricted by SQL SpellFamilyMask',
    706622: 'Primalist Raging Earth -> 681089 pool capped by AscensionAreaPool::PreparePool',
    707542: 'Stormbringer Binder of Storms restricted strictly to Conduction by SpellFamilyMask',
    800084: 'Ranger Briar Veil restricted by SQL SpellFamilyMask',
    707902: 'Felsworn Bane of Power debuff proc guarded on target == GetTarget()',
    802635: 'Tinker Steamed -> Wild Steam triggered by single-target Steam ability',
    802636: 'Tinker Steamed -> Wild Steam rank triggered by single-target Steam ability',
    802638: 'Tinker Visual Wild Steam bounded to parent Steamed cast',
    802643: 'Tinker Steamed -> Wild Steam rank triggered by single-target Steam ability',
    802679: 'Tinker Visual Wild Steam 2 bounded to parent Steamed cast',
    803262: 'Tinker Visual Wild Steam 3 bounded to parent Steamed cast',
    92250: 'Dummyfix Shadow Charge triggered only via spell_dummyfix_generic_cast_on_use on Charge',
    285477: 'Dummyfix Blade Vortex triggered only on finishing moves during Blade Flurry with 500ms recovery',
    986038: 'Dummyfix Blade Vortex enchant triggered only on finishing moves during Blade Flurry with 500ms recovery',
    92104: 'Xoroth Brimstone Buckler bounded C++ lifecycle proc',
    92117: 'Ranger Dream Flowers bounded event spawn',
    300260: 'Bloodmage Screech of the Darkwing capped by MaxShadowBats = 10',
    500012: 'Bloodmage Petrified Legions capped by MaxShadowBats = 10',
    520783: 'Wildcard Falcon Diving classless RE spell',
    573056: 'Ranger Dragonhawk Tamer strictly triggers on single-cast Horn',
    680996: 'Reaper The End Is Near restricted to Reaper ability table',
    704264: 'Venomancer Spider Lord restricted to Beetle Strike/Spit casts',
    706911: 'Cultist Depths of Madness C++ chance/bounded event proc',
    800154: 'Bloodmage Grim Omen capped by MaxShadowBats = 10',
    803037: 'Cultist Presence of N\'Zoth tentacle summon capped in AscensionCultist',
    804811: 'Bloodmage Monstrous Howl capped by MaxShadowBats = 10',
    806758: 'Tinker Clockwork Guardians capped at 2 guardians in AscensionTinkerSummons.cpp',
    807450: 'Witch Doctor Hexfire Mass Serpent Ward totem summon',
    560988: 'Venomancer Scarabs bounded chance summon spell',
    705747: 'Necromancer Unrelenting Army bounded periodic corpse summon',
    707880: 'Necromancer Unrelenting Army rank 2 bounded periodic corpse summon',
    802888: 'Primalist Eternally Chosen summons single spirit on direct heal trigger',
    803724: 'Venomancer Brood Trap bounded trap summon',
    806723: 'Starcaller Eyes in the Night bounded proc spell',
    271489: 'Wildcard Light of Life guarded in aura_wildcard_light_of_life, triggers HoT 271490 only on Halo and buff 271493',
    954814: 'Wildcard Bloodbath 5s active melee-ability proc triggers bleed 954815 and slow 954816',
    271746: 'Wildcard Locust Ranger strictly checks Steady Shot in aura_wildcard_card_restoration',
    504732: 'Primalist Thorns strictly checks SPELL_SCHOOL_MASK_NORMAL reflect in aura_ascension_primalist_thorns',
    706220: 'Primalist Terrasmash SQL ProcFlags restricts triggers strictly to OFF_ATTACK',
    561282: 'Unlearned / non-active Forestfall charge buff',
    23582: 'Stock T1 Rogue 8-set internal helper',
    23689: 'Stock Heroism item helper',
    26605: 'Stock Bloodcrown item helper',
    40971: 'Stock Bonus Healing enchant helper',
    71835: 'Stock ICC ranged weapon proc',
    71836: 'Stock ICC ranged weapon heroic proc',
    71865: 'Stock ICC healer weapon proc',
    84506: 'Non-CoA RE Unbounded Deathbringer',
    413312: 'Stock Shard of the Scale normal proc',
    413313: 'Stock Shard of the Scale heroic proc',
}

KNOWN_HIGH_FOLLOWUPS = {
    801482: ('H8', 'Templar Downfall bypasses State(player).event / Derived(info) guard'),
    801483: ('H8', 'Templar Redemption bypasses State(player).event / Derived(info) guard'),
    803331: ('H5', 'Templar Downfall/Redemption heal copy lacks AscensionInheritsPowerScaling'),
    92087: ('H7', 'Felsworn Dancing Blades lacks per-player AoE crit burst throttle'),
    800598: ('H7', 'Felsworn Dancing Blades AoE blade lacks SUPPRESS_CASTER_PROCS'),
    806536: ('H4', 'Primalist Primordial Earth trigger summons Spirit of Life (840002) without active cap'),
    572853: ('H4', 'Primalist Primordial Spirit summon (840002) lacks active cap and burst guard'),
    681425: ('H4', 'Cultist Eldritch Entities summon (397771) lacks active cap'),
    397771: ('H4', 'Manifestation of Y\'Shaarj summon lacks active cap'),
    706247: ('H4', 'Bloodmage Darkcasting trigger lacks active cap'),
    707434: ('H4', 'Bloodmage Blood Orb summon (315303) lacks active cap'),
    705075: ('H4', 'Ranger Falcon\'s Aid trigger lacks active cap'),
    520588: ('H4', 'Ranger Falconstrike summon (50393) lacks active cap'),
    706282: ('H4', 'Ranger Forest Fighter / Falconstrike summon (50393) lacks active cap'),
    704277: ('H5', 'Pyromancer Shielded by Flames derived absorb shield lacks AscensionInheritsPowerScaling'),
    653283: ('H5', 'Tinker Cybernetic Shield derived absorb shield lacks AscensionInheritsPowerScaling'),
}

SAFE_SHIELD_READBACK_EXCLUSIONS = frozenset({
    'AscensionBloodmageVitality.cpp',
    'AscensionSunClericContracts.cpp',
    'AscensionWildcardSkillcards.cpp',
})


@dataclass(frozen=True)
class Finding:
    heuristic: str
    severity: str
    spell_id: int
    spell_name: str
    trigger_id: int
    trigger_name: str
    file: str
    detail: str


def build_spell_struct():
    parts, prev = ['<'], 0
    for _, col, kind in SPELL_STRUCT_FIELDS:
        if col > prev:
            parts.append(f'{(col - prev) * 4}x')
        parts.append(kind)
        prev = col + 1
    if SPELL_FIELD_COUNT > prev:
        parts.append(f'{(SPELL_FIELD_COUNT - prev) * 4}x')
    return struct.Struct(''.join(parts))


SPELL_STRUCT = build_spell_struct()


def read_coa_sources(root: Path) -> dict[str, str]:
    coa_dir = root / 'src' / 'server' / 'coa'
    if not coa_dir.is_dir():
        return {}
    return {
        path.name: path.read_text(encoding='utf-8', errors='replace')
        for path in sorted(coa_dir.glob('*'))
        if path.is_file() and path.suffix in ('.cpp', '.h')
    }


def extract_spell_constants(text: str) -> dict[str, int]:
    constants: dict[str, int] = {}
    for name, val in re.findall(r'\b(?:constexpr\s+uint32|const\s+uint32)\s+(\w+)\s*=\s*(\d{4,7})\b', text):
        constants[name] = int(val)
    for name, val in re.findall(r'\b(\w+)\s*=\s*(\d{4,7})\s*(?:,|\n|\})', text):
        constants.setdefault(name, int(val))
    return constants


def sql_files_for_tables(root: Path) -> list[Path]:
    files: list[Path] = []
    base_dir = root / 'data' / 'sql' / 'base' / 'db_world'
    for name in ('spell_proc.sql', 'spell_script_names.sql'):
        candidate = base_dir / name
        if candidate.is_file():
            files.append(candidate)
    updates_root = root / 'data' / 'sql' / 'updates'
    for sub in ('db_world', 'pending_db_world'):
        sub_dir = updates_root / sub
        if sub_dir.is_dir():
            files.extend(sorted(sub_dir.rglob('*.sql')))
    return files


def parse_sql_int(value: str | None) -> int:
    if value is None:
        return 0
    raw = str(value).strip().strip("'")
    if raw.lower().startswith('0x'):
        return int(raw, 16)
    if '.' in raw:
        return int(float(raw))
    return int(raw)


def parse_sql_number(col: str, value: str | None) -> int | float:
    if col in ('ProcsPerMinute', 'Chance'):
        return 0.0 if value is None else float(str(value).strip().strip("'"))
    return parse_sql_int(value)


def update_targets(where_part: str) -> list[int]:
    m_in = re.search(r'(?is)`?SpellId`?\s+IN\s*\(([^)]+)\)', where_part)
    if m_in:
        return [int(x) for x in re.findall(r'-?\d+', m_in.group(1))]
    m_eq = re.search(r'(?is)`?SpellId`?\s*=\s*(-?\d+)', where_part)
    if m_eq:
        return [int(m_eq.group(1))]
    return []


def apply_sql_update(rec: dict, set_part: str) -> None:
    for assign in set_part.split(','):
        m = re.match(r'(?is)^\s*`?(\w+)`?\s*=\s*(.+?)\s*$', assign)
        if not m:
            continue
        col, expr = m.group(1), m.group(2)
        if col not in rec:
            continue
        if '|' in expr:
            vals = re.findall(r'(?:0x[0-9a-fA-F]+|\d+)', expr)
            if vals:
                rec[col] = int(rec[col]) | int(vals[-1], 0)
        elif '&' in expr and '~' in expr:
            vals = re.findall(r'(?:0x[0-9a-fA-F]+|\d+)', expr)
            if vals:
                rec[col] = int(rec[col]) & ~int(vals[-1], 0)
        else:
            try:
                rec[col] = parse_sql_number(col, expr)
            except ValueError:
                pass


def _delete_spell_script_names(script_rows: dict[int, set[str]], where: str, env: dict[str, str]) -> None:
    if not where:
        script_rows.clear()
        return
    spell_ids: list[int] = []
    m_in = re.search(r'(?is)`?spell_id`?\s+IN\s*\(([^)]+)\)', where)
    if m_in:
        spell_ids = [int(x) for x in re.findall(r'-?\d+', m_in.group(1))]
    else:
        m_eq = re.search(r'(?is)`?spell_id`?\s*=\s*(-?\d+)', where)
        if m_eq:
            spell_ids = [int(m_eq.group(1))]

    script_names: set[str] = set()
    m_sin = re.search(r'(?is)`?ScriptName`?\s+IN\s*\(([^)]+)\)', where)
    if m_sin:
        for tok in m_sin.group(1).split(','):
            name = tok.strip().strip("'")
            if name.startswith('@'):
                name = env.get(name.lower(), name)
            if name:
                script_names.add(name)
    else:
        m_seq = re.search(r"(?is)`?ScriptName`?\s*=\s*\(?\s*('[^']+'|@\w+)\s*\)?", where)
        if m_seq:
            name = m_seq.group(1).strip("'")
            if name.startswith('@'):
                name = env.get(name.lower(), name)
            if name:
                script_names.add(name)

    if spell_ids and script_names:
        for sid in spell_ids:
            if sid in script_rows:
                script_rows[sid].difference_update(script_names)
                if not script_rows[sid]:
                    script_rows.pop(sid, None)
    elif spell_ids:
        for sid in spell_ids:
            script_rows.pop(sid, None)
    elif script_names:
        empty = []
        for sid, names in script_rows.items():
            names.difference_update(script_names)
            if not names:
                empty.append(sid)
        for sid in empty:
            script_rows.pop(sid, None)


def replay_proc_and_scripts(root: Path) -> tuple[dict[int, dict], dict[int, set[str]]]:
    proc_rows: dict[int, dict] = {}
    script_rows: dict[int, set[str]] = {}
    for sql_file in sql_files_for_tables(root):
        text = sql_file.read_text(encoding='utf-8', errors='replace')
        lower = text.lower()
        has_proc = 'spell_proc' in lower
        has_script = 'spell_script_names' in lower
        if not has_proc and not has_script:
            continue
        rel = sql_file.relative_to(root).as_posix() if sql_file.is_relative_to(root) else str(sql_file)
        env: dict[str, str] = {}
        for stmt in streamed.statements(text):
            sl = stmt.lower()
            if sl.startswith('set @'):
                m_var = re.match(r'(?is)^SET\s+(@\w+)\s*:?=\s*(.+)$', stmt)
                if m_var:
                    env[m_var.group(1).lower()] = m_var.group(2).strip().strip("'")
                continue
            if has_script and 'spell_script_names' in sl:
                m_del = re.match(r'(?is)^DELETE\s+FROM\s+`?spell_script_names`?(?:\s+WHERE\s+(.*))?$', stmt)
                if m_del:
                    _delete_spell_script_names(script_rows, m_del.group(1) or '', env)
                    continue
                m_ins = re.match(
                    r'(?is)^INSERT\s+(?:IGNORE\s+)?INTO\s+`?spell_script_names`?\s*(?:\(([^)]*)\))?\s*VALUES\s*(.*)$',
                    stmt,
                )
                if m_ins:
                    for row in streamed.rows(m_ins.group(2)):
                        if len(row) < 2 or not row[0]:
                            continue
                        try:
                            sid = int(row[0])
                        except ValueError:
                            continue
                        sname = (row[1] or '').strip("'")
                        if sname.startswith('@'):
                            sname = env.get(sname.lower(), sname)
                        script_rows.setdefault(sid, set()).add(sname)
                    continue
            if has_proc and 'spell_proc' in sl:
                m_del = re.match(r'(?is)^DELETE\s+FROM\s+`?spell_proc`?(?:\s+WHERE\s+(.*))?$', stmt)
                if m_del:
                    where = m_del.group(1) or ''
                    if not where:
                        proc_rows.clear()
                    else:
                        for n in update_targets(where):
                            proc_rows.pop(n, None)
                    continue
                m_ins = re.match(
                    r'(?is)^(?:INSERT|REPLACE)\s+(?:IGNORE\s+)?INTO\s+`?spell_proc`?\s*(?:\(([^)]*)\))?\s*VALUES\s*(.*)$',
                    stmt,
                )
                if m_ins:
                    cols = (
                        tuple(c.strip(' `\r\n\t') for c in m_ins.group(1).split(','))
                        if m_ins.group(1)
                        else SPELL_PROC_COLUMNS
                    )
                    ignore = 'ignore' in stmt[:20].lower()
                    for row in streamed.rows(m_ins.group(2)):
                        if len(row) != len(cols):
                            continue
                        fields = dict(zip(cols, row))
                        try:
                            sid = int(fields['SpellId'])
                        except (KeyError, ValueError, TypeError):
                            continue
                        if ignore and sid in proc_rows:
                            continue
                        rec = {c: proc_rows.get(sid, {}).get(c, 0) for c in SPELL_PROC_COLUMNS}
                        for col, val in fields.items():
                            if col in rec and val is not None:
                                rec[col] = parse_sql_number(col, val)
                        rec['_file'] = rel
                        proc_rows[sid] = rec
                    continue
                m_upd = re.match(r'(?is)^UPDATE\s+`?spell_proc`?\s+SET\s+(.*?)\s+WHERE\s+(.*)$', stmt)
                if m_upd:
                    set_part, where_part = m_upd.group(1), m_upd.group(2)
                    for sid in update_targets(where_part):
                        if sid in proc_rows:
                            apply_sql_update(proc_rows[sid], set_part)
    return proc_rows, script_rows


def extract_contract_block(text: str, spell_label: str) -> str:
    patterns = (
        rf'case\s+{re.escape(spell_label)}\s*:',
        rf'==\s*{re.escape(spell_label)}\b',
    )
    for pat in patterns:
        match = re.search(pat, text)
        if match:
            return text[match.start():min(len(text), match.start() + 600)]
    return ''


def check_power_scaling_flags(sources: dict[str, str], spell_label: str, filename: str) -> list[str]:
    text = sources.get(filename, '')
    if not text:
        return [f'missing {filename}']
    block = extract_contract_block(text, spell_label)
    missing = []
    if 'AscensionInheritsPowerScaling = true' not in block:
        missing.append('AscensionInheritsPowerScaling = true')
    if 'BonusMultiplier = 0.0f' not in block:
        missing.append('BonusMultiplier = 0.0f')
    return missing


def check_h5_source(sources: dict[str, str], absorb_spells: set[int] | None = None) -> list[Finding]:
    findings: list[Finding] = []
    all_coa = '\n'.join(sources.values())
    all_constants: dict[str, int] = {}
    for txt in sources.values():
        all_constants.update(extract_spell_constants(txt))

    for label, spell_id, spell_name, filename in (
        ('CrystalShield', 547574, 'Crystal Shield', 'AscensionWitchDoctorCompletion.cpp'),
        ('SPELL_BLOOD_SHIELD_ABSORB', 288805, 'Blood Shield', 'AscensionDummyFixDeathKnight.cpp'),
    ):
        missing = check_power_scaling_flags(sources, label, filename)
        if missing:
            findings.append(Finding(
                'H5', 'critical', spell_id, spell_name, spell_id, spell_name,
                f'src/server/coa/{filename}',
                f'Shield read-back target missing contract flags: {", ".join(missing)}',
            ))

    for filename, txt in sources.items():
        if not filename.endswith('.cpp') or filename in SAFE_SHIELD_READBACK_EXCLUSIONS:
            continue
        for match in re.finditer(r'GetAuraEffect(?:OfRankedSpell)?\s*\(\s*([^,)]+)[^;]{0,180}GetAmount\s*\(', txt):
            token = match.group(1).strip()
            ctx_start = max(0, match.start() - 350)
            ctx_end = min(len(txt), match.end() + 450)
            ctx = txt[ctx_start:ctx_end]
            if 'CastCustomSpell' not in ctx and 'Copy(' not in ctx and 'SPELLVALUE_BASE_POINT' not in ctx:
                continue
            sid = int(token) if token.isdigit() else all_constants.get(token, 0)
            if absorb_spells is not None and sid and sid not in absorb_spells:
                continue
            if absorb_spells is None and 'Shield' not in token and 'SHIELD' not in token and 'ABSORB' not in token:
                continue
            has_scaling_contract = False
            if token in all_coa and re.search(rf'\b{re.escape(token)}\b[^}}]{{0,320}}AscensionInheritsPowerScaling\s*=\s*true', all_coa, re.S):
                has_scaling_contract = True
            if sid and re.search(rf'\b{sid}\b[^}}]{{0,320}}AscensionInheritsPowerScaling\s*=\s*true', all_coa, re.S):
                has_scaling_contract = True
            if not has_scaling_contract:
                findings.append(Finding(
                    'H5', 'critical', sid, token, sid, token,
                    f'src/server/coa/{filename}',
                    f'Read-back amount accumulation on {token} casts custom value without AscensionInheritsPowerScaling = true',
                ))

    pvp_cpp = sources.get('AscensionPvpPower.cpp', '')
    if pvp_cpp and re.search(r'void\s+ModifySpellDamageTaken\s*\([^)]*SpellInfo\s+const\*\s*(?:,|\))', pvp_cpp):
        findings.append(Finding(
            'H5', 'high', 0, 'PvpPower::ModifySpellDamageTaken', 0, '',
            'src/server/coa/AscensionPvpPower.cpp',
            'ModifySpellDamageTaken ignores SpellInfo const* instead of skipping AscensionInheritsPowerScaling',
        ))
    return findings


def check_critical_guards(sources: dict[str, str]) -> list[Finding]:
    findings: list[Finding] = []

    star = sources.get('AscensionStarcallerEvents.cpp', '')
    star_blocks = re.findall(r'case\s+805439\s*:(.*?)(?:break;|case\s+\d+:)', star, re.S)
    if len(star_blocks) < 2 or 'GetTriggeredByAuraSpellInfo()' not in star_blocks[0] or 'GetEffect(EFFECT_2)' not in star_blocks[1]:
        findings.append(Finding(
            'H2', 'critical', 805439, "Shadowsong's Mandate", 805508, "Shadowsong's Mandate",
            'src/server/coa/AscensionStarcallerEvents.cpp',
            'Missing triggeredByAura passing (GetEffect(EFFECT_2)) or self-proc origin check for 805439 -> 805508',
        ))

    necro = sources.get('AscensionNecromancerEvents.cpp', '')
    if 'passiveMinionPulse' not in necro or '504022' not in necro or '802353' not in necro or '!passiveMinionPulse' not in necro:
        findings.append(Finding(
            'H6', 'critical', 802986, 'Plague Horde', 504022, 'Zombie Plague / Disease Cloud',
            'src/server/coa/AscensionNecromancerEvents.cpp',
            'Missing passiveMinionPulse (504022 / 802353) guard in minion proc handler',
        ))
    else:
        for req_id in ('50385', '707001', '802986'):
            guarded = (
                re.search(rf'!passiveMinionPulse[^\n;{{}}]*{req_id}', necro)
                or re.search(rf'{req_id}[^\n;{{}}]*!passiveMinionPulse', necro)
            )
            if not guarded:
                findings.append(Finding(
                    'H6', 'critical', int(req_id), f'Necromancer {req_id}', 504022, 'Zombie Plague / Disease Cloud',
                    'src/server/coa/AscensionNecromancerEvents.cpp',
                    f'Minion branch {req_id} missing !passiveMinionPulse guard',
                ))

    bm = sources.get('AscensionBloodmageTalents.cpp', '')
    m_bs_proc = re.search(r'aura_ascension_bloodmage_blood_scent(.*?)void\s+Register', bm, re.S)
    if not m_bs_proc or 'effect)' not in m_bs_proc.group(1):
        findings.append(Finding(
            'H1', 'critical', 804223, 'Blood Scent', 807300, 'Blood Scent Leech',
            'src/server/coa/AscensionBloodmageTalents.cpp',
            'aura_ascension_bloodmage_blood_scent::Proc does not pass triggering effect',
        ))
    bs_contract = extract_contract_block(bm, 'SPELL_BLOOD_SCENT_LEECH')
    if 'AscensionInheritsPowerScaling = true' not in bs_contract or 'SPELL_ATTR3_SUPPRESS_CASTER_PROCS' not in bs_contract:
        findings.append(Finding(
            'H1', 'critical', 807300, 'Blood Scent Leech', 807300, 'Blood Scent Leech',
            'src/server/coa/AscensionBloodmageTalents.cpp',
            'SPELL_BLOOD_SCENT_LEECH (807300) missing AscensionInheritsPowerScaling or SUPPRESS_CASTER_PROCS',
        ))

    pool_holders = extract_area_pool_holders(sources)
    for filename, sid, name in (
        ('AscensionCultistEvents.cpp', 805180, 'Despoiled Ground'),
        ('AscensionVenomancerEvents.cpp', 704347, 'Beetle Slime'),
        ('AscensionPrimalistSecondary.cpp', 681089, 'Raging Earth'),
    ):
        if filename not in pool_holders.get(sid, set()):
            findings.append(Finding(
                'H3', 'critical', sid, name, sid, name,
                f'src/server/coa/{filename}',
                f'Missing AscensionAreaPool::PreparePool cap for {name} ({sid})',
            ))

    cleared_can, suppressed, _ = collect_cpp_attr_overrides(sources)
    wf = sources.get('AscensionWorldforgedItemProcs.cpp', '')
    wf_hook_ok = re.search(r'OnLoadSpellCustomAttr\s*\([^)]*\)[^{]*\{[^}]*ApplyWorldforgedProcAttrGuards\s*\(', wf, re.S) is not None
    missing_wf = sorted((WORLDFORGED_CLEARED_AURAS - cleared_can) | (WORLDFORGED_SUPPRESSED_PAYLOADS - suppressed))
    if not wf_hook_ok or missing_wf:
        findings.append(Finding(
            'H1', 'critical', 312855, 'Worldforged Proc Guards', missing_wf[0] if missing_wf else 0, '',
            'src/server/coa/AscensionWorldforgedItemProcs.cpp',
            f'Missing Worldforged proc attribute guards or wiring: {missing_wf}',
        ))

    for sid in sorted(WILDCARD_CLEARED_AURAS):
        if sid not in cleared_can:
            findings.append(Finding(
                'H1', 'critical', sid, f'Wildcard {sid}', sid, '',
                'src/server/coa/AscensionWildcardReconstruction.cpp',
                f'Missing Wildcard CAN_PROC_FROM_PROCS clear for spell {sid}',
            ))
    for sid in sorted(WILDCARD_SUPPRESSED_PAYLOADS):
        if sid not in suppressed:
            findings.append(Finding(
                'H1', 'critical', sid, f'Wildcard {sid}', sid, '',
                'src/server/coa/AscensionWildcardReconstruction.cpp',
                f'Missing Wildcard SUPPRESS_CASTER_PROCS guard for spell {sid}',
            ))
    return findings


def check_sql_broad_procs(proc_rows: dict[int, dict], script_rows: dict[int, set[str]]) -> list[Finding]:
    findings: list[Finding] = []
    for sid, rec in sorted(proc_rows.items()):
        attr = int(rec.get('AttributesMask', 0))
        cd = int(rec.get('Cooldown', 0))
        charges = int(rec.get('Charges', 0))
        pf = int(rec.get('ProcFlags', 0))
        fam_masks = (
            int(rec.get('SpellFamilyMask0', 0)),
            int(rec.get('SpellFamilyMask1', 0)),
            int(rec.get('SpellFamilyMask2', 0)),
        )
        if not (attr & PROC_ATTR_TRIGGERED_CAN_PROC) or cd > 0 or charges > 0:
            continue
        broad = pf == PROC_FLAG_BROAD_ALL or (
            not any(fam_masks)
            and (pf & PROC_FLAG_DONE_DIRECT)
            and (pf & PROC_FLAG_PERIODIC_ANY)
            and (float(rec.get('Chance', 0.0)) == 0.0 or float(rec.get('Chance', 0.0)) >= 20.0)
        )
        if not broad:
            continue
        abs_id = abs(sid)
        if script_rows.get(abs_id) or abs_id in LIVE_VERIFIED_ALLOWLIST or abs_id in WORLDFORGED_CLEARED_AURAS:
            continue
        severity = 'high' if abs_id in KNOWN_HIGH_FOLLOWUPS else 'critical'
        findings.append(Finding(
            'H1', severity, abs_id, f'SQL spell_proc {sid}', 0, '',
            str(rec.get('_file', 'spell_proc')),
            f'Broad spell_proc (ProcFlags=0x{pf:x}, AttributesMask={attr}, Cooldown=0) without spell_script_names entry',
        ))
    return findings


def audit_source(root: Path = ROOT) -> list[Finding]:
    sources = read_coa_sources(root)
    proc_rows, script_rows = replay_proc_and_scripts(root)
    findings = []
    findings.extend(check_h5_source(sources))
    findings.extend(check_critical_guards(sources))
    findings.extend(check_sql_broad_procs(proc_rows, script_rows))
    findings.extend(extract_event_script_guards(sources))
    dedup: dict[tuple[str, str, int, int], Finding] = {}
    for item in findings:
        key = (item.heuristic, item.severity, item.spell_id, item.trigger_id)
        dedup.setdefault(key, item)
    return sorted(dedup.values(), key=lambda f: (f.severity != 'critical', f.heuristic, f.spell_id, f.trigger_id))


def load_dbc_spells(dbc_dir: Path) -> dict[int, tuple]:
    table = client_dbc.Table.read(dbc_dir / 'Spell.dbc')
    raw = table.data[client_dbc.HEADER.size:table.string_start]
    spells: dict[int, tuple] = {}
    for row in SPELL_STRUCT.iter_unpack(raw):
        name = table.string(row[17]).decode('utf-8', errors='replace')
        spells[row[0]] = row[:17] + (name, row[18])
    return spells


def load_learnable_ids(dbc_dir: Path, sources: dict[str, str]) -> set[int]:
    learnable: set[int] = set()
    ca_path = dbc_dir / 'CharacterAdvancement.dbc'
    if ca_path.is_file():
        ca_t = client_dbc.Table.read(ca_path)
        for idx in range(ca_t.rows):
            rec = ca_t.record(idx)
            for k in range(5, 10):
                val = struct.unpack_from('<I', rec, k * 4)[0]
                if val:
                    learnable.add(val)
    sk_path = dbc_dir / 'SkillLineAbility.dbc'
    if sk_path.is_file():
        sk_t = client_dbc.Table.read(sk_path)
        for idx in range(sk_t.rows):
            val = struct.unpack_from('<I', sk_t.record(idx), 8)[0]
            if val:
                learnable.add(val)
    for name in LEARNED_DATA_COA_FILES:
        txt = sources.get(name, '')
        if txt:
            learnable.update(int(x) for x in re.findall(r'\b\d{4,7}\b', txt))
    return learnable


def is_active_dbc_payload(row: tuple) -> bool:
    for eff, aura in ((row[8], row[11]), (row[9], row[12]), (row[10], row[13])):
        if eff in ACTIVE_EFFECT_TYPES or aura in ACTIVE_AURA_TYPES:
            return True
    return False


def _statement_delimiter_left(txt: str, start: int) -> int:
    paren = 0
    for idx in range(start, -1, -1):
        ch = txt[idx]
        if ch == ')':
            paren += 1
        elif ch == '(':
            if paren > 0:
                paren -= 1
            else:
                return idx + 1
        elif paren == 0 and ch in ';{}':
            return idx + 1
    return 0


def _enclosing_open_brace(txt: str, pos: int) -> int:
    depth = 0
    for idx in range(pos - 1, -1, -1):
        ch = txt[idx]
        if ch == '}':
            depth += 1
        elif ch == '{':
            if depth == 0:
                return idx
            depth -= 1
    return -1


def _resolve_guard_tokens(chunk: str, consts: dict[str, int], arrays: dict[str, set[int]]) -> set[int]:
    ids = {int(x) for x in re.findall(r'\b\d{4,7}\b', chunk)}
    for tok in re.findall(r'\b[A-Za-z_]\w+\b', chunk):
        if tok in consts:
            ids.add(consts[tok])
        if tok in arrays:
            ids.update(arrays[tok])
    return ids


def _extract_conditions(header: str) -> list[str]:
    conditions: list[str] = []
    for m in re.finditer(r'\b(?:if|for)\s*\(', header):
        idx = m.end() - 1
        depth = 0
        end = len(header)
        for cur in range(idx, len(header)):
            if header[cur] == '(':
                depth += 1
            elif header[cur] == ')':
                depth -= 1
                if depth == 0:
                    end = cur
                    break
        conditions.append(header[idx + 1:end])
    return conditions


def _extract_case_labels(block: str, pos_in_block: int) -> list[str]:
    prefix = block[:pos_in_block]
    depth = 0
    stop = 0
    for idx in range(len(prefix) - 1, -1, -1):
        ch = prefix[idx]
        if ch == '}':
            depth += 1
        elif ch == '{':
            if depth > 0:
                depth -= 1
        elif depth == 0 and ch == ';':
            tail = prefix[max(0, idx - 16):idx + 1]
            if re.search(r'\b(?:break|continue)\s*;$', tail):
                stop = idx + 1
                break
    return re.findall(r'\bcase\s+([A-Za-z0-9_]+)\s*:', prefix[stop:])


def _extract_guard_ids(txt: str, pos: int, consts: dict[str, int], arrays: dict[str, set[int]]) -> set[int]:
    guarded: set[int] = set()
    stmt_start = _statement_delimiter_left(txt, pos - 1)
    inline_head = txt[stmt_start:pos]
    for cond in _extract_conditions(inline_head):
        guarded.update(_resolve_guard_tokens(cond, consts, arrays))

    cur = pos
    for _ in range(4):
        brace = _enclosing_open_brace(txt, cur)
        if brace < 0:
            break
        case_tokens = _extract_case_labels(txt[brace + 1:cur], cur - (brace + 1))
        for tok in case_tokens:
            guarded.update(_resolve_guard_tokens(tok, consts, arrays))
        hdr_start = _statement_delimiter_left(txt, brace - 1)
        header = txt[hdr_start:brace]
        conds = _extract_conditions(header)
        if not conds:
            break
        for cond in conds:
            guarded.update(_resolve_guard_tokens(cond, consts, arrays))
        cur = hdr_start
    return guarded


def collect_cpp_attr_overrides(sources: dict[str, str]) -> tuple[set[int], set[int], set[int]]:
    cleared_can: set[int] = set()
    suppressed: set[int] = set()
    event_guarded: set[int] = set()
    consts: dict[str, int] = {}
    for txt in sources.values():
        consts.update(extract_spell_constants(txt))

    for filename, txt in sources.items():
        if filename.endswith('Data.h'):
            for m in re.finditer(r'constexpr\s+uint32\s+\w+(?:Events|Drivers)\s*\[\]\s*=\s*\{(.*?)\};', txt, re.S):
                event_guarded.update(int(x) for x in re.findall(r'\b\d{4,7}\b', m.group(1)))
        if not filename.endswith('.cpp'):
            continue
        arrays: dict[str, set[int]] = {}
        for m_arr in re.finditer(r'\b(\w+)\s*(?:\[\d*\])?\s*=\s*\{([^}]+)\}\s*;', txt):
            arrays[m_arr.group(1)] = {int(x) for x in re.findall(r'\b\d{4,7}\b', m_arr.group(2))}

        for m in re.finditer(r'AttributesEx3\s*\|=[^;~]*\bSPELL_ATTR3_SUPPRESS_CASTER_PROCS\b', txt):
            suppressed.update(_extract_guard_ids(txt, m.start(), consts, arrays))
        for m in re.finditer(r'AttributesEx3\s*&=\s*~[^;]*\bSPELL_ATTR3_CAN_PROC_FROM_PROCS\b', txt):
            cleared_can.update(_extract_guard_ids(txt, m.start(), consts, arrays))
    return cleared_can, suppressed, event_guarded


def collect_coa_relevant_ids(sources: dict[str, str]) -> set[int]:
    relevant: set[int] = set()
    for name, txt in sources.items():
        if name in PURE_DATA_COA_FILES:
            continue
        relevant.update(int(x) for x in re.findall(r'\b\d{4,7}\b', txt))
    return relevant


def extract_event_script_guards(sources: dict[str, str]) -> list[Finding]:
    findings: list[Finding] = []
    for filename, txt in sources.items():
        if not filename.endswith('Events.cpp'):
            continue
        m_state = re.search(r'if\s*\([^;{]*\.event\b', txt)
        m_check = re.search(r'\bCheck\s*\(', txt)
        if not m_state or not m_check or m_check.start() > m_state.start():
            continue
        prefix = txt[m_check.start():m_state.start()]
        for m_id in re.finditer(r'if\s*\(([^\n;{}]*\bid\s*==\s*\d{4,7}[^\n;{}]*)\)\s*return\s+([^;]+);', prefix):
            cond_expr = m_id.group(1)
            ret_expr = m_id.group(2)
            full_stmt = m_id.group(0)
            if ('Derived' in ret_expr or 'info->Id ==' in ret_expr or 'GetCaster()' in full_stmt
                    or 'event.GetActionTarget() == GetTarget()' in ret_expr
                    or 'cooldown' in ret_expr.lower()):
                continue
            for raw_id in re.findall(r'\bid\s*==\s*(\d{4,7})', cond_expr):
                sid = int(raw_id)
                if sid in LIVE_VERIFIED_ALLOWLIST:
                    continue
                if sid in KNOWN_HIGH_FOLLOWUPS:
                    h, detail = KNOWN_HIGH_FOLLOWUPS[sid]
                    findings.append(Finding(h, 'high', sid, f'Spell {sid}', 0, '', f'src/server/coa/{filename}', detail))
                else:
                    findings.append(Finding(
                        'H8', 'critical', sid, f'Spell {sid}', 0, '', f'src/server/coa/{filename}',
                        f'Proc Check() for {sid} returns early before State.event / Derived(info) guard',
                    ))
    return findings


def _split_call_args(txt: str, open_paren: int) -> list[str]:
    args: list[str] = []
    depth = 0
    cur_start = open_paren + 1
    for idx in range(open_paren, len(txt)):
        ch = txt[idx]
        if ch == '(':
            depth += 1
        elif ch == ')':
            depth -= 1
            if depth == 0:
                args.append(txt[cur_start:idx].strip())
                return args
        elif ch == ',' and depth == 1:
            args.append(txt[cur_start:idx].strip())
            cur_start = idx + 1
    return args


def extract_area_pool_holders(sources: dict[str, str]) -> dict[int, set[str]]:
    consts: dict[str, int] = {}
    for txt in sources.values():
        consts.update(extract_spell_constants(txt))
    pool_holders: dict[int, set[str]] = {}
    for fn, txt in sources.items():
        if not fn.endswith('.cpp'):
            continue
        if re.search(r'\bspell_ascension_bloodmage_blood_trail\b', txt) and re.search(r'\bMaxBloodTrailPools\b', txt):
            sid = consts.get('SPELL_BLOOD_TRAIL', 804857)
            pool_holders.setdefault(sid, set()).add(fn)
        for m in re.finditer(r'\bAscensionAreaPool::PreparePool\s*\(', txt):
            args = _split_call_args(txt, m.end() - 1)
            if len(args) < 3:
                continue
            token = args[2].strip()
            sid = int(token) if token.isdigit() else consts.get(token, 0)
            if sid:
                pool_holders.setdefault(sid, set()).add(fn)
    return pool_holders


def check_h3_area_pools(
    spells: dict[int, tuple],
    proc_rows: dict[int, dict],
    sources: dict[str, str],
    coa_ids: set[int],
    learnable_ids: set[int],
) -> list[Finding]:
    findings: list[Finding] = []
    pool_holders = extract_area_pool_holders(sources)

    for sid, row in sorted(spells.items()):
        sp = proc_rows.get(sid) or proc_rows.get(-sid)
        pf = int(sp['ProcFlags']) if (sp and sp.get('ProcFlags')) else row[5]
        if pf == 0:
            continue
        fam = row[18]
        if fam < 18 and sid not in proc_rows and sid not in coa_ids:
            continue
        if learnable_ids and sid not in learnable_ids and sid not in coa_ids and sp is None:
            continue
        for tr in (row[14], row[15], row[16]):
            tr_row = spells.get(tr)
            if not tr_row or PERSISTENT_AREA_AURA_EFFECT not in (tr_row[8], tr_row[9], tr_row[10]):
                continue
            if tr in pool_holders or sid in LIVE_VERIFIED_ALLOWLIST:
                continue
            if fam < 18 and sid not in coa_ids:
                continue
            if sid in KNOWN_HIGH_FOLLOWUPS:
                sev = 'high'
                detail = KNOWN_HIGH_FOLLOWUPS[sid][1]
            else:
                sev = 'high' if (sp and (sp.get('Cooldown', 0) > 0 or sp.get('Chance', 100) < 50)) else 'critical'
                detail = f'Proc spell {sid} triggers persistent area pool {tr} without PreparePool cap'
            findings.append(Finding(
                'H3', sev, sid, row[17], tr, tr_row[17],
                str(sp.get('_file', 'Spell.dbc')) if sp else 'Spell.dbc', detail,
            ))
    return findings


def check_h4_summons(
    spells: dict[int, tuple], proc_rows: dict[int, dict], coa_ids: set[int], learnable_ids: set[int]
) -> list[Finding]:
    findings: list[Finding] = []
    seen: set[tuple[int, int]] = set()
    for sid, row in sorted(spells.items()):
        sp = proc_rows.get(sid) or proc_rows.get(-sid)
        pf = int(sp['ProcFlags']) if (sp and sp.get('ProcFlags')) else row[5]
        if pf == 0:
            continue
        if learnable_ids and sid not in learnable_ids and sid not in coa_ids and sp is None:
            continue
        fam = row[18]
        for tr in (row[14], row[15], row[16]):
            tr_row = spells.get(tr)
            if not tr_row or SUMMON_EFFECT not in (tr_row[8], tr_row[9], tr_row[10]):
                continue
            if fam < 18 and sid not in coa_ids:
                continue
            if (sid, tr) in seen:
                continue
            seen.add((sid, tr))
            if sid in LIVE_VERIFIED_ALLOWLIST or tr in LIVE_VERIFIED_ALLOWLIST:
                continue
            if sid in KNOWN_HIGH_FOLLOWUPS:
                sev = 'high'
                detail = KNOWN_HIGH_FOLLOWUPS[sid][1]
            elif tr in KNOWN_HIGH_FOLLOWUPS:
                sev = 'high'
                detail = KNOWN_HIGH_FOLLOWUPS[tr][1]
            else:
                sev = 'critical'
                detail = f'Proc spell {sid} triggers summon {tr} without active summon cap'
            findings.append(Finding('H4', sev, sid, row[17], tr, tr_row[17], 'Spell.dbc', detail))
    for sid in (806536, 681425, 706247, 705075):
        if sid in spells and sid in KNOWN_HIGH_FOLLOWUPS and all(f.spell_id != sid for f in findings):
            findings.append(Finding('H4', 'high', sid, spells[sid][17], 0, '', 'src/server/coa/', KNOWN_HIGH_FOLLOWUPS[sid][1]))
    return findings


def check_h1_h2_dbc(
    spells: dict[int, tuple],
    proc_rows: dict[int, dict],
    script_rows: dict[int, set[str]],
    sources: dict[str, str],
    coa_ids: set[int],
    learnable_ids: set[int],
) -> list[Finding]:
    findings: list[Finding] = []
    cleared_can, suppressed, event_guarded = collect_cpp_attr_overrides(sources)

    edges: dict[int, list[int]] = {}
    for sid, row in spells.items():
        sp = proc_rows.get(sid) or proc_rows.get(-sid)
        pf = int(sp['ProcFlags']) if (sp and sp.get('ProcFlags')) else row[5]
        if pf == 0:
            continue
        if learnable_ids and sid not in learnable_ids and sid not in coa_ids and sp is None:
            continue
        for a, tr in ((row[11], row[14]), (row[12], row[15]), (row[13], row[16])):
            if a in PROC_AURA_TYPES and tr in spells:
                edges.setdefault(sid, []).append(tr)

    for sid, row in sorted(spells.items()):
        sp = proc_rows.get(sid) or proc_rows.get(-sid)
        pf = int(sp['ProcFlags']) if (sp and sp.get('ProcFlags')) else row[5]
        dbc_can = bool(row[2] & ATTR3_CAN_PROC_FROM_PROCS)
        sql_can = bool(sp and (int(sp.get('AttributesMask', 0)) & PROC_ATTR_TRIGGERED_CAN_PROC))
        can_from_procs = (dbc_can and sid not in cleared_can) or sql_can
        audit_cleared_payloads = sid in cleared_can and dbc_can
        cd = int(sp['Cooldown']) if sp is not None else max(row[3], row[4])
        charges = int(sp['Charges']) if sp is not None else row[7]
        fam = row[18]
        in_pending_sql = bool(sp and 'pending_db_world' in str(sp.get('_file', '')))
        if (not can_from_procs and not audit_cleared_payloads) or pf == 0 or cd > 0 or charges > 0:
            continue
        if fam < 18 and sid not in coa_ids and not in_pending_sql:
            continue
        if learnable_ids and sid not in learnable_ids and sid not in coa_ids and sp is None:
            continue
        if sid in LIVE_VERIFIED_ALLOWLIST:
            continue
        sp_narrow = bool(sp and any((sp.get('SpellFamilyMask0', 0), sp.get('SpellFamilyMask1', 0), sp.get('SpellFamilyMask2', 0))))
        has_cpp_event_script = sid in event_guarded or any(
            s == 'spell_ascension_mystic_enchant_proc'
            or (s.startswith('aura_ascension_') and (s.endswith('_event') or s.endswith('_lifecycle')))
            for s in script_rows.get(sid, ())
        )
        for a, tr in ((row[11], row[14]), (row[12], row[15]), (row[13], row[16])):
            if a not in PROC_AURA_TYPES or tr not in spells:
                continue
            tr_row = spells[tr]
            tr_suppressed = bool(tr_row[2] & ATTR3_SUPPRESS_CASTER_PROCS) or tr in suppressed
            if tr_suppressed or not is_active_dbc_payload(tr_row):
                continue
            if tr in LIVE_VERIFIED_ALLOWLIST:
                continue
            if can_from_procs and (has_cpp_event_script or (sp_narrow and sid not in KNOWN_HIGH_FOLLOWUPS)):
                continue
            if not can_from_procs and has_cpp_event_script:
                continue
            if sid in KNOWN_HIGH_FOLLOWUPS:
                sev = 'high'
                detail = KNOWN_HIGH_FOLLOWUPS[sid][1]
            elif audit_cleared_payloads and not can_from_procs:
                sev = 'critical'
                detail = f'Cleared proc aura {sid} triggers active payload {tr} without SUPPRESS_CASTER_PROCS'
            else:
                sev = 'critical'
                detail = f'Proc aura {sid} has CAN_PROC_FROM_PROCS with Cooldown=0 and payload {tr} lacks SUPPRESS_CASTER_PROCS'
            findings.append(Finding(
                'H1', sev, sid, row[17], tr, tr_row[17],
                str(sp.get('_file', 'Spell.dbc')) if sp else 'Spell.dbc', detail,
            ))

    for sid, targets in sorted(edges.items()):
        if sid in LIVE_VERIFIED_ALLOWLIST or (spells[sid][18] < 18 and sid not in coa_ids):
            continue
        for tr in targets:
            tr_sup = bool(spells[tr][2] & ATTR3_SUPPRESS_CASTER_PROCS) or tr in suppressed
            if tr_sup:
                continue
            if tr == sid or sid in edges.get(tr, ()):
                findings.append(Finding(
                    'H2', 'critical', sid, spells[sid][17], tr, spells[tr][17], 'Spell.dbc',
                    f'Direct 1/2-hop proc trigger cycle between {sid} and {tr} without SUPPRESS_CASTER_PROCS',
                ))

    felsworn_events = sources.get('AscensionFelswornEvents.cpp', '')
    felsworn_h = sources.get('AscensionFelsworn.h', '')
    m_92087 = re.search(r'case\s+92087\s*:(.*?)break;', felsworn_events, re.S)
    if 800598 not in suppressed or not m_92087 or (
        'Cooldown' not in felsworn_h and 'cooldown' not in m_92087.group(1).lower() and 'GameTime' not in m_92087.group(1)
    ):
        if 92087 in spells and 800598 in spells:
            findings.append(Finding(
                'H7', 'high', 92087, spells[92087][17], 800598, spells[800598][17],
                'src/server/coa/AscensionFelswornEvents.cpp',
                KNOWN_HIGH_FOLLOWUPS[92087][1],
            ))

    venom = sources.get('AscensionVenomancerEvents.cpp', '')
    m_804963 = re.search(r'case\s+804963\s*:(.*?)(?:break;|return\s+)', venom, re.S)
    if m_804963 and 'event.GetActor() != player' not in m_804963.group(1) and '!=' not in m_804963.group(1):
        if 804963 in spells:
            findings.append(Finding(
                'H6', 'high', 804963, spells[804963][17], 630869, spells.get(630869, ('',) * 19)[17],
                'src/server/coa/AscensionVenomancerEvents.cpp',
                'Venomancer Lifeblood (804963) lacks event.GetActor() != player self-damage guard',
            ))

    for abs_id, fn_hint in ((704277, 'AscensionPyromancerContracts.cpp'), (653283, 'AscensionTinkerAugmentationTalents.cpp')):
        txt = sources.get(fn_hint, '')
        if 'AscensionInheritsPowerScaling' not in txt and abs_id in spells:
            findings.append(Finding(
                'H5', 'high', abs_id, spells[abs_id][17], abs_id, spells[abs_id][17],
                f'src/server/coa/{fn_hint}', KNOWN_HIGH_FOLLOWUPS[abs_id][1],
            ))
    return findings


def audit_dbc(root: Path = ROOT, dbc_dir: Path = DEFAULT_DBC_DIR) -> list[Finding]:
    sources = read_coa_sources(root)
    proc_rows, script_rows = replay_proc_and_scripts(root)
    spells = load_dbc_spells(dbc_dir)
    absorb_spells = {sid for sid, r in spells.items() if any(a in ABSORB_AURA_TYPES for a in (r[11], r[12], r[13]))}
    coa_ids = collect_coa_relevant_ids(sources)
    learnable_ids = load_learnable_ids(dbc_dir, sources)

    findings: list[Finding] = []
    findings.extend(check_h5_source(sources, absorb_spells))
    findings.extend(check_critical_guards(sources))
    findings.extend(check_sql_broad_procs(proc_rows, script_rows))
    findings.extend(check_h1_h2_dbc(spells, proc_rows, script_rows, sources, coa_ids, learnable_ids))
    findings.extend(check_h3_area_pools(spells, proc_rows, sources, coa_ids, learnable_ids))
    findings.extend(check_h4_summons(spells, proc_rows, coa_ids, learnable_ids))
    findings.extend(extract_event_script_guards(sources))

    dedup: dict[tuple[str, str, int, int], Finding] = {}
    for item in findings:
        key = (item.heuristic, item.severity, item.spell_id, item.trigger_id)
        dedup.setdefault(key, item)
    return sorted(dedup.values(), key=lambda f: (f.severity != 'critical', f.heuristic, f.spell_id, f.trigger_id))


def filter_findings(findings: list[Finding], severity: str) -> list[Finding]:
    if severity == 'critical':
        return [item for item in findings if item.severity == 'critical']
    if severity == 'high':
        return [item for item in findings if item.severity in ('critical', 'high')]
    return list(findings)


def main(argv=None) -> int:
    parser = argparse.ArgumentParser(description=CLI_DESCRIPTION)
    parser.add_argument('--root', type=Path, default=ROOT, help='Repository root path')
    parser.add_argument('--dbc', type=Path, default=None, help='Path to Spell.dbc directory')
    parser.add_argument('--no-dbc', action='store_true', help='Run source-only checks without reading Spell.dbc')
    parser.add_argument('--json', action='store_true', help='Emit machine-readable JSON output')
    parser.add_argument('--check', action='store_true', help='Exit non-zero if any finding at selected severity remains')
    parser.add_argument('--severity', choices=('critical', 'high', 'all'), default='critical', help='Severity threshold')
    args = parser.parse_args(argv)

    if args.no_dbc:
        use_dbc = False
        dbc_dir = args.dbc or DEFAULT_DBC_DIR
    elif args.dbc is not None:
        dbc_dir = args.dbc
        if not (dbc_dir / 'Spell.dbc').is_file():
            print(f'coa_proc_audit: Spell.dbc not found in {dbc_dir}', file=sys.stderr)
            return 2
        use_dbc = True
    else:
        dbc_dir = DEFAULT_DBC_DIR
        use_dbc = (dbc_dir / 'Spell.dbc').is_file()
    findings = audit_dbc(args.root, dbc_dir) if use_dbc else audit_source(args.root)
    selected = filter_findings(findings, args.severity)
    counts = {
        'critical': sum(1 for item in findings if item.severity == 'critical'),
        'high': sum(1 for item in findings if item.severity == 'high'),
    }

    if args.json:
        payload = {
            'mode': 'dbc' if use_dbc else 'source',
            'severity': args.severity,
            'counts': counts,
            'findings': [asdict(item) for item in selected],
        }
        print(json.dumps(payload, indent=2))
    else:
        print(f"coa_proc_audit ({'dbc' if use_dbc else 'source'}): critical={counts['critical']} high={counts['high']} shown={len(selected)}")
        for item in selected:
            print(f"[{item.severity.upper()} {item.heuristic}] {item.spell_id} ({item.spell_name}) -> {item.trigger_id} ({item.trigger_name}) @ {item.file}: {item.detail}")

    if args.check and selected:
        return 1
    return 0


if __name__ == '__main__':
    sys.exit(main())
