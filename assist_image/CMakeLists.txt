cmake_minimum_required(VERSION 3.10)
project(assist_image)

set(CMAKE_CXX_STANDARD 17)
add_compile_options(-Wall -Wextra -Wpedantic)

find_package( Eigen3 REQUIRED )
include_directories(${EIGEN3_INCLUDE_DIR})

include_directories(src/)

file(GLOB_RECURSE HEADER_FILES
        "src/*.h"
        "src/*.inl"
        )

file(GLOB_RECURSE SOURCE_FILES
        "src/*.cpp"
        )

file(GLOB_RECURSE SCENE_FILES
        "scenes/*.flow"
        "scenes/*.flow.view"
        )


find_package(assist_core REQUIRED)
#find_package(assist_utils REQUIRED)

add_library(${PROJECT_NAME} SHARED ${SOURCE_FILES} ${HEADER_FILES} ${SCENE_FILES})
target_link_libraries(${PROJECT_NAME}
    assist_core
#    assist_utils
)
set_target_properties(${PROJECT_NAME} PROPERTIES LINKER_LANGUAGE CXX)

assist_create_plugin(${PROJECT_NAME})
