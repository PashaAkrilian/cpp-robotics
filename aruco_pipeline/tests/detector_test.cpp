#include <gtest/gtest.h>

#include <opencv2/aruco.hpp>
#include <opencv2/imgproc.hpp>

#include "vision/aruco_detector.hpp"

namespace {

// Marker sintetis dengan border putih, karena detector butuh area kosong di sekitar marker
cv::Mat make_marker_image(int id) {
	cv::Mat marker;
	cv::aruco::generateImageMarker(
		cv::aruco::getPredefinedDictionary(cv::aruco::DICT_4X4_50), id, 200, marker, 1);

	cv::Mat padded;
	cv::copyMakeBorder(marker, padded, 50, 50, 50, 50, cv::BORDER_CONSTANT, cv::Scalar(255));
	return padded;
}

} // namespace 

TEST(MarkerDetectorTest, DetectsGeneratedMarker) {
	vision::MarkerDetector detector;
	auto results = detector.detect(make_marker_image(7));

	ASSERT_EQ(results.size(), 1u);
	EXPECT_EQ(results[0].id, 7);
	EXPECT_EQ(results[0].corners.size(), 4u);
}

TEST(MarkerDetectorTest, BlankImageHasNoMarkers) {
	vision::MarkerDetector detector;
	cv::Mat blank(300, 300, CV_8UC1, cv::Scalar(255));
	EXPECT_TRUE(detector.detect(blank).empty());
}

TEST(PoseTest, CenteredMarkerHasNearZeroXYAndPositiveDepth) {
    vision::MarkerDetector detector;
    cv::Mat img = make_marker_image(7);
    auto dets = detector.detect(img);
    ASSERT_EQ(dets.size(), 1u);

    cv::Mat K = vision::approximate_camera_matrix(img.cols, img.rows);
    cv::Mat dist = cv::Mat::zeros(5, 1, CV_64F);
    auto poses = vision::estimate_poses(dets, 0.05, K, dist);

    ASSERT_EQ(poses.size(), 1u);
    EXPECT_EQ(poses[0].id, 7);
    EXPECT_NEAR(poses[0].tvec[0], 0.0, 0.005);
    EXPECT_NEAR(poses[0].tvec[1], 0.0, 0.005);
    EXPECT_GT(poses[0].tvec[2], 0.0);
}

TEST(PoseTest, NoDetectionsGivesNoPoses) {
    cv::Mat K = vision::approximate_camera_matrix(300, 300);
    cv::Mat dist = cv::Mat::zeros(5, 1, CV_64F);
    EXPECT_TRUE(vision::estimate_poses({}, 0.05, K, dist).empty());
}
