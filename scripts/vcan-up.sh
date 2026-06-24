#!/usr/bin/env bash
set -euo pipefail

run_as_root() {
  if [[ "${EUID}" -eq 0 ]]; then
    "$@"
  else
    sudo "$@"
  fi
}

create_vcan_if_missing() {
  local iface="$1"
  if ip link show "${iface}" >/dev/null 2>&1; then
    echo "${iface} already exists."
    return
  fi

  run_as_root ip link add dev "${iface}" type vcan
  echo "Created ${iface}."
}

set_vcan_up() {
  local iface="$1"
  run_as_root ip link set up "${iface}"
  echo "${iface} is up."
}

echo "Preparing vcan interfaces..."
run_as_root modprobe vcan

create_vcan_if_missing vcan0
create_vcan_if_missing vcan1

set_vcan_up vcan0
set_vcan_up vcan1

echo
ip -details link show vcan0
ip -details link show vcan1

echo
echo "vcan setup complete."
