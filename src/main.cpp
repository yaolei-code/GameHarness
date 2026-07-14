#include "game_engine.h"

#include <nlohmann/json.hpp>

#include <filesystem>
#include <functional>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace gameharness;

namespace {

struct TraceStep {
    std::size_t action{};
    std::string message;
    std::string status;
    std::string hash;
    std::size_t step{};
};

struct CaseResult {
    std::string name;
    bool ok{};
    std::string status;
    std::string hash;
    std::size_t steps{};
};

std::string json_escape(const std::string& value) {
    std::ostringstream out;
    for (const char ch : value) {
        if (ch == '"' || ch == '\\') out << '\\' << ch;
        else if (ch == '\n') out << "\\n";
        else out << ch;
    }
    return out.str();
}

std::string html_escape(const std::string& value) {
    std::ostringstream out;
    for (const char ch : value) {
        if (ch == '&') out << "&amp;";
        else if (ch == '<') out << "&lt;";
        else if (ch == '>') out << "&gt;";
        else if (ch == '"') out << "&quot;";
        else out << ch;
    }
    return out.str();
}

bool write_trace(const std::filesystem::path& path, const std::vector<TraceStep>& trace) {
    if (path.has_parent_path()) std::filesystem::create_directories(path.parent_path());
    std::ofstream output(path);
    if (!output) return false;
    output << "{\n  \"steps\": [\n";
    for (std::size_t i = 0; i < trace.size(); ++i) {
        const auto& step = trace[i];
        output << "    {\"step\":" << step.step
               << ",\"action\":" << step.action
               << ",\"status\":\"" << step.status
               << "\",\"state_hash\":\"" << step.hash
               << "\",\"message\":\"" << json_escape(step.message) << "\"}";
        if (i + 1 < trace.size()) output << ",";
        output << "\n";
    }
    output << "  ]\n}\n";
    return true;
}

bool write_report(const std::filesystem::path& path, const std::vector<CaseResult>& cases,
                  std::size_t passed, std::size_t failed) {
    if (path.has_parent_path()) std::filesystem::create_directories(path.parent_path());
    std::ofstream output(path);
    if (!output) return false;
    output << "{\n  \"total\": " << (passed + failed)
           << ",\n  \"passed\": " << passed
           << ",\n  \"failed\": " << failed
           << ",\n  \"cases\": [\n";
    for (std::size_t i = 0; i < cases.size(); ++i) {
        const auto& item = cases[i];
        output << "    {\"name\":\"" << json_escape(item.name)
               << "\",\"ok\":" << (item.ok ? "true" : "false")
               << ",\"status\":\"" << item.status
               << "\",\"steps\":" << item.steps
               << ",\"state_hash\":\"" << item.hash << "\"}";
        if (i + 1 < cases.size()) output << ",";
        output << "\n";
    }
    output << "  ]\n}\n";
    return true;
}

bool write_html_report(const std::filesystem::path& path, const std::vector<CaseResult>& cases,
                       std::size_t passed, std::size_t failed) {
    if (path.has_parent_path()) std::filesystem::create_directories(path.parent_path());
    std::ofstream output(path);
    if (!output) return false;
    const auto total = passed + failed;
    const auto pass_rate = total == 0 ? 0 : static_cast<int>((passed * 100) / total);
    output << "<!doctype html>\n<html lang=\"zh-CN\">\n<head>\n"
           << "<meta charset=\"utf-8\">\n"
           << "<meta name=\"viewport\" content=\"width=device-width, initial-scale=1\">\n"
           << "<title>GameHarness — C++ Harness Regression Report</title>\n"
           << "<style>\n"
           << ":root{font-family:Inter,Segoe UI,Microsoft YaHei,PingFang SC,Arial,sans-serif;color:#1f2937;background:#f7f7fb;}\n"
           << "body{margin:0;padding:32px;}\n"
           << "main{max-width:1040px;margin:0 auto;}\n"
           << "header{display:flex;justify-content:space-between;align-items:flex-start;margin-bottom:24px;flex-wrap:wrap;gap:8px;}\n"
           << "h1{font-size:34px;margin:0 0 8px;letter-spacing:0;}\n"
           << "p{line-height:1.6;color:#4b5563;}\n"
           << ".lang-btn{padding:6px 14px;border:1px solid #d1d5db;border-radius:20px;background:#fff;cursor:pointer;font-size:13px;font-weight:600;color:#4f46e5;white-space:nowrap;}\n"
           << ".lang-btn:hover{background:#eef2ff;}\n"
           << ".grid{display:grid;grid-template-columns:repeat(4,minmax(0,1fr));gap:12px;margin:22px 0;}\n"
           << ".metric{background:white;border:1px solid #e5e7eb;border-radius:8px;padding:16px;}\n"
           << ".metric b{display:block;font-size:28px;color:#111827;margin-top:6px;}\n"
           << ".panel{background:white;border:1px solid #e5e7eb;border-radius:8px;padding:18px;margin-top:16px;}\n"
           << "table{width:100%;border-collapse:collapse;font-size:14px;}\n"
           << "th,td{text-align:left;padding:11px;border-bottom:1px solid #e5e7eb;}\n"
           << "th{color:#6b7280;font-weight:600;}\n"
           << ".ok{color:#047857;font-weight:700;}.fail{color:#b91c1c;font-weight:700;}\n"
           << ".tag{display:inline-block;border-radius:999px;padding:3px 9px;background:#eef2ff;color:#3730a3;font-size:12px;}\n"
           << "code{background:#f3f4f6;border-radius:6px;padding:2px 5px;}\n"
           << "@media(max-width:760px){body{padding:18px}.grid{grid-template-columns:1fr 1fr}h1{font-size:28px}}\n"
           << "</style>\n</head>\n<body><main>\n"
           << "<header><div><span class=\"tag\">C++ Harness Demo</span>\n"
           << "<h1 data-i18n=\"title\">GameHarness 回归测试报告</h1>\n"
           << "<p data-i18n=\"subtitle\">C++ Headless 游戏测试与调试 Harness — 本页面由 C++ CLI 在运行回放场景后自动生成。</p></div>\n"
           << "<button class=\"lang-btn\" onclick=\"toggleLang()\" id=\"langBtn\">EN</button></header>\n"
           << "<section class=\"grid\">\n"
           << "<div class=\"metric\"><span data-i18n=\"total\">总计</span><b>" << total << "</b></div>\n"
           << "<div class=\"metric\"><span data-i18n=\"passed\">通过</span><b>" << passed << "</b></div>\n"
           << "<div class=\"metric\"><span data-i18n=\"failed\">失败</span><b>" << failed << "</b></div>\n"
           << "<div class=\"metric\"><span data-i18n=\"rate\">通过率</span><b>" << pass_rate << "%</b></div>\n"
           << "</section>\n"
           << "<section class=\"panel\"><h2 data-i18n=\"provesTitle\">这个项目证明了什么</h2>\n"
           << "<p data-i18n=\"provesP1\">C++ 运行时可以在不依赖 UI 的情况下执行游戏场景，生成稳定的状态哈希，并输出机器可读的结果供 CI 和 AI Agent 分析。</p>\n"
           << "<p data-i18n=\"provesP2\">典型工作流：<code>gameharness test scenarios/ --html-report output/demo-report.html</code></p></section>\n"
           << "<section class=\"panel\"><h2 data-i18n=\"resultTitle\">场景测试结果</h2><table><thead><tr>"
           << "<th data-i18n=\"colScenario\">场景</th>"
           << "<th data-i18n=\"colResult\">结果</th>"
           << "<th data-i18n=\"colState\">游戏状态</th>"
           << "<th data-i18n=\"colSteps\">步数</th>"
           << "<th data-i18n=\"colHash\">状态哈希</th>"
           << "</tr></thead><tbody>\n";
    for (const auto& item : cases) {
        output << "<tr><td>" << html_escape(item.name) << "</td><td class=\""
               << (item.ok ? "ok\">PASS" : "fail\">FAIL") << "</td><td>"
               << "<span data-i18n-status=\"" << html_escape(item.status) << "\">"
               << html_escape(item.status) << "</span></td><td>" << item.steps << "</td><td><code>"
               << html_escape(item.hash) << "</code></td></tr>\n";
    }
    output << "</tbody></table></section>\n"
           << "<section class=\"panel\"><h2 data-i18n=\"boundaryTitle\">项目边界</h2>\n"
           << "<p data-i18n=\"boundaryP\"><strong>GameHarness</strong> 负责 C++ 游戏运行时、回放、回归测试和调试输出。<strong>mini-agent</strong> 以工具形式调用此 CLI，用自然语言解释结果。</p>\n"
           << "</section>\n"
           << "</main>\n"
           << "<script>\n"
           << "var I18N={zh:{title:'GameHarness 回归测试报告',subtitle:'C++ Headless 游戏测试与调试 Harness — 本页面由 C++ CLI 在运行回放场景后自动生成。',"
           << "total:'总计',passed:'通过',failed:'失败',rate:'通过率',"
           << "provesTitle:'这个项目证明了什么',"
           << "provesP1:'C++ 运行时可以在不依赖 UI 的情况下执行游戏场景，生成稳定的状态哈希，并输出机器可读的结果供 CI 和 AI Agent 分析。',"
           << "provesP2:'典型工作流：<code>gameharness test scenarios/ --html-report output/demo-report.html</code>',"
           << "resultTitle:'场景测试结果',colScenario:'场景',colResult:'结果',colState:'游戏状态',colSteps:'步数',colHash:'状态哈希',"
           << "boundaryTitle:'项目边界',"
           << "boundaryP:'<strong>GameHarness</strong> 负责 C++ 游戏运行时、回放、回归测试和调试输出。<strong>mini-agent</strong> 以工具形式调用此 CLI，用自然语言解释结果。',"
           << "status_won:'胜利',status_lost:'失败',status_running:'运行中'},"
           << "en:{title:'GameHarness Regression Report',subtitle:'A C++ headless testing and debugging harness for casual game logic. This page is generated by the C++ CLI after running deterministic replay scenarios.',"
           << "total:'Total cases',passed:'Passed',failed:'Failed',rate:'Pass rate',"
           << "provesTitle:'What this proves',"
           << "provesP1:'The C++ runtime can execute game scenarios without UI, produce stable state hashes, and expose machine-readable results for CI and AI Agent analysis.',"
           << "provesP2:'Typical workflow: <code>gameharness test scenarios/ --html-report output/demo-report.html</code>',"
           << "resultTitle:'Scenario Results',colScenario:'Scenario',colResult:'Result',colState:'Game state',colSteps:'Steps',colHash:'State hash',"
           << "boundaryTitle:'Project Boundary',"
           << "boundaryP:'<strong>GameHarness</strong> owns C++ game runtime, replay, regression and debug output. <strong>mini-agent</strong> calls this CLI and explains results in natural language.',"
           << "status_won:'won',status_lost:'lost',status_running:'running'}};"
           << "var lang=localStorage.getItem('ghr_lang')||'zh';"
           << "function t(k){return (I18N[lang]&&I18N[lang][k])||k;}"
           << "function toggleLang(){lang=lang==='zh'?'en':'zh';localStorage.setItem('ghr_lang',lang);applyLang();}"
           << "function applyLang(){"
           << "document.querySelectorAll('[data-i18n]').forEach(function(el){var v=t(el.getAttribute('data-i18n'));if(v){if(v.indexOf('<')===0)el.innerHTML=v;else el.textContent=v;}});"
           << "document.querySelectorAll('[data-i18n-status]').forEach(function(el){var s=el.getAttribute('data-i18n-status');var k='status_'+s;el.textContent=(I18N[lang]&&I18N[lang][k])||s;});"
           << "document.getElementById('langBtn').textContent=lang==='zh'?'EN':'中';}"
           << "applyLang();"
           << "</script>\n"
           << "</body></html>\n";
    return true;
}

std::vector<std::size_t> read_actions(const std::filesystem::path& path) {
    std::ifstream input(path);
    std::vector<std::size_t> actions;
    std::size_t action = 0;
    while (input >> action) actions.push_back(action);
    return actions;
}

struct Scenario {
    std::string name;
    std::vector<std::string> board;
    std::vector<std::size_t> actions;
    std::string expected;
};

std::vector<Scenario> load_json_scenarios(const std::filesystem::path& path) {
    std::ifstream input(path);
    if (!input) return {};
    auto json = nlohmann::json::parse(input, nullptr, false);
    if (json.is_discarded()) return {};
    std::vector<Scenario> scenarios;
    std::function<void(const nlohmann::json&, const std::string&)> parse_one =
        [&](const nlohmann::json& item, const std::string& fallback_name) {
        Scenario sc;
        sc.name = item.value("name", fallback_name);
        if (item.contains("board") && item["board"].is_array())
            for (const auto& b : item["board"]) sc.board.push_back(b.get<std::string>());
        if (item.contains("actions") && item["actions"].is_array())
            for (const auto& a : item["actions"]) sc.actions.push_back(a.get<std::size_t>());
        sc.expected = item.value("expected", "win");
        scenarios.push_back(sc);
    };
    if (json.is_array()) {
        for (const auto& item : json) parse_one(item, path.filename().string());
    } else if (json.is_object()) {
        parse_one(json, path.filename().string());
    }
    return scenarios;
}

bool match_expected(GameStatus status, const std::string& expected) {
    if (expected == "win") return status == GameStatus::Won;
    if (expected == "lost") return status == GameStatus::Lost;
    return status == GameStatus::Running;
}

} // namespace

