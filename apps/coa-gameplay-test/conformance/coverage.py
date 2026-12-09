from dataclasses import dataclass, field
import json
from pathlib import Path
import re

from behaviours import (BEHAVIOUR_ABSORB_PIERCE_RATIO, BEHAVIOUR_AGGRO_REDIRECT, BEHAVIOUR_AMOUNT_DELTA,
                        BEHAVIOUR_AURA_GRANT, BEHAVIOUR_CAST_APPLIES_AURA, BEHAVIOUR_CAST_COMBAT,
                        BEHAVIOUR_CAST_CONDITION, BEHAVIOUR_CAST_GATE, BEHAVIOUR_CHARGE_RECHARGE, BEHAVIOUR_COUNT,
                        BEHAVIOUR_CRIT_GUARANTEE, BEHAVIOUR_CRIT_MAGNITUDE, BEHAVIOUR_DURATION,
                        BEHAVIOUR_DURATION_RATIO, BEHAVIOUR_DURATION_REFRESH, BEHAVIOUR_EXCLUSIVITY,
                        BEHAVIOUR_FIXED_COUNT, BEHAVIOUR_GROUP_STACK_CAP, BEHAVIOUR_HEAL_BLOCK, BEHAVIOUR_HIT_RATIO,
                        BEHAVIOUR_IMMUNITY, BEHAVIOUR_INTERNAL_COOLDOWN, BEHAVIOUR_INTERNAL_COOLDOWN_GATE,
                        BEHAVIOUR_METRIC_DELTA, BEHAVIOUR_METRIC_RATIO_DELTA, BEHAVIOUR_MOUNT_GRANT,
                        BEHAVIOUR_OATH_CONSUMPTION, BEHAVIOUR_OATH_CONSUMPTION_REMOVAL, BEHAVIOUR_PARTY_STAT_RATIO,
                        BEHAVIOUR_RATIO, BEHAVIOUR_SINGLE_TARGET, BEHAVIOUR_THREAT_SLOPE, BEHAVIOUR_TRIGGER,
                        BEHAVIOUR_EVENT_DELAY, BEHAVIOUR_PROC_RESET, BEHAVIOUR_TAKEN_HIT,
                        BEHAVIOUR_THREAT_REDIRECT, BEHAVIOUR_DISPEL_COUNT, BEHAVIOUR_TAKEN_OUTCOME,
                        BEHAVIOUR_CRIT_RATE, BEHAVIOUR_AMOUNT_MATCH, BEHAVIOUR_SOURCE_STACK, BEHAVIOUR_FALL_DAMAGE,
                        CONDITION_CONTRAST, LEARNED_CONTRAST, OWN_CAST_CONTRAST)
from behaviours import BEHAVIOUR_CHECKS as PROSE_BEHAVIOUR_CHECKS
from compare import (BONUS_DATA, CONFORMANT, CONTRAST, DATA_ONLY, HIT_CHECKS, LINKED_VERDICT_REFERENCE, NOT_MEASURED,
                     PASSIVE_METRIC, STACKED_SAME, STATUSES, Verdict, read_verdicts)
from expiry import BEHAVIOUR_EXPIRY
from hits import NEVER_CAST, NO_HIT_EFFECT, UNMODELLED
from kinds import kind_modules, kind_rows
from metric_delta_options import option_rows
from metric_delta_options.use_time_contrast import (COST_METRIC as USE_TIME_COST, METRICS as USE_TIME_METRICS,
                                                    NAME as USE_TIME_CONTRAST, PLAIN_COST as USE_TIME_PLAIN_COST)
from passives import PASSIVE_DELTA, POWER_NAMES, RATING_NAMES
from procs import DELTA_CHECK, PROC_CHECK, PROC_ENERGIZE_CHECK
from profile import DbcSetMismatch, require_server_sha
from streamed import same_figures, streamed_texts
from stack import STACK_DPS, STACK_SOURCE, TALENT_DELTA
from triggers import (COOLDOWN_CHECK, COOLDOWN_GATE_CHECK, DURATION_CHECK, GATE_ABSENCE_CHECK, MAGNITUDE_CHECK,
                      SELF_TRIGGER_CHECK, TRIGGER_CHECK)
from values import CHECKS as VALUE_CHECKS, GAP_CLOSER_DISTANCE

COVERAGE_FILE = 'coverage.md'
JUDGED = frozenset({'ok', 'tolerated', 'alert'})
CHARACTER_CHECKS = frozenset({'known_aura'})
BEHAVIOUR_CHECKS = frozenset({PASSIVE_DELTA, PROC_CHECK, TRIGGER_CHECK, BEHAVIOUR_EXPIRY, *PROSE_BEHAVIOUR_CHECKS})
HIT_CHECK = 'hit_mean'
SPELL_KINDS = ('value', 'hit', 'passive')
PASSIVE_KIND = 'passive'
PLACEHOLDER_RULE = UNMODELLED + NEVER_CAST
NO_HIT_EFFECT_RULE = UNMODELLED + NO_HIT_EFFECT
KEY_SEPARATORS = re.compile(r'[^a-z0-9]+')


@dataclass(frozen=True)
class Coverage:
    statuses: dict[str, int]
    judged_spells: int
    spells: int
    passives_with_behaviour: int
    passives: int
    actives_with_hit: int
    actives: int
    actives_with_effect: int


@dataclass(frozen=True)
class SpellSets:
    spells: frozenset[int]
    passives: frozenset[int]
    judged: frozenset[int]
    behaviour: frozenset[int]
    hit: frozenset[int]
    hittable: frozenset[int]
    placeholders: int


def is_placeholder(verdict: Verdict) -> bool:
    return verdict.label.endswith(f' {HIT_CHECK}') and verdict.explanation == PLACEHOLDER_RULE


def scenario_kind(class_name: str, scenario: str) -> str | None:
    prefix = KEY_SEPARATORS.sub('-', f'conformance-{class_name}'.lower()).strip('-') + '-'
    if not scenario.startswith(prefix):
        return None
    return scenario[len(prefix):].split('-', 1)[0]


def spell_sets(header: dict, verdicts: list[Verdict]) -> SpellSets:
    placeholders = [verdict for verdict in verdicts if is_placeholder(verdict)]
    own = [verdict for verdict in verdicts if verdict.check not in CHARACTER_CHECKS and not is_placeholder(verdict)]
    kinds = [(scenario_kind(header['class_name'], verdict.scenario), verdict) for verdict in own]
    spells = {verdict.spell_id for kind, verdict in kinds if kind in SPELL_KINDS}
    spells |= {verdict.spell_id for verdict in placeholders}
    passives = {verdict.spell_id for kind, verdict in kinds if kind == PASSIVE_KIND}
    passives |= {verdict.spell_id for verdict in placeholders}
    judged = {verdict.spell_id for verdict in own if verdict.status in JUDGED} & spells
    behaviour = {verdict.spell_id for verdict in own
                 if verdict.status in JUDGED and verdict.check in BEHAVIOUR_CHECKS} & passives
    hit = {verdict.spell_id for verdict in own if verdict.status in JUDGED and verdict.check == HIT_CHECK}
    actives = spells - passives
    hittable = {verdict.spell_id for verdict in own
               if verdict.check == HIT_CHECK and verdict.spell_id in actives
               and not verdict.explanation.startswith(NO_HIT_EFFECT_RULE)}
    return SpellSets(frozenset(spells), frozenset(passives), frozenset(judged), frozenset(behaviour),
                     frozenset(hit & actives), frozenset(hittable), len(placeholders))


def coverage(header: dict, verdicts: list[Verdict]) -> Coverage:
    sets = spell_sets(header, verdicts)
    counted = [verdict for verdict in verdicts if not is_placeholder(verdict)]
    statuses = {status: sum(verdict.status == status for verdict in counted) for status in STATUSES}
    return Coverage(statuses, len(sets.judged), len(sets.spells), len(sets.behaviour), len(sets.passives),
                    len(sets.hit), len(sets.spells - sets.passives), len(sets.hittable))


def share(part: int, whole: int) -> str:
    return f'{part} of {whole} ({part / whole * 100:.1f}%)' if whole else f'{part} of 0'


def signed(value: int) -> str:
    return f'{value:+d}'


def spell_list(spells: frozenset[int]) -> str:
    return ', '.join(map(str, sorted(spells))) or 'None.'


