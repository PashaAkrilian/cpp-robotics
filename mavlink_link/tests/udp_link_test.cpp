#include <gtest/gtest.h>

#include "link/mav_codec.hpp"
#include "link/udp_link.hpp"

TEST(UdpLinkTest, HeartbeatOverLoopback) {
    mav::UdpSocket rx(14560);
    mav::UdpSocket tx(0);

    auto frame = mav::encode_heartbeat(1, 1, MAV_TYPE_QUADROTOR, MAV_AUTOPILOT_ARDUPILOTMEGA);
    tx.send_to(frame, "127.0.0.1", 14560);

    auto data = rx.receive(1000);
    ASSERT_EQ(data, frame);

    auto msg = mav::decode_frame(data);
    ASSERT_TRUE(msg.has_value());
    EXPECT_EQ(msg->msgid, MAVLINK_MSG_ID_HEARTBEAT);
    EXPECT_EQ(msg->sysid, 1);
}

TEST(UdpLinkTest, ReceiveTimesOutWithoutData) {
    mav::UdpSocket rx(14562);
    EXPECT_TRUE(rx.receive(50).empty());
}
