from pathlib import Path
import runpy
import struct

HERE = Path(__file__).resolve().parent
STREAMED = HERE.parent / "coa-gameplay-test" / "conformance" / "streamed.py"
streamed_texts = runpy.run_path(str(STREAMED))["streamed_texts"]
tool = runpy.run_path(str(HERE / "primalist_tooltips.py"))
TEXTS = tool["TEXTS"]
FIELD_DESCRIPTION_ENUS = tool["FIELD_DESCRIPTION_ENUS"]
FIELD_TOOLTIP_ENUS = tool["FIELD_TOOLTIP_ENUS"]
SQL_FILE = "rev_20261129_40_primalist_client_texts.sql"
UNRELATED_SPELL = 42


def make_dbc(spell_ids=None, override=None):
    ids = (*TEXTS, UNRELATED_SPELL) if spell_ids is None else spell_ids
    strings = bytearray(b"\0Unrelated\0")
    rows = []
    for spell_id in ids:
        row = [0] * 234
        row[0] = spell_id
        row[FIELD_DESCRIPTION_ENUS] = 1
        for field, (old, _) in TEXTS.get(spell_id, {}).items():
            text = (override or {}).get((spell_id, field), old)
            row[field] = len(strings)
            strings += text + b"\0"
        rows.extend(row)
    header = struct.pack("<4s4I", b"WDBC", len(ids), 234, 936, len(strings))
    return header + struct.pack(f"<{len(rows)}I", *rows) + bytes(strings)


def field_text(raw, spell_id, field):
    count = struct.unpack_from("<I", raw, 4)[0]
    strings_at = 20 + count * 936
    for index in range(count):
        record = 20 + index * 936
        if struct.unpack_from("<I", raw, record)[0] == spell_id:
            offset = strings_at + struct.unpack_from("<I", raw, record + field * 4)[0]
            return raw[offset:raw.index(b"\0", offset)]
    raise AssertionError(f"spell {spell_id} missing from candidate")


def assert_rejected(raw):
    try:
        tool["transform"](raw)
    except ValueError:
        return
    raise AssertionError("Invalid Primalist Spell.dbc was accepted")


def main():
    raw = make_dbc()
    result = tool["transform"](raw)
    assert tool["transform"](result) == result
    for spell_id, updates in TEXTS.items():
        for field, (old, new) in updates.items():
            assert old != new, (spell_id, field)
            assert field_text(result, spell_id, field) == new, (spell_id, field)
    assert field_text(result, UNRELATED_SPELL, FIELD_DESCRIPTION_ENUS) == b"Unrelated"

    rows = {spell_id: row for spell_id, row in streamed_texts().items() if row.file == SQL_FILE}
    assert set(rows) == set(TEXTS), sorted(set(rows) ^ set(TEXTS))
    for spell_id, updates in TEXTS.items():
        assert rows[spell_id].description.encode() == updates[FIELD_DESCRIPTION_ENUS][1], spell_id
        tooltip = updates.get(FIELD_TOOLTIP_ENUS)
        assert rows[spell_id].tooltip == (None if tooltip is None else tooltip[1].decode()), spell_id

    first = next(iter(TEXTS))
    assert_rejected(make_dbc(spell_ids=tuple(TEXTS)[1:]))
    assert_rejected(make_dbc(spell_ids=(*TEXTS, first)))
    assert_rejected(make_dbc(override={(first, FIELD_DESCRIPTION_ENUS): b"Unexpected text"}))
    print(f"PASS: {len(TEXTS)} Primalist client texts match {SQL_FILE}, idempotence and invalid-row rejection")


if __name__ == "__main__":
    main()