def coverage_lines(before_dir: Path, after_dir: Path, headers: tuple[dict, dict], results: tuple[Coverage, Coverage],
                   sets: tuple[SpellSets, SpellSets]) -> list[str]:
    before, after = results
    rows = [('spells judged', before.judged_spells, before.spells, after.judged_spells, after.spells),
            ('passives with a behaviour check', before.passives_with_behaviour, before.passives,
             after.passives_with_behaviour, after.passives),
            ('actives with a hit model', before.actives_with_hit, before.actives, after.actives_with_hit,
             after.actives),
            ('actives with a hit model (of those with an effect)', before.actives_with_hit,
             before.actives_with_effect, after.actives_with_hit, after.actives_with_effect)]
    lines = [f'# Conformance coverage: {headers[1]["class_name"]} (class {headers[1]["class_id"]})', '',
             f'- Before: `{before_dir}` (manifest `{headers[0].get("manifest", "")}`)',
             f'- After: `{after_dir}` (manifest `{headers[1].get("manifest", "")}`)',
             f'- Left out: {sets[0].placeholders} phase-1 placeholders before and {sets[1].placeholders} after '
             f'(`{HIT_CHECK}` verdicts with the rule `{PLACEHOLDER_RULE}`).',
             '- Class spells: spell ids with a verdict in a value, hit or passive scenario; passives: the spells of a '
             'passive scenario or of a placeholder; actives: the other class spells.',
             f'- Judged: at least one `ok` or `alert` verdict, `{"`, `".join(sorted(CHARACTER_CHECKS))}` left out. '
             f'Behaviour check: a judged `{"`, `".join(sorted(BEHAVIOUR_CHECKS))}` verdict of the passive. Hit model: '
             f'a judged `{HIT_CHECK}` verdict of the active.',
             '', '## Coverage', '', '| | before | after | difference |', '|---|---|---|---|']
    lines += [f'| {name} | {share(part, whole)} | {share(new_part, new_whole)} | {signed(new_part - part)} |'
              for name, part, whole, new_part, new_whole in rows]
    lines += ['', '## Verdicts per status', '', '| | before | after | difference |', '|---|---|---|---|']
    lines += [f'| {status} | {before.statuses[status]} | {after.statuses[status]} | '
              f'{signed(after.statuses[status] - before.statuses[status])} |' for status in STATUSES]
    lines += [f'| total | {sum(before.statuses.values())} | {sum(after.statuses.values())} | '
              f'{signed(sum(after.statuses.values()) - sum(before.statuses.values()))} |']
    lines += ['', '## Spells judged before, not after', '', spell_list(sets[0].judged - sets[1].judged),
              '', '## Spells judged after, not before', '', spell_list(sets[1].judged - sets[0].judged),
              '', '## Class spells on one side only', '',
              f'- Before only: {spell_list(sets[0].spells - sets[1].spells)}',
              f'- After only: {spell_list(sets[1].spells - sets[0].spells)}']
    return lines + ['']


ORDINAL_SUFFIX = re.compile(r' #\d+$')


def load_clauses(path: Path) -> list[dict]:
    return json.loads(Path(path).read_text(encoding='utf-8'))


def resolved_labels(label: str, statuses: dict[str, str]) -> list[str]:
    if label in statuses:
        return [label]
    if ORDINAL_SUFFIX.search(label):
        return []
    prefix = f'{label} #'
    return sorted(candidate for candidate in statuses
                 if candidate.startswith(prefix) and candidate[len(prefix):].isdigit())


DECLARED_CLAIMS = 'claims'
CLAIM_WORDS = 'claim'
CLAIM_STATE_PROMISE = 'state_promise'
CLAIM_STATE_PROMISES = {'casting': r'channel\w*'}
MIN_DECLARED_CLAIMS = 2


def clause_claims(clause: dict) -> list[dict]:
    if DECLARED_CLAIMS in clause:
        return [{CLAIM_WORDS: claim[CLAIM_WORDS], 'labels': list(claim.get('labels') or []),
                 **({CLAIM_STATE_PROMISE: claim[CLAIM_STATE_PROMISE]} if CLAIM_STATE_PROMISE in claim else {})}
                for claim in clause[DECLARED_CLAIMS]]
    words = clause.get(CLAIM_WORDS, clause.get('clause', ''))
    return [{CLAIM_WORDS: words, 'labels': list(clause.get('labels') or [])}]


EFFECTIVENESS_OF = 'effectiveness_of'
EFFECTIVENESS_WORDS = re.compile(r'\beffectiveness of\b', re.IGNORECASE)
FORMULA_TOKEN = re.compile(r'\$\{[^}]*\}')
TOOLTIP_TOKEN = re.compile(r'\$(?:/\d+;)?(\d*)([A-Za-z])(\d*)')
UNSTATED_PROPERTY_TOKENS = frozenset('dar')
LITERAL_NUMBER = re.compile(r'\b\d+(?:\.\d+)?\b')
EXTENSION_ROW = re.compile(r'\A@ext:.*:ext@\Z', re.DOTALL)


def stated_values(text: str) -> set[str]:
    formulas = set(FORMULA_TOKEN.findall(text))
    rest = FORMULA_TOKEN.sub(' ', text)
    tokens = {f'${spell}{letter.lower()}{index}' for spell, letter, index in TOOLTIP_TOKEN.findall(rest)
              if letter.lower() not in UNSTATED_PROPERTY_TOKENS}
    return formulas | tokens | set(LITERAL_NUMBER.findall(TOOLTIP_TOKEN.sub(' ', rest)))


def states_value(text: str) -> bool:
    return bool(stated_values(text))


def require_effectiveness_subjects(clauses: list[dict]):
    for clause in clauses:
        if EFFECTIVENESS_OF not in clause:
            continue
        where = f"spell {clause.get('spell')}: {clause.get('clause')!r}"
        if clause.get('kind') != 'claim' or DECLARED_CLAIMS in clause:
            raise EvidenceError(f'{where} names an effectiveness subject but is not a claim entry with its own '
                                f'labels')
        named = clause[EFFECTIVENESS_OF]
        if not isinstance(named, int) or isinstance(named, bool):
            raise EvidenceError(f'{where} names the effectiveness subject {named!r}; it is the spell id of the buff '
                                f'the clause names')
        if not EFFECTIVENESS_WORDS.search(clause.get('clause', '')):
            raise EvidenceError(f'{where} names an effectiveness subject but does not increase "the effectiveness '
                                f'of" a buff')


PROMISE_OF = 'promise_of'


def require_promise_sources(clauses: list[dict]):
    for index, clause in enumerate(clauses):
        if PROMISE_OF not in clause:
            continue
        where = f"spell {clause.get('spell')}: {clause.get('clause')!r}"
        named = clause[PROMISE_OF]
        if clause.get('kind') != 'claim' or not isinstance(named, str):
            raise EvidenceError(f'{where} names a promise source but is not a claim entry naming a clause text')
        if not any(other.get('spell') == clause.get('spell') and other.get('clause') == named
                   for other in clauses[:index]):
            raise EvidenceError(f'{where} names the promise source {named!r}, which is no earlier clause of the '
                                f'same spell')


def promise_words(clause: dict) -> str:
    return clause.get(PROMISE_OF, '')


def require_claim_state_promises(clauses: list[dict]):
    for clause in clauses:
        where = f"spell {clause.get('spell')}: {clause.get('clause')!r}"
        if CLAIM_STATE_PROMISE in clause:
            raise EvidenceError(f'{where} names a {CLAIM_STATE_PROMISE} on the clause; it belongs to a declared claim')
        for claim in clause.get(DECLARED_CLAIMS) or []:
            if CLAIM_STATE_PROMISE not in claim:
                continue
            metric = claim[CLAIM_STATE_PROMISE]
            if metric not in CLAIM_STATE_PROMISES:
                raise EvidenceError(f'{where} claim {claim.get(CLAIM_WORDS)!r} names the {CLAIM_STATE_PROMISE} '
                                    f'{metric!r}; only {sorted(CLAIM_STATE_PROMISES)} take a claim-scoped promise')
            if re.search(rf'\b(?:{CLAIM_STATE_PROMISES[metric]})\b', claim.get(CLAIM_WORDS, ''),
                         re.IGNORECASE) is None:
                raise EvidenceError(f'{where} claim {claim.get(CLAIM_WORDS)!r} names the {CLAIM_STATE_PROMISE} '
                                    f'{metric!r} but its own words do not say {CLAIM_STATE_PROMISES[metric]!r}')


def claim_state_promises(claim: dict) -> dict[str, str] | None:
    metric = claim.get(CLAIM_STATE_PROMISE)
    if metric is None:
        return None
    promises = state_promises()
    return {**promises, metric: f'{promises[metric]}|{CLAIM_STATE_PROMISES[metric]}'}


def subject_claims(clause: dict, clauses: list[dict]) -> list[dict]:
    found = clause_claims(clause)
    named = clause.get(EFFECTIVENESS_OF)
    if named is None:
        return found
    entries = [other['clause'] for other in clauses
               if other.get('spell') == named and not EXTENSION_ROW.match(other['clause'])]
    if len(set().union(*map(stated_values, entries))) != 1:
        return found
    stated = ' '.join(text for text in entries if states_value(text))
    return [{**claim, CLAIM_WORDS: f'{claim[CLAIM_WORDS]} ({stated})'} for claim in found]


