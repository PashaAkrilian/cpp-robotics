#include <gtest/gtest.h>

#include <cstddef>
#include <vector>

#include "link/cmd_ack.hpp"
#include "link/mav_codec.hpp"

namespace {

std::vector<std::uint8_t> heartbeat(std::uint8_t sysid) {
    return mav::encode_heartbeat(sysid, 1, MAV_TYPE_QUADROTOR, MAV_AUTOPILOT_ARDUPILOTMEGA);
}

// Memasukkan semua byte ke parser, mengembalikan sysid dari setiap pesan yang selesai
std::vector<std::uint8_t> feed_all(mav::StreamParser& p, const std::vector<std::uint8_t>& bytes) {
    std::vector<std::uint8_t> sysids;
    for (std::uint8_t b : bytes) {
        if (auto msg = p.feed(b)) {
            sysids.push_back(msg->sysid);
        }
    }
    return sysids;
}

}  // namespace

TEST(MavCodecTest, HeartbeatRoundTrip) {
    auto frame = mav::encode_heartbeat(1, 1, MAV_TYPE_QUADROTOR, MAV_AUTOPILOT_ARDUPILOTMEGA);
    ASSERT_FALSE(frame.empty());

    auto msg = mav::decode_frame(frame);
    ASSERT_TRUE(msg.has_value());
    EXPECT_EQ(msg->msgid, MAVLINK_MSG_ID_HEARTBEAT);
    EXPECT_EQ(msg->sysid, 1);
    EXPECT_EQ(msg->compid, 1);

    mavlink_heartbeat_t hb{};
    mavlink_msg_heartbeat_decode(&*msg, &hb);
    EXPECT_EQ(hb.type, MAV_TYPE_QUADROTOR);
    EXPECT_EQ(hb.autopilot, MAV_AUTOPILOT_ARDUPILOTMEGA);
}

TEST(MavCodecTest, CorruptedFrameIsRejected) {
    auto frame = heartbeat(1);
    ASSERT_GT(frame.size(), 12u);
    frame[12] ^= 0xFF;

    EXPECT_FALSE(mav::decode_frame(frame).has_value());
}

TEST(StreamParserTest, TwoFramesBackToBack) {
    std::vector<std::uint8_t> stream = heartbeat(1);
    auto second = heartbeat(2);
    stream.insert(stream.end(), second.begin(), second.end());

    mav::StreamParser parser;
    EXPECT_EQ(feed_all(parser, stream), (std::vector<std::uint8_t>{1, 2}));
}

TEST(StreamParserTest, FragmentedFrameCompletesOnLastByte) {
    auto frame = heartbeat(3);
    mav::StreamParser parser;

    for (std::size_t i = 0; i + 1 < frame.size(); ++i) {
        EXPECT_FALSE(parser.feed(frame[i]).has_value());
    }
    auto msg = parser.feed(frame.back());
    ASSERT_TRUE(msg.has_value());
    EXPECT_EQ(msg->sysid, 3);
}

TEST(StreamParserTest, GarbageBeforeFrameIsSkipped) {
    std::vector<std::uint8_t> stream{0x00, 0x12, 0x34};
    auto frame = heartbeat(4);
    stream.insert(stream.end(), frame.begin(), frame.end());

    mav::StreamParser parser;
    EXPECT_EQ(feed_all(parser, stream), (std::vector<std::uint8_t>{4}));
}

TEST(StreamParserTest, BadChecksumIsDroppedAndNextFrameStillParsed) {
    auto bad = heartbeat(1);
    bad[12] ^= 0xFF;
    auto good = heartbeat(2);

    std::vector<std::uint8_t> stream = bad;
    stream.insert(stream.end(), good.begin(), good.end());

    mav::StreamParser parser;
    EXPECT_EQ(feed_all(parser, stream), (std::vector<std::uint8_t>{2}));
}

