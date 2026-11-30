#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""Run NeXTSTEP test programs on a real NeXTSTEP system in the Previous
emulator, with no user input.

The script copies the programs into /nstest on a copy of a NeXTSTEP boot
disk, and adds a hook to the startup script. At boot, the hook runs the
programs one time, writes their output to /nstest/out.txt and halts the
system. The script then reads out.txt from the disk image and stops
Previous.

Usage:
  previous-test.py [options] DISK ROM PROGRAM...

  DISK     a Previous hard disk image with NeXTSTEP or OPENSTEP (68k).
           The script changes it. Give it a copy, not your only image.
  ROM      the NeXT ROM image for Previous (for example Rev_2.5_v66.BIN).
  PROGRAM  a NeXTSTEP program to run. A program whose name contains
           "abi" gets the arguments "one" and "two words".

Options:
  --machine cube030|cube040|station   the machine (default: cube040)
  --previous PATH   the Previous executable (default: $PREVIOUS or
                    "previous" in PATH)
  --timeout SEC     how long to wait for the result of one boot
                    (default: 420)
  --attempts N      how many times to boot (default: 4). Sometimes a
                    68040 system stops after the kernel mounts the root
                    file system, before /etc/rc runs. Then the script
                    boots again.
  --network         keep the network settings of the disk and connect
                    Previous's SLiRP network. By default, the script
                    sets /etc/hostconfig on the disk for a system with
                    no network and does not connect the network, because
                    some systems (for example NEXTSTEP 3.2) stop at boot
                    while they set up the network.
  --realtime        run the emulated CPU in Previous's real-time mode
  --display         show the Previous window (default: no window, with
                    the SDL "dummy" video driver)

The exit status is 0 if every program exits with status 0 and the run
finished. The output of the run goes to standard output.

Do not use this script in CI. The NeXT ROM and the NeXTSTEP disk images
are not redistributable. Use only media that you own.
"""

import argparse
import os
import shutil
import subprocess
import sys
import tempfile
import time

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import nextufs  # noqa: E402

HOOK = """
# clang-retro test hook: run /nstest/run.sh one time, then halt.
if [ -f /nstest/run.sh ]; then
	mv /nstest/run.sh /nstest/run.now
	(cd /nstest; sh ./run.now) > /nstest/out.txt 2>&1
	echo "== done" >> /nstest/out.txt
	sync; sync
	/etc/halt
fi
"""

MACHINES = {
    # name: (nMachineType, nCpuLevel, n_FPUType, nSCSI, bNBIC, banks)
    "cube030": (0, 3, 68882, 0, True, (16, 16, 16, 16)),
    "cube040": (1, 4, 68040, 1, True, (16, 16, 16, 16)),
    "station": (2, 4, 68040, 1, False, (16, 16, 0, 0)),
}


def run_script(names):
    """Return the shell script that runs the programs at boot."""
    lines = ["# clang-retro NeXTSTEP tests, run at boot.",
             "echo '== hostinfo'",
             "hostinfo",
             "ABITEST=yes; export ABITEST"]
    for name in names:
        args = ' one "two words"' if "abi" in name.lower() else ""
        lines += [f"echo '== {name}'",
                  f"./{name}{args}",
                  'echo "exit status $?"']
    return "\n".join(lines) + "\n"


OFFLINE = b"""HOSTNAME=localhost
INETADDR=-NO-
ROUTER=-NO-
IPNETMASK=
IPBROADCAST=-NO-
NETMASTER=-NO-
YPDOMAIN=-NO-
TIME=-NO-
"""


def prepare(disk, programs, offline=False):
    """Copy the programs and the hook onto the disk image. Some old images
    already have small errors (fragments that are marked as used but that
    no file uses). Only new errors stop the script."""
    fs = nextufs.UFS(disk, write=True)
    before = set(fs.check())
    fs.mkdir("/nstest")
    names = []
    for prog in programs:
        name = os.path.basename(prog)
        with open(prog, "rb") as f:
            fs.put(f.read(), "/nstest/" + name)
        names.append(name)
    fs.put(run_script(names).encode(), "/nstest/run.sh")
    if "out.txt" in fs.readdir(fs.lookup("/nstest")):
        fs.put(b"", "/nstest/out.txt", 0o644)
    try:
        ino, target = fs.resolve("/etc/rc.local")
    except FileNotFoundError:
        ino, target = fs.resolve("/etc/rc")
    rc = fs.data(ino)
    if offline:
        try:
            fs.put(OFFLINE, fs.resolve("/etc/hostconfig")[1], 0o644)
        except FileNotFoundError:
            pass
    if b"clang-retro test hook" not in rc:
        fs.put(rc.rstrip(b"\n") + b"\n" + HOOK.encode(), target, 0o644)
    errs = [e for e in fs.check() if e not in before]
    if errs:
        raise SystemExit("disk image is not consistent:\n" + "\n".join(errs))


def config(home, disk, rom, machine, ethernet=True, realtime=False):
    """Write a Previous configuration file in home."""
    mtype, cpu, fpu, scsi, nbic, banks = MACHINES[machine]
    tf = lambda b: "TRUE" if b else "FALSE"
    text = f"""[ConfigDialog]
