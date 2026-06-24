#include "wsbridge/bridge_config.hpp"

#include <cassert>

int main()
{
    wsbridge::BridgeConfig valid {};
    const wsbridge::ConfigValidationResult valid_result =
        wsbridge::validate_bridge_config(valid);
    assert(valid_result.ok == true);
    assert(valid_result.error == wsbridge::ConfigError::None);

    wsbridge::BridgeConfig invalid_ip {};
    invalid_ip.device.ip.clear();
    const wsbridge::ConfigValidationResult invalid_ip_result =
        wsbridge::validate_bridge_config(invalid_ip);
    assert(invalid_ip_result.ok == false);
    assert(invalid_ip_result.error == wsbridge::ConfigError::EmptyDeviceIp);

    wsbridge::BridgeConfig invalid_port {};
    invalid_port.channel2.tcp_port = 0;
    const wsbridge::ConfigValidationResult invalid_port_result =
        wsbridge::validate_bridge_config(invalid_port);
    assert(invalid_port_result.ok == false);
    assert(invalid_port_result.error == wsbridge::ConfigError::ChannelTcpPortZero);

    const wsbridge::ChannelSessionConfig session =
        wsbridge::make_channel_session_config(valid.device, valid.channel1);
    assert(session.channel == wsbridge::CanChannel::Channel1);
    assert(session.can_interface == "can0");
    assert(session.endpoint.host == valid.device.ip);
    assert(session.endpoint.port == valid.channel1.tcp_port);

    return 0;
}
