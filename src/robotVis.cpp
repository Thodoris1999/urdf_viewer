#include "ImguiApplication.hpp"
#include "util/common.h"
#include "gfx/DrawableSpheroid.hpp"

#include "OpenChainRigidBody.hpp"

#include <iostream>

#include "imgui.h"

using namespace bolt;
using namespace bolt::gfx;

std::string typeToString(bolt::gfx::SceneNode::Type type) {
    using Type = bolt::gfx::SceneNode::Type;
    switch (type) {
        case Type::NODE_TYPE_PLAIN: return "NODE_TYPE_PLAIN";
        case Type::NODE_TYPE_DRAWABLE: return "NODE_TYPE_DRAWABLE";
        case Type::NODE_TYPE_CAMERA: return "NODE_TYPE_CAMERA";
        default: return "UNKNOWN_TYPE";
    }
}

void printSceneNode(const bolt::gfx::SceneNode* node, int level = 0) {
    if (!node) return;

    // Indentation by level
    std::cout << std::string(level, ' ');

    // Print class name from typeid and internal enum type
    std::cout << typeid(*node).name() << " (" << typeToString(node->type()) << ")\n";

    for (int i = 0; i < node->childCount(); ++i) {
        printSceneNode(node->child(i), level + 1);
    }
}

class RobotApplication : public ImguiApplication {
public:
    RobotApplication(int width, int height, char* urdf) : ImguiApplication(width, height) {
        bool urdfParseResult = robot.fromUrdf(urdf);
        RUNTIME_ASSERT(urdfParseResult, "Failed to parse URDF file");
        scene()->root().addChild(&robot);
        scene()->loadAll();
    }

    void update() override {

    }

    void drawImgui() override {
        for (auto& [name, joint] : robot.getJoints()) {
            float value = joint->getValue();

            std::string sliderLabel = name + "##" + name;

            if (ImGui::SliderFloat(sliderLabel.c_str(), &value, 0.0f, 2*M_PI)) {
                joint->setValue(value);
            }
        }
    }

private:
    ocrb::Robot robot;
};

int main(int argc, char** argv) {
    RUNTIME_ASSERT(argc == 2, "Gimme URDF file as argument");
    RobotApplication app(1000, 1000, argv[1]);
    app.run();
}
