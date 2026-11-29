#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace mav {

class UdpSocket {
public:
    // Membuka socket UDP dan mengikatnya ke port lokal. Port 0 berarti port acak.
    explicit UdpSocket(std::uint16_t local_port);
    ~UdpSocket();

    UdpSocket(const UdpSocket&) = delete;
    UdpSocket& operator=(const UdpSocket&) = delete;

    void send_to(const std::vector<std::uint8_t>& data, const std::string& host, std::uint16_t port);

    // Menunggu paket sampai timeout_ms. Mengembalikan data kosong jika timeout.
    std::vector<std::uint8_t> receive(int timeout_ms);

private:
    int fd_ = -1;
};

}  // namespace mav
