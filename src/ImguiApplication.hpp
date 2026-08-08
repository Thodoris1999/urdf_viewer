#pragma once

#include "gui/GLFWApplication3d.hpp"

class ImguiApplication : public bolt::gui::GLFWApplication3d {
public:
    ImguiApplication(int width, int height);
    virtual ~ImguiApplication();

    virtual void run() override;
    virtual void handleEvent(const bolt::gui::GLFWAppEvent&) override;
    virtual void drawImgui() {}
};
