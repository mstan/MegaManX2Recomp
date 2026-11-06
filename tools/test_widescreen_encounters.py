#!/usr/bin/env python3
"""Replay original fortress encounters in an isolated, muted trace build.

All cases require SNESRECOMP_ENABLE_TRACE=ON for the TCP frame/RAM API.
Serges/Boss Rush also require reverse debugging; Zero uses native checkpoint0.
Progression assists bypass the unfinished introduction and select the original
stage/checkpoint loader. Entry checks never write encounter actors, level-record
live flags or arena limits. The Boss Rush combat check reduces health before
actual projectile damage; it never writes the rematch result or return state.
"""
from __future__ import annotations

import argparse
import json
import os
from pathlib import Path
import shutil
import socket
import struct
import subprocess
import sys
import time


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--exe', required=True, type=Path)
    ap.add_argument('--rom', required=True, type=Path)
    ap.add_argument('--out', required=True, type=Path,
                    help='New disposable profile/evidence directory; must not exist')
    ap.add_argument('--framework', type=Path,
                    default=Path(__file__).resolve().parents[1] / 'snesrecomp')
    ap.add_argument('--stock', action='store_true')
    ap.add_argument('--encounter', choices=('serges', 'bossrush', 'zero', 'hunter'), default='serges')
    ap.add_argument('--rescued', action='store_true', help='Earlier X-Hunter collection eligibility for the Zero case')
    ap.add_argument('--coop', choices=('x', 'zero'), help='Development co-op roster for the Zero case')
    ap.add_argument('--x3', type=Path, help='Owner X3 USA ROM required by co-op')
    ap.add_argument('--entrant', choices=(1, 2), type=int, default=1)
    ap.add_argument('--finish', action='store_true', help='Continue Zero fight/rescue through the native Sigma handoff')
    ap.add_argument('--sigma', action='store_true', help='Continue the native Sigma fight after the qualified Zero handoff')
    ap.add_argument('--sigma-state', type=Path, help='Current-build first/final Sigma arena input from a qualified earlier scene')
    ap.add_argument('--story-state', type=Path, help='Matched current-build parked-scene input; entry is qualified separately')
    ap.add_argument('--window', default='1280x720')
    ap.add_argument('--pure', action='store_true',
                    help='Use the interpreter without native dispatch bounces')
    args = ap.parse_args()
    if args.coop and (args.encounter not in ('zero', 'hunter') or not args.x3 or not args.x3.is_file()):
        ap.error('Co-op requires the Zero/Hunter case and --x3 pointing to the owner ROM')
    if args.entrant == 2 and not args.coop:
        ap.error('Player2 entry requires co-op')
    if (args.finish or args.rescued) and args.encounter != 'zero':
        ap.error('--finish and --rescued require the Zero case')
    if args.sigma and not args.finish:
        ap.error('--sigma requires --finish')
    if args.sigma_state and (not args.sigma or not args.sigma_state.is_file() or args.story_state):
        ap.error('--sigma-state requires --sigma, an existing state, and no --story-state')
    if args.story_state and (not args.finish or args.encounter != 'zero' or not args.story_state.is_file()):
        ap.error('--story-state requires --encounter zero --finish and an existing current-build state')
    sys.path.insert(0, str(args.framework.resolve() / 'tools'))
    from sneslib.client import DebugClient
    from sneslib.route import FrameDriver

    exe, rom, out = args.exe.resolve(), args.rom.resolve(), args.out.resolve()
    if not exe.is_file() or not rom.is_file():
        ap.error('Executable and ROM must exist')
    out.mkdir(parents=True, exist_ok=False)
    for path in exe.parent.iterdir():
        if path.is_file() and (path == exe or path.suffix.lower() == '.dll'):
            shutil.copy2(path, out / path.name)
    for name in ('mods', 'assets', 'shaders'):
        if (exe.parent / name).is_dir():
            shutil.copytree(exe.parent / name, out / name)
    config = out / 'config.ini'
    config.write_text(
        '[General]\nAutosave=0\nSkipLauncher=1\nDisableFrameDelay=1\nRunAhead=0\n'
        '[Graphics]\nWindowScale=2\nWindowSize=' + args.window + '\n'
        'Fullscreen=0\nVSync=0\nRenderer=software\nNewRenderer=1\n'
        '[Sound]\nEnableAudio=1\nVolume=0\n'
        '[GamepadMap]\nEnableGamepad1=false\nEnableGamepad2=false\n',
        encoding='utf-8')
    coop_config = '' if not args.coop else (
        '[[shared_resource]]\nid="megaman-x.source.x3"\npath=' + json.dumps(args.x3.resolve().as_posix()) + '\n'
        '[[feature]]\npackage_id="megaman-x2.coop"\nid="coop"\nenabled=true\n'
        '[feature.values]\nplayer1=' + json.dumps(args.coop) + '\n')
    (out / 'mods/preloaded/state.toml').write_text(
        'format_version = 1\n[[feature]]\n'
        'package_id = "megaman-x2.enhancement.widescreen"\n'
        'id = "widescreen"\nenabled = ' + str(not args.stock).lower() + '\n' + coop_config,
        encoding='utf-8')
    with socket.socket() as reservation:
        reservation.bind(('127.0.0.1', 0))
        port = reservation.getsockname()[1]
    env = {k: v for k, v in os.environ.items() if not k.startswith('SNESRECOMP_')}
    env.update(SDL_AUDIODRIVER='dummy', SDL_AUDIO_DRIVER='dummy',
               SDL_VIDEODRIVER='dummy', SDL_VIDEO_DRIVER='dummy',
               SNESRECOMP_DEBUG_PORT=str(port), SNESRECOMP_NO_LAUNCHER='1',
               MMX_REPLAY_RECORD='0')
    if args.pure:
        env.update(SNESRECOMP_EXECUTION_MODE='off', SNESRECOMP_LLE_BOUNCE='0')
    result = {'source_executable': str(exe), 'stock': args.stock,
              'window': args.window, 'pure': args.pure, 'passed': False,
              'encounter': args.encounter, 'coop': args.coop,
              'assists': ['bypass interrupted intro control state',
                          'select original fortress stage/checkpoint loader',
                          'refill player health during approach']}
    client = DebugClient(port, timeout=20)
    driver = None
    process = None
    try:
        with (out / 'run.log').open('wb') as log:
            process = subprocess.Popen(
                [str(out / exe.name), '--config', str(config), str(rom)],
                cwd=out, env=env, stdout=log, stderr=subprocess.STDOUT,
                creationflags=getattr(subprocess, 'CREATE_NO_WINDOW', 0))
            deadline = time.monotonic() + 90
            while not client.is_alive():
                if process.poll() is not None:
                    raise RuntimeError(f'Host exited: {process.returncode}')
                if time.monotonic() > deadline:
                    raise TimeoutError('TCP server did not start')
                time.sleep(.1)
            driver = FrameDriver(client, out)
            driver.wait_started()
            driver.step(600)
            for _ in range(4):
                driver.step(6, 'start')
                driver.step(120)
            driver.until(0xd1, b'\x04', 3000)
            driver.until(0xd2, b'\x04', 3000)
            driver.step(240)
            if args.encounter == 'hunter':
                from test_zero_approach import hunter_room_attempt
                result['hunter'] = hunter_room_attempt(driver, out, bool(args.coop))
            elif args.encounter == 'zero':
                from test_zero_approach import prepare_case, run_case, finish_case, continue_sigma_case, continue_sigma_final_case
                first_form_input=False
                if args.sigma_state:
                    destination=out/'saves/save8.sav'
                    destination.parent.mkdir(exist_ok=True)
                    shutil.copy2(args.sigma_state,destination)
                    driver.command('loadstate 8')
                    for _ in range(3):driver.command('step 1')
                    pool=driver.read(0xd18,0x3c0)
                    classes={pool[i+10] for i in range(0,len(pool),64) if pool[i]}
                    assert classes & {0x67,0x5e}, ('Input is not an actual native Sigma arena',classes)
                    first_form_input=0x67 in classes
                    result['prerequisite']={'current_sigma_input':str(args.sigma_state.resolve()),
                                            'scope':'Sigma arena continuation; earlier Zero scene qualified separately'}
                elif args.story_state:
                    result['prerequisite'] = {'current_scene_input': str(args.story_state.resolve()),
                                              'scope': 'Parked-scene continuation; original entry is a separate check'}
                else:
                    state, prerequisite = prepare_case(driver, out, rom, bool(args.coop))
                    result['prerequisite'] = prerequisite
                    result.update(run_case(driver, out, state, args.rescued, 'zero-entry',
                                           bool(args.coop), args.entrant - 1))
                if args.finish and not args.sigma_state:
                    result['passed'] = False
                    result['story'] = finish_case(driver, out, args.rescued,
                                                  bool(args.coop), args.entrant - 1, args.story_state)
                if args.sigma:
                    if not args.sigma_state or first_form_input:
                        result['sigma'] = continue_sigma_case(driver, out, args.entrant - 1)
                    result['sigma_final'] = continue_sigma_final_case(driver, out, bool(args.coop), args.entrant - 1, args.rescued)
            else:
                driver.write(0x1f00, bytes(0x50))
                driver.byte(0x1faf, 0x40)
                driver.byte(0x1fd2, 1)
                stage, variant, checkpoint = (10, 1, 1) if args.encounter == 'serges' else (12, 3, 3)
                result.update(stage=stage, checkpoint=checkpoint)
                if args.encounter == 'bossrush':
                    for address in range(0x1fba, 0x1fca, 2):
                        driver.word(address, 0xdc00)
                    result['assists'].append('eight prior Mavericks marked complete as rematch prerequisites; rematch result flags untouched')
                driver.command('break_add 009fe9')
                for address, value in ((0x1fad, stage), (0x1fae, variant), (0x1ebf, 1),
                                       (0x1fb2, 0), (0xd0, 2), (0xd1, 2),
                                       (0xd2, 4), (0xd3, 0)):
                    driver.byte(address, value)
                driver.command('continue')
                deadline = time.monotonic() + 40
                while True:
                    parked = driver.command('parked')
                    if parked.get('parked'):
                        break
                    if time.monotonic() > deadline:
                        raise TimeoutError('Original loader instruction stop was not reached')
                    time.sleep(.02)
                assert int(parked['pc'], 16) == 0x9fe9, parked
                driver.byte(0x1fb4, checkpoint)
                driver.command('break_clear')
                driver.step(1)
                driver.until(0xd1, b'\x04', 3000)
                driver.until(0xd2, b'\x04', 3000)
                driver.step(120)
                assert driver.byte(0x1fad) == stage and driver.byte(0x1fb4) == checkpoint
                for buttons, frames in (('right+y', 240), ('0', 480)):
                    for _ in range(frames // 30):
                        driver.byte(0x9ff, 32)
                        driver.step(30, buttons)
                driver.command('screenshot encounter.bmp')
                width, height = struct.unpack_from('<ii', (out / 'encounter.bmp').read_bytes(), 18)
                result['presentation_size'] = [width, abs(height)]
                # The packed rematch stage intentionally uses native framing:
                # the owner requested black bars instead of adjacent-room garbage.
                native_frame = args.stock or args.encounter == 'bossrush'
                assert (width == 256) if native_frame else (width > 256), width
                result['native_framing'] = native_frame
                ram = driver.read(0, 0x20000)
                (out / 'encounter.wram').write_bytes(ram)
                actors = []
                for address in range(0xd18, 0x1518, 0x40):
                    if ram[address]:
                        actors.append({'address': f'{address:04x}',
                                       'id': ram[address + 10],
                                       'state': ram[address:address + 4].hex(),
                                       'subtype': ram[address + 11],
                                       'health': ram[address + 0x27]})
                result['actors'] = actors
                result['camera'] = [int.from_bytes(ram[a:a + 2], 'little')
                                    for a in (0x1e5d, 0x1e60)]
                if args.encounter == 'serges':
                    serges = [a for a in actors if a['id'] == 0x61]
                    assert any(a['subtype'] == 0 and a['health'] > 0 for a in serges), actors
                    assert sum(a['subtype'] == 2 and a['health'] > 0 for a in serges) == 4, actors
                else:
                    assert any(a['id'] == 0x23 and a['health'] > 0 for a in actors), actors
                    boss_ids = {0x1d, 0x1e, 0x23, 0x34, 0x35, 0x38, 0x3b, 0x3c, 0x4b}
                    assert not any(a['id'] in boss_ids - {0x23} for a in actors), actors
                    assert not driver.byte(0x1fd9) & 2
                    result['assists'].append('reduce Wire Sponge health before real projectile damage')
                    for _ in range(36):
                        if driver.byte(0x1fd9) & 2:
                            break
                        for address in range(0xd18, 0x1518, 0x40):
                            obj = driver.read(address, 0x28)
                            if obj[0] and obj[1] == 2 and obj[10] == 0x23 and 0 < obj[0x27] < 128:
                                driver.byte(address + 0x27, 1)
                                x, y = int.from_bytes(obj[5:7], 'little'), int.from_bytes(obj[8:10], 'little')
                                driver.word(0x9dd, max(0x318, min(0x3d0, x - 64)))
                                driver.word(0x9e0, max(0x418, min(0x4d0, y + 14)))
                        driver.byte(0x9ff, 32)
                        driver.step(1, 'right')
                        driver.step(12, 'y')
                        driver.step(12)
                    driver.step(1200)
                    result['rematch_flags'] = driver.byte(0x1fd9)
                    result['return_checkpoint'] = driver.byte(0x1fb4)
                    driver.command('screenshot returned.bmp')
                    assert result['rematch_flags'] & 2 and result['return_checkpoint'] == 1, result
            result['passed'] = True
    except Exception as error:
        result['error'] = repr(error)
    finally:
        try:
            if driver:
                try:
                    driver.command('continue')
                finally:
                    driver.close()
            else:
                client.close()
        except Exception as error:
            result['cleanup_error'] = repr(error)
        if process and process.poll() is None:
            try:
                process.terminate()
                process.wait(timeout=15)
            except subprocess.TimeoutExpired:
                # Only this test's private child. SDL handles SIGTERM by
                # queueing quit; a failed debugger resume can leave it stopped.
                result['cleanup_error'] = 'Private host did not exit after debugger resume/SIGTERM'
                result['passed'] = False
                process.kill()
                process.wait(timeout=15)
        (out / 'result.json').write_text(json.dumps(result, indent=2) + '\n', encoding='utf-8')
    print(json.dumps(result))
    return 0 if result['passed'] else 1


if __name__ == '__main__':
    raise SystemExit(main())
