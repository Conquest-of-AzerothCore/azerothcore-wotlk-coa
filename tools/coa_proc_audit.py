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
    806559: 'Primalist Rexxar\'s Might passive triggers 806561 RexxarReady guarded by aura_ascension_rexxar_ready with Charges = 1',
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
        path.relative_to(coa_dir).as_posix(): path.read_text(encoding='utf-8', errors='replace')
        for path in sorted(coa_dir.rglob('*'))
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
    for name in ('spell_proc.sql', 'spell_script_names.sql', 'spell_ranks.sql'):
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
    if not raw or raw.upper() in ('NULL', 'DEFAULT'):
        return 0
    if raw.lower().startswith('0x'):
        return int(raw, 16)
    if '.' in raw:
        return int(float(raw))
    return int(raw)


def parse_sql_number(col: str, value: str | None) -> int | float:
    if col in ('ProcsPerMinute', 'Chance'):
        if value is None:
            return 0.0
        raw = str(value).strip().strip("'")
        if not raw or raw.upper() in ('NULL', 'DEFAULT'):
            return 0.0
        return float(raw)
    return parse_sql_int(value)


def _strip_outer_parens(expr: str) -> str:
    expr = expr.strip()
    while expr.startswith('(') and expr.endswith(')'):
        depth, quote, ok, escaped = 0, None, True, False
        for idx, ch in enumerate(expr):
            if quote:
                if escaped:
                    escaped = False
                    continue
                if ch == '\\':
                    escaped = True
                    continue
                if ch == quote:
                    quote = None
                continue
            if ch in ("'", '"', '`'):
                quote = ch
            elif ch == '(':
                depth += 1
            elif ch == ')':
                depth -= 1
                if depth == 0 and idx < len(expr) - 1:
                    ok = False
                    break
        if not ok or depth != 0:
            break
        expr = expr[1:-1].strip()
    return expr


def _split_sql_logical(expr: str, keyword: str) -> list[str]:
    expr = _strip_outer_parens(expr)
    parts: list[str] = []
    depth, quote, start, i = 0, None, 0, 0
    kw = keyword.upper()
    kw_len = len(kw)
    while i < len(expr):
        ch = expr[i]
        if quote:
            if ch == '\\':
                i += 2
                continue
            if ch == quote:
                quote = None
            i += 1
            continue
        if ch in ("'", '"', '`'):
            quote = ch
        elif ch == '(':
            depth += 1
        elif ch == ')' and depth > 0:
            depth -= 1
        elif depth == 0 and expr[i:i + kw_len].upper() == kw:
            before_ok = i == 0 or expr[i - 1].isspace() or expr[i - 1] in '()'
            after_pos = i + kw_len
            after_ok = after_pos >= len(expr) or expr[after_pos].isspace() or expr[after_pos] in '()'
            if before_ok and after_ok:
                parts.append(expr[start:i].strip())
                start = after_pos
                i = after_pos
                continue
        i += 1
    tail = expr[start:].strip()
    if tail:
        parts.append(tail)
    return parts or [expr]


def update_targets(where_part: str, env: dict[str, str] | None = None) -> list[int]:
    m_in = re.search(r'(?is)`?SpellId`?\s+IN\s*\(([^)]+)\)', where_part)
    if m_in:
        return [int(x) for x in re.findall(r'-?\d+', m_in.group(1))]
    m_eq = re.search(r'(?is)`?SpellId`?\s*=\s*(-?\d+|@\w+)', where_part)
    if m_eq:
        tok = m_eq.group(1)
        if tok.startswith('@'):
            resolved = (env or {}).get(tok.lower(), '')
            try:
                return [int(resolved, 0)]
            except ValueError:
                return []
        return [int(tok)]
    return []


def _eval_proc_atom(rec: dict, atom: str, env: dict[str, str] | None = None) -> bool:
    atom = _strip_outer_parens(atom)
    m_in = re.match(r'(?is)^(?:`?\w+`?\.)?`?(\w+)`?\s+(NOT\s+)?IN\s*\(([^)]+)\)$', atom)
    if m_in:
        col, negate, raw_list = m_in.group(1), bool(m_in.group(2)), m_in.group(3)
        if col not in rec:
            return False
        try:
            vals = {parse_sql_number(col, tok.strip()) for tok in raw_list.split(',') if tok.strip()}
        except ValueError:
            return False
        hit = rec[col] in vals
        return (not hit) if negate else hit
    m_cmp = re.match(r'(?is)^(?:`?\w+`?\.)?`?(\w+)`?\s*(=|!=|<>)\s*(.+)$', atom)
    if m_cmp:
        col, op, val_raw = m_cmp.group(1), m_cmp.group(2), m_cmp.group(3).strip()
        if col not in rec:
            return False
        if val_raw.startswith('@'):
            val_raw = (env or {}).get(val_raw.lower(), '')
            if not val_raw:
                return False
        try:
            val = parse_sql_number(col, val_raw)
        except ValueError:
            return False
        return rec[col] == val if op == '=' else rec[col] != val
    if re.match(r'^@\w+$', atom):
        raw = (env or {}).get(atom.lower())
        if raw is None:
            return False
        try:
            return int(raw, 0) != 0
        except ValueError:
            try:
                return float(raw) != 0.0
            except ValueError:
                return False
    return False