def clause_labels(clause: dict) -> list[str]:
    return [label for claim in clause_claims(clause) for label in claim['labels']]


def require_claims(clauses: list[dict]):
    for clause in clauses:
        if DECLARED_CLAIMS not in clause:
            continue
        where = f"spell {clause.get('spell')}: {clause.get('clause')!r}"
        claims = clause[DECLARED_CLAIMS]
        if clause.get('kind') != 'claim':
            raise EvidenceError(f'{where} declares claims but is not a claim entry')
        if clause.get('labels'):
            raise EvidenceError(f'{where} declares claims and also clause labels; the labels belong to its claims')
        if not isinstance(claims, list) or len(claims) < MIN_DECLARED_CLAIMS:
            raise EvidenceError(f'{where} declares {claims!r}; declared claims are a list of at least '
                                f'{MIN_DECLARED_CLAIMS}, otherwise the clause labels are its one claim')
        for claim in claims:
            if not isinstance(claim, dict) or not isinstance(claim.get(CLAIM_WORDS), str) \
                    or not isinstance(claim.get('labels'), list):
                raise EvidenceError(f'{where} declares {claim!r}; a claim is {{"claim": <words>, "labels": [...]}}')


TOOL_GAP = 'tool_gap'
TOOL_GAP_ACCEPTED = 'accepted'
TOOL_GAP_PENDING = 'pending'
MIN_TOOL_GAP_AGENTS = 2


def text_field(value) -> bool:
    return isinstance(value, str) and bool(value.strip())


def require_attempts(clause: dict, field_name: str, what: str):
    where = f"spell {clause.get('spell')}: {clause.get('clause')!r}"
    declared = clause[field_name]
    if clause.get('kind') != 'claim':
        raise EvidenceError(f'{where} declares {what} but is not a claim entry')
    if not isinstance(declared, dict) or not text_field(declared.get('reason')) \
            or not isinstance(declared.get('attempts'), list):
        raise EvidenceError(f'{where} declares {declared!r}; {what} is {{"reason": <text>, "attempts": [...]}}')
    if not declared['attempts']:
        raise EvidenceError(f'{where} declares {what} with no attempt')
    for attempt in declared['attempts']:
        if not isinstance(attempt, dict) or not text_field(attempt.get('agent')) \
                or not text_field(attempt.get('report')):
            raise EvidenceError(f'{where} declares the attempt {attempt!r}; an attempt is '
                                f'{{"agent": <who tried>, "report": <where it is written>}}')
    return where, declared


def attempting_agents(declared: dict) -> set[str]:
    return {attempt['agent'].strip() for attempt in declared['attempts']}


def require_tool_gaps(clauses: list[dict]):
    for clause in clauses:
        if TOOL_GAP not in clause:
            continue
        where, gap = require_attempts(clause, TOOL_GAP, 'a tool gap')
        acceptance = gap.get('owner_acceptance')
        if acceptance is not None and (not isinstance(acceptance, dict) or not text_field(acceptance.get('ruling'))):
            raise EvidenceError(f'{where} declares the owner acceptance {acceptance!r}; it is '
                                f'{{"ruling": <the ruling that accepts the gap>}}')


def tool_gap_state(clause: dict) -> str | None:
    gap = clause.get(TOOL_GAP)
    if gap is None:
        return None
    if gap.get('owner_acceptance') or len(attempting_agents(gap)) >= MIN_TOOL_GAP_AGENTS:
        return TOOL_GAP_ACCEPTED
    return TOOL_GAP_PENDING


NO_BEHAVIOUR_ROUTE = 'no_behaviour_route'
NO_ROUTE_TERMINAL = 'terminal'
NO_ROUTE_PENDING = 'pending'
NO_ROUTE_NOT_DATA = 'not_data'
MIN_NO_ROUTE_AGENTS = 2


def require_no_routes(clauses: list[dict]):
    for clause in clauses:
        if NO_BEHAVIOUR_ROUTE not in clause:
            continue
        where, _ = require_attempts(clause, NO_BEHAVIOUR_ROUTE, 'no behaviour route')
        if TOOL_GAP in clause:
            raise EvidenceError(f'{where} declares both a tool gap and no behaviour route; a tool gap is for an '
                                f'unproven clause, no behaviour route for a data conformant one')


def no_route_state(clause: dict, evidence: str) -> str:
    if evidence != DATA:
        return NO_ROUTE_NOT_DATA
    if len(attempting_agents(clause[NO_BEHAVIOUR_ROUTE])) >= MIN_NO_ROUTE_AGENTS:
        return NO_ROUTE_TERMINAL
    return NO_ROUTE_PENDING


def clause_proven(labels: list[str], statuses: dict[str, str]) -> bool:
    if not labels:
        return False
    for label in labels:
        matches = resolved_labels(label, statuses)
        if not matches or any(statuses.get(match) not in CONFORMANT for match in matches):
            return False
    return True


