# waveshare-can-bridge

SocketCAN bridge for Waveshare 2-CH-CAN-TO-ETH.

## Core Library

The project builds a static library `libwsbridge.a` that contains:

- `WsProtocol`
- `TcpClient`
- `CanFrame`
- `Logger`

Later, a small program `wsbridge` is built on top of this library.

Benefits of this approach:

- Easier unit testing.
- Easier project extension.
- Future Python bindings become straightforward.
- More modular and maintainable codebase.

## Architecture First

The project starts from data contracts and module interfaces, not from application logic.

- Core frame model: `include/wsbridge/can_frame.hpp`
- Architecture document: `docs/architecture.md`
- Config contract: `include/wsbridge/bridge_config.hpp`
- YAML parser skeleton: `include/wsbridge/config_parser.hpp`
- Orchestration interfaces:
  - `include/wsbridge/channel_session.hpp`
  - `include/wsbridge/bridge_manager.hpp`

## Goals

- Two independent channels:
  - `can0` -> Waveshare `CAN1` (extended 29-bit traffic)
  - `can1` -> Waveshare `CAN2` (standard 11-bit CANopen traffic)
- Clear protocol boundary via `WsProtocol` codec library.
- Production-grade Linux service (reconnect, heartbeat, metrics, systemd).

## Planned Features

- TCP session with Waveshare heartbeat.
- Protocol encoder/decoder with unit tests.
- SocketCAN integration.
- YAML configuration.
- Journald logging.
- Runtime statistics (`rx_packets`, `tx_packets`, `rx_errors`, `reconnects`).

## Initial Backlog (Issues)

- #1 Create CMake project
- #2 TCP client
- #3 Protocol decoder
- #4 Protocol encoder
- #5 SocketCAN
- #6 Dual channel support
- #7 YAML config
- #8 systemd service
- #9 Unit tests
- #10 Debian package

## Milestone v0.1

- [ ] TCP connect
- [ ] decode frame
- [ ] encode frame
- [ ] receive frame
- [ ] send frame

## Build

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Dependency: `yaml-cpp` (used by `ConfigParser`).

## Run

```bash
./wsbridge --config config/example.yaml
```

CLI options:

- `--config <path>` load YAML configuration file
- `--help` show usage

## Linux Environment

Setup checklist for Linux build/runtime:

- `docs/linux-setup.md`

## Repository Layout

```text
waveshare-can-bridge/
├── CMakeLists.txt
├── README.md
├── LICENSE
├── cmake/
├── config/
├── docs/
├── include/wsbridge/
├── src/
├── tests/
├── examples/
├── scripts/
└── systemd/
```