def matches_proc_where(rec: dict, where_part: str, env: dict[str, str] | None = None) -> bool:
    expr = _strip_outer_parens(where_part)
    or_parts = _split_sql_logical(expr, 'OR')
    if len(or_parts) > 1:
        return any(matches_proc_where(rec, part, env) for part in or_parts)
    and_parts = _split_sql_logical(expr, 'AND')
    if len(and_parts) > 1:
        return all(matches_proc_where(rec, part, env) for part in and_parts)
    return _eval_proc_atom(rec, expr, env)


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


def _delete_spell_script_disjunct(script_rows: dict[int, set[str]], disjunct: str, env: dict[str, str]) -> None:
    conjuncts = _split_sql_logical(disjunct, 'AND')
    spell_ids: list[int] | None = None
    script_names: set[str] | None = None
    for clause in conjuncts:
        clause = _strip_outer_parens(clause)
        if len(_split_sql_logical(clause, 'OR')) > 1:
            continue
        m_in = re.match(r'(?is)^`?spell_id`?\s+IN\s*\(([^)]+)\)$', clause)
        if m_in:
            spell_ids = [int(x) for x in re.findall(r'-?\d+', m_in.group(1))]
            continue
        m_eq = re.match(r'(?is)^`?spell_id`?\s*=\s*(-?\d+)$', clause)
        if m_eq:
            spell_ids = [int(m_eq.group(1))]
            continue
        m_sin = re.match(r'(?is)^`?ScriptName`?\s+IN\s*\(([^)]+)\)$', clause)
        if m_sin:
            script_names = set()
            for tok in m_sin.group(1).split(','):
                name = tok.strip().strip("'")
                if name.startswith('@'):
                    name = env.get(name.lower(), name)
                if name:
                    script_names.add(name)
            continue
        m_seq = re.match(r"(?is)^`?ScriptName`?\s*=\s*\(?\s*('[^']+'|@\w+)\s*\)?$", clause)
        if m_seq:
            name = m_seq.group(1).strip("'")
            if name.startswith('@'):
                name = env.get(name.lower(), name)
            if name:
                script_names = {name}

    if spell_ids is not None and script_names is not None:
        for sid in spell_ids:
            if sid in script_rows:
                script_rows[sid].difference_update(script_names)
                if not script_rows[sid]:
                    script_rows.pop(sid, None)
    elif spell_ids is not None and len(conjuncts) == 1:
        for sid in spell_ids:
            script_rows.pop(sid, None)
    elif script_names is not None and len(conjuncts) == 1:
        empty = []
        for sid, names in script_rows.items():
            names.difference_update(script_names)
            if not names:
                empty.append(sid)
        for sid in empty:
            script_rows.pop(sid, None)


def _delete_spell_script_names(script_rows: dict[int, set[str]], where: str, env: dict[str, str]) -> None:
    if not where:
        script_rows.clear()
        return
    for disjunct in _split_sql_logical(where, 'OR'):
        _delete_spell_script_disjunct(script_rows, disjunct, env)


def _delete_spell_ranks(first_rank_of: dict[int, int], where: str) -> None:
    if not where:
        first_rank_of.clear()
        return
    for disjunct in _split_sql_logical(where, 'OR'):
        d = _strip_outer_parens(disjunct)
        for sub in _split_sql_logical(d, 'AND'):
            s = _strip_outer_parens(sub)
            or_nested = _split_sql_logical(s, 'OR')
            if len(or_nested) > 1:
                _delete_spell_ranks(first_rank_of, s)
                continue
            m_fin = re.match(r'(?is)^(?:`?\w+`?\.)?`?first_spell_id`?\s+IN\s*\(([^)]+)\)$', s)
            if m_fin:
                targets = {int(x) for x in re.findall(r'\d+', m_fin.group(1))}
                for spell_id in [k for k, v in first_rank_of.items() if v in targets]:
                    first_rank_of.pop(spell_id, None)
                continue
            m_feq = re.match(r'(?is)^(?:`?\w+`?\.)?`?first_spell_id`?\s*=\s*(\d+)$', s)
            if m_feq:
                target = int(m_feq.group(1))
                for spell_id in [k for k, v in first_rank_of.items() if v == target]:
                    first_rank_of.pop(spell_id, None)
                continue
            m_sin = re.match(r'(?is)^(?:`?\w+`?\.)?`?spell_id`?\s+IN\s*\(([^)]+)\)$', s)
            if m_sin:
                for spell_id in re.findall(r'\d+', m_sin.group(1)):
                    first_rank_of.pop(int(spell_id), None)
                continue
            m_seq = re.match(r'(?is)^(?:`?\w+`?\.)?`?spell_id`?\s*=\s*(\d+)$', s)
            if m_seq:
                first_rank_of.pop(int(m_seq.group(1)), None)
                continue
            m_sbet = re.match(r'(?is)^(?:`?\w+`?\.)?`?spell_id`?\s+BETWEEN\s+(\d+)\s+AND\s+(\d+)$', s)
            if m_sbet:
                lo, hi = int(m_sbet.group(1)), int(m_sbet.group(2))
                for spell_id in [k for k in first_rank_of if lo <= k <= hi]:
                    first_rank_of.pop(spell_id, None)


