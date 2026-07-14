# GameHarness

> C++ 休闲游戏自动化测试与调试工具链。不是给玩家玩的小游戏，而是给游戏研发团队用的 Harness、Replay、Regression 和 Agent 调试控制台。

[![build](https://github.com/yaolei-code/GameHarness/actions/workflows/build.yml/badge.svg)](https://github.com/yaolei-code/GameHarness/actions/workflows/build.yml)
![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus)
![CMake](https://img.shields.io/badge/build-CMake-064F8C?logo=cmake)
![GoogleTest](https://img.shields.io/badge/test-GoogleTest-34A853)
![Agent Ready](https://img.shields.io/badge/AI_Agent-integration_prototype-4F46E5)

**Online Demo:** https://yaolei-code.github.io/GameHarness/

**Repository:** https://github.com/yaolei-code/GameHarness

![GameHarness overview](docs/assets/overview.svg)

## Demo Preview

### Demo Console

![Demo Console screenshot](docs/assets/demo-console.svg)

### Workflow Animation

![GameHarness workflow animation](docs/assets/demo-flow.gif)

## What It Is

正常玩游戏：

```text
玩家点击 -> UI 变化 -> 人眼判断有没有 bug
```

GameHarness 的做法：

```text
场景文件 / Replay
    -> C++ GameHarness 自动执行
    -> 输出状态、Trace、Hash、Regression Report
    -> Demo Console 展示
    -> mini-agent 读取结果并解释
```

一句话：

> C++ 负责真实运行和测试，页面负责给 HR / 面试官看懂，Agent 负责自动化分析。

## Why This Project

目标岗位偏工具链、测试基础设施和游戏研发效率方向。这个项目对应的不是“做一个小游戏”，而是：

| 岗位方向 | GameHarness 对应能力 |
|---|---|
| C++ 游戏引擎侧能力扩展 | `GameEngine`、状态建模、确定性执行 |
| 游戏客户端 Harness | Headless runtime，脱离 UI 单独跑场景 |
| CLI 工具开发 | `gameharness demo/run/replay/test` |
| 自动化测试 | GoogleTest + CTest + GitHub Actions |
| 回归验收 | `.replay` / JSON scenario / report |
| 运行时调试 | Trace、state hash、失败复现 |
| AI Agent 落地 | Python bridge / mini-agent 调用 C++ CLI |

## Features

| Module | Capability | Status |
|---|---|---|
| Game Core | 棋盘选择、槽位匹配、三消、胜负判定、状态哈希 | Done |
| CLI | `demo` / `run` / `replay` / `test` | Done |
| Replay | 从 `.replay` 文件复现动作序列 | Done |
| JSON Scenario | 用 `.json` 定义关卡、动作、预期结果 | Done |
| Unit Tests | GoogleTest，13 个测试用例 | Done |
| Trace | 每步记录 action、状态、hash | Done |
| JSON Report | `--report` 输出机器可读报告 | Done |
| HTML Report | `--html-report` 生成中英双语报告页 | Done |
| Demo Console | 可交互网页，展示游戏状态、回归结果和 Agent 说明 | Done |
| Agent Workflow | mini-agent 调用入口已具备，完整自动诊断是下一阶段 | Prototype |

## Architecture

```text
Demo Console / GitHub Pages
        |
        v
Developer or HR sees the workflow
        |
        v
C++ GameHarness CLI
        |
        +-- GameEngine: deterministic game state and rules
        +-- Replay: reproduce action sequences
        +-- Regression: run scenario suites
        +-- Trace/Report: JSON + HTML output
        |
        v
Python mini-agent bridge
        |
        v
Natural-language explanation and debugging suggestion
```

## Quick Start

```powershell
# Configure and build
cmake -S . -B build
cmake --build build

# Run unit tests
ctest --test-dir build --output-on-failure

# Run CLI demo
.\build\gameharness.exe demo

# Run regression suite and generate reports
.\build\gameharness.exe test scenarios --report output\regression-report.json --html-report output\demo-report.html

# Generate trace
.\build\gameharness.exe run 0 1 2 --trace output\trace.json

# Open visual demo
start demo-ui\index.html
```

On Windows with Scoop CMake:

```powershell
$env:PATH = "C:\Users\29480\scoop\apps\cmake\3.29.3\bin;" + $env:PATH
```

## CLI Examples

```powershell
.\build\gameharness.exe run 0 1 2 --json
.\build\gameharness.exe replay scenarios\win.replay
.\build\gameharness.exe test scenarios\json --report output\regression-report.json
.\build\gameharness.exe test scenarios --html-report output\demo-report.html
```

Example JSON scenario:

```json
{
  "name": "basic_win",
  "board": ["red", "red", "red"],
  "actions": [0, 1, 2],
  "expected": "win"
}
```

## Project Layout

```text
GameHarness/
├── include/                    C++ public headers
│   └── game_engine.h
├── src/                        C++ runtime and CLI
│   ├── game_engine.cpp
│   └── main.cpp
├── tests/                      GoogleTest unit tests
│   └── game_engine_test.cpp
├── scenarios/                  replay and JSON scenario fixtures
├── demo-ui/                    GitHub Pages demo console
│   └── index.html
├── docs/assets/                README images and animation
├── scripts/demo.ps1            local demo script
├── agent_adapter.py            Python bridge for mini-agent
└── CMakeLists.txt
```

## Relationship With mini-agent

`GameHarness` and `mini-agent` are separate projects.

```text
mini-agent
    -> calls subprocess
GameHarness C++ CLI
    -> runs scenario / replay / regression
JSON result + Trace + Report
    -> mini-agent summarizes the result
```

This keeps the C++ runtime independently testable while still showing how an AI Agent can land in a game development workflow.

## 30-Second Interview Pitch

> 我做了一个 C++ 游戏研发测试工具。游戏核心用 C++17 实现，可以不依赖 UI 单独运行。围绕它我做了 CLI、Replay 回放、回归测试、Trace 记录、JSON/HTML 报告和 GitHub Pages 演示页。它不是普通小游戏，而是模拟游戏研发里的 Harness 和测试基础设施；后续 mini-agent 可以调用这个 C++ CLI，自动分析测试失败原因。

## Roadmap

- Add `dump-state` command for per-step state inspection.
- Add expected-vs-actual mismatch reporting.
- Let Demo Console load generated JSON reports instead of static sample data.
- Wire `mini-agent` to run regression and explain failures inside the UI.

## License

MIT

