from pathlib import Path
import subprocess
import tempfile
import unittest

from check_change_boundaries import RESERVED_ID_OWNERS, RESERVED_ID_RANGES, added_lines, reserved_ids, violations


def ids(text):
    return [entry['id'] for entry in reserved_ids([('rev.sql', 1, text)])]


class BoundaryTests(unittest.TestCase):
    def test_pending_migrations_are_allowed(self):
        self.assertEqual(violations(['data/sql/updates/pending_db_world/rev.sql', 'src/server/file.cpp']), [])

    def test_all_other_sql_changes_require_an_explicit_exception(self):
        paths = ['data/sql/base/world.sql', 'data/sql/archive/rev.sql', 'data/sql/updates/db_world/rev.sql',
                 'data/sql/create/create.sql', 'modules/example/data.sql',
                 'data/sql/updates/pending_db_world_fake.sql']
        self.assertEqual(violations(paths), paths)
        self.assertEqual(violations(paths, allow_historical_sql=True), [])


class ReservedIdTests(unittest.TestCase):
    def test_both_ends_of_every_range_are_reserved(self):
        for low, high in RESERVED_ID_RANGES:
            with self.subTest(low=low, high=high):
                self.assertEqual(ids(f'INSERT INTO `t` VALUES ({low},1),({high},2);'), [low, high])

    def test_neighbours_of_the_ranges_stay_free(self):
        self.assertEqual(ids('(9422785),(9422999),(9424000),(9429001),(9429100),(9583999),(9600000),'
                             '(9999872),(9999876)'), [])

    def test_only_whole_integers_count(self):
        self.assertEqual(ids("-0.9594482, 11024.9584012, 9584000.5, 'f9584012a', x9584000, id_9423100, "
                             "x9584000U, 0x9584000UL, 9584000UL_value"), [])
        self.assertEqual(ids('WHERE `guid` BETWEEN 9999873 AND 9999875; -- 9423500'), [9999873, 9999875, 9423500])

    def test_findings_name_the_path_and_line(self):
        for suffix in ('', 'u', 'U', 'l', 'L', 'ULL', 'llu'):
            with self.subTest(suffix=suffix):
                self.assertEqual(reserved_ids([('a.cpp', 7, f'SPELL = 9590000{suffix},')]),
                                 [{'path': 'a.cpp', 'line': 7, 'id': 9590000}])

    def test_only_the_listed_owner_files_may_use_reserved_ids(self):
        for path in RESERVED_ID_OWNERS:
            with self.subTest(path=path):
                self.assertEqual(reserved_ids([(path, 1, '(9584000)')]), [])
                copy = path.replace('.sql', '_copy.sql')
                self.assertEqual(reserved_ids([(copy, 1, '(9584000)')]), [{'path': copy, 'line': 1, 'id': 9584000}])


class AddedLinesTests(unittest.TestCase):
    def git(self, root, *args):
        subprocess.run(['git', '-c', 'user.name=test', '-c', 'user.email=test@example.invalid',
                        '-c', 'core.autocrlf=false', *args], cwd=root, check=True, capture_output=True)

    def test_only_added_sql_and_cpp_lines_and_untracked_files_are_read(self):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            self.git(root, 'init', '-q')
            (root / 'old.sql').write_text('-- 9584000 kept\nDELETE FROM t;\n', encoding='utf-8')
            (root / 'notes.md').write_text('9584000\n', encoding='utf-8')
            self.git(root, 'add', '.')
            self.git(root, 'commit', '-q', '-m', 'base')
            (root / 'old.sql').write_text('-- 9584000 kept\nDELETE FROM t WHERE id = 9423001;\nSELECT 1;\n',
                                          encoding='utf-8')
            (root / 'notes.md').write_text('9584000\n9584001\n', encoding='utf-8')
            (root / 'new.cpp').write_text('int a;\nint b = 9999874;\n', encoding='utf-8')
            found = reserved_ids(added_lines('HEAD', root))
        self.assertEqual(found, [{'path': 'old.sql', 'line': 2, 'id': 9423001},
                                 {'path': 'new.cpp', 'line': 2, 'id': 9999874}])


if __name__ == '__main__':
    unittest.main()