DATA = 'data'
BEHAVIOUR = 'behaviour'
UNPROVEN = 'unproven'
BY_METRIC = 'metric'
LINKED = 'linked'
EVENT = 'event'
READBACK = 'readback'
STATE = 'state'
EVIDENCE = {
    **{check: DATA for check in VALUE_CHECKS},
    'hit_mean': BEHAVIOUR, 'melee_mean': BEHAVIOUR, 'periodic_total': BEHAVIOUR, 'unmodelled': LINKED,
    PASSIVE_DELTA: BY_METRIC, PROC_CHECK: BEHAVIOUR, PROC_ENERGIZE_CHECK: BEHAVIOUR, DELTA_CHECK: BEHAVIOUR,
    TRIGGER_CHECK: BEHAVIOUR, COOLDOWN_GATE_CHECK: BEHAVIOUR,
    COOLDOWN_CHECK: DATA, DURATION_CHECK: DATA, MAGNITUDE_CHECK: BEHAVIOUR,
    SELF_TRIGGER_CHECK: BEHAVIOUR, GATE_ABSENCE_CHECK: BEHAVIOUR,
    STACK_DPS: BEHAVIOUR, STACK_SOURCE: BEHAVIOUR, TALENT_DELTA: BEHAVIOUR,
    BEHAVIOUR_COUNT: BEHAVIOUR, BEHAVIOUR_RATIO: BY_METRIC, BEHAVIOUR_DURATION: DATA, BEHAVIOUR_DURATION_RATIO: DATA,
    BEHAVIOUR_TRIGGER: BEHAVIOUR, BEHAVIOUR_METRIC_DELTA: BY_METRIC, BEHAVIOUR_DURATION_REFRESH: DATA,
    BEHAVIOUR_AMOUNT_DELTA: DATA, BEHAVIOUR_CRIT_GUARANTEE: BEHAVIOUR, BEHAVIOUR_AURA_GRANT: BEHAVIOUR,
    BEHAVIOUR_OATH_CONSUMPTION: BY_METRIC, BEHAVIOUR_OATH_CONSUMPTION_REMOVAL: BEHAVIOUR,
    BEHAVIOUR_INTERNAL_COOLDOWN_GATE: BEHAVIOUR, BEHAVIOUR_EXCLUSIVITY: BEHAVIOUR,
    BEHAVIOUR_GROUP_STACK_CAP: BY_METRIC, BEHAVIOUR_SINGLE_TARGET: BEHAVIOUR, BEHAVIOUR_CRIT_MAGNITUDE: BY_METRIC,
    BEHAVIOUR_CHARGE_RECHARGE: BEHAVIOUR, BEHAVIOUR_FIXED_COUNT: BEHAVIOUR, BEHAVIOUR_PARTY_STAT_RATIO: BY_METRIC,
    BEHAVIOUR_CAST_GATE: BEHAVIOUR, BEHAVIOUR_CAST_CONDITION: BEHAVIOUR, BEHAVIOUR_MOUNT_GRANT: BEHAVIOUR,
    BEHAVIOUR_INTERNAL_COOLDOWN: BEHAVIOUR, BEHAVIOUR_CAST_COMBAT: BEHAVIOUR, BEHAVIOUR_AGGRO_REDIRECT: BEHAVIOUR,
    BEHAVIOUR_HEAL_BLOCK: BEHAVIOUR, BEHAVIOUR_CAST_APPLIES_AURA: DATA, BEHAVIOUR_METRIC_RATIO_DELTA: BEHAVIOUR,
    BEHAVIOUR_ABSORB_PIERCE_RATIO: BEHAVIOUR, GAP_CLOSER_DISTANCE: BEHAVIOUR, BEHAVIOUR_HIT_RATIO: BY_METRIC,
    BEHAVIOUR_EXPIRY: BEHAVIOUR, BEHAVIOUR_IMMUNITY: BEHAVIOUR, BEHAVIOUR_THREAT_SLOPE: BEHAVIOUR,
    BEHAVIOUR_EVENT_DELAY: BEHAVIOUR,
    BEHAVIOUR_PROC_RESET: BEHAVIOUR, BEHAVIOUR_TAKEN_HIT: BEHAVIOUR, BEHAVIOUR_THREAT_REDIRECT: BEHAVIOUR,
    BEHAVIOUR_DISPEL_COUNT: BEHAVIOUR, BEHAVIOUR_TAKEN_OUTCOME: BEHAVIOUR, BEHAVIOUR_CRIT_RATE: BEHAVIOUR,
    BEHAVIOUR_AMOUNT_MATCH: BEHAVIOUR, BEHAVIOUR_SOURCE_STACK: BEHAVIOUR, BEHAVIOUR_FALL_DAMAGE: BEHAVIOUR,
}
METRIC_EVIDENCE = {
    **dict.fromkeys(('aura', 'aura_stacks', 'aura_apply_count', 'spell_cast_count', 'spell_damage_count',
                     'spell_damage_total', 'spell_heal_count', 'spell_heal_total',
                     'spell_effective_heal_total', 'spell_energize_count', 'spell_energize_total', 'spell_proc_count',
                     'melee_attack_count', 'melee_damage_count', 'melee_damage_total',
                     'melee_attacks_taken', 'melee_attack_taken_last_ms', 'owned_creature_count',
                     'owned_creature_damage_count',
                     'owned_creature_damage_total', 'owned_creature_heal_count', 'owned_creature_heal_total',
                     'cast_failure', 'timeline_count', 'timeline_first_ms', 'timeline_interval_min_ms',
                     'timeline_interval_max_ms', 'timeline_interval_median_ms', 'event_first_ms',
                     'event_interval_min_ms', 'event_interval_max_ms', 'event_interval_median_ms', 'water_walk',
                     'spell_absorb_total', 'spell_damage_with_resist_total', 'spell_log_count',
                     'spell_heal_absorb_total',
                     'nearby_creature_at_client', 'spell_go_count',
                     'pet_melee_crits', 'pet_melee_plain_count', 'pet_melee_hits',
                     'pet_melee_blocked', 'health', 'owned_creature_avoided_count', 'owned_creature_attack_count',
                     'owned_creature_health', 'server_packets', 'server_packet_u32', 'server_packet_float',
                     'owned_creature_spell_cast_count', 'owned_creature_summon_count', 'summon_pending',
                     'spell_cooldown_modify_count', 'spell_damage_min', 'spell_damage_max', 'spell_heal_min',
                     'spell_heal_max', 'client_cooldown_clears'),
                    EVENT),
    **dict.fromkeys(('spell_modifier', 'spell_power_cost', 'spell_effect_value', 'spell_max_stacks',
                     'spell_cast_time_ms', 'spell_duration_ms', 'spell_effect_radius', 'spell_max_range',
                     'aura_amount', 'aura_duration_ms', 'aura_amplitude_ms', 'pet_aura_amplitude_ms', 'aura_charges',
                     'aura_crit_chance',
                     'cooldown_ms',
                     'spell_charges',
                     'spell_cooldown_packet_ms',
                     'spell_damage_done', 'spell_healing_done', 'spell_healing_taken', 'spell_critical_damage',
                     'spell_done_crit_chance', 'spell_taken_crit_chance', 'spell_hit_bonus_taken',
                     'melee_damage_done', 'aoe_damage_taken',
                     'script_spell_damage_taken', 'spell_damage_taken', 'melee_damage_taken',
                     'script_heal_received', 'item_armor_by_subclass', 'spell_effect_immune', 'spell_immune',
                     'owned_aura', 'owned_creature_aura_max_duration_ms', 'armor_reduced_damage',
                     'script_melee_damage_dealt', 'spell_done_crit_chance_scripted', 'critical_block_chance',
                     'dynamic_object_radius', 'dynamic_object_size'),
                    READBACK),
    **dict.fromkeys(('stat', 'stat_exact', 'armor', 'combat_rating', 'melee_hit_chance', 'spell_hit_chance',
                     'unit_flag_set',
                     'expertise', 'spell_power', 'attack_power', 'ranged_attack_power', 'max_health', 'max_power',
                     'power', 'run_speed_rate', 'attack_time_ms', 'parry_chance', 'dodge_chance', 'block_chance',
                     'melee_crit_chance', 'melee_crit_chance_refreshed', 'ranged_taken_crit_chance', 'spell_crit_chance',
                     'weapon_damage_min', 'resistance', 'mana_regen', 'moving', 'threat', 'owned_creature_max_health',
                     'owned_creature_attack_time_ms', 'owned_creature_crit_chance', 'owned_creature_armor',
                     'owned_creature_run_speed_rate', 'owned_creature_attack_power', 'owned_creature_spell_power',
                     'owned_creature_resistance', 'owned_creature_melee_hit_chance', 'owned_creature_cast_speed',
                     'owned_creature_threat', 'owned_creature_power',
                     'owned_creature_threat_multiplier', 'melee_crit_chance_against', 'threat_multiplier',
                     'cast_speed_multiplier', 'display_id', 'threat_per_damage',
                     'owned_creature_spell_crit_chance', 'owned_creature_school_spell_crit_chance',
                     'owned_creature_spell_hit_chance', 'alive', 'can_attack',
                     'owned_creature_react_state', 'nearest_creature_distance', 'casting',
                     'item_count', 'track_creature_type', 'owned_creature_stat', 'owned_creature_display',
                     'distance_2d', 'point_distance_2d', 'can_detect', 'temporary_spell_replacement',
                     'owned_creature_remaining_ms', 'block_value', 'school_prohibited', 'object_scale', 'rooted',
                     'distracted',
                     'carried_aura_count', 'unit_scale', 'melee_crit_taken_chance', 'display_of_creature',
                     'loot_count', 'forced_forward', 'stunned', 'dynamic_object_count'), STATE),
    'enemy_player_aura_duration_ms': READBACK,
    'map_id': READBACK,
    **dict.fromkeys(('healing_power', 'swim_speed_rate', 'skill_bonus', 'mana_regen_interrupted',
                     'position_y', 'position_z', 'viewpoint_entry', 'stealth_detection', 'reputation_gain',
                     'pet_entry', 'pet_health', 'reaction_to', 'creature_type', 'charm_entry', 'controls_self',
                     'honor_points'), STATE),
    'combat_rating_bonus': STATE,
}
CRIT_WORDS = r'critical strike chance|chance to critically'
SPELL_CRIT_WORDS = rf'{CRIT_WORDS}|critically str(?:ike|uck)|critical chance'
RATING_WORDS = '|'.join(['rating', *sorted({re.escape(name) for name in RATING_NAMES.values()})])
POWER_WORDS = '|'.join(sorted(re.escape(name) for name in POWER_NAMES.values()))
STATE_PROMISES = {
    'stat': r'strength|agility|stamina|intellect|spirit|(?:total|all) stats',
    'stat_exact': r'strength|agility|stamina|intellect|spirit|(?:total|all) stats',
    'armor': r'armou?r', 'combat_rating': RATING_WORDS, 'melee_hit_chance': r'hit chance|chance to hit',
    'spell_hit_chance': r'hit chance|chance to hit', 'expertise': r'expertise',
    'spell_power': r'spell power|spell damage',
    'attack_power': r'attack power', 'ranged_attack_power': r'ranged attack power',
    'max_health': r'(?:maximum|total) health', 'owned_creature_max_health': r'(?:maximum )?health',
    'max_power': POWER_WORDS,
    'power': rf'{POWER_WORDS}|\bcosts?', 'unit_flag_set': r'disarm\w*',
    'run_speed_rate': r'movement speed|run speed|mount(?:ed)? speed|slow\w*'
                      r'|(?:increas\w*|reduc\w*) (?:your|their|its) speed',
    'attack_time_ms': r'haste|attack speed', 'parry_chance': r'parry', 'dodge_chance': r'dodge',
    'block_chance': r'block', 'block_value': r'block value',
    'melee_crit_chance': CRIT_WORDS, 'melee_crit_chance_refreshed': rf'{CRIT_WORDS}|critically strike',
    'ranged_taken_crit_chance': CRIT_WORDS, 'spell_crit_chance': CRIT_WORDS, 'weapon_damage_min': r'weapon damage', 'resistance': r'resistances?',
    'mana_regen': r'mana regenerat\w*|restor\w* \S+ mana every', 'moving': r'flee\w*|moving', 'threat': r'threat',
    'owned_creature_attack_time_ms': r'haste|attack speed', 'owned_creature_crit_chance': CRIT_WORDS,
    'owned_creature_armor': r'armou?r', 'owned_creature_run_speed_rate': r'movement speed|run speed|slow\w*',
    'owned_creature_attack_power': r'attack power', 'owned_creature_spell_power': r'spell power|spell damage',
    'owned_creature_resistance': r'resistances?', 'owned_creature_melee_hit_chance': r'hit chance|chance to hit',
    'owned_creature_cast_speed': r'haste|cast speed', 'owned_creature_threat': r'threat',
    'owned_creature_power': r'mana|energy|rage|focus',
    'owned_creature_threat_multiplier': r'threat', 'melee_crit_chance_against': CRIT_WORDS,
    'cast_speed_multiplier': r'casting speed|cast speed|spell haste',
    'nearest_creature_distance': r'return\w*|teleport\w*',
    'track_creature_type': r'location|track\w*',
    'owned_creature_stat': r'stamina|strength|agility|intellect|spirit',
    'display_id': r'transform\w*|take on the form',
    'owned_creature_display': r'transform\w*',
    'threat_per_damage': r'threat',
    'threat_multiplier': r'threat',
    'owned_creature_spell_crit_chance': CRIT_WORDS,
    'owned_creature_school_spell_crit_chance': CRIT_WORDS,
    'spell_done_crit_chance': SPELL_CRIT_WORDS,
    'spell_done_crit_chance_scripted': SPELL_CRIT_WORDS,
    'aura_crit_chance': SPELL_CRIT_WORDS,
    'spell_taken_crit_chance': SPELL_CRIT_WORDS,
    'spell_hit_bonus_taken': r'hit chance|chance (?:for (?:allies|spells) )?to hit|chance to be hit',
    'critical_block_chance': r'critical block',
    'owned_creature_spell_hit_chance': r'hit chance|chance to hit',
    'alive': r'\bdie\b|death|dead', 'can_attack': r'\battack',
    'owned_creature_react_state': r'aggres+ive|defensive|passive',
    'casting': r'\bcast\w*|haste|all actions|interrupt\w*',
    'item_count': r'creat\w*|brew\w*|conjur\w*|receiv\w*',
    'distance_2d': (r'location|hook\w*|pull\w*|knock(?:s|ed|ing)?(?: \w+){0,3} (?:back|away)|knockback\w*'
                    r'|drag(?:s|ged|ging)?'),
    'point_distance_2d': r'leap\w*|range|yds?',
    'can_detect': r'seen|detect\w*|stealth\w*',
    'temporary_spell_replacement': r'trans?form\w*|replac\w*|last \w+ consumed',
    'owned_creature_remaining_ms': r'lasts?|duration',
    'school_prohibited': r'interrupt\w*|lock(?:s|ed|ing)? out|lockout|for \$\d*d',
    'object_scale': r'\bsize\b|\bscale\b',
    'healing_power': r'healing power|healing done', 'swim_speed_rate': r'swim\w*',
    'skill_bonus': r'skill', 'mana_regen_interrupted': r'mana regenerat\w*|mana to regenerate',
    'combat_rating_bonus': RATING_WORDS,
    'rooted': r'root\w*|unable to move',
    'stunned': r'stun\w*|unable to move|cannot move',
    'distracted': r'distract\w*',
    'dynamic_object_count': r'ring|beneath you|on the ground',
    'unit_scale': r'size|scale',
    'melee_crit_taken_chance': rf'{CRIT_WORDS}|critically strike',
    'display_of_creature': r'transform\w*|take on the form',
    'carried_aura_count': r'empower\w*|steal(?:s|ing)?|stolen',
    'loot_count': r'pocket\w*|loot\w*|unlock\w*|open\w*(?: \w+){0,2} locked|smash\w*(?: \w+){0,2} open',
    'forced_forward': r'roll forward|forc(?:e[ds]?|ing)\s+(?:you|the target|them|to move)\s+forward|moves? forward'
                      r'|forc(?:e[ds]?|ing)\s+players\s+to\s+move',
    'position_y': r'teleport\w*',
    'position_z': r'teleport\w*|knock(?:s|ed|ing)?(?: \w+){0,3} up|into the air|lift\w*',
    'viewpoint_entry': r'vision|sight|eye|see through',
    'stealth_detection': r'stealth detection|detect\w*.*stealth|stealth\w*',
    'reputation_gain': r'reputation',
    'honor_points': r'honou?r',
    'pet_entry': r'hound|pet|summon\w*|dismiss\w*|bring\w* back|tame\w*',
    'pet_health': r'dead|resurrect\w*|reviv\w*|bring\w* back|health',
    'reaction_to': r'neutral|hostile|friendly|aggressive|reaction',
    'creature_type': r'demons?|creature type',
    'charm_entry': r'control\w*|possess\w*|charm\w*',
    'controls_self': r'control\w*|possess\w*',
}
EVENT_PROMISES = {'spell_go_count': r'unleash\w*|cast\w*'}
CONTRAST_CHECKS = frozenset({PASSIVE_DELTA, BEHAVIOUR_METRIC_DELTA, BEHAVIOUR_PARTY_STAT_RATIO})
LISTED_OTHER_BUILD = 5


