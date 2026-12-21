#include <cctype>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <regex>
#include <string>
#include <vector>

namespace fs = std::filesystem;

static std::string trim(const std::string& s) {
    size_t a = 0, b = s.size();
    while (a < b && std::isspace(static_cast<unsigned char>(s[a]))) ++a;
    while (b > a && std::isspace(static_cast<unsigned char>(s[b - 1]))) --b;
    return s.substr(a, b - a);
}

static std::string map_color(const std::string& c) {
    if (c == "color.red")   return "Color4F(0.94f, 0.27f, 0.27f, 1.0f)";
    if (c == "color.green") return "Color4F(0.06f, 0.73f, 0.51f, 1.0f)";
    if (c == "color.amber") return "Color4F(0.96f, 0.62f, 0.04f, 1.0f)";
    if (c == "color.white") return "Color4F(0.97f, 0.98f, 0.99f, 1.0f)";
    return "Color4F(0.22f, 0.74f, 0.97f, 1.0f)";
}

static std::string map_key(const std::string& k) {
    if (k == "a") return "EventKeyboard::KeyCode::KEY_A";
    if (k == "d") return "EventKeyboard::KeyCode::KEY_D";
    if (k == "w") return "EventKeyboard::KeyCode::KEY_W";
    if (k == "s") return "EventKeyboard::KeyCode::KEY_S";
    if (k == "space") return "EventKeyboard::KeyCode::KEY_SPACE";
    if (k == "left")  return "EventKeyboard::KeyCode::KEY_LEFT_ARROW";
    if (k == "right") return "EventKeyboard::KeyCode::KEY_RIGHT_ARROW";
    if (k == "up")    return "EventKeyboard::KeyCode::KEY_UP_ARROW";
    if (k == "down")  return "EventKeyboard::KeyCode::KEY_DOWN_ARROW";
    return "EventKeyboard::KeyCode::KEY_D";
}

static std::string sfx_call(const std::string& p) {
    if (p == "jump") return "cl_play_synth(\"square\", 220.0f, 660.0f, 0.14f, 0.35f);";
    if (p == "coin") return "cl_play_synth(\"sine\", 880.0f, 1320.0f, 0.12f, 0.35f);";
    if (p == "hit")  return "cl_play_synth(\"noise\", 120.0f, 40.0f, 0.20f, 0.45f);";
    return "cl_play_synth(\"sine\", 440.0f, 440.0f, 0.10f, 0.30f);";
}

