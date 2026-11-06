"""Replay the final-stage Zero door from a current-build approach snapshot.

The caller runs a muted debug host. The snapshot must precede the door and
encounter allocation. --rescued supplies earlier X-Hunter collection
prerequisites. Preparation sets only the pre-door player/camera position;
the crossing never edits Zero, camera limits, control or encounter results.
"""
import argparse
import json
from pathlib import Path
import shutil
import sys
import time

# Current-build wire layout from x2_coop_context.c and x2_coop_runtime.c.
# Execution snapshots are build-specific; no legacy decoding is required.
RUNTIME_HEADER = b'X2RS\x13'
CONTEXT_HEADER = b'X2CC\x0a'
PLAYER_BYTES = 1390
CONTEXT_BYTES = 2788
RUNTIME_CORE_BYTES = 253


def save_current(driver, profile, slot=0):
    saves = Path(profile) / 'saves'
    saves.mkdir(exist_ok=True)
    state = saves / f'save{slot}.sav'
    previous = state.stat().st_mtime_ns if state.exists() else -1
    driver.command(f'savestate {slot}')
    driver.step(1)
    deadline = time.monotonic() + 5
    while not state.exists() or state.stat().st_mtime_ns <= previous:
        if time.monotonic() > deadline:
            raise TimeoutError('Current snapshot did not finish')
        time.sleep(.01)
    return state


def current_roster(driver, profile):
    """Read current-build state; never modify private players or their status."""
    data = save_current(driver, profile, 11).read_bytes()
    magic = RUNTIME_HEADER + b'\x01\0\0' + CONTEXT_HEADER + b'\x01'
    offset = data.find(magic)
    assert offset >= 0 and data.find(magic, offset + 1) < 0, 'Expected one active X2RS19/X2CC10 co-op payload'
    scene = data[offset + CONTEXT_BYTES + 180]
    players = []
    for seat in range(2):
        body = offset + 16 + seat * PLAYER_BYTES
        metadata = body + 1346
        players.append(dict(character=data[metadata + 2], status=data[metadata + 3],
                            x=int.from_bytes(data[body + 5:body + 7], 'little'),
                            y=int.from_bytes(data[body + 8:body + 10], 'little'),
                            hp=data[body + 0x27] & 127,
                            parked=bool(scene and seat != (scene & 3) - 1)))
    return players


def wait_roster_ready(driver, profile, statuses):
    """Wait for real departure/arrival completion without supplying its result."""
    for _ in range(16):
        players = current_roster(driver, profile)
        if [p['status'] for p in players] == statuses and not any(p['parked'] for p in players):
            return players
        driver.step(8)
    raise AssertionError(('Native roster beam did not finish', players))


