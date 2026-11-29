#pragma once 
#include <vector>

namespace cross {

double mean(const std::vector<double>& values);
double variance(const std::vector<double>& values);
const char* target_arch();

} // namespace cross