def replay_all_tables(root: Path) -> tuple[dict[int, dict], dict[int, set[str]], dict[int, int]]:
    proc_rows: dict[int, dict] = {}
    script_rows: dict[int, set[str]] = {}
    first_rank_of: dict[int, int] = {}
    for sql_file in sql_files_for_tables(root):
        text = sql_file.read_text(encoding='utf-8', errors='replace')
        lower = text.lower()
        has_proc = 'spell_proc' in lower
        has_script = 'spell_script_names' in lower
        has_ranks = 'spell_ranks' in lower
        if not has_proc and not has_script and not has_ranks:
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
            if has_ranks and 'spell_ranks' in sl:
                m_rdel = re.match(r'(?is)^DELETE\s+(?:`?\w+`?\s+)?FROM\s+`?spell_ranks`?(?:\s+`?\w+`?)?(?:\s+WHERE\s+(.*))?$', stmt)
                if m_rdel:
                    _delete_spell_ranks(first_rank_of, m_rdel.group(1) or '')
                    continue
                m_rins = re.match(
                    r'(?is)^(?:INSERT|REPLACE)\s+(?:IGNORE\s+)?INTO\s+`?spell_ranks`?\s*(?:\(([^)]*)\))?\s*VALUES\s*(.*)$',
                    stmt,
                )
                if m_rins:
                    cols = (
                        tuple(c.strip(' `\r\n\t') for c in m_rins.group(1).split(','))
                        if m_rins.group(1)
                        else ('first_spell_id', 'spell_id', 'rank')
                    )
                    ignore = 'ignore' in stmt[:20].lower()
                    for row in streamed.rows(m_rins.group(2)):
                        if len(row) != len(cols):
                            continue
                        fields = dict(zip(cols, row))
                        try:
                            first_id = int(fields['first_spell_id'])
                            sid = int(fields['spell_id'])
                        except (KeyError, ValueError, TypeError):
                            continue
                        if ignore and sid in first_rank_of:
                            continue
                        first_rank_of[sid] = first_id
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
                        cands = update_targets(where, env) or list(proc_rows)
                        for n in cands:
                            if n in proc_rows and matches_proc_where(proc_rows[n], where, env):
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
                    cands = update_targets(where_part, env)
                    if not cands and 'spellid' not in where_part.lower():
                        cands = list(proc_rows)
                    for sid in cands:
                        if sid in proc_rows and matches_proc_where(proc_rows[sid], where_part, env):
                            apply_sql_update(proc_rows[sid], set_part)
    return proc_rows, script_rows, first_rank_of


def replay_proc_and_scripts(root: Path) -> tuple[dict[int, dict], dict[int, set[str]]]:
    proc_rows, script_rows, _ = replay_all_tables(root)
    return proc_rows, script_rows


def resolve_proc_row(proc_rows: dict[int, dict], first_rank_of: dict[int, int], sid: int) -> dict | None:
    sp = proc_rows.get(sid)
    if sp is not None:
        return sp
    sp = proc_rows.get(-sid)
    if sp is not None:
        return sp
    first_id = first_rank_of.get(sid)
    if first_id:
        return proc_rows.get(-first_id)
    return None


def resolve_scripts(script_rows: dict[int, set[str]], first_rank_of: dict[int, int], sid: int) -> set[str]:
    scripts = set(script_rows.get(sid, ())) | set(script_rows.get(-sid, ()))
    first_id = first_rank_of.get(sid)
    if first_id:
        scripts.update(script_rows.get(first_id, ()))
        scripts.update(script_rows.get(-first_id, ()))
    return scripts


def _extract_case_span(text: str, start: int, after_colon: int) -> str:
    pos = after_colon
    while True:
        m_next_case = re.match(r'\s*case\s+[A-Za-z0-9_]+\s*:', text[pos:])
        if not m_next_case:
            break
        pos += m_next_case.end()
    depth = 0
    end = len(text)
    idx = pos
    while idx < len(text):
        ch = text[idx]
        if ch == '{':
            depth += 1
        elif ch == '}':
            if depth == 0:
                end = idx
                break
            depth -= 1
        elif depth == 0:
            rest = text[idx:]
            if re.match(r'(?:break|return)\b', rest) and (idx == pos or not text[idx - 1].isalnum()):
                semi = text.find(';', idx)
                end = semi + 1 if semi != -1 else idx
                break
            if re.match(r'(?:case\s+[A-Za-z0-9_]+\s*:|default\s*:)', rest) and (idx == pos or not text[idx - 1].isalnum()):
                end = idx
                break
        idx += 1
    return text[start:end]


def extract_all_case_blocks(text: str, spell_label: str) -> list[str]:
    return [
        _extract_case_span(text, m_case.start(), m_case.end())
        for m_case in re.finditer(rf'\bcase\s+{re.escape(spell_label)}\s*:', text)
    ]


