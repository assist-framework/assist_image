add_subdirectory(assist_image)

find_package(assist_imgui QUIET)
if(assist_imgui_FOUND)
    add_subdirectory(assist_image_widget)
endif()
