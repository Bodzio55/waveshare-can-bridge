#!/usr/bin/env bash
set -euo pipefail

if [[ "${1:-}" == "" ]]; then
  echo "Usage: $0 <interface> [candump options...]"
  echo "Example: $0 vcan0"
  exit 1
fi

iface="$1"
shift || true

echo "Starting candump on ${iface}..."
exec candump "${iface}" "$@"
