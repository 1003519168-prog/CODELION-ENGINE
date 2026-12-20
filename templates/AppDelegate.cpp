#include "axmol.h"
#include "MainScene.hpp"

class CodeLionApp : private ax::Application {
public:
    bool applicationDidFinishLaunching() override {
        auto director = ax::Director::getInstance();
        auto glview = director->getGLView();
        if (!glview) {
            glview = ax::GLViewImpl::createWithRect("CodeLion Game", ax::Rect(0, 0, 1280, 720));
            director->setGLView(glview);
        }
        director->setAnimationInterval(1.0f / 60.0f);
        director->runWithScene(MainScene::create());
        return true;
    }
    void applicationDidEnterBackground() override { ax::Director::getInstance()->stopAnimation(); }
    void applicationWillEnterForeground() override { ax::Director::getInstance()->startAnimation(); }
};
