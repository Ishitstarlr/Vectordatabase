#include "vectorforge/vector_search.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace vectorforge {

std::vector<SearchResult> VectorSearcher::topK(
    const VectorStore& store,
    const DistanceMetric& metric,
    const std::vector<float>& query,
    std::size_t k) const {
    if (query.empty() || query.size() != store.dimension()) {
        throw std::invalid_argument("query dimension does not match the store");
    }
    for (float value : query) {
        if (!std::isfinite(value)) {
            throw std::invalid_argument("query must contain finite values");
        }
    }
    if (k == 0) return {};

    std::vector<SearchResult> results;
    for (const VectorRecord& record : store.allRecords()) {
        results.push_back({record.id, metric.score(query, record.values)});
    }
    std::sort(results.begin(), results.end(), [](const SearchResult& left,
                                                  const SearchResult& right) {
        if (left.score != right.score) return left.score < right.score;
        return left.id < right.id;
    });
    if (results.size() > k) results.resize(k);
    return results;
}

}