class EvidenceError(ValueError):
    pass


def evidence_classes() -> dict[str, str]:
    return {**EVIDENCE, **kind_rows('EVIDENCE')}


CONTRAST_PROOF = {
    'owned_creature_spell_crit_chance': LEARNED_CONTRAST,
    'owned_creature_school_spell_crit_chance': LEARNED_CONTRAST,
    'enemy_player_aura_duration_ms': LEARNED_CONTRAST,
    'spell_done_crit_chance': LEARNED_CONTRAST,
    'spell_done_crit_chance_scripted': LEARNED_CONTRAST,
    'aura_crit_chance': LEARNED_CONTRAST,
    'spell_taken_crit_chance': LEARNED_CONTRAST,
    'spell_hit_bonus_taken': LEARNED_CONTRAST,
    'ranged_taken_crit_chance': LEARNED_CONTRAST,
    'critical_block_chance': LEARNED_CONTRAST,
    'spell_resist_chance': LEARNED_CONTRAST,
}
PARTNERED_CONTRASTS = frozenset({'spell_done_crit_chance_scripted', 'critical_block_chance'})
PLAIN_CRIT_NAME = r"[A-Z][\w'’]*(?: [A-Z][\w'’]*)*"
PLAIN_CRIT_SENTENCE = re.compile(rf'Increases (?:your critical strike chance|the critical strike chance of '
                                 rf'{PLAIN_CRIT_NAME}(?:(?:, | and ){PLAIN_CRIT_NAME})*) by \$\d*s\d+%\.?')
PLAIN_USE_TIME_SENTENCE = re.compile(rf'Reduces the cast time of {PLAIN_CRIT_NAME}(?:(?:, | and ){PLAIN_CRIT_NAME})* by '
                                     rf'\$\d*s\d+%\.?')
PLAIN_COST_SENTENCE = re.compile(r'Reduces the cost of all spells and abilities by \$\d*s\d+%\.?')
KIND_ROW_TABLES = {'EVIDENCE': EVIDENCE, 'METRIC_EVIDENCE': METRIC_EVIDENCE, 'STATE_PROMISES': STATE_PROMISES,
                   'CONTRAST_PROOF': CONTRAST_PROOF}
KIND_ROW_OVERRIDES = frozenset()


def kind_row_overrides(modules=None) -> list[tuple[str, str, str]]:
    modules = kind_modules() if modules is None else modules
    return sorted((table, key, module.KIND) for module in modules for table, base in KIND_ROW_TABLES.items()
                  for key in getattr(module, table, {}) if key in base)


def metric_evidence() -> dict[str, str]:
    return {**METRIC_EVIDENCE, **kind_rows('METRIC_EVIDENCE'), **option_rows('METRIC_EVIDENCE')}


def contrast_proof() -> dict[str, str]:
    return {**CONTRAST_PROOF, **kind_rows('CONTRAST_PROOF')}


def state_promises() -> dict[str, str]:
    return {**STATE_PROMISES, **kind_rows('STATE_PROMISES'), **option_rows('STATE_PROMISES')}


K3 = 'K3'
CONSUMED = 'consumed'
NOT_CONSUMED = 'not_consumed'
CONSUMPTION_FIELDS = frozenset({'label', 'route', 'spell', 'effect', 'build', 'evidence', 'result'})
SHA256 = re.compile(r'[0-9a-f]{64}')


@dataclass(frozen=True)
class Consumption:
    label: str
    route: str
    spell: int
    effect: int
    build: str
    evidence: str
    result: str


def consumption_row(row, where: str) -> Consumption:
    if not isinstance(row, dict) or set(row) != CONSUMPTION_FIELDS:
        raise EvidenceError(f'{where}: a consumption row has exactly the fields {sorted(CONSUMPTION_FIELDS)}')
    if row['route'] != K3:
        raise EvidenceError(f'{where}: route {row["route"]!r} is not {K3}, the only consumption route (ADR 0129)')
    if row['result'] not in (CONSUMED, NOT_CONSUMED):
        raise EvidenceError(f'{where}: result {row["result"]!r} is not {CONSUMED} or {NOT_CONSUMED}')
    if not isinstance(row['build'], str) or not SHA256.fullmatch(row['build']):
        raise EvidenceError(f'{where}: build {row["build"]!r} is not a worldserver binary sha256')
    if not all(isinstance(row[name], str) and row[name] for name in ('label', 'evidence')):
        raise EvidenceError(f'{where}: label and evidence are non-empty strings')
    if not all(isinstance(row[name], int) and not isinstance(row[name], bool) and row[name] >= 0
               for name in ('spell', 'effect')):
        raise EvidenceError(f'{where}: spell and effect are non-negative integers')
    return Consumption(row['label'], row['route'], row['spell'], row['effect'], row['build'], row['evidence'],
                       row['result'])


