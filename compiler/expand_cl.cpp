#include <cctype>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <regex>
#include <string>
#include <vector>

namespace fs = std::filesystem;

static std::string trim(const std::string& s) {
    const auto start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    const auto end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

static int run_cmd(const std::string& cmd) {
    std::cout << "[CodeLion] > " << cmd << "\n";
    return std::system(cmd.c_str());
}

static void write_pwa_shell(const fs::path& pwa_dir) {
    fs::create_directories(pwa_dir);

    std::ofstream manifest(pwa_dir / "manifest.json");
    manifest << R"({
  "name": "CodeLion Game",
  "short_name": "CodeLion",
  "start_url": "./index.html",
  "display": "standalone",
  "background_color": "#0F172A",
  "theme_color": "#0F172A",
  "orientation": "any",
  "icons": []
}
)";

    std::ofstream sw(pwa_dir / "sw.js");
    sw << R"(const CACHE = "codelion-pwa-v1";
const ASSETS = ["./", "./index.html", "./manifest.json"];
self.addEventListener("install", e => e.waitUntil(caches.open(CACHE).then(c => c.addAll(ASSETS))));
self.addEventListener("fetch", e => e.respondWith(caches.match(e.request).then(r => r || fetch(e.request))));
)";

    std::ofstream html(pwa_dir / "index.html");
    html << R"(<!DOCTYPE html>
<html lang="en">
<head>
  <meta charset="UTF-8" />
  <meta name="viewport" content="width=device-width, initial-scale=1.0, viewport-fit=cover" />
  <meta name="theme-color" content="#0F172A" />
  <link rel="manifest" href="./manifest.json" />
  <title>CodeLion — ConsciseLang PWA</title>
  <style>
    * { box-sizing: border-box; margin: 0; padding: 0; }
    body { background: #0F172A; color: #F8FAFC; font-family: system-ui, sans-serif; display: flex; flex-direction: column; align-items: center; justify-content: center; min-height: 100vh; padding: 16px; }
    #canvas-wrap { width: min(100vw - 32px, 1280px); aspect-ratio: 16 / 9; background: #1E293B; border: 1px solid #334155; border-radius: 8px; overflow: hidden; }
    canvas { width: 100%; height: 100%; display: block; }
    #key-bar { margin-top: 12px; display: flex; gap: 8px; flex-wrap: wrap; justify-content: center; }
    #api-key-input { background: #1E293B; color: #F8FAFC; border: 1px solid #334155; padding: 6px 10px; border-radius: 6px; width: 250px; }
    #save-key-btn { background: #38BDF8; color: #0F172A; border: none; padding: 6px 14px; border-radius: 6px; font-weight: 600; cursor: pointer; }
    .meta { margin-top: 10px; font-size: 0.8rem; color: #94A3B8; }
  </style>
</head>
<body>
  <div id="canvas-wrap"><canvas id="canvas" oncontextmenu="event.preventDefault()" tabindex="-1"></canvas></div>
  <div id="key-bar">
    <input id="api-key-input" type="password" placeholder="Gemma AI Studio API key (saved locally)" />
    <button id="save-key-btn">Save Key</button>
  </div>
  <div class="meta">Powered by CodeLion Engine &bull; ConsciseLang (.cl)</div>
  <script>
    if ("serviceWorker" in navigator) navigator.serviceWorker.register("./sw.js").catch(() => {});
    const input = document.getElementById("api-key-input"), btn = document.getElementById("save-key-btn"), K = "codelion_gemma_key";
    const s = localStorage.getItem(K); if (s) { input.value = s; btn.textContent = "Saved"; }
    btn.addEventListener("click", () => { const v = input.value.trim(); if (!v) return; localStorage.setItem(K, v); btn.textContent = "Saved"; });
  </script>
</body>
</html>
)";
}

static std::string apply_aliases(std::string line) {
    static const std::vector<std::pair<std::regex, std::string>> rules = {
        {std::regex(R"(\bdirlight\()"), "cl::dirlight(this, "},
        {std::regex(R"(\bpointlight\()"), "cl::pointlight(this, "},
        {std::regex(R"(\bentity\()"), "cl::entity(this, "},
        {std::regex(R"(\bsprite\()"), "cl::sprite(this, "},
        {std::regex(R"(\bcam\()"), "cl::cam(this, "},
        {std::regex(R"(\bbtn\()"), "cl::btn(this, "},
        {std::regex(R"(\blbl\()"), "cl::lbl(this, "},
        {std::regex(R"(\bmove\b)"), "cl::move"},
        {std::regex(R"(\brot\b)"), "cl::rot"},
        {std::regex(R"(\bscale\b)"), "cl::scale"},
        {std::regex(R"(\bcol\b)"), "cl::col"},
        {std::regex(R"(\bsound\b)"), "cl::sound"},
        {std::regex(R"(\bsave\b)"), "cl::save"},
        {std::regex(R"(\bload\b)"), "cl::load"},
        {std::regex(R"(\bprint\b)"), "cl::log"},
        {std::regex(R"(\bvec2\b)"), "ax::Vec2"},
        {std::regex(R"(\bvec3\b)"), "ax::Vec3"},
        {std::regex(R"(\bhide\(([^)]+)\))"), "$1->setVisible(false)"},
        {std::regex(R"(\bshow\(([^)]+)\))"), "$1->setVisible(true)"}
    };
    for (const auto& [pat, repl] : rules) {
        line = std::regex_replace(line, pat, repl);
    }
    static const std::regex held_re(R"(\bheld\(\"([a-zA-Z])\"\))");
    std::smatch m;
    while (std::regex_search(line, m, held_re)) {
        char key = static_cast<char>(std::toupper(m[1].str()[0]));
        std::string repl = std::string("cl::Input::held(ax::EventKeyboard::KeyCode::KEY_") + key + ")";
        line.replace(m.position(0), m.length(0), repl);
    }
    return line;
}

