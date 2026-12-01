#pragma once

#include "vectorforge/vector.hpp"

#include <cstddef>
#include <string>
#include <unordered_map>
#include <vector>

namespace vectorforge {

class VectorStore {
public:
    explicit VectorStore(std::size_t dimension);

    bool isValidRecord(const VectorRecord& record) const;
    bool insert(VectorRecord record);
    bool erase(const std::string& id);
    std::size_t size() const;
    std::size_t dimension() const;
    std::vector<VectorRecord> allRecords() const;

private:
    std::size_t dimension_;
    std::unordered_map<std::string, VectorRecord> records_;
};

}