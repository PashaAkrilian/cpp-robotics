#include "vision/aruco_detector.hpp"

#include <cstddef>

namespace vision {

MarkerDetector::MarkerDetector()
    : dict_(cv::aruco::getPredefinedDictionary(cv::aruco::DICT_4X4_50)) {}

std::vector<Detection> MarkerDetector::detect(const cv::Mat& image) const {
    std::vector<std::vector<cv::Point2f>> corners;
    std::vector<int> ids;

    cv::aruco::DetectorParameters params;
    cv::aruco::ArucoDetector detector(dict_, params);
    detector.detectMarkers(image, corners, ids);

    std::vector<Detection> result;
    result.reserve(ids.size());
    for (std::size_t i = 0; i < ids.size(); ++i) {
        result.push_back({ids[i], corners[i]});
    }
    return result;
}

cv::Mat approximate_camera_matrix(int width, int height) {
    const double f = static_cast<double>(width);
    return (cv::Mat_<double>(3, 3) << f, 0.0, width / 2.0,
                                      0.0, f, height / 2.0,
                                      0.0, 0.0, 1.0);
}

std::vector<Pose> estimate_poses(const std::vector<Detection>& detections,
                                 double marker_length_m,
                                 const cv::Mat& camera_matrix,
                                 const cv::Mat& dist_coeffs) {
    std::vector<Pose> poses;
    if (detections.empty()) return poses;

    std::vector<std::vector<cv::Point2f>> corners;
    corners.reserve(detections.size());
    for (const Detection& d : detections) {
        corners.push_back(d.corners);
    }

    std::vector<cv::Vec3d> rvecs;
    std::vector<cv::Vec3d> tvecs;
    cv::aruco::estimatePoseSingleMarkers(corners, static_cast<float>(marker_length_m),
                                         camera_matrix, dist_coeffs, rvecs, tvecs);

    poses.reserve(detections.size());
    for (std::size_t i = 0; i < detections.size(); ++i) {
        poses.push_back({detections[i].id, rvecs[i], tvecs[i]});
    }
    return poses;
}

}  // namespace vision
