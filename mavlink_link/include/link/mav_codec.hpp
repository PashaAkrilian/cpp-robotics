#pragma once

#include <array>
#include <cstdint>
#include <optional>
#include <vector>

#include <common/mavlink.h>

namespace mav {

// Membuat frame HEARTBEAT MAVLink v2 sebagai byte siap kirim.
std::vector<std::uint8_t> encode_heartbeat(std::uint8_t system_id,
                                           std::uint8_t component_id,
                                           std::uint8_t type,
                                           std::uint8_t autopilot);

// Isi perintah COMMAND_LONG. Param 1 sampai 7 sesuai definisi perintah MAVLink.
struct CommandLong {
    std::uint8_t target_system;
    std::uint8_t target_component;
    std::uint16_t command;
    std::array<float, 7> params;
};

// Membuat frame COMMAND_LONG sebagai byte siap kirim.
std::vector<std::uint8_t> encode_command_long(std::uint8_t system_id,
                                              std::uint8_t component_id,
                                              const CommandLong& cmd);

// Mendecode satu frame lengkap. Mengembalikan std::nullopt jika frame tidak valid.
std::optional<mavlink_message_t> decode_frame(const std::vector<std::uint8_t>& frame);

// Parser stream: menerima byte satu per satu dan menyimpan state di antaranya.
class StreamParser {
public:
    // Memasukkan satu byte. Mengembalikan pesan jika frame baru selesai dan valid.
    std::optional<mavlink_message_t> feed(std::uint8_t byte);

private:
    mavlink_message_t msg_{};
    mavlink_status_t status_{};
};

}  // namespace mav
