#pragma once

#include "wsbridge/bridge_config.hpp"
#include "wsbridge/channel_session.hpp"
#include "wsbridge/logger.hpp"
#include "wsbridge/tcp_client.hpp"
#include "wsbridge/ws_protocol.hpp"

namespace wsbridge {

class BridgeManager {
public:
BridgeManager(BridgeConfig config,
    WsProtocol& protocol,
    const Logger& logger);

    bool start();
    void stop();

    [[nodiscard]] ChannelSession* session(CanChannel channel);
    [[nodiscard]] const ChannelSession* session(CanChannel channel) const;

private:
    BridgeConfig config_ {};
    WsProtocol& protocol_;
    const Logger& logger_;
    TcpClient tcp_client_channel1_ {};
    TcpClient tcp_client_channel2_ {};
    ChannelSession channel1_;
    ChannelSession channel2_;
};

} // namespace wsbridge
