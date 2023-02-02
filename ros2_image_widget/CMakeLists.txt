cmake_minimum_required(VERSION 3.5)
project(ros2_image_widget)

set(CMAKE_CXX_STANDARD 17)
add_compile_options(-Wall -Wextra -Wpedantic)

include_directories(src/)

file(GLOB_RECURSE HEADER_FILES
        "src/*.h"
        "src/*.inl"
        )

file(GLOB_RECURSE SOURCE_FILES
        "src/*.cpp"
        )

find_package(ros2_flow REQUIRED)
find_package(ros2_imgui REQUIRED)
find_package(ros2_node-editor REQUIRED)
find_package(ros2_image_data REQUIRED)
find_package(glfw3 3.3 REQUIRED)

add_library(${PROJECT_NAME} SHARED ${SOURCE_FILES} ${HEADER_FILES})
target_link_libraries(${PROJECT_NAME} ros2_flow ros2_imgui ros2_node-editor ros2_image_data glfw GL GLU GLEW)
set_target_properties(${PROJECT_NAME} PROPERTIES LINKER_LANGUAGE CXX)

create_package()
