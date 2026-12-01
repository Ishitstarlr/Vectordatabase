#include "vectorforge/vector_engine.hpp"

#include <utility>

namespace vectorforge {

VectorEngine::VectorEngine(std::size_t dimension,
                           const std::string& metricName,
                           const std::string& logPath)
    : store_(dimension),
      metric_(makeDistanceMetric(metricName)),
      log_(logPath) {
    log_.replay(store_);
}

bool VectorEngine::insert(VectorRecord record) {
    if (!store_.isValidRecord(record)) {
        return false;
    }
    log_.appendInsert(record);
    return store_.insert(std::move(record));
}

bool VectorEngine::erase(const std::string& id) {
    if (id.empty()) {
        return false;
    }
    log_.appendDelete(id);
    return store_.erase(id);
}

std::vector<SearchResult> VectorEngine::search(const std::vector<float>& query,
                                               std::size_t k) const {
    return searcher_.topK(store_, *metric_, query, k);
}

std::size_t VectorEngine::size() const {
    return store_.size();
}

}