# GitHub Issues Batch

Copy and paste one section at a time into GitHub issue creation.

---

## 1) Implement SocketCAN adapter with read/write API

**Labels:** `priority:P0`, `size:M`, `milestone:M1`

### Goal
Add Linux SocketCAN read/write adapter used by channel sessions.

### Scope
- Add SocketCAN abstraction in `include/wsbridge/` and `src/`.
- Implement open/bind/read/write/close for one CAN interface.
- Map CAN frames to/from `CanFrame`.
- Add error reporting hooks through `Logger`.

### Definition of Done
- Adapter can send and receive frames on `vcan0` in local tests.
- Unit tests cover frame conversion and error paths.

---

## 2) Add vcan0/vcan1 smoke-test workflow

**Labels:** `priority:P0`, `size:S`, `milestone:M1`

### Goal
Make local integration testing repeatable for all contributors.

### Scope
- Keep `scripts/vcan-up.sh`, `scripts/vcan-down.sh`, `scripts/can-dump.sh`, `scripts/can-send.sh` as standard tooling.
- Add test instructions in docs for two-channel test loop.
- Add one-command task for quick smoke verification.

### Definition of Done
- New developer can create `vcan0` and `vcan1` and exchange sample frames in under 5 minutes.

---

## 3) Complete Waveshare TCP protocol codec and validation

**Labels:** `priority:P0`, `size:L`, `milestone:M2`

### Goal
Finalize protocol encode/decode for production payload handling.

### Scope
- Implement full frame parsing and serialization according to device protocol.
- Validate channel/frame policy (standard vs extended).
- Improve structured error taxonomy for decode/encode failures.
- Add golden-vector tests for valid and invalid payloads.

### Definition of Done
- Codec passes deterministic tests for nominal, malformed, and truncated payloads.
- Round-trip encode/decode works for representative frame sets.

### Notes
- Capture packet samples early to reduce protocol ambiguity risk.

---

## 4) Connect SocketCAN pipelines with TCP transport in ChannelSession

**Labels:** `priority:P0`, `size:L`, `milestone:M2`

### Goal
Connect CAN interface data path with `TcpClient` path inside sessions.

### Scope
- Implement outbound path: `SocketCAN -> WsProtocol::encode -> TcpClient::send_bytes`.
- Implement inbound path: `TcpClient::receive_bytes -> WsProtocol::decode -> SocketCAN`.
- Define behavior on partial I/O and transient transport errors.

### Definition of Done
- Bidirectional forwarding works in integration tests with `vcan` and synthetic TCP peer.

---

## 5) Finalize dual-channel BridgeManager runtime flow

**Labels:** `priority:P0`, `size:M`, `milestone:M3`

### Goal
Run both channels concurrently with fault isolation.

### Scope
- Add runtime loop/orchestration around both channel sessions.
- Ensure one channel failure does not fully terminate the other path.
- Add clear startup/shutdown lifecycle transitions.

### Definition of Done
- Channel 1 and Channel 2 can run independently and recover independently.

---

## 6) Add heartbeat scheduler and reconnect backoff

**Labels:** `priority:P0`, `size:M`, `milestone:M3`

### Goal
Harden runtime connectivity against device/network interruptions.

### Scope
- Implement heartbeat send/check logic.
- Add timeout detection and reconnect with backoff.
- Track reconnect and error counters for observability.

### Definition of Done
- Bridge recovers automatically after link interruption in integration test.

### Notes
- Prioritize reconnect test harness for unstable-network scenarios.

---

## 7) Add CANopen policy and routing on Channel 2

**Labels:** `priority:P1`, `size:M`, `milestone:M3`

### Goal
Enforce Channel 2 policy for CANopen traffic.

### Scope
- Enforce standard 11-bit frame policy on Channel 2.
- Add channel-specific validation and routing checks.
- Add targeted tests for CANopen-like traffic patterns.

### Definition of Done
- Channel 2 rejects non-compliant frames and passes CANopen traffic tests.

---

## 8) Integrate systemd service and journald-oriented logging

**Labels:** `priority:P1`, `size:M`, `milestone:M4`

### Goal
Make deployment and operations production-ready.

### Scope
- Add service unit file and restart policy.
- Add graceful shutdown behavior on service stop.
- Improve runtime log structure and operational messages.

### Definition of Done
- Service can be installed, started, restarted, and monitored via `systemctl` and `journalctl`.

---

## 9) Run hardware validation on Waveshare 2-CH-CAN-TO-ETH

**Labels:** `priority:P0`, `size:L`, `milestone:M4`

### Goal
Prove behavior on target device and real CAN buses.

### Scope
- Execute end-to-end test matrix on physical setup.
- Validate throughput, error handling, reconnect, and long-run stability.
- Document known issues and operational limits.

### Definition of Done
- Acceptance checklist completed and signed off for production rollout.

### Notes
- Hardware availability is a schedule risk; parallelize software verification on `vcan`.
