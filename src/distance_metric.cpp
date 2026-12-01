#include "vectorforge/distance_metric.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace vectorforge {
namespace {

void requireSameDimension(const std::vector<float>& left,
                          const std::vector<float>& right) {
    if (left.empty() || right.empty() || left.size() != right.size()) {
        throw std::invalid_argument("distance inputs must have the same nonzero dimension");
    }
    for (float value : left) {
        if (!std::isfinite(value)) {
            throw std::invalid_argument("distance inputs must contain finite values");
        }
    }
    for (float value : right) {
        if (!std::isfinite(value)) {
            throw std::invalid_argument("distance inputs must contain finite values");
        }
    }
}

}
double EuclideanDistance::score(const std::vector<float>& left,
                                const std::vector<float>& right) const {
    requireSameDimension(left, right);
    double sum = 0.0;
    for (std::size_t i = 0; i < left.size(); ++i) {
        const double difference = static_cast<double>(left[i]) - right[i];
        sum += difference * difference;
    }
    return std::sqrt(sum);
}

double CosineDistance::score(const std::vector<float>& left,
                             const std::vector<float>& right) const {
    requireSameDimension(left, right);
    double dot = 0.0;
    double leftSquared = 0.0;
    double rightSquared = 0.0;
    for (std::size_t i = 0; i < left.size(); ++i) {
        const double a = left[i];
        const double b = right[i];
        dot += a * b;
        leftSquared += a * a;
        rightSquared += b * b;
    }
    if (leftSquared == 0.0 || rightSquared == 0.0) {
        throw std::invalid_argument("cosine distance is undefined for a zero vector");
    }
    const double similarity = dot / (std::sqrt(leftSquared) * std::sqrt(rightSquared));
    return 1.0 - std::clamp(similarity, -1.0, 1.0);
}

double DotProductDistance::score(const std::vector<float>& left,
                                 const std::vector<float>& right) const {
    requireSameDimension(left, right);
    double dot = 0.0;
    for (std::size_t i = 0; i < left.size(); ++i) {
        dot += static_cast<double>(left[i]) * right[i];
    }
    return -dot;
}

std::unique_ptr<DistanceMetric> makeDistanceMetric(const std::string& name) {
    if (name == "l2") return std::make_unique<EuclideanDistance>();
    if (name == "cosine") return std::make_unique<CosineDistance>();
    if (name == "dot") return std::make_unique<DotProductDistance>();
    throw std::invalid_argument("unknown distance metric: " + name);
}

}