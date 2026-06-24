#include "wsbridge/bridge_config.hpp"

namespace wsbridge {

ConfigValidationResult validate_bridge_config(const BridgeConfig& config)
{
    if (config.device.ip.empty()) {
        return {.ok = false, .error = ConfigError::EmptyDeviceIp};
    }

    if (config.device.reconnect_attempts < 0) {
        return {.ok = false, .error = ConfigError::InvalidReconnectAttempts};
    }

    if (config.channel1.channel == config.channel2.channel) {
        return {.ok = false, .error = ConfigError::DuplicateChannelAssignments};
    }

    if (config.channel1.can_interface.empty() || config.channel2.can_interface.empty()) {
        return {.ok = false, .error = ConfigError::ChannelInterfaceEmpty};
    }

    if (config.channel1.tcp_port == 0 || config.channel2.tcp_port == 0) {
        return {.ok = false, .error = ConfigError::ChannelTcpPortZero};
    }

    return {.ok = true, .error = ConfigError::None};
}

ChannelSessionConfig make_channel_session_config(const DeviceConfig& device, const ChannelConfig& channel)
{
    return {
        .channel = channel.channel,
        .can_interface = channel.can_interface,
        .endpoint = {
            .host = device.ip,
            .port = channel.tcp_port,
        },
        .heartbeat_enabled = device.heartbeat_enabled && channel.heartbeat_enabled,
    };
}

ChannelPolicy channel_policy_from_mode(const ChannelFrameMode mode)
{
    switch (mode) {
    case ChannelFrameMode::StandardOnly:
        return kStandardOnlyPolicy;
    case ChannelFrameMode::ExtendedOnly:
        return kExtendedOnlyPolicy;
    case ChannelFrameMode::Any:
        return {
            .allow_standard = true,
            .allow_extended = true,
        };
    default:
        return {
            .allow_standard = true,
            .allow_extended = true,
        };
    }
}

std::string_view config_error_to_string(const ConfigError error)
{
    switch (error) {
    case ConfigError::None:
        return "none";
    case ConfigError::EmptyDeviceIp:
        return "empty_device_ip";
    case ConfigError::InvalidReconnectAttempts:
        return "invalid_reconnect_attempts";
    case ConfigError::DuplicateChannelAssignments:
        return "duplicate_channel_assignments";
    case ConfigError::ChannelInterfaceEmpty:
        return "channel_interface_empty";
    case ConfigError::ChannelTcpPortZero:
        return "channel_tcp_port_zero";
    default:
        return "unknown_config_error";
    }
}

} // namespace wsbridge
