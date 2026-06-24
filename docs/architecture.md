# Architecture

## Design Principles

- Keep `libwsbridge.a` as the single core library.
- Use `CanFrame` as the canonical frame model between all modules.
- Isolate Waveshare wire format handling inside `WsProtocol`.
- Keep channels independent so a failure on one path does not stop the other.

## Module Boundaries

### `CanFrame` (domain model)

File: `include/wsbridge/can_frame.hpp`

Responsibilities:

- Represents one CAN frame independently from transport.
- Encodes frame metadata (`channel`, `id`, `id_type`, `dlc`, payload bytes).
- Provides validation and channel policy helpers.

Key rules:

- Channel 1 default policy: extended frames only (29-bit).
- Channel 2 default policy: standard frames only (11-bit).

### `WsProtocol` (codec)

Files:

- `include/wsbridge/ws_protocol.hpp`
- `src/ws_protocol.cpp`

Responsibilities:

- Decode Waveshare TCP payload into `CanFrame`.
- Encode `CanFrame` into Waveshare TCP payload.
- Validate frame/channel compatibility before transport.
- Return structured errors via `DecodeResult` / `EncodeResult`.

### `BridgeConfig` (configuration contract)

Files:

- `include/wsbridge/bridge_config.hpp`
- `src/bridge_config.cpp`

Responsibilities:

- Represent runtime configuration independently from YAML parser.
- Validate required fields before any channel startup.
- Map config objects into `ChannelSessionConfig` consumed by orchestration.

### `ConfigParser` (YAML adapter skeleton)

Files:

- `include/wsbridge/config_parser.hpp`
- `src/config_parser.cpp`

Responsibilities:

- Read YAML text or file input and produce `BridgeConfig`.
- Validate required top-level sections before mapping values.
- Keep YAML-specific parsing isolated from orchestration and transport code.

Current status:

- Implemented with `yaml-cpp` for value mapping into `BridgeConfig`.
- Parses and maps:
  - `device.ip`, `device.reconnect`, `device.heartbeat`
  - `channel1/2.interface`, `channel1/2.port` (or `tcp_port`)
  - `channel1/2.standard`, `channel1/2.extended`, `channel1/2.mode`
- Applies config validation after parsing.

### `TcpClient` (transport session)

Files:

- `include/wsbridge/tcp_client.hpp`
- `src/tcp_client.cpp`

Responsibilities:

- Maintain TCP endpoint (`host`, `port`) and connection state.
- Expose transport-neutral byte I/O:
  - `send_bytes(...)`
  - `receive_bytes(...)`

Notes:

- Implements blocking POSIX socket I/O (`connect`, `send_bytes`, `receive_bytes`, `disconnect`).
- Reconnect strategy and heartbeat scheduling will be added later in this module.

### `Logger` (observability)

Files:

- `include/wsbridge/logger.hpp`
- `src/logger.cpp`

Responsibilities:

- Uniform log interface for all modules.
- Timestamped log events with explicit severity.
- Later integration target: journald sink.

### `ChannelSession` (per-channel pipeline)

Files:

- `include/wsbridge/channel_session.hpp`
- `src/channel_session.cpp`

Responsibilities:

- Own one channel pipeline (`CAN1/can0` or `CAN2/can1`).
- Bind one `TcpClient` instance to one channel configuration.
- Convert outbound `CanFrame` using `WsProtocol::encode`.
- Convert inbound payload using `WsProtocol::decode`.
- Keep per-channel lifecycle (`Stopped`, `Starting`, `Running`, `Error`).

### `BridgeManager` (orchestration)

Files:

- `include/wsbridge/bridge_manager.hpp`
- `src/bridge_manager.cpp`

Responsibilities:

- Own channel sessions and their startup/shutdown order.
- Keep channels isolated so one channel failure does not crash the whole bridge.
- Provide a central lookup for channel sessions by `CanChannel`.

### `wsbridge` CLI (entrypoint)

File:

- `src/main.cpp`

Responsibilities:

- Parse command-line options (`--config`, `--help`).
- Load YAML config via `ConfigParser`.
- Print effective runtime configuration before bridge startup.

## Data Flow

Outbound path:

`SocketCAN -> CanFrame -> WsProtocol::encode -> TcpClient::send_bytes`

Inbound path:

`TcpClient::receive_bytes -> WsProtocol::decode -> CanFrame -> SocketCAN`

Control path:

`BridgeManager -> ChannelSession(1) + ChannelSession(2) -> TcpClient/WsProtocol`

## Channel Topology

- Linux `can0` <-> Waveshare `CAN1` <-> extended frame policy.
- Linux `can1` <-> Waveshare `CAN2` <-> standard frame policy.

Each channel should run as an independent execution path in later milestones.