bShowConfigDialogAtStartup = FALSE

[Log]
bConfirmQuit = FALSE

[Sound]
bEnableSound = FALSE
bEnableMicrophone = FALSE

[Boot]
nBootDevice = 1
bVerbose = TRUE

[HardDisk]
szImageName0 = {os.path.abspath(disk)}
nDeviceType0 = 1
bDiskInserted0 = TRUE
bWriteProtected0 = FALSE

[Ethernet]
bEthernetConnected = {tf(ethernet)}
nHostInterface = 0

[ROM]
szRom030FileName = {os.path.abspath(rom)}
szRom040FileName = {os.path.abspath(rom)}
szRomTurboFileName = {os.path.abspath(rom)}

[System]
nMachineType = {mtype}
bColor = FALSE
bTurbo = FALSE
nCpuLevel = {cpu}
nCpuFreq = 25
bRealtime = {tf(realtime)}
n_FPUType = {fpu}
nSCSI = {scsi}
nRTC = 0
bNBIC = {tf(nbic)}
bADB = FALSE
nDSPType = 2
bDSPMemoryExpansion = {tf(machine != "cube030")}

[Memory]
nMemoryBankSize0 = {banks[0]}
nMemoryBankSize1 = {banks[1]}
nMemoryBankSize2 = {banks[2]}
nMemoryBankSize3 = {banks[3]}
"""
    d = os.path.join(home, ".config", "previous")
    os.makedirs(d, exist_ok=True)
    with open(os.path.join(d, "previous.cfg"), "w") as f:
        f.write(text)


def result(disk):
    """Return the contents of /nstest/out.txt, or None if it is not done."""
    try:
        fs = nextufs.UFS(disk)
        out = fs.data(fs.lookup("/nstest/out.txt")).decode("latin-1")
    except (FileNotFoundError, SystemExit, OSError):
        return None
    return out if "== done" in out else None


def boot(previous, env, log, disk, timeout):
    """Run Previous until the result is on the disk or the time is over.
    Return the result, or None. Previous does not always stop on SIGTERM,
    so the script stops it with SIGKILL."""
    proc = subprocess.Popen([previous], env=env, stdout=log,
                            stderr=subprocess.STDOUT)
    out = None
    deadline = time.time() + timeout
    try:
        while time.time() < deadline and proc.poll() is None:
            time.sleep(5)
            out = result(disk)
            if out:
                break
    finally:
        if proc.poll() is None:
            proc.kill()
            proc.wait()
    return out


def pending(disk):
    """Return True if the tests did not start yet (/nstest/run.sh is still
    there). Then the disk is as the script left it, and a new boot can
    run the tests."""
    try:
        fs = nextufs.UFS(disk)
        return "run.sh" in fs.readdir(fs.lookup("/nstest"))
    except (FileNotFoundError, SystemExit, OSError):
        return False


def main():
    """Prepare the disk, run Previous and report the result."""
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("disk")
    ap.add_argument("rom")
    ap.add_argument("programs", nargs="+")
    ap.add_argument("--machine", choices=sorted(MACHINES), default="cube040")
    ap.add_argument("--previous",
                    default=os.environ.get("PREVIOUS", "previous"))
    ap.add_argument("--timeout", type=int, default=420)
    ap.add_argument("--attempts", type=int, default=4)
    ap.add_argument("--network", action="store_true")
    ap.add_argument("--realtime", action="store_true")
    ap.add_argument("--display", action="store_true")
    a = ap.parse_args()

    prepare(a.disk, a.programs, not a.network)
    home = tempfile.mkdtemp(prefix="previous-test-")
    config(home, a.disk, a.rom, a.machine, a.network, a.realtime)
    env = dict(os.environ, HOME=home, SDL_AUDIODRIVER="dummy")
    if not a.display:
        env["SDL_VIDEODRIVER"] = "dummy"
    out = None
    for attempt in range(1, a.attempts + 1):
        log = open(os.path.join(home, "previous.log"), "w")
        out = boot(a.previous, env, log, a.disk, a.timeout)
        log.close()
        if out is not None or not pending(a.disk):
            break
        print(f"attempt {attempt}: the system did not start the tests in "
              f"{a.timeout} s; starting Previous again", file=sys.stderr)
    if out is None:
        print(f"no result after {a.attempts} attempts; Previous log: "
              f"{os.path.join(home, 'previous.log')}")
        return 2
    shutil.rmtree(home, ignore_errors=True)
    sys.stdout.write(out)
    statuses = [l for l in out.splitlines() if l.startswith("exit status")]
    ok = len(statuses) == len(a.programs) and all(
        l == "exit status 0" for l in statuses)
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