def hunter_room_attempt(driver, profile, coop):
    """Attempt the authored stage1 lower room, never supplying a part/result.

    Native29:D3D1 directories place DA8A/DABD in stage1 (D626..DACD),
    not stage2. They contain actual item07 doors at4856/5112,1959.
    Prior camera traversal is bypassed to the pre-room viewport only; the
    door must establish its own arena bounds and original encounter.
    This first attempt qualifies entry only; the part award remains separate.
    """
    driver.write(0x1f00, bytes(0x50))
    driver.write(0x1fd6, b'\x01\0\0')
    for address, value in ((0x1faf,0x40),(0x1fd2,1),(0x1fad,1),(0x1fae,0),
                           (0x1ebf,1),(0x1fb2,0),(0xd0,2),(0xd1,2),(0xd2,4),(0xd3,0)):
        driver.byte(address,value)
    driver.step(1)
    driver.until(0xd1,b'\x04',3000)
    driver.until(0xd2,b'\x04',3000)
    driver.step(120)
    if coop:
        wait_roster_ready(driver,profile,[1,1])
        driver.step(95,'0 select')
        driver.step(2)
        wait_roster_ready(driver,profile,[1,0])
    for address,value in ((0x9dd,4776),(0x9e0,1967),(0x9fa,4776),(0x9fc,1967),
                          (0x1e5d,4608),(0x1e60,1808),
                          (0x1e66,4608),(0x1e68,4608),(0x1e6a,1808),(0x1e6c,1808)):
        driver.word(address,value)
    driver.write(0x9f2,bytes(4))
    driver.byte(0x9ff,driver.byte(0x1fd1))
    driver.step(3)
    if coop:
        driver.step(1,'0 select')
        driver.step(2)
        wait_roster_ready(driver,profile,[1,1])
    samples=[]
    for frame in range(0,721,12):
        ram=driver.read(0,0x20000)
        actors=[dict(address=d,id=ram[d+10],subtype=ram[d+11],state=ram[d:d+4].hex(),
                     hp=ram[d+0x27],x=int.from_bytes(ram[d+5:d+7],'little'),
                     y=int.from_bytes(ram[d+8:d+10],'little'))
                for start,end,stride in ((0xd18,0x1518,64),(0x1518,0x1818,48))
                for d in range(start,end,stride) if ram[d]]
        samples.append(dict(frame=frame,player=[driver.word(0x9dd),driver.word(0x9e0)],
                            camera=[driver.word(0x1e5d),driver.word(0x1e60)],
                            control=ram[0x9da],parts=ram[0x1fd6:0x1fd9].hex(),actors=actors))
        if frame%120==0:
            driver.command(f'screenshot hunter-{frame:03}.bmp')
        driver.byte(0x9ff,driver.byte(0x1fd1))
        driver.step(12,'right')
    report=dict(scope='Actual optional-room entry attempt only; no part acceptance',
                assists=['stage1 loader','unearned lower-nibble Hunter stage eligibility',
                         'pre-room player/camera and traversal bounds only','health'],samples=samples)
    (Path(profile)/'hunter-attempt.json').write_text(json.dumps(report,indent=2)+'\n')
    (Path(profile)/'hunter-final.wram').write_bytes(driver.read(0,0x20000))
    save_current(driver,profile,0)
    assert any(a['hp']==32 for s in samples for a in s['actors']), samples[-1]
    return report


def prepare_case(driver, profile, rom, coop=False):
    """Select the native final-stage loader and position before its closed door.

    Only loader prerequisites and the player's pre-door position are supplied;
    the encounter record, its actors, door result and arena limits stay native.
    """
    driver.write(0x1f00, bytes(0x50))
    for address, value in ((0x1faf, 0x40), (0x1fd2, 1), (0x1fad, 5),
                           (0x1fae, 4), (0x1ebf, 1), (0x1fb2, 0),
                           (0x1fb4, 0), (0xd0, 2), (0xd1, 2), (0xd2, 4), (0xd3, 0)):
        driver.byte(address, value)
    driver.step(1)
    driver.until(0xd1, b'\x04', 3000)
    driver.until(0xd2, b'\x04', 3000)
    driver.step(120)
    assert driver.byte(0x1fad) == 5 and driver.byte(0x1fae) == 4 and driver.byte(0x1fb4) == 0
    assert driver.byte(0x9d9) == 2 and driver.byte(0x9da) < 0x1c
    if coop:
        players = current_roster(driver, profile)
        assert players[0]['status'] == 1 and players[1]['status'] in (0, 1), players
        if players[1]['status'] == 1:
            driver.step(95, '0 select')
            driver.step(2)
            # Withdrawal marks the seat absent before its native beam ends.
            # Finish that departure before moving the owner to the doorway.
            players = wait_roster_ready(driver, profile, [1, 0])
    ram = driver.read(0, 0x20000)
    (Path(profile) / 'approach-prerequisite.wram').write_bytes(ram)
    image = Path(rom).read_bytes()

    def word(address):
        return int.from_bytes(ram[address:address + 2], 'little')

    def terrain(x, y):
        # Same original layout/block lookup as src/x2_coop_terrain.c.
        screen = ram[0xe800 + (y >> 8) * 32 + (x >> 8)]
        cell = 0x2800 + ((screen * 512 + ((y & 240) << 1) + ((x & 240) >> 3)) & 65535)
        address = (word(0x9c2) | ram[0x9c4] << 16) + word(cell)
        offset = ((address >> 16) & 127) * 32768 + (address & 32767)
        return image[offset] & 63 if address & 65535 >= 32768 and offset < len(image) else -1

    landing = None
    for x in (0xd50, 0xd40, 0xd30):
        for floor in range(0x140, 0x1f0, 16):
            if terrain(x, floor) not in (0x13, 0x34, 0x35, 0x36, 0x37, 0x38, 0x3b, 0x3c, 0x3d):
                continue
            if all(terrain(x + dx, y) == 0 for y in range(floor - 44, floor) for dx in (-10, -5, 0, 5, 10)):
                landing = x, floor - 16
                break
        if landing:
            break
    if not landing:
        raise RuntimeError('No verified clear pre-door ground in the loaded native layout')
    x, y = landing
    for address, value in ((0x9dd, x), (0x9e0, y), (0x9fa, x), (0x9fc, y),
                           (0x1e5d, 0xc80), (0x1e60, 0x110)):
        driver.word(address, value)
    driver.write(0x9f2, bytes(4))
    driver.byte(0x9dc, 0)
    driver.byte(0x9df, 0)
    driver.byte(0x9ff, driver.byte(0x1fd1))
    driver.step(3)
    if coop:
        players = current_roster(driver, profile)
        assert [p['status'] for p in players] == [1, 0], players
    state = save_current(driver, profile)
    return state, dict(stage=5, variant=4, checkpoint=0, landing=[x, y],
                       roster=players if coop else None,
                       positioning='player and pre-door camera only; native door/arena results untouched')


