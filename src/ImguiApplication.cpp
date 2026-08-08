#include "ImguiApplication.hpp"

#include "imgui.h"
#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"

/**
 * Largely inspired by imgui examples
 */

ImguiApplication::ImguiApplication(int width, int height) : bolt::gui::GLFWApplication3d(width, height, bolt::gui::BACKEND_OPENGL) {
    // Setup Dear ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls

    // Setup Dear ImGui style
    ImGui::StyleColorsDark();

    // Setup Platform/Renderer backends
    const char* glsl_version = "#version 330";
    // install_callbacks=true chains onto bolt's own GLFW callbacks, so bolt's camera
    // controls keep working alongside imgui's input handling
    ImGui_ImplGlfw_InitForOpenGL(mWindow.getGlfwWindow(), true);
    ImGui_ImplOpenGL3_Init(glsl_version);
}

ImguiApplication::~ImguiApplication() {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}

void ImguiApplication::run() {
    while (mRunning) {
        handleEvents();

        update();

        // bolt draw
        mScene->draw();

        // imgui draw
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        drawImgui();

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        // swap buffers
        mWindow.swapBuffers();
    }
}

void ImguiApplication::handleEvent(const bolt::gui::GLFWAppEvent& event) {
    // imgui's GLFW callbacks are chained on top of bolt's own (see install_callbacks=true
    // above), so there's nothing to forward here beyond bolt's default camera handling.
    bolt::gui::GLFWApplication3d::handleEvent(event);
}
