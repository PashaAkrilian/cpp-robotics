#include "link/udp_link.hpp"

#include <arpa/inet.h>
#include <netinet/in.h>
#include <poll.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cstddef>
#include <stdexcept>

namespace mav {

UdpSocket::UdpSocket(std::uint16_t local_port) {
    fd_ = ::socket(AF_INET, SOCK_DGRAM, 0);
    if (fd_ < 0) {
        throw std::runtime_error("socket gagal");
    }

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(local_port);

    if (::bind(fd_, reinterpret_cast<sockaddr*>(&addr), sizeof addr) < 0) {
        ::close(fd_);
        throw std::runtime_error("bind gagal");
    }
}

UdpSocket::~UdpSocket() {
    if (fd_ >= 0) {
        ::close(fd_);
    }
}

void UdpSocket::send_to(const std::vector<std::uint8_t>& data,
                        const std::string& host,
                        std::uint16_t port) {
    sockaddr_in dst{};
    dst.sin_family = AF_INET;
    dst.sin_port = htons(port);
    if (::inet_pton(AF_INET, host.c_str(), &dst.sin_addr) != 1) {
        throw std::invalid_argument("alamat tidak valid: " + host);
    }

    const ssize_t n = ::sendto(fd_, data.data(), data.size(), 0,
                               reinterpret_cast<sockaddr*>(&dst), sizeof dst);
    if (n < 0) {
        throw std::runtime_error("sendto gagal");
    }
}

std::vector<std::uint8_t> UdpSocket::receive(int timeout_ms) {
    pollfd pfd{fd_, POLLIN, 0};
    const int rc = ::poll(&pfd, 1, timeout_ms);
    if (rc <= 0) {
        return {};
    }

    std::vector<std::uint8_t> buf(2048);
    const ssize_t n = ::recv(fd_, buf.data(), buf.size(), 0);
    if (n <= 0) {
        return {};
    }
    buf.resize(static_cast<std::size_t>(n));
    return buf;
}

}  // namespace mav
