#pragma once

#include "wsbridge/bridge_config.hpp"

#include <string>
#include <string_view>

namespace wsbridge {

enum class ConfigParseError {
    None,
    IoError,
    EmptyInput,
    MissingRequiredSection,
    InvalidFormat,
    ValidationFailed
};

struct ConfigParseResult {
    bool ok {false};
    ConfigParseError error {ConfigParseError::None};
    std::string message {};
};

[[nodiscard]] ConfigParseResult parse_config_yaml(
    std::string_view yaml_text,
    BridgeConfig& out_config
);

[[nodiscard]] ConfigParseResult parse_config_file(
    const std::string& path,
    BridgeConfig& out_config
);

[[nodiscard]] std::string_view config_parse_error_to_string(ConfigParseError error);

} // namespace wsbridge
