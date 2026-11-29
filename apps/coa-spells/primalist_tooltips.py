import argparse
from pathlib import Path
import struct

FIELD_DESCRIPTION_ENUS = 170
FIELD_TOOLTIP_ENUS = 187

TOTEMIC_SMASH_RANKS = (800178, 803914, 802553, 802554, 802555, 802556, 802557)
TOTEMIC_SMASH_OLD = (
    b"Smash an enemy for $s1% Weapon Damage plus ${$m3+0}.\r\n\r\n"
    b"Deals an additional ${$m2+$AP*0.35} damage to up to $500945i enemies within $500945a1 yds."
)
TOTEMIC_SMASH_NEW = (
    b"Smash an enemy for $s1% Weapon Damage plus ${$m3+0}.\r\n\r\n"
    b"Deals an additional ${$m2+$AP*0.35} damage to enemies within $500945a1 yds."
)

EARTHS_RAGE = 806068
EARTHS_RAGE_DESCRIPTION_OLD = (
    b"Increases movement speed by ${$m1}% and haste by ${$m2}% for $d, stacking $u times."
)
EARTHS_RAGE_DESCRIPTION_NEW = (
    b"Increases movement speed by ${$m1}% and melee haste by ${$m2}% for $d, stacking $u times."
)
EARTHS_RAGE_TOOLTIP_OLD = (
    b"Movement speed increased by ${$w1}% and haste increased by ${$w2}% per stack."
)
EARTHS_RAGE_TOOLTIP_NEW = (
    b"Movement speed increased by ${$w1}% and melee haste increased by ${$w2}% per stack."
)

PRIMAL_SHRED_BLEEDS = {
    500940: 504669, 502725: 504670, 502726: 504671, 502727: 504672, 502728: 504673,
    502729: 504674, 502730: 504675, 502731: 504676, 502732: 504684, 502733: 504669,
}
PRIMAL_SHRED_AP_COEFFICIENT = {502733: b"0.08"}
PRIMAL_SHRED_DBC_TICK_TOKEN = {502728: b"$5046731"}


def primal_shred_text(spell_id: int, tick_count: bytes) -> bytes:
    bleed = str(PRIMAL_SHRED_BLEEDS[spell_id]).encode()
    coefficient = PRIMAL_SHRED_AP_COEFFICIENT.get(spell_id, b"0.05")
    return (
        b"Command your pet to shred up to $i enemies within $" + bleed + b"a1 yds, causing them to bleed, dealing ${"
        + tick_count + b"*($" + bleed + b"m1+$" + bleed + b"ppl1+$AP*" + coefficient
        + b")} Physical damage over $" + bleed + b"d."
    )


def primal_shred_old(spell_id: int) -> bytes:
    bleed = str(PRIMAL_SHRED_BLEEDS[spell_id]).encode()
    ticks = PRIMAL_SHRED_DBC_TICK_TOKEN.get(spell_id, b"$" + bleed + b"t1")
    return primal_shred_text(spell_id, b"($" + bleed + b"d*1000/" + ticks + b")")


def primal_shred_new(spell_id: int) -> bytes:
    bleed = str(PRIMAL_SHRED_BLEEDS[spell_id]).encode()
    return primal_shred_text(spell_id, b"(($" + bleed + b"d*1000/$" + bleed + b"t1)+1)")


MOUNTAIN_THANE_RANK_2 = 681479
MOUNTAIN_THANE_OLD = (
    b"Increases your Stamina by $s1% and causes |cffffffffEarth's Rage|r to stack 1 additional times."
)
MOUNTAIN_THANE_NEW = (
    b"Increases your Stamina by $s1% and causes |cffffffffEarth's Rage|r to stack 2 additional times."
)

MOUNTAIN_HAMMER_RANKS = (681130, 681420, 681421, 681422, 681423, 681424)
MOUNTAIN_HAMMER_TAIL = (
    b"[ and up to $x nearby enemies,][] dealing ${$m1+0+$spn*0.355+$AP*0.155} Physical damage "
    b"and stunning them for $d."
)
MOUNTAIN_HAMMER_OLD = b"Throw a hammer at an enemy$?s680405" + MOUNTAIN_HAMMER_TAIL
MOUNTAIN_HAMMER_NEW = b"Throw a hammer at an enemy$?s681435" + MOUNTAIN_HAMMER_TAIL

SEISMIC_SPIKE_RANKS = (804433, 560171, 560172, 560173, 560174, 560175, 582532)
SEISMIC_SPIKE_TAIL = (
    b" nearby enemies, dealing ${$m1+0+$spn*1.2675+$AP*0.12675} Physical damage.\r\n\r\n"
    b"Generates $/10;681356s1 Rage for each target struck.$?s92149[\r\n\r\n"
    b"Generates 1 |cffc6a36aEarthshaping|r.][]\r\n\r\n"
    b"@ext:Shares a cooldown with other |CffffffffSeismic|r spells.:ext@"
)
SEISMIC_SPIKE_HEAD = b"Bring forth a massive stalagmite from the ground beneath an enemy and up to "
SEISMIC_SPIKE_OLD = SEISMIC_SPIKE_HEAD + b"$?s706173[6][4]" + SEISMIC_SPIKE_TAIL
SEISMIC_SPIKE_NEW = SEISMIC_SPIKE_HEAD + b"4" + SEISMIC_SPIKE_TAIL