def run_case(driver, profile, state, rescued=False, label='zero-approach', coop=False, entrant=0):
    profile = Path(profile)
    (profile / 'saves').mkdir(exist_ok=True)
    destination = profile / 'saves/save0.sav'
    if Path(state).resolve() != destination.resolve():
        shutil.copy2(state, destination)
    driver.command('clear_controller')
    driver.command('loadstate 0')
    for _ in range(3):
        driver.command('step 1')

    def encounter():
        pool = driver.read(0xd18, 0x800)
        return [dict(address=0xd18+i, id=pool[i+10],
                     state=pool[i:i+4].hex(), hp=pool[i+0x27])
                for i in range(0, len(pool), 64)
                if pool[i] and pool[i+10] in (8, 0x68)]

    assert driver.byte(0x1fad) == 5 and driver.byte(0x1fae) == 4
    assert driver.byte(0xd1) == 4 and driver.byte(0xd2) == 4
    assert 0xd30 <= driver.word(0x9dd) < 0xd68
    assert not encounter(), 'Snapshot already contains the encounter'
    assert driver.byte(0x9da) < 0x1c
    if rescued:
        driver.write(0x1fd6, b'\x80\x80\x80')
    else:
        assert driver.read(0x1fd6, 3) == b'\0\0\0'
    initial_roster = None
    if coop:
        # Start before native allocation. Rejoin through the real Select path:
        # a living partner's forward position can legitimately allocate the
        # dormant Zero record before either body activates its arena script.
        driver.step(1, '0 select')
        driver.step(2)
        # Rejoin is actual native arrival, with controls returning at its end.
        wait_roster_ready(driver, profile, [1, 1])
        if entrant == 1:
            # The safe join puts P2 32px ahead. Bring the follower alongside
            # through normal input so the 224px party tether does not prevent
            # P2 reaching the original arena threshold 240px from P1's spawn.
            driver.step(24, 'right')
        initial_roster = current_roster(driver, profile)
        assert [p['status'] for p in initial_roster] == [1, 1], initial_roster
        assert driver.word(0x1e5d) < 0xe00 and driver.byte(0x9da) < 0x1c
    samples = []
    for frame in range(10, 361, 10):
        maximum = driver.byte(0x1fd1)
        assert 1 <= maximum <= 32, maximum
        driver.byte(0x9ff, maximum)
        driver.step(10, 'right' if entrant == 0 else '0 right')
        samples.append(dict(frame=frame, x=driver.word(0x9dd),
                            camera=[driver.word(0x1e5d), driver.word(0x1e60)],
                            control=driver.byte(0x9da), actors=encounter()))
        last = samples[-1]
        if (frame >= 240 and last['camera'] == [0xe00, 0x110]
                and last['control'] >= 0x1c and len(last['actors']) == 1
                and last['actors'][0]['id'] == 0x68):
            break
    driver.command('screenshot ' + label + '.bmp')
    last = samples[-1]
    passed = (last['camera'] == [0xe00, 0x110]
              and last['control'] >= 0x1c
              and len(last['actors']) == 1
              and last['actors'][0]['id'] == 0x68)
    result = dict(passed=passed, rescued=rescued, samples=samples, frames=samples[-1]['frame'],
                  entrant=entrant + 1,
                  scope='Native door/camera handoff and live Zero intro; fight and aftermath are separate checks',
                  assists=['Current-build pre-door snapshot; player health and right input',
                           'Earlier collection eligibility supplied before allocation' if rescued else 'No collection assist'])
    if coop:
        result['initial_roster'] = initial_roster
        result['roster'] = current_roster(driver, profile)
        assert [p['status'] for p in result['roster']] == [1, 1], result['roster']
        assert not result['roster'][entrant]['parked'] and result['roster'][entrant ^ 1]['parked'], result['roster']
    (profile / (label + '.json')).write_text(json.dumps(result, indent=2) + '\n')
    assert passed, last
    return result


