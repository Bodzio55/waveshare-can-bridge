#pragma once

#include <cstdint>
#include <span>
#include <string>

namespace wsbridge {

enum class TcpState : std::uint8_t {
    Disconnected,
    Connecting,
    Connected
};

struct TcpEndpoint {
    std::string host {};
    std::uint16_t port {0};
};

class TcpClient {
public:
    TcpClient() = default;
    ~TcpClient();

    TcpClient(const TcpClient&) = delete;
    TcpClient& operator=(const TcpClient&) = delete;
    TcpClient(TcpClient&&) = delete;
    TcpClient& operator=(TcpClient&&) = delete;

    bool connect(const TcpEndpoint& endpoint);
    void disconnect();

    [[nodiscard]] TcpState state() const;
    [[nodiscard]] const TcpEndpoint& endpoint() const;

    bool send_bytes(std::span<const std::uint8_t> bytes);
    int receive_bytes(std::span<std::uint8_t> buffer);

private:
    int socket_fd_ {-1};
    TcpState state_ {TcpState::Disconnected};
    TcpEndpoint endpoint_ {};
};

} // namespace wsbridge
