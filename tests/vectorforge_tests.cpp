#include "vectorforge/change_log.hpp"
#include "vectorforge/distance_metric.hpp"
#include "vectorforge/vector_engine.hpp"

#include <cmath>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <vector>

namespace {

void expect(bool condition, const std::string& message) {
    if (!condition) throw std::runtime_error(message);
}

template <typename Function>
void expectThrows(Function function, const std::string& message) {
    try {
        function();
    } catch (const std::exception&) {
        return;
    }
    throw std::runtime_error(message);
}

}
int main() {
    static_assert(!std::is_copy_constructible<vectorforge::ChangeLog>::value,
                  "ChangeLog must not be copyable");
    static_assert(!std::is_copy_constructible<vectorforge::VectorEngine>::value,
                  "VectorEngine must not be copyable");

    const std::string path = "vectorforge_test.log";
    std::remove(path.c_str());

    try {
        vectorforge::EuclideanDistance l2;
        vectorforge::CosineDistance cosine;
        vectorforge::DotProductDistance dot;
        expect(std::abs(l2.score({0.0f, 0.0f}, {3.0f, 4.0f}) - 5.0) < 1e-9,
               "L2 distance should be 5");
        expect(std::abs(cosine.score({1.0f, 0.0f}, {1.0f, 0.0f})) < 1e-9,
               "identical cosine vectors should have zero distance");
        expect(std::abs(dot.score({1.0f, 2.0f}, {3.0f, 4.0f}) + 11.0) < 1e-9,
               "dot distance should be the negative dot product");
        expectThrows([&] { cosine.score({0.0f, 0.0f}, {1.0f, 1.0f}); },
                     "cosine should reject zero vectors");
        expectThrows([&] { l2.score({1.0f}, {1.0f, 2.0f}); },
                     "metrics should reject mismatched dimensions");
        expectThrows([&] { vectorforge::makeDistanceMetric("unknown"); },
                     "unknown metric names should be rejected");

        {
            vectorforge::VectorEngine engine(2, "l2", path);
            expect(engine.size() == 0, "new log should recover an empty store");
            expect(engine.insert({"north", {1.0f, 2.0f}}), "valid insert should succeed");
            expect(engine.insert({"near with space", {1.2f, 2.1f}}),
                   "IDs with spaces should be supported");
            expect(engine.insert({"north", {2.0f, 2.0f}}), "duplicate ID should update");
            expect(!engine.insert({"bad", {1.0f}}), "wrong dimensions should be rejected");
            expect(!engine.insert({"empty", {}}), "empty vectors should be rejected");
            expect(!engine.insert({"", {1.0f, 1.0f}}), "empty IDs should be rejected");
            expect(engine.size() == 2, "invalid insert should not change store size");

            const auto one = engine.search({2.0f, 2.0f}, 1);
            expect(one.size() == 1 && one.front().id == "north" && one.front().score == 0.0,
                   "topK should return the closest record");
            expect(engine.search({2.0f, 2.0f}, 0).empty(), "k=0 should return no results");
            expect(engine.search({2.0f, 2.0f}, 10).size() == 2,
                   "k larger than store size should return all records");
            expectThrows([&] { engine.search({2.0f}, 1); },
                         "search should reject a mismatched query");
            expect(!engine.erase(""), "deleting an empty ID should return false");
            expect(!engine.erase("missing"), "deleting a missing ID should return false");
            expect(engine.erase("north"), "deleting an existing ID should return true");
            expect(engine.size() == 1, "delete should update in-memory store");
        }

        {
            vectorforge::VectorEngine recovered(2, "cosine", path);
            expect(recovered.size() == 1, "replay should restore the exact remaining record");
            const auto results = recovered.search({1.2f, 2.1f}, 5);
            expect(results.size() == 1 && results.front().id == "near with space",
                   "replay should restore IDs and vector values");
            expect(std::abs(results.front().score) < 1e-6,
                   "recovered values should be precise enough for cosine comparison");
            expect(recovered.erase("near with space"), "recovered record should be deletable");
        }

        {
            vectorforge::VectorEngine emptyAgain(2, "dot", path);
            expect(emptyAgain.size() == 0, "replay should include the later delete");
        }

        std::ifstream log(path);
        std::string line;
        std::size_t lines = 0;
        while (std::getline(log, line)) ++lines;
        expect(lines == 6, "every insert and delete attempt should be logged in sequence");
        std::remove(path.c_str());
        std::cout << "All VectorForge checks passed.\n";
    } catch (const std::exception& error) {
        std::remove(path.c_str());
        std::cerr << "Check failed: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