static int transpile_cl(const fs::path& input_cl, const fs::path& out_dir) {
    std::ifstream in(input_cl);
    if (!in) {
        std::cerr << "[CodeLion] Error: Cannot open " << input_cl << "\n";
        return 1;
    }
    fs::create_directories(out_dir);

    std::vector<std::string> members, init_lines, update_lines;
    bool in_update = false, in_click = false;
    std::string raw;
    static const std::regex click_re(R"(^on_click\((\w+)\):$)");
    static const std::regex assign_re(R"(^(\w+)\s*=\s*(.+)$)");

    while (std::getline(in, raw)) {
        std::string stripped = trim(raw);
        if (stripped.empty() || stripped[0] == '#') continue;

        if (stripped == "on_update:") {
            if (in_click) { init_lines.push_back("    });"); in_click = false; }
            in_update = true;
            continue;
        }
        std::smatch cm;
        if (std::regex_match(stripped, cm, click_re)) {
            if (in_click) init_lines.push_back("    });");
            in_update = false; in_click = true;
            init_lines.push_back("    if (" + cm[1].str() + ") " + cm[1].str() + "->addClickEventListener([this](ax::Object*) {");
            continue;
        }
        std::smatch am;
        if (!in_update && !in_click && std::regex_match(stripped, am, assign_re)) {
            std::string var_name = am[1].str();
            std::string rhs = apply_aliases(am[2].str());
            members.push_back("    decltype(" + rhs + ") " + var_name + " = nullptr;");
            init_lines.push_back("    " + var_name + " = " + rhs + ";");
            continue;
        }
        std::string line = apply_aliases(stripped);
        if (in_update) update_lines.push_back("    " + line + ";");
        else if (in_click) init_lines.push_back("        " + line + ";");
        else init_lines.push_back("    " + line + ";");
    }
    if (in_click) init_lines.push_back("    });");

    std::ofstream hpp(out_dir / "MainScene.hpp");
    hpp << "// Auto-generated by CodeLion Engine\n#pragma once\n#include \"CodeLion.hpp\"\n\nclass MainScene : public ax::Scene {\npublic:\n    CREATE_FUNC(MainScene);\n    bool init() override;\n    void update(float dt) override;\nprivate:\n";
    for (const auto& m : members) hpp << m << "\n";
    hpp << "};\n";

    std::ofstream cpp(out_dir / "MainScene.cpp");
    cpp << "// Auto-generated by CodeLion Engine\n#include \"MainScene.hpp\"\n\nbool MainScene::init() {\n    if (!Scene::init()) return false;\n    cl::applyDarkslateBg(this);\n    cl::Input::init(this);\n";
    for (const auto& l : init_lines) cpp << l << "\n";
    cpp << "    scheduleUpdate();\n    return true;\n}\n\nvoid MainScene::update(float dt) {\n";
    for (const auto& l : update_lines) cpp << l << "\n";
    cpp << "}\n";

    std::cout << "[CodeLion] Generated MainScene.hpp and MainScene.cpp in " << out_dir << "\n";
    return 0;
}

static int export_project(const std::string& target, const fs::path& input_cl, const fs::path& out_dir) {
    if (transpile_cl(input_cl, out_dir / "Source") != 0) return 1;

    if (target == "pwa") {
        fs::path pwa_dir = out_dir / "pwa";
        write_pwa_shell(pwa_dir);
        std::cout << "[CodeLion] PWA ready at: " << pwa_dir << "\n";
        return 0;
    }
    if (target == "android") {
        const char* ndk = std::getenv("ANDROID_NDK_HOME");
        if (!ndk) ndk = std::getenv("ANDROID_NDK_LATEST_HOME");
        if (!ndk) ndk = std::getenv("ANDROID_NDK_ROOT");
        if (!ndk) {
            std::cerr << "[CodeLion] Error: Set ANDROID_NDK_HOME to your Android NDK path.\n";
            return 1;
        }
        std::string build_dir = (out_dir / "build-android").string();
        std::string toolchain = std::string(ndk) + "/build/cmake/android.toolchain.cmake";
        return run_cmd("cmake -B \"" + build_dir + "\" -DCMAKE_TOOLCHAIN_FILE=\"" + toolchain +
                       "\" -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-24 -DCMAKE_BUILD_TYPE=Release && cmake --build \"" +
                       build_dir + "\"");
    }
    if (target == "desktop") {
        std::string build_dir = (out_dir / "build-desktop").string();
        return run_cmd("cmake -B \"" + build_dir + "\" -DCMAKE_BUILD_TYPE=Release && cmake --build \"" + build_dir + "\"");
    }
    std::cerr << "[CodeLion] Unknown target: " << target << " (use: pwa | android | desktop)\n";
    return 1;
}

int main(int argc, char* argv[]) {
    if (argc >= 3 && std::string(argv[1]) == "export") {
        std::string target = argv[2];
        fs::path input_cl = (argc >= 4) ? argv[3] : "examples/main.cl";
        fs::path out_dir  = (argc >= 5) ? argv[4] : "export";
        return export_project(target, input_cl, out_dir);
    }
    if (argc < 3) {
        std::cerr << "Usage:\n  codelion <input.cl> <output_dir>\n  codelion export <pwa|android|desktop> [input.cl] [output_dir]\n";
        return 1;
    }
    return transpile_cl(argv[1], argv[2]);
}
