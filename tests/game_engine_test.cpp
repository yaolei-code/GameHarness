#include "game_engine.h"

#include <gtest/gtest.h>

namespace gameharness {
namespace {

TEST(GameEngine, BasicWin) {
    GameEngine engine;
    engine.load_level({"red", "red", "red"});
    EXPECT_TRUE(engine.select(0).accepted);
    EXPECT_TRUE(engine.select(1).accepted);
    EXPECT_TRUE(engine.select(2).accepted);
    EXPECT_TRUE(engine.is_won());
    EXPECT_FALSE(engine.is_lost());
    EXPECT_EQ(engine.state().step, 3);
    EXPECT_TRUE(engine.state().board[0].empty());
    EXPECT_TRUE(engine.state().slots.empty());
}

TEST(GameEngine, OutOfBounds) {
    GameEngine engine;
    engine.load_level({"blue"});
    auto result = engine.select(9);
    EXPECT_FALSE(result.accepted);
    EXPECT_EQ(result.message, "invalid or already selected object");
}

TEST(GameEngine, DoubleSelect) {
    GameEngine engine;
    engine.load_level({"red", "blue"});
    EXPECT_TRUE(engine.select(0).accepted);
    auto result = engine.select(0);
    EXPECT_FALSE(result.accepted);
    EXPECT_EQ(result.message, "invalid or already selected object");
}

TEST(GameEngine, SlotCapacityLost) {
    GameEngine engine(3);
    engine.load_level({"red", "blue", "green", "yellow"});
    EXPECT_TRUE(engine.select(0).accepted);
    EXPECT_TRUE(engine.select(1).accepted);
    EXPECT_TRUE(engine.select(2).accepted);
    auto result = engine.select(3);
    EXPECT_FALSE(result.accepted);
    EXPECT_TRUE(engine.is_lost());
    EXPECT_FALSE(engine.is_won());
    EXPECT_EQ(result.message, "slot capacity exceeded");
}

TEST(GameEngine, SelectAfterWon) {
    GameEngine engine;
    engine.load_level({"red", "red", "red"});
    engine.select(0); engine.select(1); engine.select(2);
    auto result = engine.select(0);
    EXPECT_FALSE(result.accepted);
    EXPECT_EQ(result.message, "game is already finished");
}

TEST(GameEngine, SelectAfterLost) {
    GameEngine engine(2);
    engine.load_level({"red", "blue", "green"});
    engine.select(0); engine.select(1);
    engine.select(2);  // triggers lost
    auto result = engine.select(0);
    EXPECT_FALSE(result.accepted);
    EXPECT_EQ(result.message, "game is already finished");
}

TEST(GameEngine, LoadLevelResets) {
    GameEngine engine;
    engine.load_level({"red", "red", "red"});
    engine.select(0); engine.select(1); engine.select(2);
    EXPECT_TRUE(engine.is_won());

    engine.load_level({"blue", "blue", "blue"});
    EXPECT_EQ(engine.state().status, GameStatus::Running);
    EXPECT_EQ(engine.state().step, 0);
    EXPECT_TRUE(engine.state().slots.empty());
    EXPECT_EQ(engine.state().board.size(), 3);
}

TEST(GameEngine, StateHashConsistency) {
    GameEngine a, b;
    a.load_level({"red", "blue"});
    b.load_level({"red", "blue"});
    EXPECT_EQ(a.state_hash(), b.state_hash());

    a.select(0);
    EXPECT_NE(a.state_hash(), b.state_hash());
}

TEST(GameEngine, StatusName) {
    EXPECT_EQ(status_name(GameStatus::Running), "running");
    EXPECT_EQ(status_name(GameStatus::Won), "won");
    EXPECT_EQ(status_name(GameStatus::Lost), "lost");
}

TEST(GameEngine, EmptyBoard) {
    GameEngine engine;
    engine.load_level({});
    EXPECT_FALSE(engine.is_won());
    EXPECT_FALSE(engine.is_lost());
    EXPECT_EQ(engine.state().status, GameStatus::Running);
    EXPECT_EQ(engine.state().step, 0);
}

TEST(GameEngine, NoEliminationWithOnly2) {
    GameEngine engine;
    engine.load_level({"red", "red"});
    engine.select(0); engine.select(1);
    EXPECT_EQ(engine.state().slots.size(), 2);
    EXPECT_FALSE(engine.is_won());
}

TEST(GameEngine, InterleavedMatch) {
    GameEngine engine;
    engine.load_level({"red", "blue", "red", "green", "red"});
    engine.select(0); engine.select(1); engine.select(2);
    engine.select(3); engine.select(4);
    EXPECT_EQ(engine.state().slots.size(), 2);
    EXPECT_EQ(engine.state().slots[0], "blue");
    EXPECT_EQ(engine.state().slots[1], "green");
}

TEST(GameEngine, DefaultCapacity) {
    GameEngine engine;
    engine.load_level({"a", "b", "c", "d", "e"});
    for (int i = 0; i < 5; ++i)
        EXPECT_TRUE(engine.select(i).accepted) << "select " << i;
    EXPECT_FALSE(engine.is_lost());
}

} // namespace
} // namespace gameharness
