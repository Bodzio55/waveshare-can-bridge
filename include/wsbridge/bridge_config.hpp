#pragma once

#include "wsbridge/can_frame.hpp"
#include "wsbridge/channel_session.hpp"

#include <cstdint>
#include <string>
#include <string_view>

namespace wsbridge {

struct DeviceConfig {
    std::string ip {"192.168.1.10"};
    std::int32_t reconnect_attempts {3};
    bool heartbeat_enabled {true};
};

enum class ChannelFrameMode : std::uint8_t {
    StandardOnly,
    ExtendedOnly,
    Any
};

struct ChannelConfig {
    CanChannel channel {CanChannel::Channel1};
    std::string can_interface {"can0"};
    std::uint16_t tcp_port {8000};
    ChannelFrameMode frame_mode {ChannelFrameMode::Any};
    bool heartbeat_enabled {true};
};

struct BridgeConfig {
    DeviceConfig device {};
    ChannelConfig channel1 {
        .channel = CanChannel::Channel1,
        .can_interface = "can0",
        .tcp_port = 8000,
        .frame_mode = ChannelFrameMode::ExtendedOnly,
        .heartbeat_enabled = true,
    };
    ChannelConfig channel2 {
        .channel = CanChannel::Channel2,
        .can_interface = "can1",
        .tcp_port = 8001,
        .frame_mode = ChannelFrameMode::StandardOnly,
        .heartbeat_enabled = true,
    };
};

enum class ConfigError : std::uint8_t {
    None,
    EmptyDeviceIp,
    InvalidReconnectAttempts,
    DuplicateChannelAssignments,
    ChannelInterfaceEmpty,
    ChannelTcpPortZero
};

struct ConfigValidationResult {
    bool ok {false};
    ConfigError error {ConfigError::None};
};

[[nodiscard]] ConfigValidationResult validate_bridge_config(const BridgeConfig& config);
[[nodiscard]] ChannelSessionConfig make_channel_session_config(
    const DeviceConfig& device,
    const ChannelConfig& channel
);
[[nodiscard]] ChannelPolicy channel_policy_from_mode(ChannelFrameMode mode);
[[nodiscard]] std::string_view config_error_to_string(ConfigError error);

} // namespace wsbridge
