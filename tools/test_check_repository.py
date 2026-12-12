import unittest

import check_repository


class ClientFileTests(unittest.TestCase):
    def test_read_only_blp_tools_are_allowed(self):
        for name in ['tools/inspect_blp.py', 'tools/blp_reader.py', 'apps/coa-dbc/read_blp_header.py',
                     'tools/inspect_blp2.py']:
            with self.subTest(name=name):
                self.assertIsNone(check_repository.client_file(name))

    def test_blp_tools_are_client_tools_unless_read_only(self):
        for name in ['tools/png2blp.py', 'tools/convert_to_blp.py', 'tools/blp_converter.ps1',
                     'tools/build_blp_atlas.sh', 'tools/BlpEncoder.js', 'tools/blp_export.py',
                     'tools/create_blp.py', 'tools/generate_blp.py', 'tools/to_blp.py', 'tools/blp.py',
                     'tools/blp_tool.sh', 'tools/blp2png.py', 'tools/read_and_convert_blp.py']:
            with self.subTest(name=name):
                self.assertEqual(check_repository.client_file(name),
                                 'client packaging/patching tool (.agents/rules/client-files.md)')

    def test_client_packaging_and_patching_tools_still_fail(self):
        for name in ['tools/patch_prestige_client.py', 'tools/package_hotspot_client.py',
                     'tools/make_client_patch.sh', 'tools/client_builder.ps1']:
            with self.subTest(name=name):
                self.assertEqual(check_repository.client_file(name),
                                 'client packaging/patching tool (.agents/rules/client-files.md)')

    def test_new_files_in_former_leftover_directories_fail(self):
        self.assertEqual(check_repository.client_file('modules/mod-ethereal-bazaar/client-art/new.blp'),
                         'client file (.agents/rules/client-files.md)')
        self.assertEqual(check_repository.client_file('modules/mod-ethereal-bazaar/data/new.blp'),
                         'client asset (.agents/rules/client-files.md)')

    def test_leftovers_are_exact_existing_paths(self):
        for name in check_repository.CLIENT_LEFTOVERS:
            with self.subTest(name=name):
                self.assertFalse(name.endswith('/'))
                self.assertTrue((check_repository.ROOT / name).is_file())


if __name__ == '__main__':
    unittest.main()
