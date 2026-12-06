"""Create, for the GitHub Actions build, the two inputs tools/make_release.py reads from generated/.

Both normally come from the maintainer's own machine (the game lifted there, a play session recorded there), and
generated/ is ignored by git. A CI runner has no game files, so this writes what the release's runtime library
(libacrt.a) actually needs:

  generated/v101/layout.h, layout.json
      The runtime library reads only MOD_COUNT and MOD_MAIN_BASE from layout.h (tools/make_release.py docstring;
      runtime/memory.c, loader.c, frame_rate.c, quest.c, resolution.c). Both are fixed by the port, not by the game
      files: main is always the first module at recomp/layout.py FIRST_BASE, and 1.0.1 has two modules, main and
      sdk (their sizes below are the ones tools/build_game.py wrote into modules.c of a real 1.0.1 build; the
      installer lifts the player's own game later and compiles the layout it finds into astralchain.exe).
      Written with recomp/layout.py itself, so the format cannot drift from the real one.

  generated/shader-answers.bin
      The shader variants players met (ACSANS). Taken from ci-data/shader-answers.bin when the repository has it;
      otherwise a valid file with no records, which the installer's shader step accepts (it then builds only the
      default variant of every shader).
"""
import json
import shutil
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'recomp'))
import layout  # noqa: E402  (recomp/layout.py)

VERSION = 'v101'
ANS_MAGIC = b'ACSANS\x00\x00'
ANS_VERSION = 2
ANS_REC = 4 + 32 + 32 + 152 + 1   # tools/prepare_shaders.py ANS_REC

# Module sizes of 1.0.1 (modules.c of a real build). Only MOD_COUNT and MOD_MAIN_BASE reach libacrt.a.
MODULE_SIZES = {'main': 0xcce6000, 'sdk': 0xc75000}
EXPECTED_BASES = {'main': 0x7000000000, 'sdk': 0x7267600000}   # the same build's modules.c


def write_layout():
    expected = json.loads((ROOT / 'tools' / 'data' / 'expected-v1.0.1.json').read_text(encoding='utf-8'))
    romfs_size = int(expected['romfs']['size'])
    romfs_base = layout.base_of(VERSION)
    mods, base = [], layout.FIRST_BASE
    for name in layout.ORDER:
        if name not in MODULE_SIZES:
            continue
        size = MODULE_SIZES[name]
        mods.append((name, base, size))
        base = layout.align_up(base + size)
        if name == 'main':
            base = max(base, layout.align_up(romfs_base + romfs_size))
    for name, b, _ in mods:   # the algorithm above must land on the bases a real build has
        assert b == EXPECTED_BASES[name], f'{name} base {b:#x}, expected {EXPECTED_BASES[name]:#x}'
    out = ROOT / 'generated' / VERSION
    layout.write(mods, out, romfs_size=romfs_size, romfs_base=romfs_base)
    header = (out / 'layout.h').read_text(encoding='utf-8')
    assert f'#define MOD_MAIN_BASE {layout.FIRST_BASE:#x}ull' in header
    assert f'#define MOD_COUNT {len(mods)}' in header
    print(f'{out}: layout.h and layout.json, {len(mods)} modules, main at {layout.FIRST_BASE:#x}')


def check_answers(data, where):
    if data[:8] != ANS_MAGIC:
        sys.exit(f'{where}: not an ACSANS shader-answers.bin')
    version, rec = struct.unpack_from('<II', data, 8)
    if version != ANS_VERSION or rec != ANS_REC:
        sys.exit(f'{where}: ACSANS version {version}, record {rec}; expected {ANS_VERSION}, {ANS_REC}')
    if (len(data) - 16) % ANS_REC:
        sys.exit(f'{where}: the size does not fit whole records')
    return (len(data) - 16) // ANS_REC


def write_answers():
    dst = ROOT / 'generated' / 'shader-answers.bin'
    dst.parent.mkdir(parents=True, exist_ok=True)
    src = ROOT / 'ci-data' / 'shader-answers.bin'
    if src.is_file():
        n = check_answers(src.read_bytes(), src)
        shutil.copy2(src, dst)
        print(f'{dst}: {n} recorded variants, from {src.relative_to(ROOT)}')
    else:
        dst.write_bytes(ANS_MAGIC + struct.pack('<II', ANS_VERSION, ANS_REC))
        print(f'{dst}: no records (ci-data/shader-answers.bin is not in the repository)')


if __name__ == '__main__':
    write_layout()
    write_answers()