def dreamway(destination: bytes, zone: bytes) -> bytes:
    return (
        b"Creates a |cffffffffDreamway|r to |cFFFFFFFF" + destination + b"|r in " + zone
        + b", allowing party and raid members to teleport there. Lasts $d."
    )


TEXTS = {
    **{spell_id: {FIELD_DESCRIPTION_ENUS: (TOTEMIC_SMASH_OLD, TOTEMIC_SMASH_NEW)}
       for spell_id in TOTEMIC_SMASH_RANKS},
    EARTHS_RAGE: {
        FIELD_DESCRIPTION_ENUS: (EARTHS_RAGE_DESCRIPTION_OLD, EARTHS_RAGE_DESCRIPTION_NEW),
        FIELD_TOOLTIP_ENUS: (EARTHS_RAGE_TOOLTIP_OLD, EARTHS_RAGE_TOOLTIP_NEW),
    },
    **{spell_id: {FIELD_DESCRIPTION_ENUS: (primal_shred_old(spell_id), primal_shred_new(spell_id))}
       for spell_id in PRIMAL_SHRED_BLEEDS},
    MOUNTAIN_THANE_RANK_2: {FIELD_DESCRIPTION_ENUS: (MOUNTAIN_THANE_OLD, MOUNTAIN_THANE_NEW)},
    **{spell_id: {FIELD_DESCRIPTION_ENUS: (MOUNTAIN_HAMMER_OLD, MOUNTAIN_HAMMER_NEW)}
       for spell_id in MOUNTAIN_HAMMER_RANKS},
    **{spell_id: {FIELD_DESCRIPTION_ENUS: (SEISMIC_SPIKE_OLD, SEISMIC_SPIKE_NEW)}
       for spell_id in SEISMIC_SPIKE_RANKS},
    809937: {FIELD_DESCRIPTION_ENUS: (dreamway(b"Bough Shadow", b"Duskwood"),
                                      dreamway(b"The Twilight Grove", b"Duskwood"))},
    809938: {FIELD_DESCRIPTION_ENUS: (dreamway(b"Bough Shadow", b"The Hinterlands"),
                                      dreamway(b"Seradane", b"The Hinterlands"))},
}


def read_cstring(strings: bytearray, offset: int) -> bytes:
    return bytes(strings[offset:strings.index(b"\0", offset)])


def transform(raw: bytes) -> bytes:
    magic, count, fields, size, strings_size = struct.unpack_from("<4s4I", raw)
    if magic != b"WDBC" or fields != 234 or size != 936 or len(raw) != 20 + count * size + strings_size:
        raise ValueError("Expected a complete 234-field CoA Spell.dbc")
    strings_at = 20 + count * size
    records = bytearray(raw[20:strings_at])
    strings = bytearray(raw[strings_at:])
    row_offsets = {}
    for index in range(count):
        spell_id = struct.unpack_from("<I", records, index * size)[0]
        if spell_id in TEXTS and spell_id in row_offsets:
            raise ValueError(f"Duplicate Spell.dbc row for spell {spell_id}")
        row_offsets[spell_id] = index * size
    for spell_id, updates in TEXTS.items():
        if spell_id not in row_offsets:
            raise ValueError(f"Missing Spell.dbc row for spell {spell_id}")
        base = row_offsets[spell_id]
        for field, (old, new) in updates.items():
            at = base + field * 4
            current = read_cstring(strings, struct.unpack_from("<I", records, at)[0])
            if current == new:
                continue
            if current != old:
                raise ValueError(f"Unexpected text in field {field} of spell {spell_id}: {current!r}")
            struct.pack_into("<I", records, at, len(strings))
            strings += new + b"\0"
    return struct.pack("<4s4I", magic, count, fields, size, len(strings)) + bytes(records) + bytes(strings)


def main() -> None:
    parser = argparse.ArgumentParser(
        description="Apply the 2026-11-29 Primalist client tooltip rulings (OD-10, OD-18, OD-19, OD-20) "
                    "into a separate Spell.dbc candidate.",
        epilog="This never modifies an installed client and never packages an MPQ.")
    parser.add_argument("--input", required=True, type=Path)
    parser.add_argument("--output", required=True, type=Path)
    args = parser.parse_args()
    if args.input.resolve() == args.output.resolve():
        parser.error("Use a separate output path; never overwrite the input")
    candidate = transform(args.input.read_bytes())
    with args.output.open("xb") as output:
        output.write(candidate)
    print(f"Prepared Primalist client Spell.dbc candidate ({len(TEXTS)} spells updated): {args.output}")


if __name__ == "__main__":
    main()
