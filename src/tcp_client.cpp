#include "wsbridge/tcp_client.hpp"

namespace wsbridge {

bool TcpClient::connect(const TcpEndpoint& endpoint)
{
    endpoint_ = endpoint;
    state_ = TcpState::Connecting;

    // Placeholder for real socket connect logic.
    state_ = TcpState::Disconnected;
    return false;
}

void TcpClient::disconnect()
{
    state_ = TcpState::Disconnected;
}

TcpState TcpClient::state() const
{
    return state_;
}

const TcpEndpoint& TcpClient::endpoint() const
{
    return endpoint_;
}

bool TcpClient::send_bytes(std::span<const std::uint8_t> bytes)
{
    (void)bytes;
    return false;
}

int TcpClient::receive_bytes(std::span<std::uint8_t> buffer)
{
    (void)buffer;
    return -1;
}

} // namespace wsbridge