int main(int argc, char** argv) {
    if (argc < 2 || std::string(argv[1]) == "help") {
        std::cout << "GameHarness 0.2\n"
                  << "Usage: gameharness demo\n"
                  << "       gameharness run <indices...> [--json] [--trace file]\n"
                  << "       gameharness replay <file> [--json] [--trace file]\n"
                  << "       gameharness test <directory> [--json] [--report file] [--html-report file]\n";
        return 0;
    }
    bool json_output = false;
    std::string trace_path;
    std::string report_path;
    std::string html_report_path;
    std::vector<std::string> positional;
    for (int i = 2; i < argc; ++i) {
        const std::string arg = argv[i];
        if (arg == "--json") {
            json_output = true;
        } else if (arg == "--trace" && i + 1 < argc) {
            trace_path = argv[++i];
        } else if (arg == "--report" && i + 1 < argc) {
            report_path = argv[++i];
        } else if (arg == "--html-report" && i + 1 < argc) {
            html_report_path = argv[++i];
        } else {
            positional.push_back(arg);
        }
    }
    GameEngine engine;
    engine.load_level({"red", "blue", "red", "green", "red"});
    if (std::string(argv[1]) == "demo") {
        for (std::size_t index : {0u, 1u, 2u, 3u, 4u}) {
            auto result = engine.select(index);
            std::cout << "[step " << engine.state().step << "] " << result.message << "\n";
        }
        std::cout << "Result: " << status_name(engine.state().status)
                  << "\nState hash: " << engine.state_hash() << "\n";
        return engine.is_lost() ? 2 : 0;
    } else if (std::string(argv[1]) == "test") {
        if (positional.size() != 1) { std::cerr << "test requires a directory\n"; return 1; }
        std::size_t passed = 0, failed = 0;
        std::vector<CaseResult> cases;
        for (const auto& entry : std::filesystem::recursive_directory_iterator(positional[0])) {
            const auto ext = entry.path().extension().string();
            if (ext == ".replay") {
                GameEngine scenario;
                scenario.load_level({"red", "red", "red"});
                bool ok = true;
                for (const auto action : read_actions(entry.path())) {
                    if (!scenario.select(action).accepted) { ok = false; break; }
                }
                ok = ok && scenario.is_won();
                cases.push_back({entry.path().filename().string(), ok,
                                 status_name(scenario.state().status),
                                 scenario.state_hash(), scenario.state().step});
                if (!json_output) {
                    std::cout << (ok ? "PASS " : "FAIL ") << entry.path().filename().string()
                              << " status=" << status_name(scenario.state().status)
                              << " hash=" << scenario.state_hash() << "\n";
                }
                if (ok) ++passed; else ++failed;
            } else if (ext == ".json") {
                for (const auto& sc : load_json_scenarios(entry.path())) {
                    auto board = sc.board.empty()
                        ? std::vector<std::string>{"red", "red", "red"} : sc.board;
                    GameEngine scenario;
                    scenario.load_level(board);
                    bool ok = true;
                    for (const auto action : sc.actions) {
                        if (!scenario.select(action).accepted) {
                            if (sc.expected == "lost" && scenario.is_lost()) break;
                            ok = false; break;
                        }
                    }
                    ok = ok && match_expected(scenario.state().status, sc.expected);
                    auto name = sc.name.empty() ? entry.path().filename().string() : sc.name;
                    cases.push_back({name, ok, status_name(scenario.state().status),
                                     scenario.state_hash(), scenario.state().step});
                    if (!json_output) {
                        std::cout << (ok ? "PASS " : "FAIL ") << name
                                  << " status=" << status_name(scenario.state().status)
                                  << " hash=" << scenario.state_hash() << "\n";
                    }
                    if (ok) ++passed; else ++failed;
                }
            }
        }
        if (!report_path.empty() && !write_report(report_path, cases, passed, failed)) {
            std::cerr << "cannot write report file\n"; return 1;
        }
        if (!html_report_path.empty() && !write_html_report(html_report_path, cases, passed, failed)) {
            std::cerr << "cannot write html report file\n"; return 1;
        }
        if (json_output) {
            std::cout << "{\"passed\":" << passed << ",\"failed\":" << failed
                      << ",\"total\":" << (passed + failed) << "}\n";
        } else {
            std::cout << "Summary: " << passed << " passed, " << failed << " failed\n";
        }
        return failed == 0 ? 0 : 2;
    } else if (std::string(argv[1]) == "run" || std::string(argv[1]) == "replay") {
        std::vector<std::size_t> actions;
        if (std::string(argv[1]) == "replay") {
            if (positional.size() != 1) { std::cerr << "replay requires a file\n"; return 1; }
            if (!std::filesystem::exists(positional[0])) { std::cerr << "cannot open replay file\n"; return 1; }
            actions = read_actions(positional[0]);
        } else {
            for (const auto& action_arg : positional) {
                try {
                    actions.push_back(static_cast<std::size_t>(std::stoul(action_arg)));
                } catch (const std::exception&) {
                    std::cerr << "invalid action index: " << action_arg << "\n";
                    return 1;
                }
            }
        }
        std::vector<TraceStep> trace;
        for (const auto index : actions) {
            auto result = engine.select(index);
            trace.push_back({index, result.message, status_name(engine.state().status),
                             engine.state_hash(), engine.state().step});
            if (!result.accepted) { std::cerr << "FAIL: " << result.message << "\n"; return 2; }
            if (!json_output) {
                std::cout << "[step " << engine.state().step << "] " << result.message
                          << " hash=" << engine.state_hash() << "\n";
            }
        }
        if (!trace_path.empty() && !write_trace(trace_path, trace)) {
            std::cerr << "cannot write trace file\n"; return 1;
        }
    } else { std::cerr << "Unknown command\n"; return 1; }
    if (json_output) {
        std::cout << "{\"status\":\"" << status_name(engine.state().status)
                  << "\",\"step\":" << engine.state().step
                  << ",\"state_hash\":\"" << engine.state_hash() << "\"}\n";
    } else {
        std::cout << "Result: " << status_name(engine.state().status)
                  << "\nState hash: " << engine.state_hash() << "\n";
    }
    return engine.is_lost() ? 2 : 0;
}
