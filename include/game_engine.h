#pragma once

#include <cstddef>
#include <string>
#include <vector>

namespace gameharness {

enum class GameStatus { Running, Won, Lost };

struct ActionResult {
    bool accepted;
    std::string message;
};

struct GameState {
    std::vector<std::string> board;
    std::vector<std::string> slots;
    GameStatus status{GameStatus::Running};
    std::size_t step{0};
};

class GameEngine {
public:
    explicit GameEngine(std::size_t slot_capacity = 5);
    void load_level(std::vector<std::string> objects);
    ActionResult select(std::size_t index);
    const GameState& state() const noexcept { return state_; }
    bool is_won() const noexcept { return state_.status == GameStatus::Won; }
    bool is_lost() const noexcept { return state_.status == GameStatus::Lost; }
    std::string state_hash() const;

private:
    std::size_t capacity_;
    GameState state_;
};

std::string status_name(GameStatus status);

} // namespace gameharness
