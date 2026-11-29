#include <iostream>
#include <vector>

#include "cross/stats.hpp"

int main() {
    const std::vector<double> data{1.0, 2.0, 3.0, 4.0, 5.0};

    std::cout << "arsitektur: " << cross::target_arch() << "\n";
    std::cout << "mean: " << cross::mean(data) << "\n";
    std::cout << "variance: " << cross::variance(data) << "\n";
    return 0;
}