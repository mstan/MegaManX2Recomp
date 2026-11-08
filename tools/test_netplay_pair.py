"""Two real X2 lobby/runtime peers, ported from X1 8a1806c. Private profiles only."""
import argparse
import hashlib
import tomllib
import os
import random
from pathlib import Path
import shutil
import subprocess
import time


def offline_return(args, work):
    """Use the real fresh desktop/autoload/script path, with no result pokes."""
    selected = tomllib.loads((work / "mods/preloaded/state.toml").read_text(encoding="utf-8"))
    feature = next(f for f in selected["feature"] if f["package_id"] == "megaman-x2.coop")
    seat = int(work.name[-1])
    expected_role = args.roster if not seat else ("zero" if args.roster == "x" else "x")
    assert not feature["enabled"] and feature["values"]["player1"] == expected_role
    assert feature["values"]["online-view"] == "native"
    donor = work / "local-zero.sfc"
    resource = next(r for r in selected["shared_resource"] if r["id"] == "megaman-x.source.x3")
    assert Path(resource["path"]).resolve() == donor.resolve(), "Offline persisted source path no longer belongs to this installation"
    assert hashlib.sha256(donor.read_bytes()).hexdigest() == "65b03268afac296330e8ff8d60dd0825879e13ed658b37713c034a3bd074f1d7"
    config = work / "personal.ini"
    before = (work / "personal-before.ini").read_bytes()
    script = work / "offline.script"
    script.write_text("dump start\nwait 24\ndump idle\npress p2:right 24\ndump other\n"
                      "press right 16\ndump move\npress y 1\nwait 6\ndump fire\nquit\n", encoding="utf-8")
    dumps = work / "offline-dumps"
    dumps.mkdir()
    env = {k: v for k, v in os.environ.items() if not k.startswith(
        ("MMX_", "MMX2_", "SNES_NET", "SNES_RB_", "SNESRECOMP_", "RNET_"))}
    env.update(SDL_VIDEODRIVER="dummy", SDL_AUDIODRIVER="dummy", MMX_REPLAY_RECORD="0",
               SNESRECOMP_RUNAHEAD="0", SNESRECOMP_LLE_BOUNCE="1", SNESRECOMP_RUN_FRAMES="200",
               SNESRECOMP_DUMP_DIR=str(dumps))
    log_path = work / "offline.log"
    with log_path.open("wb") as log:
        result = subprocess.run([str(work / args.exe.name), "--desktop", "--no-launcher", "--rom", str(args.rom),
                                 "--config", str(config), "--script", str(script)], cwd=work, env=env,
                                stdout=log, stderr=subprocess.STDOUT, timeout=60,
                                creationflags=subprocess.CREATE_NO_WINDOW if os.name == "nt" else 0)
    assert result.returncode == 0, log_path.read_text(errors="replace")[-4000:]
    ram = {tag: (dumps / f"{tag}.wram.bin").read_bytes() for tag in ("start", "idle", "other", "move", "fire")}
    word = lambda b, i: int.from_bytes(b[i:i+2], "little")
    first = ram["start"]
    assert first[0x1fad] == 1 and first[0x9ff] & 127 == 7 and first[0x9d9] == 2, "Fresh host did not restore the protected offline progress"
    x = word(first, 0x9dd)
    assert word(ram["idle"], 0x9dd) == x and word(ram["other"], 0x9dd) == x, "Stale online/P2 input moved the offline player"
    assert word(ram["move"], 0x9dd) > x + 8, "Fresh offline P1 input did not move its native actor"
    assert all(b[0x9ff] & 127 == 7 for b in ram.values()), "Offline restored health changed unexpectedly"
    assert any(ram["fire"][d] for d in range(0x10d8, 0x1318, 64)), "Fresh native offline Fire emitted no projectile"
    assert config.read_bytes() == before, "Offline return changed the personal config"
    print(f"OFFLINE_RESULT peer={seat} stage=1 HP=7 idle_x={x} p2_x={word(ram['other'], 0x9dd)} move_x={word(ram['move'], 0x9dd)} fire=1 config=unchanged")


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--exe", type=Path, required=True)
    p.add_argument("--rom", type=Path, required=True)
    p.add_argument("--catalog", type=Path, required=True)
    p.add_argument("--x3", type=Path, required=True)
    p.add_argument("--fixture", type=Path)
    p.add_argument("--teardown", choices=("cancel", "disconnect"))
    p.add_argument("--leaver", type=int, choices=(0, 1), default=0)
    p.add_argument("--plan-gate", choices=("agree", "refuse"), help="Check the real host plan before simulation frame0")
    p.add_argument("--output", type=Path, required=True)
    p.add_argument("--force-mispredict", type=int, default=0, help="Inject corrupt late rows with the shared validation knob")
    p.add_argument("--guest-force-mispredict", type=int, help="Use a different guest injection interval to exercise overlapping corrections")
    p.add_argument("--door-entry", type=int, choices=(1, 2), help="Cross the authored final doorway with this entrant")
    p.add_argument("--scene-late-ticks", help="Three comma-separated sample ticks for real110ms guest delays")
    p.add_argument("--zero-scene", type=int, choices=(1, 2), help="Replay final-Zero ownership/release/return for this entrant")
    p.add_argument("--roster", choices=("x", "zero"), default="zero", help="Host-agreed P1 character")
    p.add_argument("--cameras", choices=("unified", "independent"), default="unified")
    p.add_argument("--independent-gameplay", action="store_true", help="Require actual separated native peer views on the existing stage1 route")
    args = p.parse_args()
    if args.independent_gameplay and (args.cameras != "independent" or args.door_entry or args.zero_scene or args.teardown or args.plan_gate):
        p.error("Independent gameplay requires --cameras independent and the ordinary720-tick fixture")
    if args.scene_late_ticks and not args.zero_scene:
        p.error("Scene delay ticks require the final-Zero gate")
    if args.zero_scene and (args.door_entry or args.teardown or args.plan_gate):
        p.error("Choose the distinct final-Zero scene gate without another gameplay schedule")
    if not args.fixture and not args.plan_gate and not args.teardown:
        p.error("--fixture is required for gameplay checks")
    for key in ("exe", "rom", "catalog", "x3"):
        setattr(args, key, getattr(args, key).resolve(strict=True))
    if args.fixture:
        args.fixture = args.fixture.resolve(strict=True)
    root = args.output.resolve()
    root.mkdir(parents=True, exist_ok=True)
    if args.teardown and args.plan_gate:
        p.error("Choose teardown or plan agreement, not both")
    if args.teardown and (root / "online-current.sav").exists():
        raise RuntimeError("Use a fresh teardown output directory")
    catalog = args.catalog / "packages"
    processes = []
    logs = []
    port = random.randrange(20000, 50000)
    try:
        for seat in range(2):
            work = root / f"peer{seat}"
            work.mkdir(exist_ok=True)
            if (work / args.exe.name).exists() or (work / "catalog").exists() or (work / "mods").exists() or (work / "saves").exists():
                raise RuntimeError(f"Use a fresh output directory: {work}")
            mod_root = work / ("mods/preloaded" if args.teardown else "catalog")
            shutil.copytree(catalog, mod_root / "packages", dirs_exist_ok=True)
            if args.teardown:
                (work / "personal.ini").write_text(
                    "[General]\nAutosave=1\nDisableFrameDelay=0\n[Graphics]\nOutputMethod=SDL-Software\nRenderer=software\nWindowScale=1\nFullscreen=0\n"
                    "[GamepadMap]\nEnableGamepad1=false\nEnableGamepad2=false\n[Sound]\nVolume=0\nEnableAudio=1\n", encoding="utf-8")
            # Separate installations, as on two PCs: caches and LAN discovery
            # registry paths must not accidentally be shared by the harness.
            peer_exe = work / args.exe.name
            shutil.copy2(args.exe, peer_exe)
            for dll in args.exe.parent.glob("*.dll"):
                shutil.copy2(dll, work / dll.name)
            env = {k: v for k, v in os.environ.items()
                   if not k.startswith(("MMX_", "MMX2_", "SNES_NET", "SNES_RB_", "RNET_"))}
            env.update(MMX2_NETPLAY_PAIR_ROOT=str(mod_root),
                       MMX2_NETPLAY_PAIR_PORT=str(port),
                       MMX2_COOP_ZERO_ROM=str(args.x3),
                       MMX2_NETPLAY_PAIR_ROSTER=args.roster,
                       MMX2_NETPLAY_PAIR_CAMERAS=args.cameras,
                       SDL_VIDEODRIVER="dummy", SDL_AUDIODRIVER="dummy",
                       SNESRECOMP_REWIND_INTERVAL="1", MMX_REPLAY_RECORD="0",
                       SNESRECOMP_RUNAHEAD="0",
                       SNESRECOMP_LLE_BOUNCE="1")
            if args.fixture:
                env["MMX2_NETPLAY_FIXTURE"] = str(args.fixture)
            if args.independent_gameplay:
                env["MMX2_NETPLAY_INDEPENDENT_PROBE"] = "1"
            if args.plan_gate or args.teardown:
                donor = work / "local-zero.sfc"
                shutil.copy2(args.x3, donor)
                env["MMX2_COOP_ZERO_ROM"] = str(donor)
                if args.plan_gate:
                    env["MMX2_NETPLAY_PLAN_GATE"] = args.plan_gate
            if args.teardown:
                env.update(MMX2_NETPLAY_TEARDOWN=args.teardown, MMX2_NETPLAY_LEAVER=str(args.leaver))
                if args.teardown == "disconnect":
                    env["MMX2_NETPLAY_FIXTURE"] = str(root / "online-current.sav")
            interval = args.guest_force_mispredict if seat and args.guest_force_mispredict is not None else args.force_mispredict
            if interval:
                env["RNET_RB_FORCE_MISPREDICT"] = str(interval)
            if seat:
                env["MMX2_NETPLAY_PAIR_GUEST"] = "1"
            if args.door_entry:
                env["MMX2_NETPLAY_PAIR_DOOR"] = str(args.door_entry)
            if args.zero_scene:
                env["MMX2_NETPLAY_ZERO_SCENE"] = str(args.zero_scene)
                if args.scene_late_ticks:
                    env["MMX2_NETPLAY_ZERO_LATE"] = args.scene_late_ticks
            log = (work / "pair.log").open("wb")
            logs.append(log)
            processes.append(subprocess.Popen([str(peer_exe), str(args.rom)], cwd=work,
                env=env, stdout=log, stderr=subprocess.STDOUT,
                creationflags=subprocess.CREATE_NO_WINDOW if os.name == "nt" else 0))
            if not seat:
                time.sleep(0.4)
        for process in processes:
            process.wait(timeout=180 if args.zero_scene else 75)
    finally:
        for process in processes:
            if process.poll() is None:
                process.kill()
                process.wait()
        for log in logs:
            log.close()
    ok = True
    results = []
    scene_results = []
    for seat, process in enumerate(processes):
        log = (root / f"peer{seat}/pair.log").read_text(errors="replace")
        lines = [line for line in log.splitlines() if line.startswith("TEARDOWN_RESULT" if args.teardown else "PLAN_RESULT" if args.plan_gate else "PAIR_RESULT")]
        print(f"Peer {seat}: exit={process.returncode}; log={root / f'peer{seat}/pair.log'}")
        print("\n".join(lines if lines else log.splitlines()[-18:]))
        if args.zero_scene:
            ok &= "RB correction LOST" not in log
            print("\n".join(line for line in log.splitlines() if line.startswith("PAIR_ZERO")))
            scene_results.extend(dict(item.split("=", 1) for item in line.split()[1:])
                                 for line in log.splitlines() if line.startswith("PAIR_ZERO_RESULT "))
        if args.door_entry:
            print("\n".join(line for line in log.splitlines() if line.startswith("PAIR_DOOR")))
        ok &= process.returncode == 0 and ("X2 NETPLAY TEARDOWN CHECKS PASSED" if args.teardown else "X2 NETPLAY PLAN CHECKS PASSED" if args.plan_gate else "X2 NETPLAY PAIR CHECKS PASSED") in log
        if lines:
            results.append(dict(item.split("=", 1) for item in lines[0].split()[1:]))
    if args.teardown:
        ok &= len(results) == 2
        if ok:
            assert all(r["case"] == args.teardown and int(r["leaver"]) == args.leaver and r["active"] == "0" for r in results)
            for seat in range(2):
                offline_return(args, root / f"peer{seat}")
        raise SystemExit(0 if ok else 1)
    if args.zero_scene:
        ok &= len(scene_results) == 2
        if len(scene_results) == 2:
            # Restored-state coverage and replayed transitions are distinct.
            # The driver must actually rewind from each required scene phase;
            # both peers confirm all transitions and converge afterward.
            replayed = int(scene_results[0]["replayed"]) | int(scene_results[1]["replayed"])
            loaded = int(scene_results[0]["loaded"]) | int(scene_results[1]["loaded"])
            ok &= loaded == 15 and all(int(r["entrant"]) == args.zero_scene and
                                        int(r["confirmed"]) > int(r["last"]) for r in scene_results)
            print(f"PAIR_ZERO_COVERAGE entrant={args.zero_scene} loaded={loaded} replayed={replayed}")
    if len(results) == 2:
        if args.plan_gate:
            ok &= all(r["roster"] == args.roster and r["case"] == args.plan_gate and
                      r["tick"] == "0" and r["finished"] == "0" for r in results)
            raise SystemExit(0 if ok else 1)
        ok &= all(results[0][key] == results[1][key] for key in ("roster", "frames", "x", "hp"))
        ok &= all(r["roster"] == args.roster for r in results)
        ok &= all(int(r["confirmed"]) >= int(r["frames"]) - 70 for r in results)
        ok &= any(int(r["replay"]) > 0 for r in results)
    else:
        ok = False
    raise SystemExit(0 if ok else 1)


if __name__ == "__main__":
    main()
