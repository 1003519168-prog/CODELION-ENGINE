#pragma once
#include "axmol.h"
#include "ui/CocosGUI.h"
#include "audio/AudioEngine.h"
#include <string>
#include <unordered_map>

namespace color {
    inline const ax::Color3B deep_slate = {15, 23, 42};    // #0F172A
    inline const ax::Color3B slate      = {30, 41, 59};    // #1E293B
    inline const ax::Color3B border     = {51, 65, 85};    // #334155
    inline const ax::Color3B text       = {248, 250, 252}; // #F8FAFC
    inline const ax::Color3B muted      = {148, 163, 184}; // #94A3B8
    inline const ax::Color3B accent     = {56, 189, 248};  // #38BDF8
    inline const ax::Color3B white      = {255, 255, 255};
}

namespace cl {
    struct Input {
        static inline std::unordered_map<ax::EventKeyboard::KeyCode, bool> keys;

        static void init(ax::Scene* scene) {
            auto listener = ax::EventListenerKeyboard::create();
            listener->onKeyPressed = [](ax::EventKeyboard::KeyCode code, ax::Event*) {
                keys[code] = true;
            };
            listener->onKeyReleased = [](ax::EventKeyboard::KeyCode code, ax::Event*) {
                keys[code] = false;
            };
            scene->getEventDispatcher()->addEventListenerWithSceneGraphPriority(listener, scene);
        }

        static bool held(ax::EventKeyboard::KeyCode k) {
            auto it = keys.find(k);
            return it != keys.end() && it->second;
        }
    };

    inline void applyDarkslateBg(ax::Scene* scene) {
        auto bg = ax::LayerColor::create(ax::Color4B(15, 23, 42, 255));
        scene->addChild(bg, -100);
    }

    // 3D & 2D Primitives
    inline ax::MeshRenderer* entity(ax::Scene* scene, const std::string& model, const ax::Color3B& col, const ax::Vec3& pos) {
        auto e = ax::MeshRenderer::create(model);
        if (e) {
            e->setColor(col);
            e->setPosition3D(pos);
            scene->addChild(e);
        }
        return e;
    }

    inline ax::Sprite* sprite(ax::Scene* scene, const std::string& img, const ax::Vec2& pos) {
        auto s = ax::Sprite::create(img);
        if (s) {
            s->setPosition(pos);
            scene->addChild(s);
        }
        return s;
    }

    // Lighting & Camera
    inline ax::DirectionLight* dirlight(ax::Scene* scene, const ax::Vec3& dir, const ax::Color3B& col) {
        auto l = ax::DirectionLight::create(dir, col);
        if (l) scene->addChild(l);
        return l;
    }

    inline ax::PointLight* pointlight(ax::Scene* scene, const ax::Vec3& pos, const ax::Color3B& col) {
        auto l = ax::PointLight::create(pos, col, 100.0f);
        if (l) scene->addChild(l);
        return l;
    }

    inline ax::Camera* cam(ax::Scene* scene, const ax::Vec3& pos, const ax::Vec3& look_at) {
        auto size = ax::Director::getInstance()->getVisibleSize();
        auto c = ax::Camera::createPerspective(60.0f, size.width / size.height, 0.1f, 1000.0f);
        if (c) {
            c->setCameraFlag(ax::CameraFlag::USER1);
            c->setPosition3D(pos);
            c->lookAt(look_at);
            scene->addChild(c);
        }
        return c;
    }

    // Minimalistic Darkslate UI
    inline ax::ui::Button* btn(ax::Scene* scene, const std::string& title, const ax::Vec2& pos) {
        auto size = ax::Director::getInstance()->getVisibleSize();
        auto b = ax::ui::Button::create();
        b->setTitleText(title);
        b->setTitleColor(color::text);
        b->setTitleFontSize(18);
        b->setPosition(ax::Vec2(size.width * 0.5f + pos.x * size.width * 0.5f,
                                size.height * 0.5f + pos.y * size.height * 0.5f));
        scene->addChild(b, 10);
        return b;
    }

    inline ax::ui::Text* lbl(ax::Scene* scene, const std::string& text, const ax::Vec2& pos) {
        auto size = ax::Director::getInstance()->getVisibleSize();
        auto l = ax::ui::Text::create(text, "Arial", 18);
        l->setColor(color::text);
        l->setPosition(ax::Vec2(size.width * 0.5f + pos.x * size.width * 0.5f,
                                size.height * 0.5f + pos.y * size.height * 0.5f));
        scene->addChild(l, 10);
        return l;
    }

    // Transforms & Physics Hook
    inline void move(ax::Node* obj, const ax::Vec3& delta) {
        if (obj) obj->setPosition3D(obj->getPosition3D() + delta);
    }

    inline void rot(ax::Node* obj, const ax::Vec3& deg) {
        if (obj) obj->setRotation3D(obj->getRotation3D() + deg);
    }

    inline void scale(ax::Node* obj, float factor) {
        if (obj) obj->setScale(factor);
    }

    inline void col(ax::Node* obj, const std::string& type) {
        (void)obj; (void)type; // Hook for Physics3D/Box2D expansion
    }

    // Audio, Save/Load, Logging
    inline int sound(const std::string& file) {
        return ax::AudioEngine::play2d(file);
    }

    inline void save(const std::string& key, const std::string& val) {
        auto ud = ax::UserDefault::getInstance();
        ud->setStringForKey(key.c_str(), val);
        ud->flush();
    }

    inline std::string load(const std::string& key, const std::string& fallback = "") {
        return ax::UserDefault::getInstance()->getStringForKey(key.c_str(), fallback);
    }

    inline void log(const std::string& msg) {
        ax::log("[CodeLion] %s", msg.c_str());
    }
}
