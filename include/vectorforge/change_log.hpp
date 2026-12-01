#pragma once

#include "vectorforge/vector.hpp"
#include "vectorforge/vector_store.hpp"

#include <cstdint>
#include <fstream>
#include <string>

namespace vectorforge {

class ChangeLog {
public:
    explicit ChangeLog(const std::string& path);
    ~ChangeLog() = default;

    ChangeLog(const ChangeLog&) = delete;
    ChangeLog& operator=(const ChangeLog&) = delete;
    ChangeLog(ChangeLog&&) = delete;
    ChangeLog& operator=(ChangeLog&&) = delete;

    void replay(VectorStore& store);
    void appendInsert(const VectorRecord& record);
    void appendDelete(const std::string& id);

private:
    void appendLine(const std::string& line);

    std::string path_;
    std::ofstream output_;
    std::uint64_t nextSequence_ = 1;
    bool replayed_ = false;
};

}