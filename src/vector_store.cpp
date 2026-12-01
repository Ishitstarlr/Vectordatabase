#include "vectorforge/vector_store.hpp"

#include <cmath>
#include <stdexcept>
#include <utility>

namespace vectorforge {

VectorStore::VectorStore(std::size_t dimension) : dimension_(dimension) {
    if (dimension_ == 0) {
        throw std::invalid_argument("vector dimension must be greater than zero");
    }
}

bool VectorStore::isValidRecord(const VectorRecord& record) const {
    if (record.id.empty() || record.values.empty() || record.values.size() != dimension_) {
        return false;
    }
    for (float value : record.values) {
        if (!std::isfinite(value)) {
            return false;
        }
    }
    return true;
}

bool VectorStore::insert(VectorRecord record) {
    if (!isValidRecord(record)) {
        return false;
    }
    const std::string id = record.id;
    records_.insert_or_assign(id, std::move(record));
    return true;
}

bool VectorStore::erase(const std::string& id) {
    return records_.erase(id) > 0;
}

std::size_t VectorStore::size() const {
    return records_.size();
}

std::size_t VectorStore::dimension() const {
    return dimension_;
}

std::vector<VectorRecord> VectorStore::allRecords() const {
    std::vector<VectorRecord> result;
    result.reserve(records_.size());
    for (const auto& entry : records_) {
        result.push_back(entry.second);
    }
    return result;
}

}