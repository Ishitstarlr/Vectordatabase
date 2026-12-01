#pragma once

#include <memory>
#include <string>
#include <vector>

namespace vectorforge {

class DistanceMetric {
public:
    virtual ~DistanceMetric() = default;
    virtual double score(const std::vector<float>& left,
                         const std::vector<float>& right) const = 0;
};

class EuclideanDistance final : public DistanceMetric {
public:
    double score(const std::vector<float>& left,
                 const std::vector<float>& right) const override;
};

class CosineDistance final : public DistanceMetric {
public:
    double score(const std::vector<float>& left,
                 const std::vector<float>& right) const override;
};

class DotProductDistance final : public DistanceMetric {
public:
    double score(const std::vector<float>& left,
                 const std::vector<float>& right) const override;
};

std::unique_ptr<DistanceMetric> makeDistanceMetric(const std::string& name);

}