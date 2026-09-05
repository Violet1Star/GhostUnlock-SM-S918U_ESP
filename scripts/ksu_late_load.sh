#!/bin/bash
# KernelSU late-load handoff (DEFEX-safe path) for SM-S918U1.
# Requires: exploit already run this boot (root daemon alive, SELinux
# permissive), and a matching ksud binary from
# BuSung-dev/Root-My-Galaxy-Payloads kernelsu/ (5.15.189 / android13).
# usage: ksu_late_load.sh <ksud-file> [serial]
set -euo pipefail
KSUD_FILE="${1:?usage: $0 <ksud-file> [serial]}"
SERIAL="${2:-}"
A="adb"
[ -n "$SERIAL" ] && A="adb -s $SERIAL"
D=/data/local/tmp

$A push "$KSUD_FILE" $D/ksud-s25u-kdp >/dev/null
$A shell chmod 755 $D/ksud-s25u-kdp
$A shell "$D/cve-2026-43499-root -c 'cp $D/ksud-kdp $D/ksud-s25u-kdp; chmod 755 $D/ksud-s25u-kdp'" >/dev/null 2>&1 || true
$A shell "$D/cve-2026-43499-root --late-load"
$A shell "grep kernelsu /proc/modules && su -c id"
