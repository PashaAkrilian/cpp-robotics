
#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace mav {

class TcpClient {
public:
    // Terhubung ke host:port. Melempar std::runtime_error jika gagal.
    TcpClient(const std::string& host, std::uint16_t port);
    ~TcpClient();

    TcpClient(const TcpClient&) = delete;
    TcpClient& operator=(const TcpClient&) = delete;

    void send(const std::vector<std::uint8_t>& data);

    // Menunggu data sampai timeout_ms. Mengembalikan data kosong jika timeout.
    std::vector<std::uint8_t> receive(int timeout_ms);

private:
    int fd_ = -1;
};

}  // namespace mav