def finish_case(driver, profile, rescued=False, coop=False, entrant=0, state=None):
    """Reuse the qualified original Zero/rescue -> Sigma route, with explicit assists."""
    def actors():
        pool = driver.read(0xd18, 0x3c0)
        return [dict(address=0xd18+i, id=pool[i+10], mode=pool[i+1],
                     phase=pool[i+2], hp=pool[i+0x27],
                     x=int.from_bytes(pool[i+5:i+7], 'little'),
                     y=int.from_bytes(pool[i+8:i+10], 'little'))
                for i in range(0, len(pool), 64) if pool[i]]

    def observe():
        return dict(control=driver.byte(0x9da), camera=[driver.word(0x1e5d), driver.word(0x1e60)],
                    player=[driver.word(0x9dd), driver.word(0x9e0)], actors=actors())

    def pulse():
        driver.byte(0x9ff, driver.byte(0x1fd1))
        driver.step(6, 'b' if entrant == 0 else '0 b')
        driver.step(54)
        assert driver.byte(0xd2) == 4 and driver.byte(0x9da) != 12, observe()

    result = dict(passed=False, rescued=rescued,
                  assists=['Native B dialogue input and player health',
                           'Both players follow the original floor opening with Right'] if coop else
                          ['Native B dialogue input, player health and original Right/fall route'])
    try:
        # A new-process/older-state promise is not implied. Exercise the actual
        # current snapshot decoder while the new story scene owns its partner.
        if state is None:
            save_current(driver, profile, 10)
        else:
            destination = Path(profile) / 'saves/save10.sav'
            destination.parent.mkdir(exist_ok=True)
            if Path(state).resolve() != destination.resolve():
                shutil.copy2(state, destination)
            result['current_scene_input'] = str(Path(state).resolve())
        def replay(label):
            driver.command('loadstate 10')
            for _ in range(3):
                driver.command('step 1')
            driver.step(30)
            data = save_current(driver, profile, 9).read_bytes()
            marker = RUNTIME_HEADER + bytes([bool(coop)]) + b'\0\0'
            offset = data.find(marker)
            assert offset >= 0
            driver.command('screenshot ' + label + '.bmp')
            return (driver.read(0, 0x20000), data[offset:offset+CONTEXT_BYTES+RUNTIME_CORE_BYTES],
                    (Path(profile) / (label + '.bmp')).read_bytes())
        assert replay('zero-scene-first') == replay('zero-scene-replayed'), 'Parked-scene current-build replay diverged'
        result['scene_replay'] = 'Matched all128KiB WRAM, private context/native ownership and rendered pixels after31 future frames'
        assert driver.byte(0x1fad) == 5 and driver.byte(0x1fae) == 4
        assert driver.read(0x1fd6, 3) == (b'\x80\x80\x80' if rescued else bytes(3))
        if coop:
            result['loaded_roster'] = current_roster(driver, profile)
            assert result['loaded_roster'][entrant ^ 1]['parked'], result['loaded_roster']
        if not rescued:
            live = []
            for _ in range(45):
                pulse()
                live = [a for a in actors() if a['id'] == 0x68 and a['mode'] == 2]
                if live and live[0]['hp'] == 32 and driver.byte(0x9da) < 0x1c:
                    break
            assert live and live[0]['hp'] == 32 and driver.byte(0x9da) < 0x1c, observe()
            result['original_live_fight'] = observe()
            if coop:
                result['fight_roster'] = wait_roster_ready(driver, profile, [1, 1])
                assert all(p['status'] == 1 and not p['parked'] for p in result['fight_roster']), result['fight_roster']
            driver.byte(live[0]['address'] + 0x27, 1)
            result['assists'].append('Original live32HP Zero reduced to1 before real charged projectile damage; shooter positioning')
            defeated = False
            for cycle in range(8):
                for n in range(0, 240, 3):
                    aa = [a for a in actors() if a['id'] == 0x68]
                    if aa and aa[0]['mode'] == 8:
                        result['original_defeat'] = aa[0]
                        defeated = True
                        break
                    assert aa and aa[0]['mode'] == 2, observe()
                    a = aa[0]
                    cx, cy = driver.word(0x1e5d), driver.word(0x1e60)
                    x, y = max(cx+24, min(cx+208, a['x']-64)), max(cy+24, min(cy+192, a['y']+14))
                    for address, value in ((0x9dd,x),(0x9e0,y),(0x9fa,x),(0x9fc,y)):
                        driver.word(address,value)
                    driver.byte(0x9ff, driver.byte(0x1fd1))
                    buttons = 'right+y' if n == 0 else 'y' if n < 201 else '0'
                    driver.step(3, buttons if entrant == 0 else '0 '+buttons)
                if defeated:
                    break
            assert defeated, observe()
        rows = []
        for _ in range(120):
            pulse()
            rows.append(observe())
            if rows[-1]['control'] < 0x1c and not any(a['id'] == 0x68 for a in rows[-1]['actors']):
                break
        result['continuation'] = rows
        assert rows[-1]['control'] < 0x1c and not any(a['id'] == 0x68 for a in rows[-1]['actors']), rows[-1]
        if coop:
            result['returned_roster'] = wait_roster_ready(driver, profile, [1, 1])
            assert all(p['status'] == 1 and not p['parked'] for p in result['returned_roster']), result['returned_roster']
        driver.step(120, 'right right' if coop else 'right')
        driver.step(900)
        result['handoff'] = observe()
        assert result['handoff']['camera'] == [0xe00,0xd00] and any(a['id'] == 0x67 for a in result['handoff']['actors']), result['handoff']
        if coop:
            result['handoff_roster'] = current_roster(driver, profile)
            assert all(p['status'] == 1 and not p['parked'] for p in result['handoff_roster']), result['handoff_roster']
        driver.command('screenshot zero-sigma-handoff.bmp')
        result['passed'] = True
    finally:
        (Path(profile) / 'zero-story.json').write_text(json.dumps(result, indent=2)+'\n', encoding='utf-8')
    return result


