#include "game_engine.h"

#include <functional>
#include <sstream>
#include <utility>

namespace gameharness {

GameEngine::GameEngine(std::size_t slot_capacity) : capacity_(slot_capacity) {}

void GameEngine::load_level(std::vector<std::string> objects) {
    state_ = {};
    state_.board = std::move(objects);
}

ActionResult GameEngine::select(std::size_t index) {
    if (state_.status != GameStatus::Running) return {false, "game is already finished"};
    if (index >= state_.board.size() || state_.board[index].empty()) return {false, "invalid or already selected object"};
    if (state_.slots.size() >= capacity_) { state_.status = GameStatus::Lost; return {false, "slot capacity exceeded"}; }

    const auto color = state_.board[index];
    state_.board[index].clear();
    state_.slots.push_back(color);
    ++state_.step;

    std::size_t count = 0;
    for (const auto& slot : state_.slots) if (slot == color) ++count;
    if (count >= 3) {
        std::vector<std::string> remaining;
        for (const auto& slot : state_.slots) if (slot != color) remaining.push_back(slot);
        state_.slots = std::move(remaining);
    }

    bool board_empty = true;
    for (const auto& object : state_.board) if (!object.empty()) board_empty = false;
    if (board_empty && state_.slots.empty()) state_.status = GameStatus::Won;
    return {true, "selected " + color};
}

std::string GameEngine::state_hash() const {
    std::ostringstream input;
    for (const auto& x : state_.board) input << x << '|';
    input << ':';
    for (const auto& x : state_.slots) input << x << '|';
    input << ':' << state_.step << ':' << status_name(state_.status);
    return std::to_string(std::hash<std::string>{}(input.str()));
}

std::string status_name(GameStatus status) {
    if (status == GameStatus::Won) return "won";
    if (status == GameStatus::Lost) return "lost";
    return "running";
}

} // namespace gameharness
