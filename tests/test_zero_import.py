"""Real-ROM import checks. All derived data lives in a disposable directory.

python tests/test_zero_import.py --exe build-coop-checks/x2_zero_import.exe \
    --rom /private/mmx3.sfc --reference /X1/tools/extract_zero.py
"""
import argparse
import importlib.util
from pathlib import Path
import subprocess
import tempfile
import unittest

class ImportTests(unittest.TestCase):
    def setUp(self):
        self.scratch = tempfile.TemporaryDirectory(prefix='x2-zero-', dir=ARGS.scratch)
        self.addCleanup(self.scratch.cleanup)
        self.root = Path(self.scratch.name)

    def command(self, *args, ok=True):
        r = subprocess.run([str(ARGS.exe), *map(str, args)], capture_output=True, text=True)
        self.assertEqual(r.returncode, 0 if ok else 1, r.stdout+r.stderr)
        return r

    def test_original_and_copier_header_match_reference(self):
        original = self.root/'zero.bin'
        self.command('build', ARGS.rom, original)
        self.command('check', original)
        self.command('check-rom', ARGS.rom)
        self.command('compare-rom', ARGS.rom, original)
        spec = importlib.util.spec_from_file_location('x1_zero_reference', ARGS.reference)
        reference = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(reference)
        expected, _, _ = reference.extract(ARGS.rom)
        self.assertEqual(original.read_bytes(), expected)
        headered = self.root/'headered.smc'
        headered.write_bytes(bytes(512)+ARGS.rom.read_bytes())
        alternate = self.root/'headered.bin'
        self.command('build', headered, alternate)
        self.command('compare-rom', headered, alternate)
        self.assertEqual(original.read_bytes(), alternate.read_bytes())

    def test_wrong_missing_and_truncated_rom_preserve_cache(self):
        cache = self.root/'zero.bin'
        cache.write_bytes(b'preserve previous cache')
        bad = self.root/'bad.sfc'
        for data in (b'', bytes(32768), ARGS.rom.read_bytes()[:-1]):
            bad.write_bytes(data)
            self.command('build', bad, cache, ok=False)
            self.command('check-rom', bad, ok=False)
            self.assertEqual(cache.read_bytes(), b'preserve previous cache')
        self.command('build', self.root/'missing.sfc', cache, ok=False)
        self.assertEqual(cache.read_bytes(), b'preserve previous cache')
        self.assertEqual(sorted(p.name for p in self.root.iterdir()), ['bad.sfc','zero.bin'])

    def test_source_cannot_be_output(self):
        rom = self.root/'source.sfc'
        source = ARGS.rom.read_bytes()
        rom.write_bytes(source)
        self.command('build', rom, rom, ok=False)
        self.assertEqual(rom.read_bytes(), source)

    def test_corrupt_pack_rejected(self):
        pack = self.root/'zero.bin'
        self.command('build', ARGS.rom, pack)
        original = pack.read_bytes()
        # Signature, dimensions, animation pointer/duration, muzzle, body pixel,
        # charge pixel, saber dimensions, incomplete and extra data.
        first_sequence=int.from_bytes(original[476:478],'little')
        for offset,value in [(0,0),(8,0),(477,0),(476+first_sequence,0),(1616,1),
                             (1812,128),(len(original)-1,16),(278,0)]:
            with self.subTest(offset=offset):
                data=bytearray(original);data[offset]=value
                pack.write_bytes(data)
                self.command('check', pack, ok=False)
        for data in (original[:-1], original+b'\0'):
            pack.write_bytes(data)
            self.command('check', pack, ok=False)

    def test_failed_publication_cleans_own_temporary(self):
        directory=self.root/'directory'
        directory.mkdir()
        self.command('build', ARGS.rom, directory, ok=False)
        self.assertEqual(list(self.root.iterdir()), [directory])

    def test_native_animation_graphs(self):
        if not ARGS.x2:
            self.skipTest('--x2 supplies the native movement reference')
        pack=self.root/'zero.bin'
        self.command('build', ARGS.rom, pack)
        self.command('map', ARGS.x2, pack)

if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--exe',required=True,type=Path)
    parser.add_argument('--rom',required=True,type=Path)
    parser.add_argument('--reference',required=True,type=Path)
    parser.add_argument('--scratch',type=Path)
    parser.add_argument('--x2',type=Path)
    ARGS=parser.parse_args()
    ARGS.exe=ARGS.exe.resolve();ARGS.rom=ARGS.rom.resolve()
    unittest.main(argv=['test_zero_import'],verbosity=2)