def load_consumption(path: Path) -> list[Consumption]:
    path = Path(path)
    if not path.is_file():
        return []
    rows = json.loads(path.read_text(encoding='utf-8'))
    if not isinstance(rows, list):
        raise EvidenceError(f'{path} holds {type(rows).__name__}, not a JSON array of consumption rows')
    return [consumption_row(row, f'{path}[{index}]') for index, row in enumerate(rows)]


def consumption_results(rows, build: str | None) -> dict[str, str]:
    results = {}
    for row in rows:
        if build is None or row.build != build:
            continue
        results[row.label] = NOT_CONSUMED if NOT_CONSUMED in (row.result, results.get(row.label)) else CONSUMED
    return results


def acting(verdict: Verdict) -> bool:
    if verdict.status not in CONFORMANT or verdict.status == 'closed' or (verdict.detail or {}).get(DATA_ONLY):
        return False
    kind = evidence_classes().get(verdict.check)
    return kind == BEHAVIOUR or (kind == BY_METRIC and metric_class(verdict) == EVENT)


@dataclass(frozen=True)
class ClauseCoverage:
    proven: int
    behaviour: int
    total: int
    unproven: list[dict]
    evidence: list[tuple[dict, str]]
    not_measured: list[str]
    claim_evidence: list[list[str]] = field(default_factory=list)
    tool_gaps: list[tuple[dict, str]] = field(default_factory=list)
    promoted: frozenset[str] = frozenset()
    not_consumed: frozenset[str] = frozenset()
    no_routes: list[tuple[dict, str]] = field(default_factory=list)
    project_text: list[dict] = field(default_factory=list)

    @property
    def data(self) -> int:
        return self.proven - self.behaviour

    @property
    def terminal_no_route(self) -> int:
        return sum(state == NO_ROUTE_TERMINAL for _, state in self.no_routes)

    @property
    def open_data(self) -> int:
        return self.data - self.terminal_no_route

    @property
    def accepted_tool_gaps(self) -> int:
        return sum(state == TOOL_GAP_ACCEPTED for _, state in self.tool_gaps)

    @property
    def pending_tool_gaps(self) -> int:
        return sum(state == TOOL_GAP_PENDING for _, state in self.tool_gaps)

    @property
    def resolved(self) -> int:
        return self.proven + self.accepted_tool_gaps


def require_build(verdicts: list[Verdict], build: str | None, where: str):
    if not verdicts:
        return
    if build is None:
        raise EvidenceError(f'{where}: no single build is named for these verdicts (runs of several builds, or a '
                            f'compare that predates per-verdict builds); compare the runs of one build again')
    other = sorted(verdict.label for verdict in verdicts if verdict.build != build)
    if other:
        shown = ', '.join(other[:LISTED_OTHER_BUILD]) + (', ...' if len(other) > LISTED_OTHER_BUILD else '')
        raise EvidenceError(f'{where}: {len(other)} verdicts come from another build than {build}, alerts and proofs '
                            f'alike, and are refused: {shown}')


def require_known_checks(verdicts: list[Verdict]):
    unknown = sorted({verdict.check for verdict in verdicts if verdict.check not in evidence_classes()})
    if unknown:
        raise EvidenceError(f'checks {unknown} have no evidence class in coverage.EVIDENCE')


def metric_class(verdict: Verdict) -> str:
    metric = (verdict.detail or {}).get(PASSIVE_METRIC)
    if metric is None:
        raise EvidenceError(f'{verdict.label}: check {verdict.check} carries no observed metric in its detail')
    if metric not in metric_evidence():
        raise EvidenceError(f'{verdict.label}: metric {metric!r} has no evidence class in coverage.METRIC_EVIDENCE')
    return metric_evidence()[metric]


def require_generated_metric_evidence(expectations) -> None:
    classes, known = evidence_classes(), metric_evidence()
    missing = sorted({(expectation.label, metric) for expectation in expectations
                      if classes.get(expectation.check) == BY_METRIC
                      for metric in [observed_metric(expectation.model or {})]
                      if isinstance(metric, str) and metric not in known})
    if missing:
        raise EvidenceError('; '.join(f'{label}: metric {metric!r} has no evidence class in coverage.METRIC_EVIDENCE'
                                      for label, metric in missing))


def observed_metric(model: dict) -> str | None:
    return model.get('evidence_metric', model.get('metric', model.get('observe_metric')))


NO_STACK_WORDS = r'do(?:es)? not stack'
CONDITION_WORDS = r'while|whenever|as long as|after killing'
PRIMARY_ATTRIBUTES_WORDS = r'primary attributes'
PRIMARY_STAT_IDS = frozenset({0, 1, 2, 3, 4})


def primary_attributes_measured(verdict: Verdict, clause: str, promise: str,
                                claim_verdicts: tuple[Verdict, ...]) -> bool:
    detail = verdict.detail or {}
    if (verdict.check != BEHAVIOUR_METRIC_DELTA or detail.get(PASSIVE_METRIC) != 'stat_exact'
            or detail.get(CONTRAST) not in (LEARNED_CONTRAST, OWN_CAST_CONTRAST)):
        return False
    if re.search(rf'\b(?:{PRIMARY_ATTRIBUTES_WORDS})\b', f'{clause} {promise}', re.IGNORECASE) is None:
        return False
    measured = {(other.detail or {}).get('stat') for other in claim_verdicts
                if other.status in CONFORMANT and other.status != 'closed'
                and other.check == BEHAVIOUR_METRIC_DELTA
                and (other.detail or {}).get(PASSIVE_METRIC) == 'stat_exact'
                and (other.detail or {}).get(CONTRAST) in (LEARNED_CONTRAST, OWN_CAST_CONTRAST)
                and not (other.detail or {}).get(DATA_ONLY)}
    return PRIMARY_STAT_IDS <= measured


def promised_state(verdict: Verdict, clause: str, promise: str = '', promises: dict[str, str] | None = None,
                   claim_verdicts: tuple[Verdict, ...] = ()) -> bool:
    detail = verdict.detail or {}
    if verdict.check == BEHAVIOUR_GROUP_STACK_CAP:
        return (detail.get(STACKED_SAME) is True
                and re.search(rf'\b(?:{NO_STACK_WORDS})\b', clause, re.IGNORECASE) is not None)
    if verdict.check not in CONTRAST_CHECKS:
        return False
    if verdict.check == BEHAVIOUR_METRIC_DELTA and detail.get(CONTRAST) == CONDITION_CONTRAST and \
            re.search(rf'^\s*(?:{CONDITION_WORDS})\b', clause, re.IGNORECASE) is not None:
        return True
    if verdict.check == BEHAVIOUR_METRIC_DELTA and detail.get(CONTRAST) not in (LEARNED_CONTRAST, OWN_CAST_CONTRAST):
        return False
    words = (state_promises() if promises is None else promises).get(detail[PASSIVE_METRIC])
    if words is not None and re.search(rf'\b(?:{words})\b', f'{clause} {promise}', re.IGNORECASE) is not None:
        return True
    return primary_attributes_measured(verdict, clause, promise, claim_verdicts)


def conditional_text(text: str) -> bool:
    return PLAIN_CRIT_SENTENCE.fullmatch(text.strip()) is None


def spell_sentence(clause: dict, clauses: list[dict]) -> str:
    return ' '.join(other.get('clause', '') for other in clauses if other.get('spell') == clause.get('spell'))


def partners_hold(verdict: Verdict, text: str, partners: tuple[Verdict, ...]) -> bool:
    metric = (verdict.detail or {}).get(PASSIVE_METRIC)
    if metric not in PARTNERED_CONTRASTS:
        return True
    gains = [other.expected for other in partners
             if other.status in CONFORMANT and other.status != 'closed' and other.check == verdict.check
             and (other.detail or {}).get(PASSIVE_METRIC) == metric
             and (other.detail or {}).get(CONTRAST) == LEARNED_CONTRAST and other.expected is not None]
    return any(gain != 0 for gain in gains) and (not conditional_text(text) or any(gain == 0 for gain in gains))


def opted_use_time(verdict: Verdict) -> bool:
    detail = verdict.detail or {}
    return detail.get(PASSIVE_METRIC) in USE_TIME_METRICS and isinstance(detail.get(USE_TIME_CONTRAST), dict)


