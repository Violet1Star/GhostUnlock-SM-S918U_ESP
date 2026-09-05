#!/bin/bash
# Sanity checks after a successful run.
# usage: verify_root.sh [serial]
set -u
SERIAL="${1:-}"
A="adb"
[ -n "$SERIAL" ] && A="adb -s $SERIAL"
D=/data/local/tmp
echo "--- daemon root ---"
$A shell "$D/cve-2026-43499-root -c 'id; getenforce'"
echo "--- kernelsu module ---"
$A shell 'grep kernelsu /proc/modules' || echo "(module not loaded — run --late-load)"
echo "--- su ---"
$A shell "su -c 'id; getenforce'" || true
