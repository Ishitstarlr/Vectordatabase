#include "vectorforge/vector_engine.hpp"

#include <exception>
#include <iostream>
#include <string>
#include <vector>

int main(int argc, char* argv[]) {
    const std::string metric = argc > 1 ? argv[1] : "l2";
    const std::string logPath = argc > 2 ? argv[2] : "vectorforge.log";

    try {
        vectorforge::VectorEngine engine(2, metric, logPath);
        std::cout << "Recovered " << engine.size() << " vector(s) from " << logPath << ".\n";

        engine.insert({"north", {1.0f, 2.0f}});
        engine.insert({"east", {4.0f, 2.0f}});
        engine.insert({"near", {1.2f, 2.1f}});

        const std::vector<float> query{1.0f, 2.0f};
        std::cout << "Top matches using " << metric << ":\n";
        for (const auto& result : engine.search(query, 2)) {
            std::cout << "  " << result.id << " (score: " << result.score << ")\n";
        }
    } catch (const std::exception& error) {
        std::cerr << "VectorForge error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
