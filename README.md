# 🎮 GameHarness

**C++ 休闲游戏自动化测试与调试工具链**

> 不是给玩家玩的小游戏，而是给游戏研发团队用的测试和调试工具台。

## 在线演示

🔗 **Demo Console（交互式）**：https://yaolei-code.github.io/GameHarness/

📄 **回归测试报告（静态）**：打开 `output/demo-report.html`

---

## 一句话说清这个项目

正常玩游戏：鼠标点 → 画面动 → 眼睛看有没有 bug。

GameHarness：把操作步骤写在文件里 → C++ 自动执行 → 告诉你通过还是失败 → 每一步都有记录 → AI 还能帮你分析结果。

它就做三件事：**自动跑测试、精确复现 bug、让 AI 帮你解读结果**。

---

## 为什么不做贪吃蛇、五子棋

目标岗位要的不是"会写游戏"，而是：

- 能不能用 C++ 做游戏研发工具链
- 能不能做自动化测试和回归验证
- 能不能把 AI Agent 接入研发流程

这个项目用一个很简单的三消游戏规则，证明了上面每一项能力。

---

## 项目结构

```
GameHarness/
├── include/                    头文件
│   └── game_engine.h          游戏引擎接口
├── src/                        源代码
│   ├── game_engine.cpp        游戏核心（规则、状态、哈希）
│   └── main.cpp               CLI 命令行工具
├── tests/                      单元测试
│   └── game_engine_test.cpp   GoogleTest（13 个用例）
├── scenarios/                  测试场景
│   ├── pass/win.replay        通关场景
│   ├── failure.replay         失败场景（预期内）
│   └── json/                   JSON 格式场景
├── demo-ui/                    演示页面
│   └── index.html             交互式 Demo Console（中英双语）
├── output/                     生成的报告
│   └── demo-report.html       C++ 自动生成的回归报告
├── CMakeLists.txt              CMake 构建
└── agent_adapter.py            Python 桥接（供 mini-agent 调用）
```

---

## 快速开始

```powershell
# 构建
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build

# 跑测试
ctest --test-dir build --output-on-failure

# 生成报告
.\build\gameharness.exe test scenarios --html-report output\demo-report.html

# 打开演示页面
start demo-ui\index.html
```

---

## 当前能力

| 模块 | 内容 | 状态 |
|------|------|------|
| 游戏核心 | 棋盘选择、槽位匹配、三消、胜负判定、状态哈希 | ✅ |
| CLI 工具 | `demo` / `run` / `replay` / `test` | ✅ |
| JSON 场景 | `.json` 文件定义关卡和预期结果 | ✅ |
| 单元测试 | GoogleTest，13 个用例 | ✅ |
| Trace | 每步记录 action、状态、哈希 | ✅ |
| JSON 报告 | `--report` 输出机器可读报告 | ✅ |
| HTML 报告 | `--html-report` 自动生成带样式报告（中英双语） | ✅ |
| Demo Console | 交互式网页，能玩、能看测试结果 | ✅ |
| Agent 集成 | Python bridge / mini-agent 调用入口已具备；完整自动诊断 workflow 是下一阶段 | ⚠️ |

---

## CLI 命令

```powershell
# 自动演示 5 步
.\build\gameharness.exe demo

# 手动指定操作序列
.\build\gameharness.exe run 0 1 2

# JSON 输出（供 Agent 调用）
.\build\gameharness.exe run 0 1 2 --json

# 从文件回放
.\build\gameharness.exe replay scenarios\win.replay

# 批量回归测试
.\build\gameharness.exe test scenarios

# 生成 HTML 报告
.\build\gameharness.exe test scenarios --html-report output\demo-report.html

# 输出每步 Trace
.\build\gameharness.exe run 0 1 2 --trace output\trace.json
```

---

## 技术栈

```
C++17 · CMake · GoogleTest · nlohmann/json · MinGW · GitHub Actions
```

Agent 侧：Python · FastAPI · mini-agent（独立项目）

---

## 面试 30 秒介绍

> 我做了一个 C++ 游戏研发测试工具。游戏核心用 C++17 写，可以不依赖画面单独运行。围绕它构建了 CLI 命令行、Replay 回放、回归测试和 Trace 记录。每一步执行都有哈希，测试结果可以生成结构化报告。我还把自己之前做的 AI Agent 接进来，让 Agent 自动分析测试失败原因。

---

## 与 mini-agent 的关系

```
mini-agent（Python AI Agent 平台）
    ↓  调用 subprocess
GameHarness CLI（C++）
    ↓  执行、记录、输出
JSON 结果 / Trace / HTML 报告
    ↓  回传
mini-agent 用自然语言解释结果
```

两个独立仓库，通过 CLI + JSON 连接，互不 import 对方代码。

---

## License

MIT
