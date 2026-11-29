#include "link/mav_codec.hpp"

namespace mav {

std::vector<std::uint8_t> encode_heartbeat(std::uint8_t system_id,
                                           std::uint8_t component_id,
                                           std::uint8_t type,
                                           std::uint8_t autopilot) {
    mavlink_message_t msg;
    mavlink_msg_heartbeat_pack(system_id, component_id, &msg,
                               type, autopilot,
                               0,                  // base_mode
                               0,                  // custom_mode
                               MAV_STATE_ACTIVE);  // system_status

    std::vector<std::uint8_t> buf(MAVLINK_MAX_PACKET_LEN);
    const std::uint16_t len = mavlink_msg_to_send_buffer(buf.data(), &msg);
    buf.resize(len);
    return buf;
}

std::vector<std::uint8_t> encode_command_long(std::uint8_t system_id,
                                              std::uint8_t component_id,
                                              const CommandLong& cmd) {
    mavlink_message_t msg;
    mavlink_msg_command_long_pack(system_id, component_id, &msg,
                                  cmd.target_system, cmd.target_component,
                                  cmd.command,
                                  0,  // confirmation
                                  cmd.params[0], cmd.params[1], cmd.params[2],
                                  cmd.params[3], cmd.params[4], cmd.params[5],
                                  cmd.params[6]);

    std::vector<std::uint8_t> buf(MAVLINK_MAX_PACKET_LEN);
    const std::uint16_t len = mavlink_msg_to_send_buffer(buf.data(), &msg);
    buf.resize(len);
    return buf;
}

std::optional<mavlink_message_t> decode_frame(const std::vector<std::uint8_t>& frame) {
    mavlink_message_t msg{};
    mavlink_status_t status{};

    for (std::uint8_t byte : frame) {
        if (mavlink_parse_char(MAVLINK_COMM_0, byte, &msg, &status) == MAVLINK_FRAMING_OK) {
            return msg;
        }
    }
    return std::nullopt;
}

std::optional<mavlink_message_t> StreamParser::feed(std::uint8_t byte) {
    // Frame dengan checksum salah ditolak oleh library, dan parser lanjut mencari frame berikutnya
    if (mavlink_parse_char(MAVLINK_COMM_0, byte, &msg_, &status_) == MAVLINK_FRAMING_OK) {
        return msg_;
    }
    return std::nullopt;
}

}  // namespace mav
