#include "game_engine.h"

#include <cassert>

using namespace gameharness;

int main() {
    GameEngine engine;
    engine.load_level({"red", "red", "red"});
    assert(engine.select(0).accepted);
    assert(engine.select(1).accepted);
    assert(engine.select(2).accepted);
    assert(engine.is_won());

    engine.load_level({"blue"});
    assert(!engine.select(9).accepted);
    return 0;
}
