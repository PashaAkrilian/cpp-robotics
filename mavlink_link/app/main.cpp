#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <string>
#include <thread>

#include "link/cmd_ack.hpp"
#include "link/mav_codec.hpp"
#include "link/tcp_link.hpp"
#include "link/udp_link.hpp"

namespace {

void usage() {
    std::fprintf(stderr,
                 "Pakai:\n"
                 "  link_demo send [port]   kirim HEARTBEAT ke 127.0.0.1:port (default 14550)\n"
                 "  link_demo recv [port]   terima dan cetak pesan di port (default 14550)\n"
                 "  link_demo cmd  [port]   kirim COMMAND_LONG ke SITL via TCP (default 5760)\n");
}

const char* name_of(std::uint32_t msgid) {
    switch (msgid) {
        case MAVLINK_MSG_ID_HEARTBEAT:
            return "HEARTBEAT";
        case MAVLINK_MSG_ID_SYS_STATUS:
            return "SYS_STATUS";
        case MAVLINK_MSG_ID_ATTITUDE:
            return "ATTITUDE";
        case MAVLINK_MSG_ID_GLOBAL_POSITION_INT:
            return "GLOBAL_POSITION_INT";
        case MAVLINK_MSG_ID_COMMAND_ACK:
            return "COMMAND_ACK";
        case MAVLINK_MSG_ID_AUTOPILOT_VERSION:
            return "AUTOPILOT_VERSION";
        default:
            return "lainnya";
    }
}

// Mengirim perintah ke autopilot dan menunggu COMMAND_ACK. Kode keluar: 0 diterima, 2 ditolak, 3 tidak ada ACK.
int run_cmd(std::uint16_t port) {
    mav::TcpClient link("127.0.0.1", port);

    // Kenalkan diri sebagai GCS dulu, lalu kirim perintah
    link.send(mav::encode_heartbeat(255, 190, MAV_TYPE_GCS, MAV_AUTOPILOT_INVALID));

    mav::CommandLong cmd{};
    cmd.target_system = 1;
    cmd.target_component = 1;
    cmd.command = static_cast<std::uint16_t>(MAV_CMD_REQUEST_AUTOPILOT_CAPABILITIES);
    cmd.params = {1.f, 0.f, 0.f, 0.f, 0.f, 0.f, 0.f};
    link.send(mav::encode_command_long(255, 190, cmd));
    std::printf("COMMAND_LONG terkirim (command=%u), menunggu COMMAND_ACK...\n",
                static_cast<unsigned>(cmd.command));

    mav::StreamParser parser;
    std::size_t total_bytes = 0;
    const auto deadline = std::chrono::steady_clock::now() + std::chrono::seconds(5);
    while (std::chrono::steady_clock::now() < deadline) {
        auto data = link.receive(200);
        total_bytes += data.size();
        for (std::uint8_t byte : data) {
            auto msg = parser.feed(byte);
            if (!msg) continue;
            std::printf("  diterima msgid=%3u %-20s sysid=%u compid=%u seq=%u\n", msg->msgid,
                        name_of(msg->msgid), msg->sysid, msg->compid, msg->seq);
            if (msg->msgid != MAVLINK_MSG_ID_COMMAND_ACK) continue;

            mavlink_command_ack_t ack{};
            mavlink_msg_command_ack_decode(&*msg, &ack);
            std::printf("COMMAND_ACK: command=%u result=%u (%s)\n",
                        static_cast<unsigned>(ack.command), static_cast<unsigned>(ack.result),
                        mav::result_name(ack.result));
            if (auto code = mav::ack_exit_code(*msg, cmd)) return *code;
        }
    }

    std::printf("Tidak ada COMMAND_ACK final dalam 5 detik (%zu byte diterima)\n", total_bytes);
    if (total_bytes == 0) {
        std::printf(
            "Tidak ada data sama sekali. Port %u mungkin sudah dipakai klien lain "
            "(mis. MAVProxy di 5760). Coba: link_demo cmd 5762\n",
            static_cast<unsigned>(port));
    }
    return 3;
}

}  // namespace

int main(int argc, char** argv) {
    if (argc < 2) {
        usage();
        return 1;
    }

    const std::string mode = argv[1];
    const std::uint16_t arg_port =
        (argc > 2) ? static_cast<std::uint16_t>(std::atoi(argv[2])) : 0;

    if (mode == "cmd") {
        try {
            return run_cmd(arg_port != 0 ? arg_port : 5760);
        } catch (const std::exception& e) {
            std::fprintf(stderr, "Error: %s\n", e.what());
            return 1;
        }
    }

    const std::uint16_t port = (arg_port != 0) ? arg_port : 14550;

    if (mode == "send") {
        mav::UdpSocket sock(0);
        for (int i = 0; i < 5; ++i) {
            auto frame = mav::encode_heartbeat(1, 1, MAV_TYPE_QUADROTOR, MAV_AUTOPILOT_ARDUPILOTMEGA);
            sock.send_to(frame, "127.0.0.1", port);
            std::printf("HEARTBEAT terkirim ke 127.0.0.1:%u\n", port);
            std::this_thread::sleep_for(std::chrono::seconds(1));
        }
        return 0;
    }

    if (mode == "recv") {
        mav::UdpSocket sock(port);
        mav::StreamParser parser;
        std::printf("Menunggu di port %u (Ctrl+C untuk berhenti)\n", port);

        while (true) {
            auto data = sock.receive(1000);
            for (std::uint8_t byte : data) {
                auto msg = parser.feed(byte);
                if (!msg) continue;
                std::printf("msgid=%3u %-20s sysid=%u compid=%u\n",
                            msg->msgid, name_of(msg->msgid), msg->sysid, msg->compid);
            }
        }
    }

    usage();
    return 1;
}
