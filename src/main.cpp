#include "wsbridge/bridge_config.hpp"
#include "wsbridge/bridge_manager.hpp"
#include "wsbridge/config_parser.hpp"
#include "wsbridge/logger.hpp"
#include "wsbridge/ws_protocol.hpp"

#include <iostream>
#include <optional>
#include <string>

namespace {

std::string to_string(const wsbridge::ChannelFrameMode mode)
{
    switch (mode) {
    case wsbridge::ChannelFrameMode::StandardOnly:
        return "standard_only";
    case wsbridge::ChannelFrameMode::ExtendedOnly:
        return "extended_only";
    case wsbridge::ChannelFrameMode::Any:
        return "any";
    default:
        return "unknown";
    }
}

std::string usage()
{
    return "Usage: wsbridge [--config <path>] [--help]";
}

} // namespace

int main(int argc, char** argv)
{
    const wsbridge::Logger logger {};
    logger.info("wsbridge bootstrap started");

    std::optional<std::string> config_path {};
    for (int index = 1; index < argc; ++index) {
        const std::string arg = argv[index];
        if (arg == "--help" || arg == "-h") {
            std::cout << usage() << '\n';
            return 0;
        }

        if (arg == "--config") {
            if (index + 1 >= argc) {
                logger.error("Missing value for --config option");
                std::cerr << usage() << '\n';
                return 1;
            }

            config_path = argv[++index];
            continue;
        }

        logger.error("Unknown argument: " + arg);
        std::cerr << usage() << '\n';
        return 1;
    }

    wsbridge::BridgeConfig config {};
    if (config_path.has_value()) {
        const wsbridge::ConfigParseResult parse_result =
            wsbridge::parse_config_file(*config_path, config);
        if (!parse_result.ok) {
            logger.error(
                "Configuration parse failed (" +
                std::string(wsbridge::config_parse_error_to_string(parse_result.error)) +
                "): " + parse_result.message
            );
            return 1;
        }

        logger.info("Configuration loaded from: " + *config_path);
    } else {
        logger.info("No config file provided, using built-in defaults");
    }

    std::cout << "Device IP: " << config.device.ip
              << ", reconnect: " << config.device.reconnect_attempts
              << ", heartbeat: " << (config.device.heartbeat_enabled ? "true" : "false") << '\n';
    std::cout << "Channel1: iface=" << config.channel1.can_interface
              << ", port=" << config.channel1.tcp_port
              << ", mode=" << to_string(config.channel1.frame_mode) << '\n';
    std::cout << "Channel2: iface=" << config.channel2.can_interface
              << ", port=" << config.channel2.tcp_port
              << ", mode=" << to_string(config.channel2.frame_mode) << '\n';

    wsbridge::WsProtocol protocol {};
    wsbridge::BridgeManager bridge_manager {config, protocol, logger};
    if (!bridge_manager.start()) {
        logger.error("BridgeManager failed to start");
        return 2;
    }

    logger.info("BridgeManager started; shutting down bootstrap run");
    bridge_manager.stop();

    return 0;
}
