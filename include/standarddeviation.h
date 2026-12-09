#pragma once

#if defined(_WIN32)
#if defined(NAKALIB_EXPORTS)
#define NAKALIB_API __declspec(dllexport)
#else
#define NAKALIB_API __declspec(dllimport)
#endif
#else
#define NAKALIB_API
#endif

#include <algorithm>
#include <cmath>
#include <print>
#include <stdexcept>
#include <vector>

namespace nakaguma::math::statistics {

    template <typename T>
    class standarddeviation {
    public:
        static double population(const std::vector<T>& values) {
            if (values.empty()) {
                throw std::invalid_argument("Cannot compute standard deviation of an empty dataset.");
            }
            const double mean = compute_mean(values);
            const double variance = sum_squared_diffs(values, mean) / static_cast<double>(values.size());
            return std::sqrt(variance);
        }

        static double sample(const std::vector<T>& values) {
            if (values.size() < 2) {
                throw std::invalid_argument("Sample standard deviation requires at least two values.");
            }
            const double mean = compute_mean(values);
            const double variance = sum_squared_diffs(values, mean) / static_cast<double>(values.size() - 1);
            return std::sqrt(variance);
        }

    private:
        static double compute_mean(const std::vector<T>& values) {
            const long double sum = std::ranges::fold_left(
                values,
                0.0L,
                [](long double acc, const T& v) {
                    return acc + static_cast<long double>(v);
                }
            );
            return static_cast<double>(sum / static_cast<long double>(values.size()));
        }

        static double sum_squared_diffs(const std::vector<T>& values, double mean) {
            const long double mean_ld = static_cast<long double>(mean);
            const long double sq_sum = std::ranges::fold_left(
                values,
                0.0L,
                [mean_ld](long double acc, const T& v) {
                    const long double diff = static_cast<long double>(v) - mean_ld;
                    return acc + (diff * diff);
                }
            );
            return static_cast<double>(sq_sum);
        }
    };

} // namespace nakaguma::math