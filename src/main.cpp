#include "game_engine.h"

#include <iostream>
#include <fstream>
#include <filesystem>
#include <string>
#include <vector>

using namespace gameharness;

int main(int argc, char** argv) {
    if (argc < 2 || std::string(argv[1]) == "help") {
        std::cout << "GameHarness 0.1\nUsage: gameharness demo | run <indices...> | replay <file> | test <directory>\n";
        return 0;
    }
    const bool json_output = argc > 2 && std::string(argv[argc - 1]) == "--json";
    GameEngine engine;
    engine.load_level({"red", "blue", "red", "green", "red"});
    if (std::string(argv[1]) == "demo") {
        for (std::size_t index : {0u, 1u, 2u, 3u, 4u}) {
            auto result = engine.select(index);
            std::cout << "[step " << engine.state().step << "] " << result.message << "\n";
        }
    } else if (std::string(argv[1]) == "test") {
        if (argc < 3 || argc > 4) { std::cerr << "test requires a directory\n"; return 1; }
        const bool report_json = argc == 4 && std::string(argv[3]) == "--json";
        std::size_t passed = 0, failed = 0;
        for (const auto& entry : std::filesystem::directory_iterator(argv[2])) {
            if (entry.path().extension() != ".replay") continue;
            GameEngine scenario;
            scenario.load_level({"red", "blue", "red", "green", "red"});
            std::ifstream input(entry.path());
            std::size_t action = 0;
            bool ok = true;
            while (input >> action) {
                if (!scenario.select(action).accepted) { ok = false; break; }
            }
            ok = ok && scenario.is_won();
            if (!report_json) {
                std::cout << (ok ? "PASS " : "FAIL ") << entry.path().filename().string()
                          << " status=" << status_name(scenario.state().status)
                          << " hash=" << scenario.state_hash() << "\n";
            }
            if (ok) ++passed; else ++failed;
        }
        if (report_json) {
            std::cout << "{\"passed\":" << passed << ",\"failed\":" << failed
                      << ",\"total\":" << (passed + failed) << "}\n";
        } else {
            std::cout << "Summary: " << passed << " passed, " << failed << " failed\n";
        }
        return failed == 0 ? 0 : 2;
    } else if (std::string(argv[1]) == "run" || std::string(argv[1]) == "replay") {
        std::vector<std::size_t> actions;
        if (std::string(argv[1]) == "replay") {
            if (argc != 3) { std::cerr << "replay requires a file\n"; return 1; }
            std::ifstream input(argv[2]);
            if (!input) { std::cerr << "cannot open replay file\n"; return 1; }
            std::size_t action = 0;
            while (input >> action) actions.push_back(action);
        } else {
            const int end = json_output ? argc - 1 : argc;
            for (int i = 2; i < end; ++i) actions.push_back(static_cast<std::size_t>(std::stoul(argv[i])));
        }
        for (const auto index : actions) {
            auto result = engine.select(index);
            if (!result.accepted) { std::cerr << "FAIL: " << result.message << "\n"; return 2; }
            std::cout << "[step " << engine.state().step << "] " << result.message
                      << " hash=" << engine.state_hash() << "\n";
        }
    } else { std::cerr << "Unknown command\n"; return 1; }
    if (json_output) {
        std::cout << "{\"status\":\"" << status_name(engine.state().status)
                  << "\",\"step\":" << engine.state().step
                  << ",\"state_hash\":\"" << engine.state_hash() << "\"}\n";
    } else {
        std::cout << "Result: " << status_name(engine.state().status)
                  << "\nState hash: " << engine.state_hash() << "\n";
    }
    return engine.is_lost() ? 2 : 0;
}
