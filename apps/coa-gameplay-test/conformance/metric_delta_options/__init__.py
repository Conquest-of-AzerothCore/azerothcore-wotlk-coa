from functools import cache
from importlib import import_module
import pkgutil


@cache
def option_modules() -> tuple:
    found = [import_module(f'{__name__}.{module.name}') for module in pkgutil.iter_modules(__path__)
             if not module.name.startswith('test_')]
    return tuple(sorted(found, key=lambda module: (module.ORDER, module.NAME)))


def option_rows(table: str) -> dict:
    return {key: value for module in option_modules() for key, value in getattr(module, table, {}).items()}


def parsed_options(entry: dict) -> tuple[tuple[str, object], ...]:
    return tuple((module.NAME, module.parse(entry[module.NAME])) for module in option_modules()
                 if entry.get(module.NAME) is not None)


def forbids_expected(entry: dict) -> bool:
    return any(getattr(module, 'FORBIDS_EXPECTED', False) and entry.get(module.NAME) is not None
               for module in option_modules())


def checked_options(spec):
    present = dict(spec.options)
    for module in option_modules():
        if hasattr(module, 'check'):
            module.check(spec, present.get(module.NAME))


def option_class_file(class_file: dict, spec, records) -> dict:
    present = dict(spec.options)
    for module in option_modules():
        if module.NAME in present and hasattr(module, 'class_file'):
            class_file = module.class_file(class_file, spec, present[module.NAME], records)
    return class_file


def option_fixtures(class_file: dict, spec, scenario: dict):
    present = dict(spec.options)
    for module in option_modules():
        if module.NAME in present and hasattr(module, 'fixtures'):
            module.fixtures(class_file, spec, present[module.NAME], scenario)


def option_phase_steps(spec, after: bool) -> list[dict]:
    present = dict(spec.options)
    return [step for module in option_modules() if module.NAME in present and hasattr(module, 'phase_steps')
            for step in module.phase_steps(spec, present[module.NAME], after)]


def option_attack_phase_steps(spec, after: bool) -> list[dict]:
    present = dict(spec.options)
    return [step for module in option_modules() if module.NAME in present and hasattr(module, 'attack_phase_steps')
            for step in module.attack_phase_steps(spec, present[module.NAME], after)]


def option_swing_steps(spec, records, swing_ms: int, after: bool) -> list[dict] | None:
    present = dict(spec.options)
    blocks = [module.swing_steps(spec, present[module.NAME], records, swing_ms, after) for module in option_modules()
              if module.NAME in present and hasattr(module, 'swing_steps')]
    if len(blocks) > 1:
        raise ValueError(f'{spec.spell} sets more than one option that replaces its attack_swings swings')
    return blocks[0] if blocks else None


def option_model(spec) -> dict:
    present = dict(spec.options)
    return {key: value for module in option_modules() if module.NAME in present and hasattr(module, 'model')
            for key, value in module.model(spec, present[module.NAME]).items()}


def option_setup_cast_steps(spec, index: int, after: bool) -> list[dict]:
    present = dict(spec.options)
    return [step for module in option_modules() if module.NAME in present and hasattr(module, 'setup_cast_steps')
            for step in module.setup_cast_steps(spec, present[module.NAME], index, after)]


def option_setup_cast_target(spec, index: int) -> str | None:
    present = dict(spec.options)
    return next((module.setup_cast_target(spec, present[module.NAME], index) for module in option_modules()
                 if module.NAME in present and hasattr(module, 'setup_cast_target')), None)


def option_trigger_cast(spec, step: dict) -> dict:
    present = dict(spec.options)
    for module in option_modules():
        if module.NAME in present and hasattr(module, 'trigger_cast'):
            step = module.trigger_cast(spec, present[module.NAME], step)
    return step


def option_after_trigger_steps(spec, after: bool) -> list[dict]:
    present = dict(spec.options)
    modules = [module for module in option_modules()
               if module.NAME in present and hasattr(module, 'after_trigger_steps')]
    modules.sort(key=lambda module: not (hasattr(module, 'after_trigger_first')
                                         and module.after_trigger_first(present[module.NAME])))
    return [step for module in modules for step in module.after_trigger_steps(spec, present[module.NAME], after)]


def option_verdict(verdict, run, model: dict):
    for module in option_modules():
        if module.NAME in model and hasattr(module, 'verdict'):
            verdict = module.verdict(verdict, run, model[module.NAME])
    return verdict


class OptionRun:
    def __init__(self, run, values: dict):
        self._run = run
        self.values = values

    def __getattr__(self, name):
        return getattr(self._run, name)


def option_run(run, model: dict):
    values = run.values
    for module in option_modules():
        if module.NAME in model and hasattr(module, 'run_values'):
            values = module.run_values(values, model[module.NAME])
    return run if values is run.values else OptionRun(run, values)
