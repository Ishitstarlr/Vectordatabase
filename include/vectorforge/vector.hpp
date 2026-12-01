#pragma once

#include <string>
#include <vector>

namespace vectorforge {

struct VectorRecord {
    std::string id;
    std::vector<float> values;
};

}