def required_contrast(verdict: Verdict) -> str | None:
    return LEARNED_CONTRAST if opted_use_time(verdict) else contrast_proof().get(verdict.detail[PASSIVE_METRIC])


def use_time_partners_hold(verdict: Verdict, text: str, partners: tuple[Verdict, ...]) -> bool:
    metric = verdict.detail[PASSIVE_METRIC]
    arms = verdict.detail[USE_TIME_CONTRAST].get('arms') or []
    held = {other.label: other for other in partners
            if other.label in arms and other.status in CONFORMANT and other.status != 'closed'
            and other.check == verdict.check and opted_use_time(other)
            and other.detail[PASSIVE_METRIC] == metric and other.detail.get(CONTRAST) == LEARNED_CONTRAST
            and None not in (other.measured, other.expected, other.low, other.high)
            and other.detail[USE_TIME_CONTRAST].get('gain') == other.expected}
    if set(held) != set(arms):
        return False
    gains = [other.expected for other in held.values()]
    moved = [abs(gain) for gain in gains if gain != 0]
    if not moved or any(abs(other.measured - other.expected) > (other.high - other.low) / 2
                        or (other.high - other.low) / 2 >= min(moved) / 2 for other in held.values()):
        return False
    return plain_use_time(verdict, text) or any(gain == 0 for gain in gains)


def plain_use_time(verdict: Verdict, text: str) -> bool:
    if PLAIN_USE_TIME_SENTENCE.fullmatch(text.strip()) is not None:
        return True
    return (verdict.detail[USE_TIME_CONTRAST].get(USE_TIME_PLAIN_COST) is True
            and verdict.detail[PASSIVE_METRIC] == USE_TIME_COST
            and PLAIN_COST_SENTENCE.fullmatch(text.strip()) is not None)


def judged_sentence(clause: str, sentence: str) -> str:
    return sentence if clause.strip() in sentence else f'{clause} {sentence}'


def verdict_evidence(verdict: Verdict, clause: str, by_label: dict[str, Verdict],
                     seen: frozenset[str] = frozenset(), promoted: frozenset[str] = frozenset(),
                     row: str = '', promise: str = '', partners: tuple[Verdict, ...] = (),
                     sentence: str | None = None, promises: dict[str, str] | None = None,
                     claim_verdicts: tuple[Verdict, ...] = ()) -> str:
    if verdict.status not in CONFORMANT:
        return UNPROVEN
    kind = evidence_classes()[verdict.check]
    if kind == LINKED:
        referenced = [by_label[label] for label in LINKED_VERDICT_REFERENCE.findall(verdict.explanation)
                      if label in by_label and label not in seen]
        found = {verdict_evidence(other, clause, by_label, seen | {verdict.label}, promoted) for other in referenced}
        return BEHAVIOUR if BEHAVIOUR in found else DATA
    if verdict.status != 'closed' and verdict.label in promoted:
        return BEHAVIOUR
    if verdict.status == 'closed' or kind == DATA or (verdict.detail or {}).get(DATA_ONLY):
        return DATA
    if kind == BEHAVIOUR:
        return BEHAVIOUR
    observed = metric_class(verdict)
    detail = verdict.detail or {}
    required = required_contrast(verdict)
    judged = judged_sentence(clause, row if sentence is None else sentence)
    gate = use_time_partners_hold if opted_use_time(verdict) else partners_hold
    if required is not None and detail.get(CONTRAST) == required and gate(verdict, judged, partners):
        words = (state_promises() if promises is None else promises).get(detail[PASSIVE_METRIC])
        if words is None or re.search(rf'\b(?:{words})\b', f'{clause} {row} {promise}', re.IGNORECASE) is not None:
            return BEHAVIOUR
    words = EVENT_PROMISES.get((verdict.detail or {}).get(PASSIVE_METRIC))
    if words is not None and re.search(rf'\b(?:{words})\b', clause, re.IGNORECASE) is None:
        return DATA
    if observed == EVENT or (observed == STATE and promised_state(verdict, clause, promise, promises, claim_verdicts)):
        return BEHAVIOUR
    return DATA


BONUS_HIT_CHECKS = HIT_CHECKS | {BEHAVIOUR_HIT_RATIO}
BONUS_HIT_METRICS = frozenset({'spell_damage_total', 'spell_heal_total', 'melee_damage_total'})
HIT_SPELL_POWER = 'spell_power'
SPELL_POWER_COEFFICIENT = 'direct_bonus'


def applied_hit(verdict: Verdict) -> bool:
    if verdict.status not in CONFORMANT or verdict.status == 'closed':
        return False
    return verdict.check in BONUS_HIT_CHECKS or (
        verdict.check == BEHAVIOUR_METRIC_DELTA and (verdict.detail or {}).get(PASSIVE_METRIC) in BONUS_HIT_METRICS)


def bonus_terms_unproven(matched: list[Verdict]) -> bool:
    rows = [verdict.detail[BONUS_DATA] for verdict in matched
            if isinstance((verdict.detail or {}).get(BONUS_DATA), dict)]
    if not rows:
        return False
    hits = [verdict for verdict in matched if applied_hit(verdict)]
    if any(row.get(SPELL_POWER_COEFFICIENT) for row in rows):
        hits = [verdict for verdict in hits if ((verdict.detail or {}).get(HIT_SPELL_POWER) or 0) > 0]
    return not hits


def row_verdicts(labels: list[str], by_label: dict[str, Verdict], statuses: dict[str, str]) -> tuple[Verdict, ...]:
    return tuple(by_label[match] for label in labels for match in resolved_labels(label, statuses))


def claim_evidence(claim: dict, by_label: dict[str, Verdict], statuses: dict[str, str],
                   promoted: frozenset[str] = frozenset(), row: str = '', promise: str = '',
                   row_labels: list[str] | None = None, sentence: str | None = None) -> str:
    labels = claim['labels']
    if not clause_proven(labels, statuses):
        return UNPROVEN
    matched = [by_label[match] for label in labels for match in resolved_labels(label, statuses)]
    if bonus_terms_unproven(matched):
        return UNPROVEN
    partners = tuple(matched) if row_labels is None else row_verdicts(row_labels, by_label, statuses)
    found = {verdict_evidence(verdict, claim[CLAIM_WORDS], by_label, promoted=promoted, row=row, promise=promise,
                              partners=partners, sentence=sentence, promises=claim_state_promises(claim),
                              claim_verdicts=tuple(matched))
             for verdict in matched}
    return BEHAVIOUR if BEHAVIOUR in found else DATA


def claims_evidence(found: list[str]) -> str:
    if UNPROVEN in found:
        return UNPROVEN
    return BEHAVIOUR if all(status == BEHAVIOUR for status in found) else DATA


def clause_evidence(clause: dict, by_label: dict[str, Verdict], statuses: dict[str, str],
                    promoted: frozenset[str] = frozenset()) -> str:
    return claims_evidence([claim_evidence(claim, by_label, statuses, promoted, clause.get('clause', ''),
                                           promise_words(clause), clause_labels(clause))
                            for claim in clause_claims(clause)])


TEXT_SOURCE = 'text_source'
DBC_CLAUSE = 'dbc_clause'
INDEPENDENT_BASES = frozenset({'owner_ruling', 'live_source'})
TEXT_CORRECTION = 'text_correction'
TEXT_BASES = INDEPENDENT_BASES | {TEXT_CORRECTION, 'align_to_server'}


def require_text_sources(clauses: list[dict], streamed: frozenset[int]):
    for clause in clauses:
        source = clause.get(TEXT_SOURCE)
        where = f"spell {clause.get('spell')}: {clause.get('clause')!r}"
        if clause.get('spell') in streamed and source is None:
            raise EvidenceError(f'{where} is read from a streamed client text and names no {TEXT_SOURCE}')
        if source is not None and source.get('basis') not in TEXT_BASES:
            raise EvidenceError(f'{where} has a {TEXT_SOURCE} basis {source.get("basis")!r}, not one of '
                                f'{sorted(TEXT_BASES)}')


def independent_text(clause: dict) -> bool:
    source = clause.get(TEXT_SOURCE)
    if source is None or source['basis'] in INDEPENDENT_BASES or DBC_CLAUSE not in clause:
        return True
    return source['basis'] == TEXT_CORRECTION and same_figures(clause[DBC_CLAUSE], clause['clause'])