def continue_sigma_case(driver, profile, entrant=0):
    """Evaluate original first Sigma combat, then retain its actual continuation.

    Health/position assists prepare real projectile contact. No actor allocation,
    damage result, defeat, stage-clear or ending flag is written. This bounded
    first fight alone cannot qualify the complete Sigma/ending contract.
    """
    def actors():
        pool = driver.read(0xd18, 0x3c0)
        return [dict(address=0xd18+i, id=pool[i+10], mode=pool[i+1],
                     phase=pool[i+2], hp=pool[i+0x27] & 127,
                     x=int.from_bytes(pool[i+5:i+7], 'little'),
                     y=int.from_bytes(pool[i+8:i+10], 'little'))
                for i in range(0, len(pool), 64) if pool[i]]

    def observe():
        body=driver.read(0x9d8,0x70)
        return dict(state=list(driver.read(0xd0, 4)), control=body[2], sequence=body[0x6f], pose=body[0x17],
                    camera=[driver.word(0x1e5d), driver.word(0x1e60)], actors=actors())

    result = dict(passed=False, scope='First original Sigma combat; complete ending remains unqualified',
                  assists=['Primary player health/protection and shooter positioning',
                           'Initialized32HP boss reduced to1 before actual native projectile damage'])
    try:
        save_current(driver, profile, 7)
        rows=[]
        for _ in range(60):
            driver.byte(0x9ff, driver.byte(0x1fd1))
            driver.step(6, 'b' if entrant == 0 else '0 b')
            driver.step(54)
            rows.append(observe())
            live=[a for a in rows[-1]['actors'] if a['mode']==2 and a['hp']==32]
            if live and rows[-1]['control'] < 0x1c:
                break
        result['intro']=rows
        assert live and rows[-1]['control'] < 0x1c, rows[-1]
        boss=live[0]
        result['initialized_boss']=boss.copy()
        driver.byte(boss['address']+0x27, 1)
        result['contact']=[]
        defeated=False
        for tick in range(0, 2400, 3):
            aa=[a for a in actors() if a['address']==boss['address'] and a['id']==boss['id']]
            assert aa, ('Native boss disappeared without observed damage/defeat', observe())
            if not aa[0]['hp']:
                result['defeat']=observe()
                defeated=True
                break
            assert aa[0]['mode']==2, ('Boss left its live routine without an observed fatal hit', observe())
            a=aa[0]
            cx,cy=driver.word(0x1e5d),driver.word(0x1e60)
            x=max(cx+24,min(cx+208,a['x']-64));y=max(cy+24,min(cy+192,a['y']+14))
            for address,value in ((0x9dd,x),(0x9e0,y),(0x9fa,x),(0x9fc,y)):
                driver.word(address,value)
            driver.byte(0x9ff,driver.byte(0x1fd1))
            driver.byte(0xa00,128)
            buttons='right+y' if tick%240==0 else 'y' if tick%240<201 else '0'
            driver.step(3,buttons if entrant==0 else '0 '+buttons)
            if tick%60==0:result['contact'].append(observe())
        assert defeated,observe()
        driver.step(900)
        result['continuation']=observe()
        save_current(driver,profile,8)
        driver.command('screenshot sigma-first-continuation.bmp')
        result['passed']=True
    finally:
        (Path(profile)/'sigma-story.json').write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8')
    return result