TEST(CommandLongTest, RoundTripFields) {
    mav::CommandLong cmd{};
    cmd.target_system = 1;
    cmd.target_component = 1;
    cmd.command = static_cast<std::uint16_t>(MAV_CMD_COMPONENT_ARM_DISARM);
    cmd.params = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};

    auto frame = mav::encode_command_long(255, 190, cmd);
    auto msg = mav::decode_frame(frame);
    ASSERT_TRUE(msg.has_value());
    EXPECT_EQ(msg->msgid, MAVLINK_MSG_ID_COMMAND_LONG);
    EXPECT_EQ(msg->sysid, 255);
    EXPECT_EQ(msg->compid, 190);

    mavlink_command_long_t d{};
    mavlink_msg_command_long_decode(&*msg, &d);
    EXPECT_EQ(d.target_system, 1);
    EXPECT_EQ(d.target_component, 1);
    EXPECT_EQ(d.command, static_cast<uint16_t>(MAV_CMD_COMPONENT_ARM_DISARM));
    EXPECT_FLOAT_EQ(d.param1, 1.0f);
}

TEST(CommandLongTest, AllSevenParamsPreserved) {
    mav::CommandLong cmd{};
    cmd.target_system = 2;
    cmd.target_component = 3;
    cmd.command = static_cast<std::uint16_t>(MAV_CMD_DO_SET_MODE);
    cmd.params = {1.f, 2.f, 3.f, 4.f, 5.f, 6.f, 7.f};

    auto msg = mav::decode_frame(mav::encode_command_long(255, 190, cmd));
    ASSERT_TRUE(msg.has_value());

    mavlink_command_long_t d{};
    mavlink_msg_command_long_decode(&*msg, &d);
    EXPECT_FLOAT_EQ(d.param1, 1.f);
    EXPECT_FLOAT_EQ(d.param2, 2.f);
    EXPECT_FLOAT_EQ(d.param3, 3.f);
    EXPECT_FLOAT_EQ(d.param4, 4.f);
    EXPECT_FLOAT_EQ(d.param5, 5.f);
    EXPECT_FLOAT_EQ(d.param6, 6.f);
    EXPECT_FLOAT_EQ(d.param7, 7.f);
    EXPECT_EQ(d.target_system, 2);
    EXPECT_EQ(d.target_component, 3);
}

namespace {

const mav::CommandLong kRequestCaps{1, 1, MAV_CMD_REQUEST_AUTOPILOT_CAPABILITIES, {1.f}};

mavlink_message_t ack_from(std::uint8_t sysid, std::uint16_t command, std::uint8_t result) {
    mavlink_message_t msg{};
    mavlink_msg_command_ack_pack(sysid, 1, &msg, command, result, 0, 0, 255, 190);
    return msg;
}

}  // namespace

TEST(CmdAckTest, AcceptedGivesZero) {
    auto msg = ack_from(1, kRequestCaps.command, MAV_RESULT_ACCEPTED);
    EXPECT_EQ(mav::ack_exit_code(msg, kRequestCaps), 0);
}

TEST(CmdAckTest, DeniedGivesTwo) {
    auto msg = ack_from(1, kRequestCaps.command, MAV_RESULT_DENIED);
    EXPECT_EQ(mav::ack_exit_code(msg, kRequestCaps), 2);
}

TEST(CmdAckTest, UnrelatedMessagesKeepWaiting) {
    auto other_command = ack_from(1, MAV_CMD_DO_SET_MODE, MAV_RESULT_ACCEPTED);
    auto other_system = ack_from(2, kRequestCaps.command, MAV_RESULT_ACCEPTED);
    auto in_progress = ack_from(1, kRequestCaps.command, MAV_RESULT_IN_PROGRESS);
    auto not_ack = mav::decode_frame(heartbeat(1));
    ASSERT_TRUE(not_ack.has_value());

    EXPECT_FALSE(mav::ack_exit_code(other_command, kRequestCaps).has_value());
    EXPECT_FALSE(mav::ack_exit_code(other_system, kRequestCaps).has_value());
    EXPECT_FALSE(mav::ack_exit_code(in_progress, kRequestCaps).has_value());
    EXPECT_FALSE(mav::ack_exit_code(*not_ack, kRequestCaps).has_value());
}

TEST(CmdAckTest, ResultNames) {
    EXPECT_STREQ(mav::result_name(MAV_RESULT_ACCEPTED), "ACCEPTED");
    EXPECT_STREQ(mav::result_name(MAV_RESULT_UNSUPPORTED), "UNSUPPORTED");
    EXPECT_STREQ(mav::result_name(200), "TIDAK_DIKENAL");
}
