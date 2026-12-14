import unittest

from procs import proc_chance
from profile import DBC_DIR, load_class_file

PRIMALIST_CLASS_ID = 31
TERRASMASH = 706220


def terrasmash(class_file: dict, **changes) -> dict:
    entry = next(entry for entry in class_file['procs'] if entry['aura'] == TERRASMASH)
    return {**entry, **changes}


@unittest.skipUnless(DBC_DIR.is_dir(), f'server DBC set not found at {DBC_DIR}')
class LiteralChanceTest(unittest.TestCase):
    def setUp(self):
        self.primalist = load_class_file(PRIMALIST_CLASS_ID)

    def test_a_literal_chance_the_streamed_tooltip_prints_is_the_expected_chance(self):
        self.assertEqual(proc_chance(self.primalist, terrasmash(self.primalist)), 60.0)

    def test_a_literal_chance_the_tooltip_does_not_print_is_refused(self):
        with self.assertRaisesRegex(ValueError, 'shows no literal chance 45%'):
            proc_chance(self.primalist, terrasmash(self.primalist, chance_token='45%'))

    def test_the_replaced_token_is_no_longer_read(self):
        with self.assertRaisesRegex(ValueError, r'shows no chance token \$h'):
            proc_chance(self.primalist, terrasmash(self.primalist, chance_token='$h'))


if __name__ == '__main__':
    unittest.main()
