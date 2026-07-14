# GameHarness

> 面向游戏研发流程的 C++ 自动化测试与调试工具链原型。它不是给玩家玩的小游戏，而是给研发团队使用的 Harness、Replay、回归测试和 Agent 调试控制台。

[![构建状态](https://github.com/yaolei-code/GameHarness/actions/workflows/build.yml/badge.svg)](https://github.com/yaolei-code/GameHarness/actions/workflows/build.yml)
![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus)
![CMake](https://img.shields.io/badge/构建-CMake-064F8C?logo=cmake)
![GoogleTest](https://img.shields.io/badge/测试-GoogleTest-34A853)
![Agent](https://img.shields.io/badge/AI_Agent-集成原型-4F46E5)

**GitHub 仓库：** https://github.com/yaolei-code/GameHarness

**演示页面：** https://yaolei-code.github.io/GameHarness/

![项目总览](docs/assets/overview.svg)

## 演示预览

### Demo Console 页面

![Demo Console 截图](docs/assets/demo-console.svg)

### 执行流程动图

![GameHarness 流程动图](docs/assets/demo-flow.gif)

## 这个项目是什么

普通小游戏的流程通常是：

```text
玩家点击 -> 画面变化 -> 人眼判断有没有 bug
```

GameHarness 的流程是：

```text
场景文件 / Replay
    -> C++ GameHarness 自动执行
    -> 输出状态、Trace、Hash、回归测试报告
    -> Demo Console 展示结果
    -> mini-agent 后续可读取结果并解释失败原因
```

一句话概括：

> C++ 负责真实运行和测试，页面负责让 HR / 面试官看懂，Agent 负责自动化分析。

## 为什么做这个项目

目标岗位偏工具链、测试基础设施和游戏研发效率方向。这个项目不是为了证明“会写一个小游戏”，而是为了证明：

- 能用 C++ 写可测试的游戏逻辑核心
- 能把游戏逻辑和 UI 分离，做 Headless Harness
- 能做 CLI 工具、Replay、自动化测试和回归验证
- 能输出 Trace / JSON / HTML 报告，支持调试和 CI
- 能把 AI Agent 接入研发流程，让 Agent 调用工具并解释结果

| 岗位方向 | GameHarness 对应能力 |
|---|---|
| C++ 游戏引擎侧能力扩展 | `GameEngine`、状态建模、确定性执行 |
| 游戏客户端 Harness | 不依赖 UI 的 Headless Runtime |
| CLI 工具开发 | `gameharness demo/run/replay/test` |
| 自动化测试 | GoogleTest + CTest + GitHub Actions |
| 回归验收 | `.replay`、JSON 场景、报告输出 |
| 运行时调试 | Trace、state hash、失败复现 |
| AI Agent 落地 | Python bridge / mini-agent 调用 C++ CLI |

## 当前能力

| 模块 | 能力 | 状态 |
|---|---|---|
| 游戏核心 | 棋盘选择、槽位匹配、三消、胜负判定、状态哈希 | 已完成 |
| CLI 工具 | `demo` / `run` / `replay` / `test` | 已完成 |
| Replay | 从 `.replay` 文件复现动作序列 | 已完成 |
| JSON 场景 | 用 `.json` 定义关卡、动作、预期结果 | 已完成 |
| 单元测试 | GoogleTest，13 个测试用例 | 已完成 |
| Trace | 每步记录 action、状态、hash | 已完成 |
| JSON 报告 | `--report` 输出机器可读报告 | 已完成 |
| HTML 报告 | `--html-report` 生成中英双语报告页 | 已完成 |
| Demo Console | 交互式网页，展示游戏状态、回归结果和 Agent 说明 | 已完成 |
| Agent 工作流 | mini-agent 调用入口已具备，完整自动诊断是下一阶段 | 原型阶段 |

## 架构

```text
Demo Console / GitHub Pages
        |
        v
HR / 面试官可以直接看到演示流程
        |
        v
C++ GameHarness CLI
        |
        +-- GameEngine：确定性游戏状态和规则
        +-- Replay：复现动作序列
        +-- Regression：批量运行场景
        +-- Trace / Report：输出 JSON 和 HTML 报告
        |
        v
Python mini-agent bridge
        |
        v
自然语言解释和调试建议
```

## 快速开始

```powershell
# 配置和构建
cmake -S . -B build
cmake --build build

# 运行单元测试
ctest --test-dir build --output-on-failure

# 运行 CLI demo
.\build\gameharness.exe demo

# 运行回归测试并生成报告
.\build\gameharness.exe test scenarios --report output\regression-report.json --html-report output\demo-report.html

# 生成 Trace
.\build\gameharness.exe run 0 1 2 --trace output\trace.json

# 打开可视化演示页
start demo-ui\index.html
```

如果 Windows 上已经通过 Scoop 安装 CMake，但 PowerShell 找不到 `cmake`，可以临时加入 PATH：

```powershell
$env:PATH = "C:\Users\29480\scoop\apps\cmake\3.29.3\bin;" + $env:PATH
```

## CLI 示例

```powershell
.\build\gameharness.exe run 0 1 2 --json
.\build\gameharness.exe replay scenarios\win.replay
.\build\gameharness.exe test scenarios\json --report output\regression-report.json
.\build\gameharness.exe test scenarios --html-report output\demo-report.html
```

JSON 场景示例：

```json
{
  "name": "basic_win",
  "board": ["red", "red", "red"],
  "actions": [0, 1, 2],
  "expected": "win"
}
```

## 项目结构

```text
GameHarness/
├── include/                    C++ 头文件
│   └── game_engine.h
├── src/                        C++ 运行时和 CLI
│   ├── game_engine.cpp
│   └── main.cpp
├── tests/                      GoogleTest 单元测试
│   └── game_engine_test.cpp
├── scenarios/                  Replay 和 JSON 场景
├── demo-ui/                    GitHub Pages 演示页面
│   └── index.html
├── docs/assets/                README 图片和动图
├── scripts/demo.ps1            本地演示脚本
├── agent_adapter.py            给 mini-agent 调用的 Python 桥接
└── CMakeLists.txt
```

## 和 mini-agent 的关系

`GameHarness` 和 `mini-agent` 是两个独立项目：

```text
mini-agent
    -> subprocess 调用
GameHarness C++ CLI
    -> 执行场景 / Replay / 回归测试
JSON 结果 + Trace + Report
    -> mini-agent 读取并总结
```

这样设计的好处是：C++ 运行时可以独立构建和测试，同时又能展示 AI Agent 如何落地到游戏研发流程中。

## 30 秒面试介绍

> 我做了一个 C++ 游戏研发测试工具。游戏核心用 C++17 实现，可以不依赖 UI 单独运行。围绕它我做了 CLI、Replay 回放、回归测试、Trace 记录、JSON/HTML 报告和 GitHub Pages 演示页。它不是普通小游戏，而是模拟游戏研发里的 Harness 和测试基础设施；后续 mini-agent 可以调用这个 C++ CLI，自动分析测试失败原因。

## 下一步计划

- 增加 `dump-state` 命令，用于查看每一步状态。
- 增加 expected-vs-actual mismatch 对比报告。
- 让 Demo Console 读取真实生成的 JSON 报告，而不是静态示例数据。
- 接入 `mini-agent`，在页面里展示真实的 Agent 自动分析结果。

## License

MIT

