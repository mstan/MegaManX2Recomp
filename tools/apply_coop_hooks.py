#!/usr/bin/env python3
"""Keep X2's player and animation boundaries authoritative during co-op.

Adapted from X1's apply_coop_hooks.py at 8a1806c. Generated child routines keep
their existing implementations. An uncompiled entry already uses the interpreter.
"""
import argparse
from pathlib import Path
import re

MARKER='/*X2-COOP*/'
ENTRY=re.compile(r'RecompReturn bank_([0-9A-Fa-f]{2})_([0-9A-Fa-f]{4})_M[01]X[01]\(CpuState \*cpu\) \{')
TARGETS={0:{0x851e,0x8549,0xce73,0xcf80,0xcfa1,0xcfc3,0xd008,0xd02d,0xd0a0,0xd0c2,0xd107,0xd124,0xd3f9,0xd42a,0xd49c,0xd859,0xdddc,0xde9e,0xdebd,0xf712,
            0x9f3e,0xe52e,0xc331,0xa195,0xdc50,0xdce9,0xd813,0xd834,0xd15a,0xd17c,0xd1c1,0xd1e3,0xda97,0xdae5},
         1:{0x892b,0x8dd4,0x8e1e,0x8ea1,0x8ed8,0x8efc,0x9cfd,0x9eeb,0xd822,0xdf49,0xdfc8,0xe126},
         2:{0xa000,0xa0f8,0xac19,0xad36},
         3:{0x8000,0x8128},
         4:{0xaba8,0xb317,0xb70b},
         5:{0x87af,0x924f,0x9290,0x92d4,0x92e5,0x93b5},
         7:{0xd170,0xd695,0xdea0},
         8:{0x9428,0x9c70,0xa632,0xa63f,0xa67d,0xa6c8,0xa6f7,0xc690,0xc673,0xc9b8,0xc314,0xcb5c,0xbecc,0xcc7f,0xcd2e,
            0xc232,0xd752,0xd79a,0xd865,0xd963,0xda28,0xda72,0xda9b,0xdcdd,0xdd02},
         0x29:{0x930b,0x9660,0xba6f,0xcfdd,0xd298},
         0x2a:{0xc87b}}
# These boundaries are unnecessary for the default unified simulation. The
# large-actor outer entries D1C1/D1E3 also serve actual capture ownership.
# D834 queues Giga's class0 auxiliaries through the ordinary P2 owner hooks,
# so it too must remain routed in unified co-op.
# F712/F716 bracket the actual dash updater's borrowed creator context. A
# compiled F712 would bypass both opcode hooks and update the anchor instead.
# Class51's horizontal/downward phase bodies tail into93B5. Route those
# original bodies so their embedded pinch predicate/RTS stays observable;
# the outer controller, script advancement and allocation still run once.
# Frozen Crystal phase4/6/8 bodies inline8F77. Keep that actual support
# wrapper observable so a creator's own refusal cannot hide an eligible rider;
# only contact/carry is borrowed, never these phase bodies or world motion.
# Ground dash9C70 contains the actual release, reverse, jump and timer exits.
# Keep these observable for Zero's terrain-dependent short-clearance hold;
# X still takes every original branch without modification.
# Scene commands and the beetle's private camera tests must expose their
# opcode callbacks even when their original entry functions were compiled.
INDEPENDENT_TARGETS={0:{0xdc50,0xdce9,0xd813,0xd15a,0xd17c,0xda97},
                     7:{0xd170,0xd695,0xdea0},8:{0xdcdd,0xdd02}}

def apply(source):
    output=[f'{MARKER} #define SNESRECOMP_NATIVE_CONTINUATIONS 1\n',
            f'{MARKER} #include "snes/interp_bridge.h"\n']
    pending=0
    bank=-1
    count=0
    for line in source.splitlines(keepends=True):
        if MARKER in line:
            continue
        output.append(line)
        entry=ENTRY.match(line)
        if entry:
            bank=int(entry[1],16)&127
        # As in X1's apply_zero_hooks.py, replace the loaded muzzle-table
        # byte before the generated LDA updates A/N/Z. Later native mirror,
        # spread, collision and owner-bound Chain calculations stay intact.
        # Runtime opcode hooks cover these same reads in the interpreter.
        if bank==1:
            load=re.search(r'uint8 (_v\d+) = cpu_read8\(cpu,.*0xb5f([67])',line)
            if load:
                axis=int(load[2]=='7')
                output.append(f'    {MARKER} {{ extern unsigned X2CoopRuntimeMuzzleOffset(unsigned, unsigned, unsigned, unsigned); {load[1]} = (uint8)X2CoopRuntimeMuzzleOffset(cpu->D, cpu->X, {axis}, {load[1]}); }}\n')
        if entry and int(entry[2],16) in TARGETS.get(int(entry[1],16)&127,set()):
            if pending:
                raise ValueError('Missing native controller prologue')
            pending=int(entry[1],16)<<16|int(entry[2],16)
        if pending and 'g_cpu_entry_s[g_recomp_stack_top - 1] = _entry_s;' in line:
            condition='X2CoopControllerRoutingEnabled()'
            declarations='extern bool X2CoopControllerRoutingEnabled(void);'
            if (pending & 65535) in INDEPENDENT_TARGETS.get((pending>>16)&127,set()):
                condition+=' && X2CoopViewsIndependent()'
                declarations+=' extern bool X2CoopViewsIndependent(void);'
            output.append(f'  {MARKER} {{ {declarations} if ({condition}) {{ RecompReturn r = interp_tier_dispatch_bank_miss(cpu, 0x{pending:06x}u, _entry_s, _hrv); RecompStackPop(); return r; }} }}\n')
            pending=0;count+=1
    if pending:
        raise ValueError('Missing native controller prologue')
    return ''.join(output),count

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--gen-dir',required=True,type=Path)
    args=parser.parse_args()
    count=0
    for pattern in ('bank*.c',):
        for path in args.gen_dir.glob(pattern):
            source=path.read_text(encoding='utf-8')
            updated,n=apply(source);count+=n
            if updated!=source:
                path.write_text(updated,encoding='utf-8',newline='\n')
    print(f'X2 co-op: {count} compiled actor entries routed; remaining entries use native interpreter fallback')

if __name__=='__main__':
    main()
