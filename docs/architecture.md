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

- Reconnect strategy and heartbeat scheduling will be added later in this module.

### `Logger` (observability)

Files:

- `include/wsbridge/logger.hpp`
- `src/logger.cpp`

Responsibilities:

- Uniform log interface for all modules.
- Timestamped log events with explicit severity.
- Later integration target: journald sink.

## Data Flow

Outbound path:

`SocketCAN -> CanFrame -> WsProtocol::encode -> TcpClient::send_bytes`

Inbound path:

`TcpClient::receive_bytes -> WsProtocol::decode -> CanFrame -> SocketCAN`

## Channel Topology

- Linux `can0` <-> Waveshare `CAN1` <-> extended frame policy.
- Linux `can1` <-> Waveshare `CAN2` <-> standard frame policy.

Each channel should run as an independent execution path in later milestones.
