#!/usr/bin/env bash
set -euo pipefail

if [[ "${1:-}" == "" || "${2:-}" == "" ]]; then
  echo "Usage: $0 <interface> <canid#data>"
  echo "Example: $0 vcan0 123#1122334455667788"
  exit 1
fi

iface="$1"
frame="$2"

echo "Sending frame on ${iface}: ${frame}"
cansend "${iface}" "${frame}"