def clause_coverage(clauses: list[dict], verdicts: list[Verdict], build: str | None = None,
                    consumption=(), streamed: frozenset[int] | None = None) -> ClauseCoverage:
    require_build(verdicts, build, 'clause coverage')
    require_known_checks(verdicts)
    require_claims(clauses)
    require_tool_gaps(clauses)
    require_no_routes(clauses)
    require_effectiveness_subjects(clauses)
    require_promise_sources(clauses)
    require_claim_state_promises(clauses)
    require_text_sources(clauses, frozenset(streamed_texts()) if streamed is None else streamed)
    by_label = {verdict.label: verdict for verdict in verdicts}
    statuses = {verdict.label: verdict.status for verdict in verdicts}
    results = consumption_results(consumption, build)
    promoted = frozenset(label for label, result in results.items() if result == CONSUMED)
    not_consumed = frozenset(label for label, result in results.items() if result == NOT_CONSUMED)
    claims = [clause for clause in clauses if clause.get('kind') == 'claim']
    per_claim = [[claim_evidence(claim, by_label, statuses, promoted, clause.get('clause', ''),
                                 promise_words(clause), clause_labels(clause), spell_sentence(clause, clauses))
                  for claim in subject_claims(clause, clauses)]
                 for clause in claims]
    project_text = [clause for clause in claims if not independent_text(clause)]
    evidence = [(clause, UNPROVEN if any(clause is other for other in project_text) else claims_evidence(found))
                for clause, found in zip(claims, per_claim)]
    unproven = [clause for clause, status in evidence if status == UNPROVEN]
    behaviour = sum(status == BEHAVIOUR for _, status in evidence)
    not_measured = sorted(verdict.label for verdict in verdicts if verdict.status == NOT_MEASURED)
    tool_gaps = [(clause, tool_gap_state(clause)) for clause in unproven if TOOL_GAP in clause]
    no_routes = [(clause, no_route_state(clause, status)) for clause, status in evidence
                 if NO_BEHAVIOUR_ROUTE in clause]
    return ClauseCoverage(len(claims) - len(unproven), behaviour, len(claims), unproven, evidence, not_measured,
                          per_claim, tool_gaps, promoted & by_label.keys(), not_consumed & by_label.keys(),
                          no_routes, project_text)


def clause_coverage_lines(result: ClauseCoverage) -> list[str]:
    lines = [f'clauses proven: {share(result.proven, result.total)}',
             f'behaviour proven: {share(result.behaviour, result.total)}',
             f'data conformant: {share(result.data, result.total)}',
             f'data conformant, no behaviour route (terminal: a stated reason and attempts by two agents, closed, '
             f'not resolved): {share(result.terminal_no_route, result.total)}',
             f'data conformant, still open: {share(result.open_data, result.total)}',
             f'tool gaps accepted (a second attempt by another agent or an owner acceptance, counted resolved, not '
             f'proven): {result.accepted_tool_gaps}',
             f'tool gaps pending (one agent\'s attempt only, counted unresolved): {result.pending_tool_gaps}',
             f'clauses resolved (proven or accepted tool gap): {share(result.resolved, result.total)}',
             f'not measured (CalcValue read of an effect whose amount a CalcAmount hook sets, counted unproven): '
             f'{len(result.not_measured)}',
             f'readbacks promoted by a K3 consumption row (the acting reading moved under a server mutant): '
             f'{len(result.promoted)}',
             f'readbacks shown not consumed by a K3 row (the acting reading did not move, kept as data): '
             f'{len(result.not_consumed)}', '']
    for title, labels in (('K3 promoted labels:', result.promoted), ('K3 not consumed labels:', result.not_consumed)):
        if labels:
            lines.append(title)
            lines += [f'  {label}' for label in sorted(labels)]
    if result.project_text:
        lines.append('Judged against a project-written text, no independent expectation (counted unproven):')
        lines += [f"  spell {clause.get('spell')}: {clause.get('clause')}" for clause in result.project_text]
    if result.not_measured:
        lines.append('Not measured labels:')
        lines += [f'  {label}' for label in result.not_measured]
    if result.unproven:
        lines.append('Unproven clauses:')
        found = {id(clause): statuses for (clause, _), statuses in zip(result.evidence, result.claim_evidence)}
        for clause in result.unproven:
            if DECLARED_CLAIMS not in clause:
                lines.append(f"  spell {clause.get('spell')}: {clause.get('clause')} "
                            f"(labels {clause.get('labels') or []})")
                continue
            lines.append(f"  spell {clause.get('spell')}: {clause.get('clause')}")
            for claim, status in zip(clause_claims(clause), found.get(id(clause), [])):
                lines.append(f"    claim {claim[CLAIM_WORDS]!r}: {status} (labels {claim['labels']})")
    if result.tool_gaps:
        lines.append('Tool gaps (ADR 0127):')
        for clause, state in result.tool_gaps:
            gap = clause[TOOL_GAP]
            agents = ', '.join(attempt['agent'] for attempt in gap['attempts'])
            accepted = f"; owner acceptance {gap['owner_acceptance']['ruling']}" if gap.get('owner_acceptance') else ''
            lines.append(f"  spell {clause.get('spell')}: {clause.get('clause')}: {state} ({gap['reason']}; attempts "
                         f"by {agents}{accepted})")
    if result.no_routes:
        lines.append('No behaviour route:')
        for clause, state in result.no_routes:
            declared = clause[NO_BEHAVIOUR_ROUTE]
            agents = ', '.join(attempt['agent'] for attempt in declared['attempts'])
            lines.append(f"  spell {clause.get('spell')}: {clause.get('clause')}: {state} ({declared['reason']}; "
                         f"attempts by {agents})")
    return lines


def claim_rows(clause: dict, statuses: list[str], sha: str) -> list[dict]:
    rows = evidence_rows(clause, statuses, sha)
    if NO_BEHAVIOUR_ROUTE in clause:
        state = no_route_state(clause, claims_evidence(statuses))
        rows = [{**row, NO_BEHAVIOUR_ROUTE: clause[NO_BEHAVIOUR_ROUTE], 'no_behaviour_route_state': state}
                for row in rows]
    if TOOL_GAP not in clause:
        return rows
    return [{**row, TOOL_GAP: clause[TOOL_GAP], 'tool_gap_state': tool_gap_state(clause)}
            if row['evidence'] == UNPROVEN else row for row in rows]


def evidence_rows(clause: dict, statuses: list[str], sha: str) -> list[dict]:
    claims = clause_claims(clause)
    status = claims_evidence(statuses)
    if DECLARED_CLAIMS not in clause:
        return [{'spell': clause['spell'], 'clause': clause['clause'], **(
            {CLAIM_WORDS: clause[CLAIM_WORDS]} if CLAIM_WORDS in clause else {}), 'labels': claims[0]['labels'],
            'kind': 'claim', 'evidence': status, 'spell_dbc_sha256': sha}]
    if status != UNPROVEN:
        return [{'spell': clause['spell'], 'clause': clause['clause'],
                 DECLARED_CLAIMS: [{**claim, 'evidence': found} for claim, found in zip(claims, statuses)],
                 'kind': 'claim', 'evidence': status, 'spell_dbc_sha256': sha}]
    return [{'spell': clause['spell'], 'clause': clause['clause'], CLAIM_WORDS: claim[CLAIM_WORDS],
             'labels': claim['labels'], 'kind': 'claim', 'evidence': found, 'spell_dbc_sha256': sha}
            for claim, found in zip(claims, statuses)]


def fragment_entries(result: ClauseCoverage, header: dict) -> list[dict]:
    sha = require_server_sha(header.get('spell_dbc_sha256'), f'verdicts of {header.get("results")}')
    return [row for (clause, _), statuses in zip(result.evidence, result.claim_evidence)
            for row in claim_rows(clause, statuses, sha)]


def write_fragment(path: Path, entries: list[dict]) -> Path:
    path = Path(path)
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open('x', encoding='utf-8') as stream:
        stream.write(json.dumps(entries, indent=2) + '\n')
    return path


def read_fragment(path: Path) -> list[dict]:
    entries = json.loads(Path(path).read_text(encoding='utf-8'))
    if not isinstance(entries, list):
        raise EvidenceError(f'{path} holds {type(entries).__name__}, not a JSON array of ledger entries')
    for index, entry in enumerate(entries):
        try:
            require_server_sha(entry.get('spell_dbc_sha256'), f'{path}[{index}]')
        except DbcSetMismatch as error:
            raise EvidenceError(str(error)) from error
    return entries


def write_coverage(before_dir: Path, after_dir: Path, out_dir: Path) -> Path:
    before_header, before = read_verdicts(before_dir)
    after_header, after = read_verdicts(after_dir)
    if before_header['class_id'] != after_header['class_id']:
        raise ValueError(f'class {before_header["class_id"]} before, class {after_header["class_id"]} after')
    require_build(before, before_header.get('build'), f'coverage of {before_dir}')
    require_build(after, after_header.get('build'), f'coverage of {after_dir}')
    headers = (before_header, after_header)
    results = (coverage(before_header, before), coverage(after_header, after))
    sets = (spell_sets(before_header, before), spell_sets(after_header, after))
    out_dir = Path(out_dir)
    out_dir.mkdir(parents=True, exist_ok=True)
    path = out_dir / COVERAGE_FILE
    path.write_text('\n'.join(coverage_lines(Path(before_dir), Path(after_dir), headers, results, sets)),
                    encoding='utf-8')
    return path
