#include "wsbridge/tcp_client.hpp"

#include <cerrno>
#include <cstddef>
#include <string>

#ifndef _WIN32
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>
#endif

namespace wsbridge {

#ifndef _WIN32
namespace {

void close_socket_fd(int& socket_fd)
{
    if (socket_fd >= 0) {
        ::close(socket_fd);
        socket_fd = -1;
    }
}

bool is_retryable_errno(const int error_code)
{
    return error_code == EINTR;
}

} // namespace
#endif

TcpClient::~TcpClient()
{
    disconnect();
}

bool TcpClient::connect(const TcpEndpoint& endpoint)
{
#ifdef _WIN32
    (void)endpoint;
    state_ = TcpState::Disconnected;
    return false;
#else
    disconnect();

    if (endpoint.host.empty() || endpoint.port == 0) {
        state_ = TcpState::Disconnected;
        return false;
    }

    state_ = TcpState::Connecting;
    endpoint_ = endpoint;

    struct addrinfo hints {};
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_protocol = IPPROTO_TCP;

    struct addrinfo* result = nullptr;
    const std::string port = std::to_string(endpoint.port);
    const int resolve_status = ::getaddrinfo(endpoint.host.c_str(), port.c_str(), &hints, &result);
    if (resolve_status != 0 || result == nullptr) {
        state_ = TcpState::Disconnected;
        return false;
    }

    bool connected = false;
    for (const struct addrinfo* it = result; it != nullptr; it = it->ai_next) {
        const int candidate_fd = ::socket(it->ai_family, it->ai_socktype, it->ai_protocol);
        if (candidate_fd < 0) {
            continue;
        }

        if (::connect(candidate_fd, it->ai_addr, static_cast<socklen_t>(it->ai_addrlen)) == 0) {
            socket_fd_ = candidate_fd;
            connected = true;
            break;
        }

        ::close(candidate_fd);
    }

    ::freeaddrinfo(result);

    if (!connected) {
        state_ = TcpState::Disconnected;
        return false;
    }

    state_ = TcpState::Connected;
    return true;
#endif
}

void TcpClient::disconnect()
{
#ifndef _WIN32
    close_socket_fd(socket_fd_);
#else
    socket_fd_ = -1;
#endif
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
#ifdef _WIN32
    (void)bytes;
    return false;
#else
    if (state_ != TcpState::Connected || socket_fd_ < 0) {
        return false;
    }

    std::size_t sent_total = 0;
    while (sent_total < bytes.size()) {
        const std::size_t remaining = bytes.size() - sent_total;
        const ssize_t sent_now = ::send(
            socket_fd_,
            reinterpret_cast<const char*>(bytes.data() + sent_total),
            remaining,
            0
        );

        if (sent_now < 0) {
            if (is_retryable_errno(errno)) {
                continue;
            }

            disconnect();
            return false;
        }

        if (sent_now == 0) {
            disconnect();
            return false;
        }

        sent_total += static_cast<std::size_t>(sent_now);
    }

    return true;
#endif
}

int TcpClient::receive_bytes(std::span<std::uint8_t> buffer)
{
#ifdef _WIN32
    (void)buffer;
    return -1;
#else
    if (state_ != TcpState::Connected || socket_fd_ < 0) {
        return -1;
    }

    if (buffer.empty()) {
        return 0;
    }

    while (true) {
        const ssize_t received = ::recv(
            socket_fd_,
            reinterpret_cast<char*>(buffer.data()),
            buffer.size(),
            0
        );

        if (received > 0) {
            return static_cast<int>(received);
        }

        if (received == 0) {
            disconnect();
            return 0;
        }

        if (is_retryable_errno(errno)) {
            continue;
        }

        disconnect();
        return -1;
    }
#endif
}

} // namespace wsbridge
