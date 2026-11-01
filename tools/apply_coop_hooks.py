#!/usr/bin/env python3
"""Keep X2's player and animation boundaries authoritative during co-op.

Adapted from X1's apply_coop_hooks.py at 8a1806c. Generated child routines keep
their existing implementations. An uncompiled entry already uses the interpreter.
"""
import argparse
from pathlib import Path
import re

MARKER='/*X2-COOP*/'
ENTRY=re.compile(r'RecompReturn bank_([0-9A-Fa-f]{2})_(9428|C690|C673|C9B8|C314)_M[01]X[01]\(CpuState \*cpu\) \{')

def apply(source):
    output=[]
    pending=0
    count=0
    for line in source.splitlines(keepends=True):
        if MARKER in line:
            continue
        output.append(line)
        entry=ENTRY.match(line)
        if entry and (int(entry[1],16)&127)==8:
            if pending:
                raise ValueError('Missing native controller prologue')
            pending=int(entry[1],16)<<16|int(entry[2],16)
        if pending and 'g_cpu_entry_s[g_recomp_stack_top - 1] = _entry_s;' in line:
            output.append(f'  {MARKER} {{ extern bool X2CoopControllerRoutingEnabled(void); if (X2CoopControllerRoutingEnabled()) {{ RecompReturn r = interp_tier_dispatch_bank_miss(cpu, 0x{pending:06x}u, _entry_s, _hrv); RecompStackPop(); return r; }} }}\n')
            pending=0;count+=1
    if pending:
        raise ValueError('Missing native controller prologue')
    return ''.join(output),count

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--gen-dir',required=True,type=Path)
    args=parser.parse_args()
    count=0
    for pattern in ('bank08*.c','bank88*.c'):
        for path in args.gen_dir.glob(pattern):
            source=path.read_text(encoding='utf-8')
            updated,n=apply(source);count+=n
            if updated!=source:
                path.write_text(updated,encoding='utf-8',newline='\n')
    print(f'X2 co-op: {count} compiled actor entries routed; remaining entries use native interpreter fallback')

if __name__=='__main__':
    main()
