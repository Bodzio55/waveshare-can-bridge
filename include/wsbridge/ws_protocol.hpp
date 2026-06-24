#pragma once

#include "wsbridge/can_frame.hpp"

#include <cstddef>
#include <cstdint>
#include <span>
#include <string_view>
#include <vector>

namespace wsbridge {

enum class ProtocolError {
    None,
    InvalidLength,
    InvalidChannel,
    InvalidIdentifier,
    InvalidDlc,
    UnsupportedFrameType,
    MalformedPacket
};

struct DecodeResult {
    bool ok {false};
    ProtocolError error {ProtocolError::None};
};

struct EncodeResult {
    bool ok {false};
    ProtocolError error {ProtocolError::None};
};

class WsProtocol {
public:
    [[nodiscard]] DecodeResult decode(
        std::span<const std::uint8_t> payload,
        CanFrame& out_frame
    ) const;

    [[nodiscard]] EncodeResult encode(
        const CanFrame& frame,
        std::vector<std::uint8_t>& out_payload
    ) const;

    [[nodiscard]] static bool is_frame_accepted_on_channel(const CanFrame& frame);
    [[nodiscard]] static std::string_view error_to_string(ProtocolError error);
};

} // namespace wsbridge
