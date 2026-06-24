#include "wsbridge/config_parser.hpp"

#include <fstream>
#include <iterator>

#include <yaml-cpp/yaml.h>

namespace wsbridge {

namespace {

[[nodiscard]] bool has_required_sections(const YAML::Node& root)
{
    return root["device"] && root["channel1"] && root["channel2"];
}

template <typename T>
void assign_if_present(const YAML::Node& parent, const char* key, T& value)
{
    const YAML::Node child = parent[key];
    if (child && child.IsScalar()) {
        value = child.as<T>();
    }
}

ChannelFrameMode parse_frame_mode(const YAML::Node& channel_node, const ChannelFrameMode fallback)
{
    const YAML::Node mode_node = channel_node["mode"];
    if (mode_node && mode_node.IsScalar()) {
        const std::string mode = mode_node.as<std::string>();
        if (mode == "standard" || mode == "standard_only") {
            return ChannelFrameMode::StandardOnly;
        }
        if (mode == "extended" || mode == "extended_only") {
            return ChannelFrameMode::ExtendedOnly;
        }
        if (mode == "any") {
            return ChannelFrameMode::Any;
        }
    }

    const YAML::Node standard_node = channel_node["standard"];
    if (standard_node && standard_node.IsScalar() && standard_node.as<bool>()) {
        return ChannelFrameMode::StandardOnly;
    }

    const YAML::Node extended_node = channel_node["extended"];
    if (extended_node && extended_node.IsScalar() && extended_node.as<bool>()) {
        return ChannelFrameMode::ExtendedOnly;
    }

    return fallback;
}

void map_channel_node(
    const YAML::Node& channel_node,
    const std::uint16_t fallback_port,
    ChannelConfig& channel_out
)
{
    const bool has_port = channel_node["port"] && channel_node["port"].IsScalar();
    const bool has_tcp_port = channel_node["tcp_port"] && channel_node["tcp_port"].IsScalar();

    assign_if_present(channel_node, "interface", channel_out.can_interface);
    assign_if_present(channel_node, "port", channel_out.tcp_port);
    assign_if_present(channel_node, "heartbeat", channel_out.heartbeat_enabled);

    if (!has_port) {
        assign_if_present(channel_node, "tcp_port", channel_out.tcp_port);
    }

    if (!has_port && !has_tcp_port && channel_out.tcp_port == 0) {
        channel_out.tcp_port = fallback_port;
    }

    channel_out.frame_mode = parse_frame_mode(channel_node, channel_out.frame_mode);
}

} // namespace

ConfigParseResult parse_config_yaml(std::string_view yaml_text, BridgeConfig& out_config)
{
    out_config = BridgeConfig {};

    if (yaml_text.find_first_not_of(" \t\r\n") == std::string_view::npos) {
        return {
            .ok = false,
            .error = ConfigParseError::EmptyInput,
            .message = "Configuration YAML is empty.",
        };
    }

    YAML::Node root {};
    try {
        root = YAML::Load(std::string(yaml_text));
    } catch (const YAML::ParserException& ex) {
        return {
            .ok = false,
            .error = ConfigParseError::InvalidFormat,
            .message = ex.what(),
        };
    }

    if (!has_required_sections(root)) {
        return {
            .ok = false,
            .error = ConfigParseError::MissingRequiredSection,
            .message = "Expected sections: device, channel1, channel2.",
        };
    }

    const YAML::Node device = root["device"];
    assign_if_present(device, "ip", out_config.device.ip);
    assign_if_present(device, "reconnect", out_config.device.reconnect_attempts);
    assign_if_present(device, "heartbeat", out_config.device.heartbeat_enabled);
    if (!device["heartbeat"]) {
        assign_if_present(root, "heartbeat", out_config.device.heartbeat_enabled);
    }

    map_channel_node(root["channel1"], 8000, out_config.channel1);
    map_channel_node(root["channel2"], 8001, out_config.channel2);

    const ConfigValidationResult validation = validate_bridge_config(out_config);
    if (!validation.ok) {
        return {
            .ok = false,
            .error = ConfigParseError::ValidationFailed,
            .message = std::string(config_error_to_string(validation.error)),
        };
    }

    return {
        .ok = true,
        .error = ConfigParseError::None,
        .message = "Configuration parsed successfully.",
    };
}

ConfigParseResult parse_config_file(const std::string& path, BridgeConfig& out_config)
{
    std::ifstream stream(path);
    if (!stream.is_open()) {
        return {
            .ok = false,
            .error = ConfigParseError::IoError,
            .message = "Cannot open config file: " + path,
        };
    }

    const std::string yaml_text(
        (std::istreambuf_iterator<char>(stream)),
        std::istreambuf_iterator<char>()
    );

    return parse_config_yaml(yaml_text, out_config);
}

std::string_view config_parse_error_to_string(const ConfigParseError error)
{
    switch (error) {
    case ConfigParseError::None:
        return "none";
    case ConfigParseError::IoError:
        return "io_error";
    case ConfigParseError::EmptyInput:
        return "empty_input";
    case ConfigParseError::MissingRequiredSection:
        return "missing_required_section";
    case ConfigParseError::InvalidFormat:
        return "invalid_format";
    case ConfigParseError::ValidationFailed:
        return "validation_failed";
    default:
        return "unknown_parse_error";
    }
}

} // namespace wsbridge
