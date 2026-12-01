#pragma once

#include "vectorforge/distance_metric.hpp"
#include "vectorforge/vector_store.hpp"

#include <string>
#include <vector>

namespace vectorforge {

struct SearchResult {
    std::string id;
    double score;
};

class VectorSearcher {
public:
    std::vector<SearchResult> topK(const VectorStore& store,
                                   const DistanceMetric& metric,
                                   const std::vector<float>& query,
                                   std::size_t k) const;
};

}