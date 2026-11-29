#include "cross/stats.hpp"

#include <stdexcept>

namespace cross {

double mean(const std::vector<double>& values) {
    if (values.empty()) {
        throw std::invalid_argument("mean: input kosong");
    }
    double sum = 0.0;
    for (double x : values) {
        sum += x;
    }
    return sum / static_cast<double>(values.size());
}

double variance(const std::vector<double>& values) {
    const double m = mean(values);
    double acc = 0.0;
    for (double x : values) {
        acc += (x - m) * (x - m);
    }
    return acc / static_cast<double>(values.size());
}

// Ditentukan saat kompilasi, bukan saat runtime
const char* target_arch() {
#if defined(__aarch64__)
    return "aarch64";
#elif defined(__x86_64__)
    return "x86_64";
#else
    return "unknown";
#endif
}

}  // namespace cross