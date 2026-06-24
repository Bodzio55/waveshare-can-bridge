# Implementation Roadmap

This roadmap converts the next development phases into issue-ready tasks with clear scope, priority, and definition of done.

## Milestone M1 - Linux CAN I/O Foundation

### M1.1 Implement SocketCAN adapter

- Priority: P0
- Size: M
- Goal: add Linux SocketCAN read/write adapter used by channel sessions.
- Suggested issue title: `Implement SocketCAN adapter with read/write API`
- Scope:
  - Add SocketCAN abstraction in `include/wsbridge/` and `src/`.
  - Implement open/bind/read/write/close for one CAN interface.
  - Map CAN frames to/from `CanFrame`.
  - Add error reporting hooks through `Logger`.
- Done criteria:
  - Adapter can send and receive frames on `vcan0` in local tests.
  - Unit tests cover frame conversion and error paths.

### M1.2 Add virtual CAN test workflow

- Priority: P0
- Size: S
- Goal: make local integration testing repeatable for all contributors.
- Suggested issue title: `Add vcan0/vcan1 smoke-test workflow`
- Scope:
  - Keep `scripts/vcan-up.sh`, `scripts/vcan-down.sh`, `scripts/can-dump.sh`, `scripts/can-send.sh` as standard tooling.
  - Add test instructions in docs for two-channel test loop.
  - Add one command task for quick smoke verification.
- Done criteria:
  - New developer can create `vcan0` and `vcan1` and exchange sample frames in under 5 minutes.

## Milestone M2 - Protocol and Transport Coupling

### M2.1 Implement complete Waveshare Ethernet codec

- Priority: P0
- Size: L
- Goal: finalize protocol encode/decode for production payload handling.
- Suggested issue title: `Complete Waveshare TCP protocol codec and validation`
- Scope:
  - Implement full frame parsing and serialization according to device protocol.
  - Validate channel/frame policy (standard vs extended).
  - Improve structured error taxonomy for decode/encode failures.
  - Add golden-vector tests for valid and invalid payloads.
- Done criteria:
  - Codec passes deterministic tests for nominal, malformed, and truncated payloads.
  - Round-trip encode/decode works for representative frame sets.

### M2.2 Wire SocketCAN with TCP transport

- Priority: P0
- Size: L
- Goal: connect CAN interface data path with `TcpClient` path inside sessions.
- Suggested issue title: `Connect SocketCAN pipelines with TCP transport in ChannelSession`
- Scope:
  - Implement outbound path: `SocketCAN -> WsProtocol::encode -> TcpClient::send_bytes`.
  - Implement inbound path: `TcpClient::receive_bytes -> WsProtocol::decode -> SocketCAN`.
  - Define behavior on partial I/O and transient transport errors.
- Done criteria:
  - Bidirectional forwarding works in integration tests with `vcan` and synthetic TCP peer.

## Milestone M3 - Full Bridge Runtime

### M3.1 Complete dual-channel bridge orchestration

- Priority: P0
- Size: M
- Goal: run both channels concurrently with fault isolation.
- Suggested issue title: `Finalize dual-channel BridgeManager runtime flow`
- Scope:
  - Add runtime loop/orchestration around both channel sessions.
  - Ensure one channel failure does not fully terminate the other path.
  - Add clear startup/shutdown lifecycle transitions.
- Done criteria:
  - Channel 1 and Channel 2 can run independently and recover independently.

### M3.2 Add heartbeat and automatic reconnection

- Priority: P0
- Size: M
- Goal: harden runtime connectivity against device/network interruptions.
- Suggested issue title: `Add heartbeat scheduler and reconnect backoff`
- Scope:
  - Implement heartbeat send/check logic.
  - Add timeout detection and reconnect with backoff.
  - Track reconnect and error counters for observability.
- Done criteria:
  - Bridge recovers automatically after link interruption in integration test.

### M3.3 Integrate CANopen behavior on Channel 2

- Priority: P1
- Size: M
- Goal: enforce Channel 2 policy for CANopen traffic.
- Suggested issue title: `Add CANopen policy and routing on Channel 2`
- Scope:
  - Enforce standard 11-bit frame policy on Channel 2.
  - Add channel-specific validation and routing checks.
  - Add targeted tests for CANopen-like traffic patterns.
- Done criteria:
  - Channel 2 rejects non-compliant frames and passes CANopen traffic tests.

## Milestone M4 - Production Readiness and Hardware Validation

### M4.1 Add systemd integration and production logging

- Priority: P1
- Size: M
- Goal: make deployment and operations production-ready.
- Suggested issue title: `Integrate systemd service and journald-oriented logging`
- Scope:
  - Add service unit file and restart policy.
  - Add graceful shutdown behavior on service stop.
  - Improve runtime log structure and operational messages.
- Done criteria:
  - Service can be installed, started, restarted, and monitored via `systemctl` and `journalctl`.

### M4.2 Validate with physical Waveshare hardware

- Priority: P0
- Size: L
- Goal: prove behavior on target device and real CAN buses.
- Suggested issue title: `Run hardware validation on Waveshare 2-CH-CAN-TO-ETH`
- Scope:
  - Execute end-to-end test matrix on physical setup.
  - Validate throughput, error handling, reconnect, and long-run stability.
  - Document known issues and operational limits.
- Done criteria:
  - Acceptance checklist completed and signed off for production rollout.

## Suggested Implementation Order

1. M1.1 -> M1.2
2. M2.1 -> M2.2
3. M3.1 -> M3.2 -> M3.3
4. M4.1 -> M4.2

## Dependencies and Risks

- Waveshare protocol ambiguities can block M2.1; capture packet samples early.
- Runtime behavior under unstable networks can delay M3.2; prioritize reconnect test harness.
- Physical hardware access can delay M4.2; parallelize software verification on `vcan`.
