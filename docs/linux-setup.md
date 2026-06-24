# Linux Setup Checklist

This project should be built and tested on Linux, because runtime dependencies (`SocketCAN`, `systemd`, POSIX sockets) are Linux-native.

## 1) Install Required Packages (Ubuntu/Debian)

```bash
sudo apt update
sudo apt install -y \
  build-essential \
  cmake \
  ninja-build \
  git \
  pkg-config \
  libyaml-cpp-dev \
  can-utils \
  clang-format \
  clang-tidy
```

Optional tools:

```bash
sudo apt install -y gdb valgrind
```

## 2) Clone Repository

```bash
git clone <YOUR_GITHUB_REPO_URL> waveshare-can-bridge
cd waveshare-can-bridge
```

## 3) Configure and Build

```bash
cmake -S . -B build -G Ninja
cmake --build build
```

## 4) Run Tests

```bash
ctest --test-dir build --output-on-failure
```

## 5) Validate YAML Config Parsing

Use the prepared config file:

```bash
./build/wsbridge --config config/example.yaml
```

You should see parsed config values printed by the CLI.

## 6) Prepare Virtual CAN Interfaces (vcan)

Useful before real hardware integration.

```bash
sudo modprobe vcan
sudo ip link add dev vcan0 type vcan
sudo ip link add dev vcan1 type vcan
sudo ip link set up vcan0
sudo ip link set up vcan1
```

Quick check:

```bash
ip -details link show vcan0
ip -details link show vcan1
```

## 7) Basic CAN Tool Smoke Test

Terminal A:

```bash
candump vcan0
```

Terminal B:

```bash
cansend vcan0 123#1122334455667788
```

If `candump` displays frames, Linux CAN tooling is ready.

## 8) Waveshare Device Network Sanity Check

Make sure the device is reachable:

```bash
ping -c 3 <WAVESHARE_IP>
```

Optionally verify TCP port access:

```bash
nc -vz <WAVESHARE_IP> <PORT>
```

## 9) Recommended Daily Workflow

1. Edit code (Windows or Linux editor is fine).
2. Build and test on Linux.
3. Run `wsbridge --config ...` on Linux.
4. Validate CAN behavior with `candump`/`cansend`.

## 10) Next Integration Milestones

- Add SocketCAN adapter (`can0`, `can1`) to `ChannelSession`.
- Implement Waveshare frame codec (`WsProtocol`) with real wire format.
- Add reconnect/backoff and heartbeat scheduler.
- Add `systemd` service unit and journald-oriented runtime logs.
