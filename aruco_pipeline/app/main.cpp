#include <climits>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <vector>

#include <opencv2/aruco.hpp>
#include <opencv2/calib3d.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/videoio.hpp>

#include "vision/aruco_detector.hpp"

int main(int argc, char** argv) {
    // Argumen: panjang sisi marker dalam meter (wajib), indeks kamera (default 0)
    bool args_ok = argc == 2 || argc == 3;
    double marker_m = 0.0;
    long camera_index = 0;
    char* end = nullptr;
    if (args_ok) {
        marker_m = std::strtod(argv[1], &end);
        args_ok = end != argv[1] && *end == '\0' && std::isfinite(marker_m) && marker_m > 0.0;
    }
    if (args_ok && argc == 3) {
        camera_index = std::strtol(argv[2], &end, 10);
        args_ok = end != argv[2] && *end == '\0' && camera_index >= 0 && camera_index <= INT_MAX;
    }
    if (!args_ok) {
        std::fprintf(stderr, "Pakai: detect_demo <panjang_marker_m> [indeks_kamera]\n");
        return 1;
    }

    cv::VideoCapture cap(static_cast<int>(camera_index));
    if (!cap.isOpened()) {
        std::fprintf(stderr, "Kamera %ld tidak bisa dibuka\n", camera_index);
        return 1;
    }

    vision::MarkerDetector detector;
    cv::Mat frame;
    cv::Mat K;
    cv::Mat gray;
    bool dark_warned = false;
    cv::Mat dist = cv::Mat::zeros(5, 1, CV_64F);

    while (true) {
        if (!cap.read(frame) || frame.empty()) break;

        if (K.empty()) {
            K = vision::approximate_camera_matrix(frame.cols, frame.rows);
        }

        if (!dark_warned) {
            cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
            if (cv::mean(gray)[0] < 20.0) {
                std::fprintf(stderr,
                             "Peringatan: frame terlalu gelap. Cek penutup kamera, cahaya, "
                             "atau coba indeks kamera lain.\n");
                dark_warned = true;
            }
        }

        auto dets = detector.detect(frame);
        if (!dets.empty()) {
            auto poses = vision::estimate_poses(dets, marker_m, K, dist);

            std::vector<std::vector<cv::Point2f>> corners;
            std::vector<int> ids;
            for (const auto& d : dets) {
                corners.push_back(d.corners);
                ids.push_back(d.id);
            }
            cv::aruco::drawDetectedMarkers(frame, corners, ids);

            for (const auto& p : poses) {
                cv::drawFrameAxes(frame, K, dist, p.rvec, p.tvec,
                                  static_cast<float>(marker_m * 0.5));
                std::printf("id=%d  x=%+.3f  y=%+.3f  z=%.3f m\n",
                            p.id, p.tvec[0], p.tvec[1], p.tvec[2]);
            }
        }

        cv::imshow("aruco", frame);
        if ((cv::waitKey(1) & 0xFF) == 'q') break;
    }

    return 0;
}
