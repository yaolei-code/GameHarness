# GameHarness

一个以 C++ 为主的休闲游戏研发自动化 Harness 原型。它把游戏规则与 UI 分离，支持 Headless 运行、可重复动作执行、状态哈希和基础回归测试。

## 项目定位

这是独立于 `mini-agent` 的 C++ 工具链项目。两个项目通过 CLI/JSON 连接：GameHarness 负责可靠执行和诊断，Python Agent 负责工具编排和自然语言分析。

详细架构见 [docs/architecture.md](docs/architecture.md)。构建完成后可运行 `powershell -ExecutionPolicy Bypass -File scripts/demo.ps1` 做一次完整演示。

## 当前能力

- C++17 游戏核心：有限槽位、三消、胜负状态
- Headless CLI：`demo`、`run`、`replay`
- State hash：用于回放和回归结果比较
- CTest 单元测试

## 构建与运行

```powershell
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
.
build\Debug\gameharness.exe demo
```

Replay 文件当前使用空白分隔的动作索引，便于先验证确定性执行；后续会升级为 JSON 场景和结构化报告。

`scenarios/pass` 是稳定通过的演示集；根目录下的 `failure.replay` 是故障回归夹具，用于验证失败退出码和诊断输出。

机器调用可使用 JSON 输出：

```powershell
.\build\Debug\gameharness.exe run 0 1 2 --json
```

最后一行会返回 `status`、`step` 和 `state_hash`，Python bridge 会自动解析。

架构方向：Python Agent 保留为编排层，通过 CLI 调用这个 C++ Harness。`agent_adapter.py` 提供了最小 Python bridge，后续可在 `mini-agent` 中包装为正式 tool。

## Git 状态

本目录是独立 Git 仓库，便于单独展示 C++ 工程能力；`mini-agent` 的历史和运行环境不会被这个实验项目污染。