def continue_sigma_final_case(driver, profile, coop=False, entrant=0, rescued=False):
    """Real final-form damage and original ending progression, with explicit assists."""
    def actors():
        pool=driver.read(0xd18,0x3c0)
        return [dict(address=0xd18+i,id=pool[i+10],mode=pool[i+1],phase=pool[i+2],hp=pool[i+0x27]&127,
                     x=int.from_bytes(pool[i+5:i+7],'little'),y=int.from_bytes(pool[i+8:i+10],'little'))
                for i in range(0,len(pool),64) if pool[i]]
    def observe():
        body=driver.read(0x9d8,0x70)
        return dict(state=list(driver.read(0xd0,4)),control=body[2],sequence=body[0x6f],pose=body[0x17],
                    camera=[driver.word(0x1e5d),driver.word(0x1e60)],actors=actors())
    result=dict(passed=False,rescued=rescued,
                assists=['Original initialized64HP final form reduced to1 before real native projectile damage',
                         'Primary player health/protection, shooter positioning and native B dialogue input'])
    try:
        assert driver.read(0x1fd6,3)==(b'\x80\x80\x80' if rescued else bytes(3)), 'Final form has the wrong earlier parts prerequisites'
        result['start']=observe()
        if coop:result['starting_roster']=current_roster(driver,profile)
        intro=[]
        for _ in range(90):
            driver.byte(0x9ff,driver.byte(0x1fd1))
            driver.step(6,'b' if entrant==0 else '0 b');driver.step(54)
            intro.append(observe())
            live=[a for a in intro[-1]['actors'] if a['id']==0x5e and a['mode']==2 and a['hp']==64]
            if live and intro[-1]['control']<0x1c:break
        result['intro']=intro
        assert live and intro[-1]['control']<0x1c,intro[-1]
        boss=live[0];result['initialized_boss']=boss.copy()
        driver.byte(boss['address']+0x27,1)
        result['contact']=[];defeated=False
        for tick in range(0,4800,3):
            aa=[a for a in actors() if a['address']==boss['address'] and a['id']==boss['id']]
            assert aa,('Final form disappeared without observed fatal damage',observe())
            if not aa[0]['hp']:
                result['defeat']=observe();defeated=True;break
            a=aa[0];cx,cy=driver.word(0x1e5d),driver.word(0x1e60)
            x=max(cx+24,min(cx+208,a['x']-64));y=max(cy+24,min(cy+192,a['y']+14))
            for address,value in ((0x9dd,x),(0x9e0,y),(0x9fa,x),(0x9fc,y)):driver.word(address,value)
            driver.byte(0x9ff,driver.byte(0x1fd1));driver.byte(0xa00,128)
            buttons='right+y' if tick%240==0 else 'y' if tick%240<201 else '0'
            driver.step(3,buttons if entrant==0 else '0 '+buttons)
            if tick%60==0:result['contact'].append(observe())
        assert defeated,observe()
        if coop:result['defeated_roster']=current_roster(driver,profile)
        save_current(driver,profile,6)
        ending=[]
        for tick in range(0,36000,60):
            driver.step(6,'b' if entrant==0 else '0 b');driver.step(54)
            if tick%300==0:
                row=observe();row['after_defeat_frames']=tick+60;ending.append(row)
                if tick%1800==0:driver.command('screenshot sigma-ending-'+str(tick//1800)+'.bmp')
                # This stable final screen was reached in the full native
                # stock/co-op timelines; allow its drawing/fade to finish.
                if row['state']==[2,6,4,4]:
                    driver.step(240)
                    row=observe();row['after_defeat_frames']=tick+300;ending.append(row)
                    break
        result['ending']=ending
        assert ending[-1]['state']==[2,6,4,4],('Native ending never reached its final screen',ending[-1])
        save_current(driver,profile,5)
        driver.command('screenshot sigma-ending-final.bmp')
        # Retain actual ending/credits images for review before disposing the
        # full acceptance contract; mode changes alone do not prove an ending.
        result['scope']='Final form defeat and natural ending timeline; visual ending disposition pending'
        result['passed']=True
    finally:
        (Path(profile)/'sigma-final.json').write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8')
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--port', required=True, type=int)
    parser.add_argument('--profile', required=True, type=Path)
    parser.add_argument('--state', required=True, type=Path)
    parser.add_argument('--rescued', action='store_true')
    parser.add_argument('--framework', type=Path,
                        default=Path(__file__).resolve().parents[1] / 'snesrecomp')
    args = parser.parse_args()
    sys.path.insert(0, str(args.framework / 'tools'))
    from sneslib.client import DebugClient
    from sneslib.route import FrameDriver
    driver = FrameDriver(DebugClient(args.port, timeout=20), args.profile)
    try:
        print(json.dumps(run_case(driver, args.profile, args.state, args.rescued)))
    finally:
        driver.close()


if __name__ == '__main__':
    main()
