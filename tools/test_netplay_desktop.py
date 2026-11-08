"""Cold-boot two real X2 desktop hosts; check pacing and save isolation.

Ported from X1 at 8a1806c. This is boot/session coverage; passing does not
qualify co-op gameplay, campaign content, a two-machine LAN, or WAN transport.
"""
import argparse
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import tomllib


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ("exe", "rom", "x3", "catalog", "output"):
        parser.add_argument("--" + name, type=Path, required=True)
    parser.add_argument("--port", type=int, default=18010)
    parser.add_argument("--player1", choices=("x", "zero"), default="x")
    parser.add_argument("--view", choices=("native", "16:9", "21:9", "32:9"), default="16:9")
    parser.add_argument("--cameras", choices=("unified", "independent"), default="unified")
    parser.add_argument("--guest-cameras", choices=("unified", "independent"))
    parser.add_argument("--guest-player1", choices=("x", "zero"),
                        help="Give the guest a different offline preference to test host agreement")
    parser.add_argument("--guest-view", choices=("native", "16:9", "21:9", "32:9"))
    parser.add_argument("--guest-exe", type=Path,
                        help="Use a separately built peer for simulation identity rejection")
    parser.add_argument("--expect-profile-refusal", action="store_true",
                        help="Require differing simulation sources/assets to stop before frame0")
    parser.add_argument("--expect-mod-refusal", action="store_true",
                        help="Require mismatched direct-IP choices to stop both peers before frame0")
    parser.add_argument("--savestate-menu", action="store_true",
                        help="Exercise host save/load/cancel and guest authority checks")
    parser.add_argument("--force-mismatch", action="store_true",
                        help="With --savestate-menu: diverge the guest once so the "
                             "host's state and slot must be sent to repair it")
    parser.add_argument("--menu-hold-ms", type=int, default=0,
                        help="With --savestate-menu: time to stay in each menu "
                             "(default 1000); long holds prove a paused match stays connected")
    parser.add_argument("--menu-start", type=int, default=0,
                        help="With --savestate-menu: frame of the first menu (default 60); "
                             "a later frame pauses with title audio playing")
    parser.add_argument("--audio", action="store_true",
                        help="Enable audio (SDL dummy driver), as players run it")
    parser.add_argument("--frames", type=int, default=0, help="Override the frame budget")
    parser.add_argument("--peer-env", action="append", default=[], metavar="SEAT:KEY=VALUE",
                        help="Extra environment for one seat, e.g. 0:RNET_RB_FORCE_MISPREDICT=20 "
                             "(engine validation knobs; repeatable)")
    parser.add_argument("--delay-sync", action="store_true")
    parser.add_argument("--state-host", action="store_true",
                        help="Use mmx_state_tests --desktop, which reuses the compiled game/host")
    args = parser.parse_args()
    if args.expect_profile_refusal and (not args.guest_exe or args.expect_mod_refusal):
        parser.error("profile refusal requires --guest-exe and cannot combine with mod refusal")
    if args.guest_exe:
        args.guest_exe = args.guest_exe.resolve(strict=True)
    frames = (480 + max(0, args.menu_start - 60)) if args.savestate_menu else 180
    if args.frames:
        frames = args.frames
    for name in ("exe", "rom", "x3", "catalog"):
        setattr(args, name, getattr(args, name).resolve(strict=True))
    root = args.output.resolve()
    catalog = args.catalog
    processes = []
    try:
        for seat in range(2):
            peer = root / f"peer{seat}"
            peer.mkdir(parents=True, exist_ok=True)
            # Never overwrite an existing test/user installation or save.
            if (peer / args.exe.name).exists() or (peer / "saves").exists():
                raise RuntimeError(f"Use a fresh output directory: {peer}")
            source_exe = args.guest_exe if seat and args.guest_exe else args.exe
            exe = peer / source_exe.name
            shutil.copy2(source_exe, exe)
            for dll in source_exe.parent.glob("*.dll"):
                shutil.copy2(dll, peer / dll.name)
            mods = peer / "mods/preloaded"
            shutil.copytree(catalog, mods / "packages")
            role = args.guest_player1 if seat and args.guest_player1 else args.player1
            view = args.guest_view if seat and args.guest_view else args.view
            cameras = args.guest_cameras if seat and args.guest_cameras else args.cameras
            (mods / "state.toml").write_text(
                'format_version = 1\n[[shared_resource]]\n'
                'id = "megaman-x.source.x3"\npath = ' +
                json.dumps(str(args.x3), ensure_ascii=False) + '\n'
                '[[feature]]\npackage_id = "megaman-x2.coop"\nid = "coop"\nenabled = false\n'
                '[feature.values]\nplayer1 = ' + json.dumps(role) + '\nonline-view = ' +
                json.dumps(view) + '\nonline-cameras = ' + json.dumps(cameras) + '\n', encoding="utf-8")
            (peer / "config.ini").write_text(
                '[General]\nAutosave=1\nDisableFrameDelay=0\n'
                '[Graphics]\nOutputMethod=SDL-Software\nWindowScale=1\nFullscreen=0\n'
                '[GamepadMap]\nEnableGamepad1=false\nEnableGamepad2=false\n'
                '[Sound]\nVolume=0\nEnableAudio=' + ('1' if args.audio else '0') + '\n', encoding="utf-8")
            (peer / "saves").mkdir()
            sentinel = b'X2 test-owned offline state sentinel\n'
            (peer / "saves/save11.sav").write_bytes(sentinel)
            env = {k: v for k, v in os.environ.items() if not k.startswith(
                ("MMX_", "SNES_NET", "SNES_RB_", "SNESRECOMP_", "RNET_", "LNG_"))}
            env.update(SNES_NETPLAY="1", SNES_NET_SLOT=str(seat),
                MMX_REPLAY_RECORD="0",
                SNES_NET_BIND=f"127.0.0.1:{args.port + seat}",
                SNES_NET_PEER=f"127.0.0.1:{args.port + 1 - seat}",
                SNES_NET_INPUT_PLAYER="0", SNESRECOMP_RUN_FRAMES=str(frames),
                SDL_VIDEODRIVER="dummy", SDL_AUDIODRIVER="dummy")
            if args.savestate_menu:
                env["SNES_NET_MENU_SELFTEST"] = "1"
                env["SNES_NET_MENU_SELFTEST_SHOTS"] = str(peer)
                if args.menu_start:
                    env["SNES_NET_MENU_SELFTEST_START"] = str(args.menu_start)
                if args.menu_hold_ms:
                    env["SNES_NET_MENU_SELFTEST_HOLD_MS"] = str(args.menu_hold_ms)
                if args.force_mismatch and seat == 1:
                    env["SNES_NET_MENU_FORCE_MISMATCH"] = "1"
            if args.delay_sync:
                env["SNES_NET_MODE"] = "delay"
            for item in args.peer_env:
                where, _, kv = item.partition(":")
                key, _, value = kv.partition("=")
                if int(where) == seat:
                    env[key] = value
            log = (peer / "desktop.log").open("wb")
            proc = subprocess.Popen([str(exe)] + (["--desktop"] if args.state_host else []) +
                ["--no-launcher", "--rom", str(args.rom)],
                cwd=peer, env=env, stdout=log, stderr=subprocess.STDOUT,
                creationflags=subprocess.CREATE_NO_WINDOW if os.name == "nt" else 0)
            processes.append((proc, log, peer))
        digests, profiles, pauses, saves = [], [], [], []
        profile_refusals, refused_identities = [], []
        for proc, log, peer in processes:
            result = proc.wait(timeout=40 + 3 * args.menu_hold_ms // 1000 + frames // 15)
            log.close()
            text = (peer / "desktop.log").read_text(errors="replace")
            assert result == 0 or (args.expect_profile_refusal and result == 1), text[-4000:]
            assert not (peer / "saves/save0.sav").exists(), "Online match wrote an offline autosave"
            assert (peer / "saves/save11.sav").read_bytes() == sentinel, "Online match changed the offline state"
            selected = tomllib.loads((peer / "mods/preloaded/state.toml").read_text(encoding="utf-8"))
            offline = next(f for f in selected['feature'] if f['package_id'] == 'megaman-x2.coop')
            expected_role = args.guest_player1 if peer.name == 'peer1' and args.guest_player1 else args.player1
            expected_view = args.guest_view if peer.name == 'peer1' and args.guest_view else args.view
            expected_cameras = args.guest_cameras if peer.name == 'peer1' and args.guest_cameras else args.cameras
            assert not offline['enabled'] and offline['values']['player1'] == expected_role and \
                offline['values']['online-view'] == expected_view and \
                offline['values']['online-cameras'] == expected_cameras, "Room settings overwrote offline preferences"
            if args.expect_profile_refusal:
                direct = "execution_profile_refused" in text
                # A refusing peer can send BYE before the other finishes its
                # profile exchange. Both must stop before frame0; at least
                # one must prove the actual profile mismatch, not just leave.
                assert (direct or "peer_disconnect_detail reason=received_bye" in text) and "simulations=0 " in text and \
                    "RB boot digest agreed" not in text and \
                    "execution profile=portable-c-v1 transcript=" not in text, text[-6000:]
                identity = re.search(r"simulation sources=([0-9a-f]{64}) assets=([0-9a-f]{64}).*qualification=([0-9a-f]{8})", text)
                assert identity, "Missing actual loaded simulation identity"
                profile_refusals.append(direct)
                refused_identities.append(identity.groups())
                print(f"{peer.name}: differing simulation identity refused before frame0")
                continue
            if args.expect_mod_refusal:
                assert "mod_set_not_agreed" in text and "simulations=0 " in text and \
                    "RB boot digest agreed" not in text, text[-6000:]
                print(f"{peer.name}: mismatched room refused before frame0; offline preferences preserved")
                continue
            digest = re.search(r"RB boot digest agreed \(([0-9a-f]+)\)", text)
            if not args.delay_sync:
                assert digest, text[-4000:]
                digests.append(re.findall(r"RB boot digest agreed \(([0-9a-f]+)\)", text))
            # The first peer to reach the frame budget leaves; the other, a few
            # ticks behind it under the input delay, then sees it go.
            timing = re.search(r"video totals: simulations=(\d+) presentations=\d+ seconds=([0-9.]+)", text)
            assert timing, text[-4000:]
            simulated, elapsed = int(timing.group(1)), float(timing.group(2))
            # The budget counts replayed frames too, so under injected
            # mispredicts the peer that rewinds less is far behind when the
            # other's budget runs out.
            slack = frames if any("FORCE_MISPREDICT" in e for e in args.peer_env) else 10
            assert simulated == frames or (frames - slack <= simulated < frames and
                "netplay barrier requested exit" in text), text[-4000:]
            # A replay that disagrees with the timeline it replaced is a desync.
            assert not re.search(r"RB (POST|BASELINE) FORK", text), text[-4000:]
            assert elapsed >= simulated / 60 - 0.1, f"Guest outran the SNES frame rate: {elapsed}s"
            profile = re.findall(r"execution profile=portable-c-v1 transcript=([0-9a-f]+)", text)
            assert len(profile) == 1, text[-4000:]
            profiles.append(profile[0])
            assert "session save root -> saves/netplay-x2-" in text, text[-4000:]
            assert "match refused" not in text and "INPUT desync" not in text, text[-4000:]
            if any("FORCE_MISPREDICT" in e for e in args.peer_env):
                assert "forced late row" in text and "RESIM episode" in text, text[-6000:]
            if args.savestate_menu:
                assert text.count("menu resumed serial=") == 3, text[-6000:]
                assert "menu sync failed" not in text and "RB fork" not in text, text[-6000:]
                # Every pause lands on one tick with one state on both peers.
                pauses.append(re.findall(r"menu paused at tick (\d+) hash=([0-9a-f]{8})", text))
                if args.force_mismatch:
                    # The first pause and the first save diverge on the guest
                    # and are repaired from the host; everything after matches.
                    if peer.name == "peer0":
                        assert text.count("peers MISMATCH - sending host state") == 1, text[-6000:]
                        assert "every peer paused on host state" in text, text[-6000:]
                        assert "save slot=11 verify peers MISMATCH - sending host slot" in text
                    else:
                        assert "menu applied host state at tick" in text, text[-6000:]
                        assert "menu save slot=11 replaced by host copy" in text, text[-6000:]
                        # Its slot is empty at the load: the host's copy is sent and loaded.
                        assert "menu load slot=11 received host copy" in text, text[-6000:]
                        assert "menu load slot=11 applied" in text, text[-6000:]
                else:
                    assert "MISMATCH" not in text, text[-6000:]
                if peer.name == "peer0":
                    assert all(f"action={action}" in text for action in ("save", "load", "cancel"))
                    assert len(re.findall(r"hash=[0-9a-f]{8} peers match", text)) == \
                        (2 if args.force_mismatch else 3), text[-6000:]
                    if not args.force_mismatch:
                        assert "menu save slot=11 verify peers match" in text, text[-6000:]
                    assert "menu load slot=11 applied on every peer" in text, text[-6000:]
                    saves.append(peer / "saves/netplay-x2-host/save11.sav")
                else:
                    assert "guest actions refused" in text
                    assert text.count("guest mirror open") == 3, text[-6000:]
                    assert "menu save slot=11 written locally" in text, text[-6000:]
                    assert "menu load slot=11 applied" in text, text[-6000:]
                    assert list((peer / "saves").glob("*.sav")) == [peer / "saves/save11.sav"], "Guest wrote a personal save"
                    saves.append(peer / "saves/netplay-x2-guest/save11.sav")
            print(f"{peer.name}: {simulated} frames in {elapsed:.3f}s, no autosave")
        if args.expect_profile_refusal:
            assert len(profile_refusals) == 2 and any(profile_refusals), "No peer proved execution-profile refusal"
            assert len(set(refused_identities)) == 2, "Profile-refusal peers did not load different actual identities"
            return
        if args.expect_mod_refusal:
            return
        assert profiles[0] == profiles[1], f"Capability transcripts differ: {profiles}"
        if not args.delay_sync:
            assert digests[0] == digests[1], f"Boot/resume states differ: {digests}"
            if args.savestate_menu:
                # Save and cancel resume in the same epoch; the load starts a
                # new one, and so does a pause whose state had to be replaced.
                expected = 3 if args.force_mismatch else 2
                assert len(digests[0]) == expected, f"Unexpected epoch agreements: {digests}"
        if args.savestate_menu:
            assert len(pauses[0]) == 3 and len(pauses[1]) == 3, f"Missing pauses: {pauses}"
            assert [t for t, _ in pauses[0]] == [t for t, _ in pauses[1]], f"Ticks differ: {pauses}"
            first = 1 if args.force_mismatch else 0
            assert pauses[0][first:] == pauses[1][first:], f"Pauses differ: {pauses}"
            blobs = [path.read_bytes() for path in saves]
            assert blobs[0] == blobs[1], "Peers hold different slot 12 states"
            thumbs = [Path(str(path) + ".thumb") for path in saves]
            assert all(t.exists() for t in thumbs), "Missing thumbnail"
            if args.force_mismatch:
                assert thumbs[0].read_bytes() == thumbs[1].read_bytes(), "Host thumbnail not sent"
            print(f"pauses agreed {pauses[0]}; slot 12 identical on both peers ({len(blobs[0])} bytes)")
    finally:
        for proc, log, _ in processes:
            if proc.poll() is None:
                proc.kill()
                proc.wait()
            log.close()


if __name__ == "__main__":
    main()
