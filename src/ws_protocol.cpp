#include "wsbridge/ws_protocol.hpp"

namespace wsbridge {

DecodeResult WsProtocol::decode(std::span<const std::uint8_t> payload, CanFrame& out_frame) const
{
    if (payload.empty()) {
        return {.ok = false, .error = ProtocolError::InvalidLength};
    }

    out_frame = {};
    return {.ok = false, .error = ProtocolError::MalformedPacket};
}

EncodeResult WsProtocol::encode(const CanFrame& frame, std::vector<std::uint8_t>& out_payload) const
{
    out_payload.clear();
    if (!frame.is_valid()) {
        return {.ok = false, .error = ProtocolError::InvalidIdentifier};
    }

    if (!is_frame_accepted_on_channel(frame)) {
        return {.ok = false, .error = ProtocolError::UnsupportedFrameType};
    }

    return {.ok = false, .error = ProtocolError::MalformedPacket};
}

bool WsProtocol::is_frame_accepted_on_channel(const CanFrame& frame)
{
    const auto policy = default_policy_for_channel(frame.channel);
    if (!policy.has_value()) {
        return false;
    }

    return policy->allows(frame);
}

std::string_view WsProtocol::error_to_string(const ProtocolError error)
{
    switch (error) {
    case ProtocolError::None:
        return "none";
    case ProtocolError::InvalidLength:
        return "invalid_length";
    case ProtocolError::InvalidChannel:
        return "invalid_channel";
    case ProtocolError::InvalidIdentifier:
        return "invalid_identifier";
    case ProtocolError::InvalidDlc:
        return "invalid_dlc";
    case ProtocolError::UnsupportedFrameType:
        return "unsupported_frame_type";
    case ProtocolError::MalformedPacket:
        return "malformed_packet";
    default:
        return "unknown_error";
    }
}

} // namespace wsbridge