static std::string format_cpp_text(const std::string& raw) {
    std::string out = "std::string(\"";
    for (size_t i = 0; i < raw.size(); ++i) {
        if (raw[i] == '{') {
            size_t close = raw.find('}', i + 1);
            if (close != std::string::npos) {
                std::string v = trim(raw.substr(i + 1, close - i - 1));
                out += "\") + std::to_string(static_cast<int>(_vars[\"" + v + "\"])) + std::string(\"";
                i = close;
                continue;
            }
        }
        if (raw[i] == '"') out += "\\\"";
        else out += raw[i];
    }
    out += "\")";
    return out;
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cerr << "Usage: conciselang_c <input.cl> <output_dir>\n";
        return 1;
    }
    std::ifstream in(argv[1]);
    if (!in) {
        std::cerr << "[ConciseLang] Cannot open " << argv[1] << "\n";
        return 1;
    }
    fs::path out_dir = argv[2];
    fs::create_directories(out_dir);

    std::vector<std::string> init_lines, update_lines;
    bool in_update = false;
    int depth = 0;

    std::regex re_let(R"(^let\s+(\w+)\s*=\s*(.+)$)");
    std::regex re_assign(R"(^(\w+)\s*(\+=|-=|=)\s*(.+)$)");
    std::regex re_entity(R"(^(\w+)\s*=\s*entity\(\s*\"(\w+)\"\s*,\s*(color\.\w+)\s*,\s*vec3\(\s*([^,]+)\s*,\s*([^,]+)\s*,\s*([^)]+)\s*\)\s*\))");
    std::regex re_circle(R"(^(\w+)\s*=\s*circle\(\s*(color\.\w+)\s*,\s*vec2\(\s*([^,]+)\s*,\s*([^)]+)\s*\)\s*,\s*([^)]+)\s*\))");
    std::regex re_rect(R"(^(\w+)\s*=\s*rect\(\s*(color\.\w+)\s*,\s*vec2\(\s*([^,]+)\s*,\s*([^)]+)\s*\)\s*,\s*vec2\(\s*([^,]+)\s*,\s*([^)]+)\s*\)\s*\))");
    std::regex re_text(R"(^text\(\s*(\w+)\s*,\s*\"([^\"]*)\"\s*,\s*vec2\(\s*([^,]+)\s*,\s*([^)]+)\s*\)\s*\))");
    std::regex re_set_text(R"(^set_text\(\s*(\w+)\s*,\s*\"([^\"]*)\"\s*\))");
    std::regex re_held(R"(^if\s+held\(\s*\"(\w+)\"\s*\)\s*:)");
    std::regex re_touch(R"(^if\s+touch\s*:)");
    std::regex re_if_cmp(R"(^if\s+(\w+)\s*(>=|<=|==|!=|>|<)\s*(.+)\s*:)");
    std::regex re_collide(R"(^on_collide\(\s*(\w+)\s*,\s*(\w+)\s*\)\s*:)");
    std::regex re_move(R"(^move\(\s*(\w+)\s*,\s*vec3\(\s*([^,]+)\s*,\s*([^,]+)\s*,\s*([^)]+)\s*\)\s*\))");
    std::regex re_set_pos(R"(^set_pos\(\s*(\w+)\s*,\s*vec2\(\s*([^,]+)\s*,\s*([^)]+)\s*\)\s*\))");
    std::regex re_beep(R"(^beep\(\s*\"(\w+)\"\s*,\s*([^,]+)\s*,\s*([^,]+)\s*,\s*([^,]+)\s*,\s*([^)]+)\s*\))");
    std::regex re_noise(R"(^noise\(\s*([^,]+)\s*,\s*([^)]+)\s*\))");
    std::regex re_sfx(R"(^sfx\(\s*\"(\w+)\"\s*\))");

    auto emit = [&](const std::string& stmt) {
        if (in_update) update_lines.push_back(std::string(depth > 1 ? "        " : "    ") + stmt);
        else init_lines.push_back("    " + stmt);
    };

    std::string line;
    while (std::getline(in, line)) {
        std::string t = trim(line);
        if (t.empty() || t[0] == '#') continue;
        std::smatch m;
        if (t == "on_update:") { in_update = true; depth = 1; continue; }
        if (t == "end") { if (in_update) { --depth; if (depth > 0) update_lines.push_back("    }"); else in_update = false; } continue; }
        if (std::regex_match(t, m, re_let)) { emit("_vars[\"" + m[1].str() + "\"] = static_cast<float>(" + trim(m[2]) + ");"); continue; }
        if (std::regex_match(t, m, re_entity)) {
            std::string n = m[1], sh = m[2], col = map_color(m[3]), x = trim(m[4]), y = trim(m[5]);
            init_lines.push_back("    { auto n = DrawNode::create();");
            init_lines.push_back(sh == "circle" ? "      n->drawSolidCircle(Vec2::ZERO, 22.0f, 0.0f, 24, " + col + ");" : "      n->drawSolidRect(Vec2(-22,-22), Vec2(22,22), " + col + ");");
            init_lines.push_back("      n->setPosition(Vec2(origin.x + visibleSize.width*0.5f + (" + x + ")*40.0f, origin.y + visibleSize.height*0.5f + (" + y + ")*40.0f)); this->addChild(n); _entities[\"" + n + "\"] = {n,44.0f,44.0f}; }");
            continue;
        }
        if (std::regex_match(t, m, re_circle)) {
            std::string n = m[1], col = map_color(m[2]), x = trim(m[3]), y = trim(m[4]), r = trim(m[5]);
            init_lines.push_back("    { auto n = DrawNode::create(); n->drawSolidCircle(Vec2::ZERO, " + r + "f, 0.0f, 24, " + col + "); n->setPosition(Vec2(origin.x + visibleSize.width*0.5f + (" + x + ")*40.0f, origin.y + visibleSize.height*0.5f + (" + y + ")*40.0f)); this->addChild(n); _entities[\"" + n + "\"] = {n,(" + r + "f)*2.0f,(" + r + "f)*2.0f}; }");
            continue;
        }
        if (std::regex_match(t, m, re_rect)) {
            std::string n = m[1], col = map_color(m[2]), x = trim(m[3]), y = trim(m[4]), w = trim(m[5]), h = trim(m[6]);
            init_lines.push_back("    { auto n = DrawNode::create(); n->drawSolidRect(Vec2(-(" + w + "f)*0.5f,-(" + h + "f)*0.5f), Vec2((" + w + "f)*0.5f,(" + h + "f)*0.5f), " + col + "); n->setPosition(Vec2(origin.x + visibleSize.width*0.5f + (" + x + ")*40.0f, origin.y + visibleSize.height*0.5f + (" + y + ")*40.0f)); this->addChild(n); _entities[\"" + n + "\"] = {n," + w + "f," + h + "f}; }");
            continue;
        }
        if (std::regex_match(t, m, re_text)) {
            init_lines.push_back("    { auto l = Label::createWithSystemFont(" + format_cpp_text(m[2]) + ", \"Arial\", 24); l->setPosition(Vec2(origin.x + visibleSize.width*0.5f + (" + trim(m[3]) + ")*40.0f, origin.y + visibleSize.height*0.5f + (" + trim(m[4]) + ")*40.0f)); this->addChild(l, 10); _labels[\"" + m[1].str() + "\"] = l; }");
            continue;
        }
        if (std::regex_match(t, m, re_set_text)) { emit("if (auto it = _labels.find(\"" + m[1].str() + "\"); it != _labels.end()) it->second->setString(" + format_cpp_text(m[2]) + ");"); continue; }
        if (in_update && std::regex_match(t, m, re_held)) { update_lines.push_back("    if (_keys[" + map_key(m[1]) + "]) {"); ++depth; continue; }
        if (in_update && std::regex_match(t, m, re_touch)) { update_lines.push_back("    if (_touching) {"); ++depth; continue; }
        if (in_update && std::regex_match(t, m, re_if_cmp)) { update_lines.push_back("    if (_vars[\"" + m[1].str() + "\"] " + m[2].str() + " (" + trim(m[3]) + ")) {"); ++depth; continue; }
        if (in_update && std::regex_match(t, m, re_collide)) { update_lines.push_back("    if (checkCollide(\"" + m[1].str() + "\", \"" + m[2].str() + "\")) {"); ++depth; continue; }
        if (std::regex_match(t, m, re_move)) { emit("if (auto it = _entities.find(\"" + m[1].str() + "\"); it != _entities.end()) it->second.node->setPosition(it->second.node->getPosition() + Vec2((" + trim(m[2]) + ")*40.0f, (" + trim(m[3]) + ")*40.0f));"); continue; }
        if (std::regex_match(t, m, re_set_pos)) { emit("if (auto it = _entities.find(\"" + m[1].str() + "\"); it != _entities.end()) it->second.node->setPosition(Vec2(_director->getVisibleOrigin().x + _director->getVisibleSize().width*0.5f + (" + trim(m[2]) + ")*40.0f, _director->getVisibleOrigin().y + _director->getVisibleSize().height*0.5f + (" + trim(m[3]) + ")*40.0f));"); continue; }
        if (std::regex_match(t, m, re_beep)) { emit("cl_play_synth(\"" + m[1].str() + "\", " + trim(m[2]) + "f, " + trim(m[3]) + "f, " + trim(m[4]) + "f, " + trim(m[5]) + "f);"); continue; }
        if (std::regex_match(t, m, re_noise)) { emit("cl_play_synth(\"noise\", 120.0f, 40.0f, " + trim(m[1]) + "f, " + trim(m[2]) + "f);"); continue; }
        if (std::regex_match(t, m, re_sfx)) { emit(sfx_call(m[1].str())); continue; }
        if (std::regex_match(t, m, re_assign)) { emit("_vars[\"" + m[1].str() + "\"] " + m[2].str() + " static_cast<float>(" + trim(m[3]) + ");"); continue; }
    }

    std::ofstream(out_dir / "MainScene.h")
        << "#pragma once\n#include \"axmol.h\"\n#include <unordered_map>\n#include <string>\n"
        << "struct ClEntity { ax::Node* node = nullptr; float w = 44.0f, h = 44.0f; };\n"
        << "class MainScene : public ax::Scene {\npublic:\n  bool init() override;\n  void update(float dt) override;\n  CREATE_FUNC(MainScene);\n"
        << "private:\n  bool checkCollide(const std::string& a, const std::string& b);\n"
        << "  std::unordered_map<std::string, ClEntity> _entities;\n  std::unordered_map<std::string, ax::Label*> _labels;\n"
        << "  std::unordered_map<std::string, float> _vars;\n  std::unordered_map<ax::EventKeyboard::KeyCode, bool> _keys;\n  bool _touching = false;\n};\n";

    std::ofstream cpp(out_dir / "MainScene.cpp");
    cpp << "#include \"MainScene.h\"\n#include \"conciselang/synth.hpp\"\n#include \"audio/AudioEngine.h\"\n#include <cmath>\nUSING_NS_AX;\n\n"
        << "static void cl_play_synth(const std::string& wave, float f0, float f1, float dur, float vol) {\n"
        << "  auto pcm = conciselang::generate_pcm(wave, f0, f1, dur, vol);\n"
        << "  std::string path = FileUtils::getInstance()->getWritablePath() + \"_cl_\" + wave + \".wav\";\n"
        << "  if (conciselang::write_wav(path, pcm)) AudioEngine::play2d(path);\n}\n\n"
        << "bool MainScene::checkCollide(const std::string& a, const std::string& b) {\n"
        << "  auto ia = _entities.find(a), ib = _entities.find(b); if (ia==_entities.end()||ib==_entities.end()) return false;\n"
        << "  auto pa = ia->second.node->getPosition(), pb = ib->second.node->getPosition();\n"
        << "  return std::fabs(pa.x-pb.x)*2.f < (ia->second.w+ib->second.w) && std::fabs(pa.y-pb.y)*2.f < (ia->second.h+ib->second.h);\n}\n\n"
        << "bool MainScene::init() {\n  if (!Scene::init()) return false;\n  auto visibleSize = _director->getVisibleSize(); auto origin = _director->getVisibleOrigin();\n"
        << "  auto bg = DrawNode::create(); bg->drawSolidRect(origin, origin + visibleSize, Color4F(0.06f, 0.09f, 0.16f, 1.0f)); this->addChild(bg, -1);\n";
    for (auto& l : init_lines) cpp << l << "\n";
    cpp << "  auto kb = EventListenerKeyboard::create(); kb->onKeyPressed=[this](EventKeyboard::KeyCode c,Event*){_keys[c]=true;}; kb->onKeyReleased=[this](EventKeyboard::KeyCode c,Event*){_keys[c]=false;};\n"
        << "  _eventDispatcher->addEventListenerWithSceneGraphPriority(kb, this);\n"
        << "  auto tl = EventListenerTouchOneByOne::create(); tl->onTouchBegan=[this](Touch*,Event*){_touching=true;return true;}; tl->onTouchEnded=[this](Touch*,Event*){_touching=false;}; tl->onTouchCancelled=[this](Touch*,Event*){_touching=false;};\n"
        << "  _eventDispatcher->addEventListenerWithSceneGraphPriority(tl, this); this->scheduleUpdate(); return true;\n}\n"
        << "void MainScene::update(float dt) {\n";
    for (auto& l : update_lines) cpp << l << "\n";
    cpp << "}\n";
    return 0;
}