def extract_contract_block(text: str, spell_label: str) -> str:
    m_case = re.search(rf'\bcase\s+{re.escape(spell_label)}\s*:', text)
    if m_case:
        return _extract_case_span(text, m_case.start(), m_case.end())

    for m_eq in re.finditer(rf'==\s*{re.escape(spell_label)}\b', text):
        open_paren = -1
        paren = 0
        stmt_start = 0
        for cur in range(m_eq.start() - 1, -1, -1):
            ch = text[cur]
            if ch == ')':
                paren += 1
            elif ch == '(':
                if paren > 0:
                    paren -= 1
                else:
                    m_if = re.search(r'\bif\s*$', text[max(0, cur - 16):cur])
                    if m_if:
                        open_paren = cur
                        stmt_start = cur - len(m_if.group(0))
                    else:
                        stmt_start = cur + 1
                    break
            elif paren == 0 and ch in ';{}':
                stmt_start = cur + 1
                break
        if open_paren >= 0:
            depth, end_paren = 0, len(text)
            for cur in range(open_paren, len(text)):
                if text[cur] == '(':
                    depth += 1
                elif text[cur] == ')':
                    depth -= 1
                    if depth == 0:
                        end_paren = cur
                        break
            body_start = end_paren + 1
            while body_start < len(text) and text[body_start].isspace():
                body_start += 1
            if body_start < len(text) and text[body_start] == '{':
                depth, end_brace = 0, len(text)
                for cur in range(body_start, len(text)):
                    if text[cur] == '{':
                        depth += 1
                    elif text[cur] == '}':
                        depth -= 1
                        if depth == 0:
                            end_brace = cur + 1
                            break
                return text[stmt_start:end_brace]
            semi = text.find(';', body_start)
            return text[stmt_start:(semi + 1 if semi != -1 else len(text))]
        semi = text.find(';', m_eq.end())
        return text[stmt_start:(semi + 1 if semi != -1 else len(text))]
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
        if not filename.endswith('.cpp') or Path(filename).name in SAFE_SHIELD_READBACK_EXCLUSIONS:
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

    pool_holders, unguarded_pool_casts = analyze_area_pools(sources, {805180, 704347, 681089})
    for filename, sid, name in (
        ('AscensionCultistEvents.cpp', 805180, 'Despoiled Ground'),
        ('AscensionVenomancerEvents.cpp', 704347, 'Beetle Slime'),
        ('AscensionPrimalistSecondary.cpp', 681089, 'Raging Earth'),
    ):
        if filename not in pool_holders.get(sid, set()) or sid in unguarded_pool_casts:
            detail = (
                f'Unguarded area pool cast for {name} ({sid}) in src/server/coa/{unguarded_pool_casts[sid][0]}'
                if sid in unguarded_pool_casts
                else f'Missing AscensionAreaPool::PreparePool cap for {name} ({sid})'
            )
            findings.append(Finding(
                'H3', 'critical', sid, name, sid, name,
                f'src/server/coa/{unguarded_pool_casts[sid][0] if sid in unguarded_pool_casts else filename}',
                detail,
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


def extract_proc_guard_scripts(root: Path, sources: dict[str, str]) -> set[str]:
    texts = list(sources.values())
    spells_dir = root / 'src' / 'server' / 'scripts' / 'Spells'
    if spells_dir.is_dir():
        for path in sorted(spells_dir.rglob('*')):
            if path.is_file() and path.suffix in ('.cpp', '.h'):
                texts.append(path.read_text(encoding='utf-8', errors='replace'))
    registered: set[str] = set()
    reg_pat = re.compile(
        r'\b(?:RegisterSpellScript|RegisterAuraScript|RegisterSpellAndAuraScriptPair|RegisterSpellScriptWithArgs)\s*\(([^)]+)\)'
    )
    loader_pat = re.compile(r'\bSpellScriptLoader\s*\(\s*"([A-Za-z_]\w*)"\s*\)')
    for txt in texts:
        for arg_list in reg_pat.findall(txt):
            registered.update(re.findall(r'\b[A-Za-z_]\w*\b', arg_list))
        registered.update(loader_pat.findall(txt))
    guarded: set[str] = set()
    pattern = re.compile(r'\bAura(?:CheckProc|CheckEffectProc|PrepareProc)Fn\s*\(\s*([A-Za-z_]\w*)\s*::\s*([A-Za-z_]\w*)')
    for txt in texts:
        for cls, meth in pattern.findall(txt):
            if cls not in registered:
                continue
            if re.search(rf'\b(?:{re.escape(cls)}\s*::\s*)?{re.escape(meth)}\s*\([^;{{}}]*\)\s*(?:const\s*)?(?:override\s*)?\{{', txt):
                guarded.add(cls)
    return guarded


def check_sql_broad_procs(
    proc_rows: dict[int, dict],
    script_rows: dict[int, set[str]],
    proc_guard_scripts: set[str] | None = None,
    first_rank_of: dict[int, int] | None = None,
) -> list[Finding]:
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
        scripts = resolve_scripts(script_rows, first_rank_of or {}, abs_id)
        guarded = any(s in proc_guard_scripts for s in scripts) if proc_guard_scripts is not None else bool(scripts)
        if guarded or abs_id in LIVE_VERIFIED_ALLOWLIST or abs_id in WORLDFORGED_CLEARED_AURAS:
            continue
        severity = 'high' if abs_id in KNOWN_HIGH_FOLLOWUPS else 'critical'
        findings.append(Finding(
            'H1', severity, abs_id, f'SQL spell_proc {sid}', 0, '',
            str(rec.get('_file', 'spell_proc')),
            f'Broad spell_proc (ProcFlags=0x{pf:x}, AttributesMask={attr}, Cooldown=0) without proc-guard script entry',
        ))
    return findings


def audit_source(root: Path = ROOT) -> list[Finding]:
    sources = read_coa_sources(root)
    proc_rows, script_rows, first_rank_of = replay_all_tables(root)
    proc_guard_scripts = extract_proc_guard_scripts(root, sources)
    findings = []
    findings.extend(check_h5_source(sources))
    findings.extend(check_critical_guards(sources))
    findings.extend(check_sql_broad_procs(proc_rows, script_rows, proc_guard_scripts, first_rank_of))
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
        if Path(name).name in PURE_DATA_COA_FILES:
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
                    or 'cooldown' in ret_expr.lower()
                    or ret_expr.strip() == 'false'):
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


def _if_controlled_span(txt: str, pos: int) -> tuple[int, int] | None:
    paren = 0
    open_paren = -1
    for cur in range(pos - 1, -1, -1):
        ch = txt[cur]
        if ch == ')':
            paren += 1
        elif ch == '(':
            if paren > 0:
                paren -= 1
            else:
                if re.search(r'\bif\s*$', txt[max(0, cur - 16):cur]):
                    open_paren = cur
                break
        elif paren == 0 and ch in ';{}':
            break
    if open_paren < 0:
        return None
    depth = 0
    end_paren = -1
    for cur in range(open_paren, len(txt)):
        if txt[cur] == '(':
            depth += 1
        elif txt[cur] == ')':
            depth -= 1
            if depth == 0:
                end_paren = cur
                break
    if end_paren < 0:
        return None
    body_start = end_paren + 1
    while body_start < len(txt) and txt[body_start].isspace():
        body_start += 1
    if body_start >= len(txt):
        return None
    if txt[body_start] == '{':
        return (body_start, _matching_close_brace(txt, body_start, limit=4000))
    depth_p = 0
    depth_b = 0
    for cur in range(body_start, len(txt)):
        ch = txt[cur]
        if ch == '(':
            depth_p += 1
        elif ch == ')':
            depth_p = max(0, depth_p - 1)
        elif ch == '{':
            depth_b += 1
        elif ch == '}':
            depth_b = max(0, depth_b - 1)
        elif ch == ';' and depth_p == 0 and depth_b == 0:
            return (body_start, cur + 1)
    return (body_start, len(txt))


def _has_same_branch_prepare_pool(txt: str, cast_pos: int, prep_spans: list[tuple[int, int]]) -> bool:
    if not prep_spans:
        return False
    limit = max(0, cast_pos - 700)
    depth = 0
    prefix_start = limit
    for idx in range(cast_pos - 1, limit - 1, -1):
        ch = txt[idx]
        if ch == '}':
            depth += 1
        elif ch == '{':
            depth = max(0, depth - 1)
        elif depth == 0:
            if ch == ';' and re.search(r'\bbreak\s*$', txt[max(limit, idx - 12):idx]):
                prefix_start = idx + 1
                break
            if ch == ':' and re.search(r'(?:case\s+[A-Za-z0-9_]+|default)\s*$', txt[max(limit, idx - 32):idx]):
                prefix_start = idx + 1
                break
    for p_start, p_end in prep_spans:
        if p_start < prefix_start or p_end > cast_pos:
            continue
        rel_depth = 0
        valid = True
        for idx in range(p_end, cast_pos):
            ch = txt[idx]
            if ch == '{':
                rel_depth += 1
            elif ch == '}':
                rel_depth -= 1
                if rel_depth < 0:
                    valid = False
                    break
            elif rel_depth == 0 and ch == 'e' and re.match(r'else\b', txt[idx:]) and (idx == p_end or not txt[idx - 1].isalnum()):
                valid = False
                break
        if valid:
            if_span = _if_controlled_span(txt, p_start)
            if if_span is not None and not (if_span[0] <= cast_pos < if_span[1]):
                continue
            return True
    return False


def _inside_function_named(txt: str, pos: int, func_name: str) -> bool:
    cur = pos
    for _ in range(4):
        brace = _enclosing_open_brace(txt, cur)
        if brace < 0:
            break
        hdr_start = _statement_delimiter_left(txt, brace - 1)
        if re.search(rf'\b{re.escape(func_name)}\b', txt[hdr_start:brace]):
            return True
        cur = hdr_start
    return False


def analyze_area_pools(
    sources: dict[str, str], target_pool_ids: set[int] | None = None
) -> tuple[dict[int, set[str]], dict[int, list[str]]]:
    global_consts: dict[str, int] = {}
    for txt in sources.values():
        global_consts.update(extract_spell_constants(txt))
    pool_holders: dict[int, set[str]] = {}
    global_hook_pools: set[int] = set()
    prep_by_file_sid: dict[tuple[str, int], list[tuple[int, int]]] = {}
    file_consts: dict[str, dict[str, int]] = {}
    for fn, txt in sources.items():
        if not fn.endswith('.cpp'):
            continue
        consts = dict(global_consts)
        consts.update(extract_spell_constants(txt))
        file_consts[fn] = consts
        if re.search(r'\bspell_ascension_bloodmage_blood_trail\b', txt) and re.search(r'\bMaxBloodTrailPools\b', txt):
            sid = consts.get('SPELL_BLOOD_TRAIL', 804857)
            pool_holders.setdefault(sid, set()).add(fn)
            global_hook_pools.add(sid)
        for m in re.finditer(r'\bAscensionAreaPool::PreparePool\s*\(', txt):
            args = _split_call_args(txt, m.end() - 1)
            if len(args) < 3:
                continue
            token = args[2].strip()
            sid = int(token) if token.isdigit() else consts.get(token, 0)
            if sid:
                pool_holders.setdefault(sid, set()).add(fn)
                prep_by_file_sid.setdefault((fn, sid), []).append((m.start(), m.end()))
                if _inside_function_named(txt, m.start(), 'OnSpellBeforeEffects'):
                    global_hook_pools.add(sid)
    tracked_ids = set(pool_holders) if target_pool_ids is None else (set(pool_holders) | set(target_pool_ids))
    unguarded_casts: dict[int, list[str]] = {}
    cast_pat = re.compile(r'(?:->|\.|(?<![A-Za-z0-9_]))(?:Cast|CastSpell|CastCustomSpell|DoCast|DoCastAOE|DoCastVictim|DoCastSelf)\s*\(')
    for fn, txt in sources.items():
        if not fn.endswith('.cpp'):
            continue
        consts = file_consts.get(fn, global_consts)
        for m_cast in cast_pat.finditer(txt):
            args = _split_call_args(txt, m_cast.end() - 1)
            for arg in args:
                tok = arg.strip()
                if not tok:
                    continue
                cast_sid = int(tok) if tok.isdigit() else consts.get(tok, 0)
                if cast_sid in tracked_ids and cast_sid not in global_hook_pools:
                    if not _has_same_branch_prepare_pool(txt, m_cast.start(), prep_by_file_sid.get((fn, cast_sid), [])):
                        files = unguarded_casts.setdefault(cast_sid, [])
                        if fn not in files:
                            files.append(fn)
                    break
    return pool_holders, unguarded_casts


def extract_area_pool_holders(sources: dict[str, str]) -> dict[int, set[str]]:
    return analyze_area_pools(sources)[0]


def check_h3_area_pools(
    spells: dict[int, tuple],
    proc_rows: dict[int, dict],
    sources: dict[str, str],
    coa_ids: set[int],
    learnable_ids: set[int],
    first_rank_of: dict[int, int] | None = None,
) -> list[Finding]:
    findings: list[Finding] = []
    pool_ids = {
        tr
        for row in spells.values()
        for tr in (row[14], row[15], row[16])
        if tr in spells and PERSISTENT_AREA_AURA_EFFECT in (spells[tr][8], spells[tr][9], spells[tr][10])
    }
    pool_holders, unguarded_pool_casts = analyze_area_pools(sources, pool_ids)
    ranks = first_rank_of or {}

    for sid, row in sorted(spells.items()):
        sp = resolve_proc_row(proc_rows, ranks, sid)
        pf = int(sp['ProcFlags']) if (sp and sp.get('ProcFlags')) else row[5]
        if pf == 0:
            continue
        fam = row[18]
        if fam < 18 and sp is None and sid not in coa_ids:
            continue
        if learnable_ids and sid not in learnable_ids and sid not in coa_ids and sp is None:
            continue
        disabled_mask = int(sp.get('DisableEffectsMask', 0)) if sp is not None else 0
        for eff_idx, tr in enumerate((row[14], row[15], row[16])):
            if disabled_mask & (1 << eff_idx):
                continue
            tr_row = spells.get(tr)
            if not tr_row or PERSISTENT_AREA_AURA_EFFECT not in (tr_row[8], tr_row[9], tr_row[10]):
                continue
            if (tr in pool_holders and tr not in unguarded_pool_casts) or sid in LIVE_VERIFIED_ALLOWLIST:
                continue
            if fam < 18 and sid not in coa_ids:
                continue
            if tr in unguarded_pool_casts:
                sev = 'high' if (sp and (sp.get('Cooldown', 0) > 0 or sp.get('Chance', 100) < 50)) else 'critical'
                detail = f'Unguarded area pool cast for {tr_row[17]} ({tr}) in src/server/coa/{unguarded_pool_casts[tr][0]}'
                loc = f'src/server/coa/{unguarded_pool_casts[tr][0]}'
            elif sid in KNOWN_HIGH_FOLLOWUPS:
                sev = 'high'
                detail = KNOWN_HIGH_FOLLOWUPS[sid][1]
                loc = str(sp.get('_file', 'Spell.dbc')) if sp else 'Spell.dbc'
            else:
                sev = 'high' if (sp and (sp.get('Cooldown', 0) > 0 or sp.get('Chance', 100) < 50)) else 'critical'
                detail = f'Proc spell {sid} triggers persistent area pool {tr} without PreparePool cap'
                loc = str(sp.get('_file', 'Spell.dbc')) if sp else 'Spell.dbc'
            findings.append(Finding('H3', sev, sid, row[17], tr, tr_row[17], loc, detail))
    return findings


def _matching_close_brace(txt: str, open_pos: int, limit: int = 4000) -> int:
    depth = 0
    end = min(len(txt), open_pos + limit)
    for idx in range(open_pos, end):
        if txt[idx] == '{':
            depth += 1
        elif txt[idx] == '}':
            depth -= 1
            if depth == 0:
                return idx + 1
    return end


def _collect_capped_block_ids(
    txt: str, outer_start: int, outer_end: int, consts: dict[str, int], script_to_sids: dict[str, set[int]]
) -> set[int]:
    ids = {int(raw_id) for raw_id in re.findall(r'\b\d{4,7}\b', txt[outer_start:outer_end])}
    for tok in re.findall(r'\b[A-Za-z_]\w*\b', txt[outer_start:outer_end]):
        if tok in consts:
            ids.add(consts[tok])
    class_ctx = txt[max(0, outer_start - 1200):outer_start]
    for sname in re.findall(r'\bPrepare(?:Spell|Aura)Script\s*\(\s*(\w+)\s*\)', class_ctx):
        ids.update(script_to_sids.get(sname, ()))
    return ids


def _enclosing_cap_span(txt: str, start: int, max_levels: int, max_chars: int) -> tuple[int, int]:
    outer_start = start
    outer_end = start
    cur = start
    for _ in range(max_levels):
        brace = _enclosing_open_brace(txt, cur)
        if brace < 0:
            break
        close_pos = _matching_close_brace(txt, brace, limit=max_chars)
        hdr_start = _statement_delimiter_left(txt, brace - 1)
        if close_pos - hdr_start > max_chars:
            break
        outer_start, outer_end = hdr_start, close_pos
        cur = hdr_start
    return outer_start, outer_end


def extract_capped_summons(sources: dict[str, str], script_rows: dict[int, set[str]]) -> set[int]:
    global_consts: dict[str, int] = {}
    for txt in sources.values():
        global_consts.update(extract_spell_constants(txt))
    script_to_sids: dict[str, set[int]] = {}
    for sid, names in script_rows.items():
        abs_id = abs(sid)
        for name in names:
            script_to_sids.setdefault(name, set()).add(abs_id)

    cap_loop_pat = re.compile(
        r'\.size\(\)\s*(?:>=|>)\s*[A-Za-z0-9_]+|\+\s*[A-Za-z0-9_]+\s*<=\s*[A-Za-z_]\w*\.size\(\)'
    )
    capped: set[int] = set()
    for fn, txt in sources.items():
        if not fn.endswith('.cpp'):
            continue
        consts = dict(global_consts)
        consts.update(extract_spell_constants(txt))
        for m in re.finditer(r'\b(?:DespawnOrUnsummon|UnSummon)\s*\(', txt):
            outer_start, outer_end = _enclosing_cap_span(txt, m.start(), 4, 4000)
            if outer_end > outer_start and cap_loop_pat.search(txt[outer_start:outer_end]):
                capped.update(_collect_capped_block_ids(txt, outer_start, outer_end, consts, script_to_sids))
        for m_rej in re.finditer(r'\bif\s*\([^{};]*\.size\(\)\s*(?:>=|>)\s*[A-Za-z0-9_]+[^{};]*\)', txt):
            body_start = m_rej.end()
            while body_start < len(txt) and txt[body_start].isspace():
                body_start += 1
            if body_start >= len(txt):
                continue
            semi = txt.find(';', body_start)
            body_end = _matching_close_brace(txt, body_start, limit=1200) if txt[body_start] == '{' else (semi + 1 if semi != -1 else len(txt))
            rej_body = txt[body_start:body_end]
            if 'PreventDefaultEffect' not in rej_body and not re.search(r'\breturn\b', rej_body):
                continue
            outer_start, outer_end = _enclosing_cap_span(txt, m_rej.start(), 2, 3000)
            if outer_end <= outer_start:
                outer_start, outer_end = m_rej.start(), body_end
            capped.update(_collect_capped_block_ids(txt, outer_start, outer_end, consts, script_to_sids))
    return capped


def check_h4_summons(
    spells: dict[int, tuple],
    proc_rows: dict[int, dict],
    coa_ids: set[int],
    learnable_ids: set[int],
    sources: dict[str, str] | None = None,
    script_rows: dict[int, set[str]] | None = None,
    first_rank_of: dict[int, int] | None = None,
) -> list[Finding]:
    findings: list[Finding] = []
    seen: set[tuple[int, int]] = set()
    ranks = first_rank_of or {}
    capped_summons = extract_capped_summons(sources or {}, script_rows or {})
    for sid, row in sorted(spells.items()):
        sp = resolve_proc_row(proc_rows, ranks, sid)
        pf = int(sp['ProcFlags']) if (sp and sp.get('ProcFlags')) else row[5]
        if pf == 0:
            continue
        if learnable_ids and sid not in learnable_ids and sid not in coa_ids and sp is None:
            continue
        fam = row[18]
        disabled_mask = int(sp.get('DisableEffectsMask', 0)) if sp is not None else 0
        for eff_idx, tr in enumerate((row[14], row[15], row[16])):
            if disabled_mask & (1 << eff_idx):
                continue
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
            if sid in capped_summons or tr in capped_summons:
                continue
            if sid in KNOWN_HIGH_FOLLOWUPS:
                sev = 'high'
                detail = KNOWN_HIGH_FOLLOWUPS[sid][1]
            elif tr in KNOWN_HIGH_FOLLOWUPS:
                sev = 'high'
                detail = KNOWN_HIGH_FOLLOWUPS[tr][1]
            else:
                sev = 'critical'
                detail = f'Proc spell {sid} triggers summon {tr} without verified active summon cap'
            findings.append(Finding('H4', sev, sid, row[17], tr, tr_row[17], 'Spell.dbc', detail))
    for sid, cap_key in ((806536, 572853), (681425, 397771), (706247, 707434), (705075, 520588)):
        if sid in capped_summons or cap_key in capped_summons:
            continue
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
    first_rank_of: dict[int, int] | None = None,
) -> list[Finding]:
    findings: list[Finding] = []
    cleared_can, suppressed, event_guarded = collect_cpp_attr_overrides(sources)
    ranks = first_rank_of or {}

    edges: dict[int, list[int]] = {}
    for sid, row in spells.items():
        sp = resolve_proc_row(proc_rows, ranks, sid)
        pf = int(sp['ProcFlags']) if (sp and sp.get('ProcFlags')) else row[5]
        if pf == 0:
            continue
        if learnable_ids and sid not in learnable_ids and sid not in coa_ids and sp is None:
            continue
        disabled_mask = int(sp.get('DisableEffectsMask', 0)) if sp is not None else 0
        for eff_idx, (a, tr) in enumerate(((row[11], row[14]), (row[12], row[15]), (row[13], row[16]))):
            if (disabled_mask & (1 << eff_idx)) == 0 and a in PROC_AURA_TYPES and tr in spells:
                edges.setdefault(sid, []).append(tr)

    for sid, row in sorted(spells.items()):
        sp = resolve_proc_row(proc_rows, ranks, sid)
        pf = int(sp['ProcFlags']) if (sp and sp.get('ProcFlags')) else row[5]
        dbc_can = bool(row[2] & ATTR3_CAN_PROC_FROM_PROCS)
        sql_can = bool(sp and (int(sp.get('AttributesMask', 0)) & PROC_ATTR_TRIGGERED_CAN_PROC))
        can_from_procs = (dbc_can and sid not in cleared_can) or sql_can
        audit_cleared_payloads = sid in cleared_can and dbc_can
        cd = int(sp['Cooldown']) if sp is not None else 0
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
        sp_scripts = resolve_scripts(script_rows, ranks, sid)
        has_cpp_event_script = sid in event_guarded or any(
            s == 'spell_ascension_mystic_enchant_proc'
            or (s.startswith('aura_ascension_') and (s.endswith('_event') or s.endswith('_lifecycle')))
            for s in sp_scripts
        )
        disabled_mask = int(sp.get('DisableEffectsMask', 0)) if sp is not None else 0
        for eff_idx, (a, tr) in enumerate(((row[11], row[14]), (row[12], row[15]), (row[13], row[16]))):
            if (disabled_mask & (1 << eff_idx)) or a not in PROC_AURA_TYPES or tr not in spells:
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
    blocks_92087 = extract_all_case_blocks(felsworn_events, '92087')
    gate_timers: set[str] = set()
    sched_timers: set[str] = set()
    for blk in blocks_92087:
        for m in re.finditer(r'\b(?:HasTimeUntilEvent|HasSpellCooldown)\s*\(\s*([A-Za-z_]\w*)\s*\)', blk):
            span = _if_controlled_span(blk, m.start())
            stmt_prefix = re.split(r'[;{}]', blk[:m.start()])[-1]
            if (span is not None and re.search(r'\breturn\b', blk[span[0]:span[1]])) or re.search(r'\breturn\b', stmt_prefix):
                gate_timers.add(m.group(1))
        if '800598' in blk:
            sched_timers.update(re.findall(r'\b(?:ScheduleEvent|AddCooldown)\s*\(\s*([A-Za-z_]\w*)\b', blk))
    if 800598 not in suppressed or not (gate_timers & sched_timers):
        if 92087 in spells and 800598 in spells:
            findings.append(Finding(
                'H7', 'high', 92087, spells[92087][17], 800598, spells[800598][17],
                'src/server/coa/AscensionFelswornEvents.cpp',
                KNOWN_HIGH_FOLLOWUPS[92087][1],
            ))

    venom = sources.get('AscensionVenomancerEvents.cpp', '')
    block_804963 = extract_contract_block(venom, '804963')
    has_self_guard = bool(re.search(
        r'\b(?:event\.GetActor\(\)|actor)\s*!=\s*(?:player|GetTarget\(\))'
        r'|\b(?:player|GetTarget\(\))\s*!=\s*(?:event\.GetActor\(\)|actor)\b',
        block_804963,
    ))
    if block_804963 and not has_self_guard:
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
    proc_rows, script_rows, first_rank_of = replay_all_tables(root)
    proc_guard_scripts = extract_proc_guard_scripts(root, sources)
    spells = load_dbc_spells(dbc_dir)
    absorb_spells = {sid for sid, r in spells.items() if any(a in ABSORB_AURA_TYPES for a in (r[11], r[12], r[13]))}
    coa_ids = collect_coa_relevant_ids(sources)
    learnable_ids = load_learnable_ids(dbc_dir, sources)

    findings: list[Finding] = []
    findings.extend(check_h5_source(sources, absorb_spells))
    findings.extend(check_critical_guards(sources))
    findings.extend(check_sql_broad_procs(proc_rows, script_rows, proc_guard_scripts, first_rank_of))
    findings.extend(check_h1_h2_dbc(spells, proc_rows, script_rows, sources, coa_ids, learnable_ids, first_rank_of))
    findings.extend(check_h3_area_pools(spells, proc_rows, sources, coa_ids, learnable_ids, first_rank_of))
    findings.extend(check_h4_summons(spells, proc_rows, coa_ids, learnable_ids, sources, script_rows, first_rank_of))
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
