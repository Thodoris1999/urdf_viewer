cmake_minimum_required(VERSION 3.12)
project(ocrb)

add_subdirectory(extern/bolt/bolt)
add_subdirectory(extern/imgui EXCLUDE_FROM_ALL)

set(ocrb_SRC
    src/OpenChainRigidBody.cpp

    extern/urdf/joint.cpp
    extern/urdf/model.cpp
    extern/urdf/link.cpp
    extern/urdf/pose.cpp

    extern/tinyxml2/tinyxml2.cpp
)

add_library(ocrb ${ocrb_SRC})
target_include_directories(ocrb PUBLIC extern/urdf extern/tinyxml2)
target_link_libraries(ocrb PUBLIC bolt::gfx)

add_executable(robotVis src/robotVis.cpp src/ImguiApplication.cpp)
target_include_directories(robotVis PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(robotVis PRIVATE imgui ocrb bolt::gui bolt::math bolt::gfx)
