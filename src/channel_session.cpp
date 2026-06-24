#include "wsbridge/channel_session.hpp"

#include <utility>
#include <vector>

namespace wsbridge {

ChannelSession::ChannelSession(
    ChannelSessionConfig config,
    WsProtocol& protocol,
    TcpClient& tcp_client,
    const Logger& logger
)
    : config_(std::move(config))
    , protocol_(protocol)
    , tcp_client_(tcp_client)
    , logger_(logger)
{
}

bool ChannelSession::start()
{
    state_ = ChannelSessionState::Starting;
    if (!tcp_client_.connect(config_.endpoint)) {
        state_ = ChannelSessionState::Error;
        logger_.error("ChannelSession connect failed");
        return false;
    }

    state_ = ChannelSessionState::Running;
    logger_.info("ChannelSession started");
    return true;
}

void ChannelSession::stop()
{
    tcp_client_.disconnect();
    state_ = ChannelSessionState::Stopped;
    logger_.info("ChannelSession stopped");
}

ChannelSessionState ChannelSession::state() const
{
    return state_;
}

const ChannelSessionConfig& ChannelSession::config() const
{
    return config_;
}

bool ChannelSession::handle_outbound_frame(const CanFrame& frame)
{
    if (frame.channel != config_.channel) {
        logger_.warn("ChannelSession outbound frame on wrong channel");
        return false;
    }

    std::vector<std::uint8_t> payload {};
    const EncodeResult encoded = protocol_.encode(frame, payload);
    if (!encoded.ok) {
        logger_.warn(WsProtocol::error_to_string(encoded.error));
        return false;
    }

    return tcp_client_.send_bytes(payload);
}

bool ChannelSession::handle_inbound_payload(std::span<const std::uint8_t> payload, CanFrame& out_frame)
{
    const DecodeResult decoded = protocol_.decode(payload, out_frame);
    if (!decoded.ok) {
        logger_.warn(WsProtocol::error_to_string(decoded.error));
        return false;
    }

    if (out_frame.channel != config_.channel) {
        logger_.warn("ChannelSession inbound frame routed to wrong channel");
        return false;
    }

    return true;
}

} // namespace wsbridge
