# GhostUnlock — Samsung Galaxy S23 Ultra (SM-S918U1, dm3q)

Temporary, **bootloader-stays-locked** root for the US Galaxy S23 Ultra
(SM-S918U1, Snapdragon 8 Gen 2 / kalama) on stock Android 16 / One UI,
firmware `73.0.A.2.53`-generation build `S918U1UES8FZG1` (security patch
2026-07-05), kernel `5.15.189-android13-8-33413713-abS918U1UES8FZG1`.

Port of [GhostLock / CVE-2026-43499](https://github.com/BuSung-dev/Root-My-Galaxy-Payloads)
to the US Snapdragon S23 Ultra, hardware-verified end to end:

```
tracefs KASLR slide → controlled mm_struct slab → shaped SKB reclaim →
MCAST stack writer → fake ashmem fops → configfs ARW → pipe physical RW →
root usermode helper (uid=0, u:r:kernel:s0)
→ KernelSU late-load (su available, SELinux re-enforced)
```

US Snapdragon Samsungs have **no bootloader unlock path** — this exploit is
the only root route on this hardware, and it never needs one.

---

## What you get here

| Path | What |
|---|---|
| `prebuilt/cve-2026-43499-app.so` | exploit payload for the exact build (built from upstream Apache-2.0 source, includes a root-UMH publish-retry fix) |
| `prebuilt/cve-2026-43499-root` | root helper/runner + client (also carries the KernelSU late-load DEFEX-safe exec patch) |
| `target/target.h` | device offsets with per-value provenance comments |
| `target/p0_fingerprint.h` | P0/KASLR fingerprint table generated from the exact kernel image |
| `evidence/` | BTF-derived struct layouts + offset manifest |
| `patches/` | the three upstream deltas this port adds |
| `scripts/` | run / KernelSU late-load / verify scripts |

**No Samsung firmware is distributed here.** The offsets and fingerprint were
derived from the exact `S918U1UES8FZG1` boot image. Nothing KernelSU-licensed
(GPL) is shipped — the module is late-loaded at runtime from artifacts you
pull from the upstream repo.

## Requirements

- SM-S918U1 on build `S918U1UES8FZG1` (other builds need re-derived offsets —
  see `target/` provenance and the upstream porting docs).
- USB debugging (wireless adb works but is ~1 MB/s; USB is ~20 MB/s).
- Platform-tools.
- KernelSU manager APK + the matching `ksud`/module from
  [BuSung-dev/Root-My-Galaxy-Payloads `kernelsu/`](https://github.com/BuSung-dev/Root-My-Galaxy-Payloads)
  (same kernel build family `5.15.189-33413713`; all module imports verified
  present in this kernel).

## Quick start

```sh
# 1. push payload + helper (wait ~1 min after boot; success rate is best
#    close to a fresh boot)
adb push prebuilt/cve-2026-43499-app.so  /data/local/tmp/dm3q.so
adb push prebuilt/cve-2026-43499-root    /data/local/tmp/cve-2026-43499-root
adb shell chmod 755 /data/local/tmp/cve-2026-43499-root

# 2. run one attempt (the runner enforces one per boot after the writer fires)
adb shell "SLIDE_SOURCE=tracefs EXPLOIT_ATTEMPTS=1 \
  P0_ATTEMPT_TIMEOUT_SEC=115 EXPLOIT_ATTEMPT_TIMEOUT_SEC=600 \
  /data/local/tmp/cve-2026-43499-root --run-payload \
  /data/local/tmp/dm3q.so /data/local/tmp/cve-2026-43499-root \
  /data/local/tmp/dm3q-fzg1.log"

# 3. verify
adb shell "/data/local/tmp/cve-2026-43499-root -c 'id; getenforce'"
# uid=0(root) ... context=u:r:kernel:s0
# Permissive        ← exploit leaves SELinux permissive; KernelSU re-enforces
```

Success is **probabilistic** — the UMH worklist publish races real kernel
work items (this port adds an 8× retry with rollback that makes it land far
more often; upstream aborted after one attempt). Runs close to boot succeed
most often. If the log says
`stack writer ran; refusing retry on this boot` — **reboot and run again**.

## Getting `su` (KernelSU late-load, DEFEX-safe)

The Samsung DEFEX "Safeplace" kills `/data` binaries exec'd from `sh` — even
as root. The root helper's `--late-load` path handles this correctly by
bind-mounting `ksud` over `/system/bin/logcat` in a private mount namespace
and exec'ing it there (no DEFEX trigger). This port also patched the exec
args (`--allow-shell` instead of the manager-only `--ephemeral`) so the shell
domain gets `su`.

```sh
# stage ksud at the path the helper expects (see src/su_daemon.c KSU_LOADER_PATH)
adb push ksud-dm2q-S916BXXSAFZG1-kdp /data/local/tmp/ksud-s25u-kdp
adb shell chmod 755 /data/local/tmp/ksud-s25u-kdp

# while SELinux is still permissive, immediately:
adb shell /data/local/tmp/cve-2026-43499-root --late-load

adb shell "su -c 'id'"
# uid=0(root) ... context=u:r:ksu:s0     (KernelSU re-enforces SELinux)
```

**Do not** `setenforce` through the daemon socket and do not run `ksud`
directly from `sh` — the first flips SELinux enforcing and locks the daemon
socket (kernel-labeled socket, shell can't reconnect under enforcing), the
second triggers a DEFEX Safeplace kill that also re-enforces SELinux. If
SELinux got re-enabled before the late-load: reboot, re-exploit, then
late-load immediately.

Both root and KernelSU are **volatile per boot**. Re-run the exploit after
every reboot (fresh boots land on attempt 1 most often).

## What was changed vs upstream (patches/)

| Patch | Why |
|---|---|
| `0001-root-umh-publish-retry.patch` | the root-UMH worklist publish raced real `system_unbound_wq` items and aborted (`prepublish write failed counters=1/1/1`); now retries up to 8× with guarded rollback (port of the upstream PR #231 fix) |
| `0002-su-daemon-late-load-args.patch` | `--ephemeral` isn't supported by the shipped ksud builds; replaced with `--allow-shell` so `su` resolves for the shell domain |
| `0003-target-makefile-stanza.patch` | build stanza for the new target (MCAST stack writer) |

## Offset provenance (`target/`, `evidence/`)

Every value in `target/target.h` was derived from the **exact-build**
`S918U1UES8FZG1` kernel image — recovered kallsyms, BTF (`vmlinux.btf`),
disassembly. Key deltas vs the hardware-proven `dm2q-S916BXXSAFZG1` reference
(same kernel build family): `KMALLOC_CACHES`/`ANON_PIPE_BUF_OPS`/
`ASHMEM_FOPS` at +0x500, `SLIDE_NFULNL_LOGGER_NAME` at 0x1d5e353; text,
tracefs callers (`worker_thread+0x78`, `wait_for_vfork_done+0x44`),
`selinux_state` (enforcing @ +0), boot-id oracle offsets and all struct
layouts are identical. `MCAST_WAITER_OFF 0x78` disasm-verified. Full
provenance comments are in `target/target.h`; per-value provenance in
`evidence/target.manifest.json`.

## Warnings

- Kernel-memory-corruption exploit: offsets self-verify and fail closed, but
  a failed attempt after the stack-writer stage can leave stale PI state —
  one attempt per boot, reboot between attempts.
- Do not flash or modify partitions; nothing here needs an unlock and
  nothing here survives a reboot.
- The exploit leaves SELinux permissive until the KernelSU late-load
  re-enforces it — keep the restore/late-load window short.
- Only use on devices you own.

## Credits

- [BuSung-dev/Root-My-Galaxy-Payloads](https://github.com/BuSung-dev/Root-My-Galaxy-Payloads)
  — Apache-2.0; engine, runbook and the hardware-proven dm2q/dm3q reference
  profiles this port builds on.
- [NebuSec/CyberMeowfia](https://github.com/NebuSec/CyberMeowfia) — upstream
  CVE-2026-43499 research (Apache-2.0).
- [tiann/KernelSU](https://github.com/tiann/KernelSU) — late-load design;
  GPL module artifacts stay in the upstream repo.
- The XDA/Reddit community reporters of the dm2q/dm3q hardware evidence.

See `NOTICE` for the full attribution text.

## License

Apache-2.0 — same as every upstream project used here.
