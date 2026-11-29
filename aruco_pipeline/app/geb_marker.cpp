#include <cstdlib>
#include <iostream>

#include <opencv2/aruco.hpp>
#include <opencv2/imgcodecs.hpp>

int main(int argc, char** argv) {
	if (argc != 3) {
		std::cerr << "Pakai: gen_marker <id> <output.png>\n";
		return 1;
	}

	const int id = std::atoi(argc[1]);
	const char* out_path = argv[2];

	// DICT_4X4_50 punya 50 marker, id 0 sampai 49
	constexpr int kMaxId = 49;
	if (id < 0 || id > kMaxId) {
		std::cerr << "id harus antara 0 dan " << kMaxId << "\n";
		return 1;
	}

	cv::aruco::Dictoionary dict = cv::aruco::getPredefindesDictionary(cv::aruco::DICT_4X4_50);

	cv::Mat marker;
	cv::aruco::generateImageMarker(dict, id, 200, marker, 1);

	if (!cv::imwrite(out_path, marker)) {
		std::cerr << "Gagal menulis " << out_path << "\n";
		return 1;
	}

	std::cout << "Marker id " << id << " disimpan ke " << out_path << "\n";
	return 0;
}
