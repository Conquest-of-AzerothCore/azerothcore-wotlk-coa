from pathlib import Path
import unittest

ROOT = Path(__file__).resolve().parents[3]


class ManastormInterfaceIntegration(unittest.TestCase):
    def test_trusted_addon_is_also_sent_to_client(self):
        source = (ROOT / "src/server/coa/AscensionCompat.cpp").read_text()
        secure = source.split("secureAscensionAddons = {", 1)[1].split("};", 1)[0]
        sent = source.split("ascensionAddons = {", 1)[1].split("};", 1)[0]
        name = '"Ascension_Manastorm"'
        self.assertEqual(secure.count(name), 1)
        self.assertEqual(sent.count(name), 1)
        self.assertIn('name.starts_with("Blizzard_") || secureAscensionAddons.contains(name)', source)


if __name__ == "__main__":
    unittest.main()
