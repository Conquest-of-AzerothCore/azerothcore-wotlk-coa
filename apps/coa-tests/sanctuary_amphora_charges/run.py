from pathlib import Path
import sqlite3

ROOT = Path(__file__).resolve().parents[3]
SQL = ROOT / "data/sql/updates/pending_db_characters/rev_20261213_01_sanctuary_amphora_charges.sql"


def main():
    db = sqlite3.connect(":memory:")
    db.create_function("CONCAT", -1, lambda *values: "".join(values))
    db.execute("CREATE TABLE item_instance (guid INTEGER, itemEntry INTEGER, charges TEXT)")
    db.executemany("INSERT INTO item_instance VALUES (?, ?, ?)", [
        (1, 558971, "0 0 0 0 0 "),
        (2, 558971, "0 12 -3 4 5 "),
        (3, 558971, "-1 0 0 0 0 "),
        (4, 558971, "10 0 0 0 0 "),
        (5, 558972, "0 0 0 0 0 "),
        (6, 558971, None),
    ])
    sql = SQL.read_text(encoding="utf-8")
    expected = [
        (1, 558971, "-1 0 0 0 0 "),
        (2, 558971, "-1 12 -3 4 5 "),
        (3, 558971, "-1 0 0 0 0 "),
        (4, 558971, "10 0 0 0 0 "),
        (5, 558972, "0 0 0 0 0 "),
        (6, 558971, None),
    ]
    for _ in range(2):
        db.executescript(sql)
        assert db.execute("SELECT guid, itemEntry, charges FROM item_instance ORDER BY guid").fetchall() == expected
    print("PASS: amphora charges repaired, other values preserved, migration idempotent")


if __name__ == "__main__":
    main()
