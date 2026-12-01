import json
from pathlib import Path
import tempfile
import unittest

import check_source


COA = check_source.COA


def seed(root, files, shared, no_effect):
    for name, text in files.items():
        path = root / COA / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text, encoding='utf-8')
    snapshots = root / check_source.SNAPSHOTS
    snapshots.mkdir(parents=True)
    for class_id, class_name in [(19, 'templar'), (21, 'ranger')]:
        (snapshots / f'{class_name}.json').write_text(
            json.dumps({'class_id': class_id, 'class_name': class_name, 'generations': {}}), encoding='utf-8')
    data = root / check_source.COA_FILE_CLASSES
    data.parent.mkdir(parents=True, exist_ok=True)
    data.write_text(json.dumps({'shared': shared, 'no_effect': no_effect}), encoding='utf-8')


class ClassFileTests(unittest.TestCase):
    def test_class_file_owner_follows_the_prefix_boundary(self):
        classes = {'shared': [COA + 'AscensionGuardianTravel.cpp', COA + 'AscensionGuardianTravelPolicy.h'],
                   'no_effect': {}}
        owned = {'AscensionWitchDoctorAuras.cpp': 13, 'AscensionWitchHunterStake.h': 15,
                 'AscensionTemplar.cpp': 19, 'AscensionTemplar.h': 19, 'AscensionSunClericAuras.cpp': 27,
                 'AscensionPrimalistTotem.cpp': 31, 'AscensionVenomancerWasp.cpp': 29,
                 'AscensionGuardianDrums.cpp': 18}
        for name, class_id in owned.items():
            with self.subTest(name=name):
                self.assertEqual(check_source.class_file_owner(COA + name, classes), class_id)
        for path in [COA + 'AscensionGuardianTravel.cpp', COA + 'AscensionGuardianTravelPolicy.h',
                     COA + 'AscensionTemplars.cpp', COA + 'AscensionTemplar.txt',
                     COA + 'x/AscensionTemplarA.cpp', COA + 'AscensionCompat.cpp',
                     'src/server/game/Entities/Unit/Unit.cpp']:
            with self.subTest(path=path):
                self.assertIsNone(check_source.class_file_owner(path, classes))

    def test_no_prefix_extends_another_at_a_word_boundary(self):
        prefixes = [prefix for prefix, _ in check_source.CLASS_FILE_PREFIXES.values()]
        self.assertEqual(len(prefixes), 21)
        for shorter in prefixes:
            for longer in prefixes:
                if longer != shorter and longer.startswith(shorter):
                    self.assertFalse(longer[len(shorter)].isupper(), (shorter, longer))

    def test_every_finished_class_has_a_prefix_and_every_prefix_has_files(self):
        self.assertLessEqual({entry['class_id'] for entry in check_source.finished_classes()},
                             set(check_source.CLASS_FILE_PREFIXES))
        names = [path.name for path in (check_source.ROOT / COA).iterdir()]
        classes = check_source.coa_file_classes()
        for class_id, (prefix, _) in check_source.CLASS_FILE_PREFIXES.items():
            with self.subTest(class_id=class_id):
                self.assertTrue(any(check_source.class_file_owner(COA + name, classes) == class_id
                                    for name in names))

    def test_the_data_file_is_sorted_with_one_line_reasons(self):
        classes = check_source.coa_file_classes()
        self.assertEqual(classes['shared'], sorted(set(classes['shared'])))
        self.assertEqual(list(classes['no_effect']), sorted(classes['no_effect']))
        for path, reason in classes['no_effect'].items():
            with self.subTest(path=path):
                self.assertTrue(reason.strip())
                self.assertNotIn('\n', reason)

    def test_every_coa_source_file_is_in_exactly_one_category(self):
        self.assertEqual(check_source.classification_errors(), [])

    def test_only_the_reviewed_no_effect_file_names_a_finished_class(self):
        naming = [path for path in check_source.coa_file_classes()['no_effect']
                  if check_source.names_finished_class(path)]
        self.assertEqual(naming, [COA + 'AscensionAccountInfo.cpp'])

    def test_classification_errors_find_each_defect(self):
        files = {'AscensionNewHelper.cpp': '', 'AscensionBoth.cpp': '', 'AscensionTemplarExtra2.cpp': '',
                 'AscensionTemplarExtra.cpp': 'CLASS_RANGER',
                 'AscensionVenomancerX.cpp': '#include "AscensionTemplarLibrams.h"',
                 'AscensionVenomancerY.cpp': '#  include "AscensionTemplarLibrams.h"',
                 'AscensionTemplarOwn.cpp': 'CLASS_MONK', 'AscensionClassyThing.cpp': 'CLASS_MONKEY',
                 'AscensionPlain.cpp': 'CLASS_RANGER', 'AscensionRangerMonkey.cpp': 'CLASS_MONKEY',
                 'nested/AscensionTemplarA.cpp': ''}
        shared = [COA + 'AscensionBoth.cpp', COA + 'AscensionClassyThing.cpp', COA + 'AscensionGhost.cpp',
                  COA + 'AscensionPlain.cpp']
        no_effect = {COA + 'AscensionBoth.cpp': 'listed twice', COA + 'AscensionTemplarExtra2.cpp': 'matches'}
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            seed(root, files, shared, no_effect)
            errors = check_source.classification_errors(root)
        self.assertEqual(errors, [
            COA + 'AscensionBoth.cpp: listed in both shared and no_effect',
            COA + 'AscensionGhost.cpp: listed but not a file',
            COA + 'AscensionNewHelper.cpp: in no category',
            COA + 'AscensionTemplarExtra.cpp: owned by class 19 but names another finished class',
            COA + 'AscensionTemplarExtra2.cpp: no_effect file matches a class prefix',
            COA + 'AscensionVenomancerX.cpp: owned by class 29 but names another finished class',
            COA + 'AscensionVenomancerY.cpp: owned by class 29 but names another finished class',
            COA + 'nested/AscensionTemplarA.cpp: in no category',
        ])

    def test_a_finished_class_without_generations_still_prints(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            seed(root, {'AscensionTemplarA.cpp': ''}, [], {})
            reruns = check_source.conformance_reruns([COA + 'AscensionTemplarA.cpp'], root)
        self.assertEqual(reruns['classes'], [])
        self.assertIn('AscensionTemplarA.cpp (templar 19)', check_source.rerun_text(reruns))


if __name__ == '__main__':
    unittest.main()
