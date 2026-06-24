#include "wsbridge/ws_protocol.hpp"

#include <array>
#include <cassert>

int main()
{
    wsbridge::WsProtocol protocol {};
    wsbridge::CanFrame frame {};

    const std::array<std::uint8_t, 0> empty {};
    const wsbridge::DecodeResult decoded = protocol.decode(empty, frame);
    assert(decoded.ok == false);
    assert(decoded.error == wsbridge::ProtocolError::InvalidLength);
    return 0;
}
