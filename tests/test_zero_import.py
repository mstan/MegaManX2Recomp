"""Real-ROM import checks. All derived data lives in a disposable directory.

python tests/test_zero_import.py --exe build-coop-checks/x2_zero_import.exe \
    --rom /private/mmx3.sfc --reference /X1/tools/extract_zero.py
"""
import argparse
import importlib.util
import hashlib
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

    def test_complete_loaded_pack_identity(self):
        pack = self.root/'zero.bin'
        self.command('build', ARGS.rom, pack)
        original = pack.read_bytes()
        first = self.command('fingerprint', pack).stdout.strip()
        self.assertEqual(first, hashlib.sha256(original).hexdigest())
        # A valid palette edit keeps the same pack/schema/donor claim but must
        # change content identity. This also hashes the appended SPC payload.
        altered = bytearray(original);altered[20] ^= 1
        pack.write_bytes(altered)
        second = self.command('fingerprint', pack).stdout.strip()
        self.assertEqual(second, hashlib.sha256(altered).hexdigest())
        self.assertNotEqual(first, second)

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
        result=self.command('map', ARGS.x2, pack)
        offsets=[int(v,16) for line in result.stdout.splitlines() if line.startswith('animation_offsets=')
                 for v in line.split('=',1)[1].split(',')]
        self.assertEqual(len(offsets),133)
        x2=ARGS.x2.read_bytes();x3=ARGS.rom.read_bytes()
        if len(x3)&0x7fff==512:x3=x3[512:]
        def lorom(pc):return (pc>>16&127)*32768+(pc&32767)
        def word(data,p):return int.from_bytes(data[p:p+2],'little')
        def pointer(data,pc):return int.from_bytes(data[lorom(pc):lorom(pc)+3],'little')
        begin=pointer(x2,0x2fa000);end=pointer(x2,0x2fa003)
        native=x2[lorom(begin):lorom(begin)+end-begin]
        begin=pointer(x3,0x3f8000);zero_base=pointer(x3,0x3f80de)
        reference=x3[lorom(begin):lorom(zero_base)+0x474]
        zero=pack.read_bytes()[476:476+0x474]
        original_zero=x3[lorom(zero_base):lorom(zero_base)+0x474]
        def graph(data,p):
            rows=[];seen={}
            while p not in seen:
                self.assertLess(len(rows),512)
                self.assertTrue(0<=p<=len(data)-3 and data[p])
                seen[p]=len(rows);rows.append(tuple(data[p:p+3]));flags=data[p+1];p+=3
                if flags&128:p+=int.from_bytes(data[p:p+2],'little',signed=True)
            return tuple(rows),seen[p]
        x3_graphs=[graph(reference,word(reference,j*2)) for j in range(136)]
        adaptations={0x79:0x30,0x7a:0x34,0x81:0x5b,0x82:0x52,0x83:0x55,0x84:0x5a}
        exact=bridged=landing=adapted=0
        for i,offset in enumerate(offsets):
            if not offset:continue
            original=graph(native,word(native,i*2));imported=graph(zero,offset)
            if i in adaptations:
                source=adaptations[i]
                self.assertEqual(offset,word(original_zero,source*2))
                self.assertEqual(imported,graph(original_zero,word(original_zero,source*2)))
                adapted+=1;continue
            if original==imported:exact+=1;continue
            if i==0x70:
                self.assertEqual(imported,x3_graphs[0x7e])
                self.assertEqual(offset,word(zero,0x7e*2))
                self.assertEqual(original[0][:-1],imported[0][:-1])
                self.assertEqual(original[0][-1],(255,128,62))
                self.assertEqual(imported[0][-1],(255,128,0))
                self.assertEqual(original[1],len(original[0])-1)
                self.assertEqual(imported[1],original[1])
                landing+=1;continue
            # Same original X3 sequence key selects X or Zero's own graph.
            self.assertTrue(any(original==x3_graphs[j] and offset==word(zero,j*2) for j in range(136)),i)
            bridged+=1
        self.assertEqual((exact,bridged,landing,adapted),(100,20,1,6))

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
