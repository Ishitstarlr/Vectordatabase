#pragma once

#include "vectorforge/change_log.hpp"
#include "vectorforge/distance_metric.hpp"
#include "vectorforge/vector_search.hpp"
#include "vectorforge/vector_store.hpp"

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

namespace vectorforge {

class VectorEngine {
public:
    VectorEngine(std::size_t dimension,
                 const std::string& metricName,
                 const std::string& logPath = "vectorforge.log");

    bool insert(VectorRecord record);
    bool erase(const std::string& id);
    std::vector<SearchResult> search(const std::vector<float>& query,
                                     std::size_t k) const;
    std::size_t size() const;

private:
    VectorStore store_;
    std::unique_ptr<DistanceMetric> metric_;
    VectorSearcher searcher_;
    ChangeLog log_;
};

}