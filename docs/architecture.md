# Architecture

```text
User request
    |
    v
Python mini-agent
    |  Skill: run_game_scenario
    |  subprocess + JSON result
    v
C++ GameHarness CLI
    |
    +-- GameEngine: rules and state transitions
    +-- Replay: deterministic action sequence
    +-- Regression: batch scenario execution
    +-- State hash: first-line mismatch signal
```

## Ownership boundaries

- C++ owns game state, rules, deterministic execution and exit codes.
- Python owns tool registration, process orchestration and natural-language explanation.
- Neither project imports the other's implementation modules.

This boundary keeps the C++ runtime independently testable and keeps the existing
Python Agent stable while still demonstrating an end-to-end AI-assisted workflow.
