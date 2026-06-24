#!/usr/bin/env bash
set -euo pipefail

run_as_root() {
  if [[ "${EUID}" -eq 0 ]]; then
    "$@"
  else
    sudo "$@"
  fi
}

delete_if_exists() {
  local iface="$1"
  if ip link show "${iface}" >/dev/null 2>&1; then
    run_as_root ip link delete "${iface}" type vcan
    echo "Deleted ${iface}."
  else
    echo "${iface} does not exist."
  fi
}

delete_if_exists vcan0
delete_if_exists vcan1

echo "vcan teardown complete."
