#pragma once

#include <optional>

#include "link/mav_codec.hpp"

namespace mav {

// Nama MAV_RESULT untuk log.
inline const char* result_name(std::uint8_t result) {
    switch (result) {
        case MAV_RESULT_ACCEPTED: return "ACCEPTED";
        case MAV_RESULT_TEMPORARILY_REJECTED: return "TEMPORARILY_REJECTED";
        case MAV_RESULT_DENIED: return "DENIED";
        case MAV_RESULT_UNSUPPORTED: return "UNSUPPORTED";
        case MAV_RESULT_FAILED: return "FAILED";
        case MAV_RESULT_IN_PROGRESS: return "IN_PROGRESS";
        case MAV_RESULT_CANCELLED: return "CANCELLED";
        default: return "TIDAK_DIKENAL";
    }
}

// Kode keluar mode cmd untuk satu pesan: 0 diterima, 2 ditolak,
// std::nullopt jika pesan ini bukan jawaban final untuk cmd (terus menunggu).
inline std::optional<int> ack_exit_code(const mavlink_message_t& msg, const CommandLong& cmd) {
    if (msg.msgid != MAVLINK_MSG_ID_COMMAND_ACK || msg.sysid != cmd.target_system) {
        return std::nullopt;
    }
    mavlink_command_ack_t ack{};
    mavlink_msg_command_ack_decode(&msg, &ack);
    if (ack.command != cmd.command || ack.result == MAV_RESULT_IN_PROGRESS) {
        return std::nullopt;
    }
    return ack.result == MAV_RESULT_ACCEPTED ? 0 : 2;
}

}  // namespace mav
