from dataclasses import replace

NAME = 'game_time_anchor'
ORDER = 46
REQUIRED_KEYS = {'after', 'source'}
KEYS = REQUIRED_KEYS | {'expired', 'setup_spell', 'learn'}


def parsed_window(raw, moment: str) -> list[int]:
    if (not isinstance(raw, list) or len(raw) != 2 or not all(type(bound) is int for bound in raw)
            or not 0 < raw[0] <= raw[1]):
        raise ValueError(f'game_time_anchor {moment} window {raw!r} needs two whole milliseconds 0 < low <= high')
    return list(raw)


def parse(raw) -> dict:
    if (not isinstance(raw, dict) or not REQUIRED_KEYS <= set(raw) <= KEYS or ('setup_spell' in raw) == ('learn' in raw)
            or raw.get('learn', True) is not True):
        raise ValueError(f'game_time_anchor is {{"setup_spell": id or "learn": true, "after": [low, high], optional '
                         f'"expired": [low, high], "source": text}}, not {raw!r}')
    if 'learn' not in raw and (type(raw['setup_spell']) is not int or raw['setup_spell'] <= 0):
        raise ValueError(f'game_time_anchor setup_spell must be a spell id, not {raw["setup_spell"]!r}')
    if not isinstance(raw['source'], str) or not raw['source'].strip():
        raise ValueError('game_time_anchor source cites the duration the windows bracket')
    after = parsed_window(raw['after'], 'after')
    expired = parsed_window(raw['expired'], 'expired') if 'expired' in raw else None
    if expired is not None and expired[0] <= after[1]:
        raise ValueError(f'game_time_anchor expired window {expired} must open after the after window {after}')
    anchor = {'setup_spell': raw.get('setup_spell'), 'after': after, 'expired': expired, 'source': raw['source']}
    return {**anchor, 'learn': True} if 'learn' in raw else anchor


def check(spec, anchor):
    if anchor is None:
        return
    if spec.game_time is None or spec.attack_swings:
        raise ValueError(f'{spec.spell} game_time_anchor moves no stamp of its own: it needs game_time around a '
                         f'trigger cast')
    if (anchor['expired'] is None) != (spec.expiry_wait_ms is None):
        raise ValueError(f'{spec.spell} game_time_anchor has an expired window exactly when the entry reads an expiry')
    if anchor.get('learn') and spec.setup_only_after:
        raise ValueError(f'{spec.spell} game_time_anchor learn needs a gate learn, not setup_only_after')
    if not anchor.get('learn') and (anchor['setup_spell'] not in spec.setup_casts
                                    or anchor['setup_spell'] == spec.trigger_spell):
        raise ValueError(f'{spec.spell} game_time_anchor anchors on one of its setup casts, not on the trigger')


def anchored_step(spec, anchor: dict) -> tuple[str, int]:
    return ('learn', spec.spell if spec.gate_spell is None else spec.gate_spell) if anchor.get('learn') else \
        ('cast', anchor['setup_spell'])


def anchor_label(spec, anchor: dict) -> str:
    action, spell = anchored_step(spec, anchor)
    return f'{spec.spell} game_time {"learn" if action == "learn" else "setup"} {spell}'


def fixtures(class_file: dict, spec, anchor: dict, scenario: dict):
    from behaviours import BEFORE, game_time_labels, metric_delta_label
    from profile import CASTER, measurement
    steps = scenario['steps']
    labels = [step.get('label') for step in steps]
    stamp = labels.index(game_time_labels(spec)[0])
    before = labels.index(metric_delta_label(spec, BEFORE))
    action, spell = anchored_step(spec, anchor)
    first = 0 if action == 'learn' else before + 1
    setups = [index for index in range(first, stamp) if steps[index].get('action') == action
              and steps[index].get('actor') == CASTER and steps[index].get('spell') == spell]
    if not setups:
        raise ValueError(f'{spec.spell} game_time_anchor finds no treatment {action} of {spell} before the trigger')
    steps.insert(setups[-1], measurement(anchor_label(spec, anchor), CASTER, 'game_time_ms'))
    windows = f'the after reading {anchor["after"][0]}..{anchor["after"][1]} ms' + (
        f' and the expired reading {anchor["expired"][0]}..{anchor["expired"][1]} ms'
        if anchor['expired'] is not None else '')
    moment = 'the learn' if action == 'learn' else 'the treatment phase\'s last setup cast'
    scenario['contract'] += (f' The game time is also read right before {moment} of {spell}, and {windows} after '
                             f'that {action} must hold ({anchor["source"]}).')


def model(spec, anchor: dict) -> dict:
    from behaviours import game_time_labels
    _, after_stamp, expired_stamp = game_time_labels(spec)
    reads = [('after', after_stamp, anchor['after'])]
    if anchor['expired'] is not None:
        reads.append(('expired', expired_stamp, anchor['expired']))
    learned = {'learn': True, 'anchor_text': f'the learn of {anchored_step(spec, anchor)[1]}'} \
        if anchor.get('learn') else {}
    return {NAME: {'setup_spell': anchor['setup_spell'], 'anchor_label': anchor_label(spec, anchor),
                   'reads': [list(read) for read in reads], 'source': anchor['source'], **learned}}


def verdict(verdict, run, anchor: dict):
    if verdict.status == 'unmeasured':
        return verdict
    origin = anchor.get('anchor_text') or f'the setup cast of {anchor["setup_spell"]}'
    start = run.values.get(anchor['anchor_label'])
    if start is None or any(run.values.get(label) is None for _, label, _ in anchor['reads']):
        return replace(verdict, status='unmeasured',
                       explanation=f'{verdict.explanation}; a game-time stamp from {origin} is missing, so the '
                                   f'reading\'s time after it is not known')
    texts, inside = [], True
    for moment, label, (low, high) in anchor['reads']:
        elapsed = run.values[label] - start
        inside = inside and low <= elapsed <= high
        texts.append(f'the {moment} reading at {elapsed:g} ms of game time after {origin} (window {low:g}..{high:g} '
                     f'ms)')
    explanation = f'{verdict.explanation}; {", ".join(texts)}'
    if not inside:
        return replace(verdict, status='alert', explanation=f'{explanation}: a reading falls outside its window '
                                                            f'from {origin.rsplit(" of ", 1)[0]}, so the bracket is '
                                                            f'not proven')
    return replace(verdict, explanation=explanation)
