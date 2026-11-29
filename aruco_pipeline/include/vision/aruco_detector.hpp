#pragma once 

#include <vector>

#include <opencv2/aruco.hpp>
#include <opencv2/core.hpp>

namespace vision {

struct Detection {
	int id;
	std::vector<cv::Point2f> corners; // 4 sudut marker
};

struct Pose {
	int id;
	cv::Vec3d rvec; // rotasi (Rodrigues)
	cv::Vec3d tvec; // posisi marker relatif kamera, dalam meter
};

class MarkerDetector {
public:
	MarkerDetector();

	// Mengembalikan semua marker DICT_4X4_50 yang terdeteksi di gambar 
	std::vector<Detection> detect(const cv::Mat& image) const;

private:
	cv::aruco::Dictionary dict_;
};

// Matrix kamera perkiraan: fokus = lebar gambar, pusat di tengah gambar.
cv::Mat approximate_camera_matrix(int width, int height);

// Estimasi pose tiap marker, marker_length_m = panjang sisi marker dalam meter
std::vector<Pose> estimate_poses(const std::vector<Detection>& detections,
				 double marker_length_m,
				 const cv::Mat& camera_matrix,
				 const cv::Mat& dist_coeffs);

} // namespace 
