# GameHarness

**C++ Game Development Harness + Demo Console + AI Agent Integration**

[Repository](https://github.com/yaolei-code/GameHarness) · [Online Demo](https://yaolei-code.github.io/GameHarness/) · [Demo Console](demo-ui/index.html)

GameHarness is a C++ game development tooling prototype for casual-game R&D workflows. It separates game logic from UI, runs deterministic scenarios headlessly, produces trace/report output, and exposes results that an AI Agent can analyze.

中文定位：这是一个面向游戏研发工具链岗位的 C++ 项目。它不是普通小游戏，也不是把 Python AI Agent 重写成 C++；它要做的是一个可演示、可测试、可回放、可被 Agent 调用的游戏研发 Harness。

![GameHarness overview](docs/assets/overview.svg)

## At A Glance

| Area | What it shows |
|---|---|
| C++ Core | finite-slot puzzle logic, deterministic state transitions, state hash |
| Harness / CLI | `run`, `replay`, `test`, JSON output, stable exit codes |
| Testing | CMake, CTest, GoogleTest, GitHub Actions-ready workflow |
| Debugging | trace output, regression report, HTML report |
| Demo Page | HR-friendly visual console for game state, regression summary, Agent explanation |
| AI Agent Fit | mini-agent can call the C++ CLI and explain test or regression results |

## Demo Links

- **Online Demo:** https://yaolei-code.github.io/GameHarness/
- **Local Demo Console:** `demo-ui/index.html`
- **Generated Report:** `output/demo-report.html` after running `scripts/demo.ps1`

The current online page is a front-end demo console. The C++ CLI remains the source of truth for build, test, replay, trace, and report generation.

## Quick Start

```powershell
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
powershell -ExecutionPolicy Bypass -File scripts\demo.ps1
start demo-ui\index.html
```

Verified locally:

```text
13/13 GoogleTest tests passed
Demo script generated output\demo-report.html
```

## Final Decision

最终决定做这个方向：

```text
GameHarness = C++ 游戏研发 Harness
             + HR 可打开的演示页面
             + mini-agent 自动化分析集成
```

三个部分都需要：

```text
1. C++ GameHarness
   真实的 C++ 游戏逻辑、Harness、CLI、Replay、回归测试、Trace。

2. Demo Console / Demo Page
   给 HR 或面试官看的可视化页面，展示游戏状态、测试结果、回放过程和报告。

3. AI Agent Integration
   让现有 mini-agent 调用 C++ Harness，读取 JSON / Trace / Report，并用自然语言解释结果。
```

一句话版本：

> C++ 负责真实运行和测试，页面负责展示，Agent 负责自动化分析。

## Why Not Just Build A Small Game

这个项目不能做成普通 C++ 小游戏。

不推荐方向：

- C++ 贪吃蛇
- C++ 五子棋
- C++ 学生管理系统
- 只有 UI 的小游戏
- 从零写完整游戏引擎
- 从零写一个 C++ 版 ChatGPT Agent

原因是目标岗位不是单纯游戏玩法开发，也不是聊天机器人开发。岗位重点更像：

- 游戏客户端 Harness 环境
- 工具链开发
- 自动化测试
- 构建与回归验收
- 运行时调试
- AI Agent 在研发流程中的落地

所以本项目要做的是：

```text
不是“给玩家玩的小游戏”
而是“给游戏研发同学用的测试和调试工具台”
```

页面要有，但页面应该是 Demo Console，而不是普通游戏 UI。

## Target Job Match

岗位描述中的工作内容和本项目对应关系：

| 岗位需要 | 本项目对应能力 |
|---|---|
| C++ 参与游戏引擎侧能力扩展 | C++ Game Core / Runtime API |
| 游戏客户端 Harness 环境建设 | Headless GameHarness |
| CLI 工具开发 | `gameharness` command line tool |
| 自动化测试 | CTest + scenario regression |
| 回归验收 | replay suite + JSON / HTML report |
| 运行时调试 | trace, state hash, future dump-state |
| 研发效率中台 | machine-readable report and demo page |
| AI Agent 落地 | mini-agent calls C++ CLI and explains failures |

## Project Architecture

推荐最终架构：

```text
                HR / Interviewer
                       |
                       v
          Demo Console / Visual Page
                       |
                       v
              Backend / Bridge Layer
                       |
             calls CLI / reads report
                       |
                       v
              C++ GameHarness CLI
                       |
        +--------------+--------------+
        |              |              |
   Game Core        Replay        Regression
        |              |              |
        +--------------+--------------+
                       |
                       v
            JSON Report / Trace / Hash
                       |
                       v
              Python mini-agent
                       |
                       v
        Natural-language failure analysis
```

The intended boundary is:

- C++ owns game logic, deterministic execution, replay, regression, trace, status, exit code, report files.
- Demo page owns visualization and HR-friendly presentation.
- Python mini-agent owns tool orchestration and natural-language explanation.

## Repository Boundary

This workspace intentionally contains two separate projects:

```text
ai agent/
  mini-agent/      Python AI Agent runtime and tool orchestration
  GameHarness/     C++ game testing and debugging harness
```

They should stay separate Git repositories.

`GameHarness` proves:

- C++
- CMake
- CLI
- game-state modeling
- replay
- regression testing
- debugging output
- visual demo report

`mini-agent` proves:

- Agent runtime
- tool calling
- memory
- approval flow
- trace
- natural-language analysis
- workflow orchestration

The two projects connect through CLI / JSON / report files. They should not import each other's internal implementation.

## Demo Console Vision

The final visible product should be a page named:

```text
GameHarness Demo Console
```

It should look like a game development testing console, not a consumer game.

Recommended page sections:

```text
Left: Game State
- board objects
- selected slots
- current step
- running / won / lost status

Middle: Controls
- Run Scenario
- Replay
- Run Regression
- Generate Report

Right: Debug Panel
- action sequence
- per-step state hash
- trace output
- pass / fail result

Bottom: AI Agent Analysis
- mini-agent command
- tools called
- report summary
- failure explanation
- next debugging suggestion
```

The page should let HR understand the project quickly, while the underlying C++ code proves the real engineering work.

## C++ Game Core

The game logic should stay intentionally small.

Current rule:

```text
There is a board of colored objects.
The player selects object indices.
Selected objects enter finite slots.
Three objects of the same color are removed.
If all objects are removed and slots are empty, the game is won.
If slots exceed capacity, the game is lost.
```

This is inspired by casual puzzle game mechanics such as matching, finite slots, and deterministic level state. It should not copy any company's assets, names, levels, or proprietary rules.

The C++ core should expose clean APIs:

```cpp
class GameEngine {
public:
    void load_level(std::vector<std::string> objects);
    ActionResult select(std::size_t index);
    const GameState& state() const noexcept;
    bool is_won() const noexcept;
    bool is_lost() const noexcept;
    std::string state_hash() const;
};
```

## Harness Capabilities

The CLI should support:

```powershell
.\build\Debug\gameharness.exe demo
.\build\Debug\gameharness.exe run 0 1 2 --json
.\build\Debug\gameharness.exe replay scenarios\pass\win.replay
.\build\Debug\gameharness.exe test scenarios\pass
```

Expected engineering capabilities:

- headless execution
- deterministic action sequence
- replay from file
- regression suite
- stable exit codes
- JSON output
- trace file
- regression report
- HTML demo report

The key idea:

```text
Harness = controllable + observable + repeatable runtime
```

## Report And Page Output

The C++ CLI should be able to generate machine-readable and human-readable output.

JSON report:

```powershell
.\build\Debug\gameharness.exe test scenarios\pass --report output\regression-report.json
```

HTML demo page:

```powershell
.\build\Debug\gameharness.exe test scenarios\pass --html-report output\demo-report.html
```

Trace:

```powershell
.\build\Debug\gameharness.exe replay scenarios\pass\win.replay --trace output\trace.json
```

Important:

> The HTML page is allowed to be visually simple, but its data must come from real C++ execution.

## AI Agent Integration

The company does not need a generic chatting Agent here. The useful Agent is a workflow Agent for game development.

Agent should be able to:

- call C++ CLI
- run scenario tests
- run regression suite
- replay failed cases
- read JSON report
- read trace file
- explain first failure in natural language
- suggest next debugging step

Example user request:

```text
Check whether the latest GameHarness change caused a gameplay regression.
```

Expected Agent workflow:

```text
1. run_game_regression
2. read_report
3. if failed, replay_failed_case
4. read_trace
5. summarize failure step, status, state hash, and likely cause
```

Example final Agent answer:

```text
Regression suite finished: 12 passed, 1 failed.
The first failure is level_042 at step 17.
Expected status was running, actual status became lost.
The slot count reached capacity after action 6.
Next check should focus on match removal after the third red object.
```

## Current MVP Status

✅ Implemented:

- C++17 + CMake + GoogleTest + nlohmann/json
- `GameEngine` (finite-slot matching, win/loss)
- CLI: `demo`, `run`, `replay`, `test`
- `.replay` files + JSON scenario files
- Trace output (`--trace`)
- JSON report (`--report`)
- HTML report (`--html-report`)
- Demo Console page (`demo-ui/index.html`)
- 13 GoogleTest unit tests
- Python bridge (`agent_adapter.py`)
- mini-agent skill integration (`gameharness_skill.py`)

## Quick Start

```powershell
# Build
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build

# Run tests
ctest --test-dir build --output-on-failure

# Generate reports
.\build\gameharness.exe test scenarios --html-report output\demo-report.html
.\build\gameharness.exe run 0 1 2 --trace output\trace.json

# Open Demo Console
start demo-ui\index.html
```

## Roadmap

### Phase 1: Make C++ Harness Credible

Goal: prove C++ and testing infrastructure basics.

- clean C++ GameEngine
- scenario execution
- replay
- regression suite
- CTest
- GitHub Actions
- JSON report
- HTML report

### Phase 2: Build HR Demo Console

Goal: make the project understandable in 30 seconds.

- visual board and slot state
- run scenario button
- replay button
- regression button
- pass / fail summary
- trace panel
- report link
- short explanation text

Possible implementation choices:

- static HTML generated by C++ as first version
- later interactive page backed by a small local server
- or a page inside `mini-agent` frontend that calls GameHarness tools

Do not spend too much time on decoration before the C++ workflow is real.

### Phase 3: Improve Scenario And Debugging

Goal: make it feel like real game development tooling.

- JSON scenario format
- named levels
- expected status
- expected state hash
- state snapshots
- `dump-state`
- first mismatch detection
- baseline vs current report

### Phase 4: Add Agent Workflow

Goal: show AI Agent landing in game R&D workflow.

- `mini-agent` calls GameHarness CLI
- Agent reads report and trace
- Agent explains regression result
- Agent suggests next debugging step
- Demo Console includes Agent analysis panel

## What Other AI Assistants Should Do Next

If another AI assistant reads this README, it should not change the project direction.

Do this:

1. Keep `GameHarness` as the C++ core project.
2. Keep `mini-agent` as the Python Agent orchestration project.
3. Improve C++ Harness features before adding decorative UI.
4. Build a Demo Console that visualizes real C++ output.
5. Add Agent integration after CLI/report/trace are stable.
6. Keep the project interview-friendly and easy to explain.

Do not do this:

1. Do not turn the project into only a small game.
2. Do not rewrite mini-agent in C++.
3. Do not make a pretty page with fake data.
4. Do not merge both projects into one messy repository.
5. Do not claim features are complete before they are runnable.

## Interview Pitch

Short English pitch:

> GameHarness is a C++ headless testing and debugging harness for casual game logic. It separates game rules from UI, executes deterministic scenarios, supports replay and regression validation, generates trace/report output, and can be called by an AI Agent to automate failure analysis.

Chinese pitch:

> 这个项目不是普通小游戏，而是面向游戏研发流程的 C++ Harness 和 Demo Console。我用 C++ 实现可重复执行的游戏逻辑、CLI、Replay、回归测试、Trace 和报告输出，再让现有 mini-agent 调用它做自动化分析。页面负责让 HR 看懂，C++ 负责真实执行，Agent 负责解释测试和失败原因。

## What This Project Proves

- I can write and organize a C++ project.
- I can use CMake and CTest.
- I can separate game logic from UI.
- I understand headless Harness design.
- I can build CLI tools for development workflows.
- I can implement replay and regression validation.
- I can produce trace and report outputs for debugging.
- I can build an HR-friendly demo page from real tool output.
- I can connect AI Agent workflows with C++ game development infrastructure.
