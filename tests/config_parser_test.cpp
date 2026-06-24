#include "wsbridge/config_parser.hpp"

#include <cassert>
#include <string>

int main()
{
    wsbridge::BridgeConfig config {};

    const wsbridge::ConfigParseResult empty_result =
        wsbridge::parse_config_yaml("", config);
    assert(empty_result.ok == false);
    assert(empty_result.error == wsbridge::ConfigParseError::EmptyInput);

    const std::string mapped_yaml =
        "device:\n"
        "  ip: 192.168.1.50\n"
        "  reconnect: 7\n"
        "heartbeat: true\n"
        "channel1:\n"
        "  interface: can0\n"
        "  port: 9100\n"
        "  extended: true\n"
        "channel2:\n"
        "  interface: can1\n"
        "  port: 9200\n"
        "  standard: true\n";

    const wsbridge::ConfigParseResult mapped_result =
        wsbridge::parse_config_yaml(mapped_yaml, config);
    assert(mapped_result.ok == true);
    assert(mapped_result.error == wsbridge::ConfigParseError::None);
    assert(config.device.ip == "192.168.1.50");
    assert(config.device.reconnect_attempts == 7);
    assert(config.device.heartbeat_enabled == true);
    assert(config.channel1.can_interface == "can0");
    assert(config.channel1.tcp_port == 9100);
    assert(config.channel1.frame_mode == wsbridge::ChannelFrameMode::ExtendedOnly);
    assert(config.channel2.can_interface == "can1");
    assert(config.channel2.tcp_port == 9200);
    assert(config.channel2.frame_mode == wsbridge::ChannelFrameMode::StandardOnly);

    const std::string invalid_yaml =
        "device:\n"
        "  ip: 10.0.0.1\n"
        "channel1:\n"
        "  interface: can0\n"
        "  port: 0\n"
        "channel2:\n"
        "  interface: can1\n"
        "  port: 9002\n";
    const wsbridge::ConfigParseResult invalid_result =
        wsbridge::parse_config_yaml(invalid_yaml, config);
    assert(invalid_result.ok == false);
    assert(invalid_result.error == wsbridge::ConfigParseError::ValidationFailed);

    return 0;
}
