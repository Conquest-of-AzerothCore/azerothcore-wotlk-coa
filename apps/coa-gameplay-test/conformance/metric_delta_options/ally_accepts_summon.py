from dataclasses import replace

NAME = 'ally_accepts_summon'
ORDER = 52
FIELDS = {'ally', 'after_ms'}
MAX_AFTER_MS = 30000
SUMMON_RESPONSE_OPCODE = 684
ACCEPT = 1
PENDING_METRIC = 'summon_pending'


def parse(raw) -> dict:
    from metric_delta_options.ally_arm import ALLY_IDS
    if not isinstance(raw, dict) or set(raw) != FIELDS:
        raise ValueError(f'{NAME} is {{"ally", "after_ms"}}, not {raw!r}')
    ally, after_ms = raw['ally'], raw['after_ms']
    if ally not in ALLY_IDS:
        raise ValueError(f'{NAME} ally is the id of an ally fixture, one of {list(ALLY_IDS)}, not {ally!r}')
    if isinstance(after_ms, bool) or not isinstance(after_ms, int) or not 0 < after_ms <= MAX_AFTER_MS:
        raise ValueError(f'{NAME} after_ms is a whole number of ms above 0 and at most {MAX_AFTER_MS}, not '
                         f'{after_ms!r}')
    return {'ally': ally, 'after_ms': after_ms}


def check(spec, value):
    if value is None:
        return
    if spec.attack_swings or spec.trigger_item is not None:
        raise ValueError(f'{spec.spell} {NAME} answers a summon after a trigger cast, not after swings or an item use')
    if spec.wait_ms <= 0:
        raise ValueError(f'{spec.spell} {NAME} needs a wait after the answer for the ally to arrive')
    from metric_delta_options.ally_arm import NAME as ALLY_ARM
    ally = dict(spec.options).get(ALLY_ARM)
    if ally is None or value['ally'] not in ally.ally_ids:
        raise ValueError(f'{spec.spell} {NAME} answers for {value["ally"]!r}, not a grouped ally of its ally_arm')


def pending_label(spec) -> str:
    from behaviours import metric_delta_label
    return f'{metric_delta_label(spec, "after")} {NAME} {PENDING_METRIC}'


def accept_step(ally: str, label: str) -> dict:
    from profile import CASTER
    return {'action': 'client_packet', 'label': label, 'actor': ally, 'opcode': SUMMON_RESPONSE_OPCODE,
            'fields': [{'actor_guid': CASTER}, {'u8': ACCEPT}], 'consumed': False}


def phase_steps(spec, value: dict, after: bool) -> list[dict]:
    if after:
        return []
    return [accept_step(value['ally'], 'The ally accepts with no summon pending (CMSG_SUMMON_RESPONSE)')]


def after_trigger_steps(spec, value: dict, after: bool) -> list[dict]:
    if not after:
        return []
    from profile import measurement
    return [{'action': 'wait', 'label': 'until the summon is pending', 'ms': value['after_ms']},
            measurement(pending_label(spec), value['ally'], PENDING_METRIC),
            accept_step(value['ally'], 'The ally accepts the summon (CMSG_SUMMON_RESPONSE)')]


def fixtures(class_file: dict, spec, value: dict, scenario: dict):
    scenario['contract'] += (f' {value["ally"]} answers the summon with CMSG_SUMMON_RESPONSE '
                             f'({SUMMON_RESPONSE_OPCODE}, accept): in the control phase with no summon pending, in '
                             f'the treatment phase '
                             f'{value["after_ms"]} ms after the trigger cast, right after a {PENDING_METRIC} read '
                             f'that must be 1 (else the trial is unmeasured); the entry\'s own reading follows the '
                             f'wait after the answer.')


def model(spec, value: dict) -> dict:
    return {NAME: {**value, 'pending_label': pending_label(spec)}}


def verdict(verdict, run, recorded: dict):
    if verdict.status == 'unmeasured':
        return verdict
    pending = run.values.get(recorded['pending_label'])
    if pending is None:
        return replace(verdict, status='unmeasured', explanation=f'{verdict.explanation}; {NAME}: the pending '
                                                                 f'summon was not read before the answer')
    if pending != 1:
        return replace(verdict, status='unmeasured', explanation=f'{verdict.explanation}; {NAME}: {pending:g} '
                                                                 f'summon pending when the ally answered, not 1')
    return replace(verdict, explanation=f'{verdict.explanation}; {NAME}: the summon was pending when '
                                        f'{recorded["ally"]} accepted')
