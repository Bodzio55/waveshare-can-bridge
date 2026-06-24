#pragma once

#include "wsbridge/can_frame.hpp"
#include "wsbridge/logger.hpp"
#include "wsbridge/tcp_client.hpp"
#include "wsbridge/ws_protocol.hpp"

#include <cstdint>
#include <span>
#include <string>

namespace wsbridge {

enum class ChannelSessionState : std::uint8_t {
    Stopped,
    Starting,
    Running,
    Error
};

struct ChannelSessionConfig {
    CanChannel channel {CanChannel::Channel1};
    std::string can_interface {"can0"};
    TcpEndpoint endpoint {};
    bool heartbeat_enabled {true};
};

class ChannelSession {
public:
    ChannelSession(
        ChannelSessionConfig config,
        WsProtocol& protocol,
        TcpClient& tcp_client,
        const Logger& logger
    );

    bool start();
    void stop();

    [[nodiscard]] ChannelSessionState state() const;
    [[nodiscard]] const ChannelSessionConfig& config() const;

    [[nodiscard]] bool handle_outbound_frame(const CanFrame& frame);
    [[nodiscard]] bool handle_inbound_payload(
        std::span<const std::uint8_t> payload,
        CanFrame& out_frame
    );

private:
    ChannelSessionConfig config_ {};
    WsProtocol& protocol_;
    TcpClient& tcp_client_;
    const Logger& logger_;
    ChannelSessionState state_ {ChannelSessionState::Stopped};
};

} // namespace wsbridge
