 

add_subdirectory(ros2_image_data)
add_subdirectory(ros2_image_data_widget)
#add_subdirectory(ros2_image_task)

if (NOT DEFINED BUILD_FLOW_GL OR ${BUILD_FLOW_GL})
    add_subdirectory(ros2_image_gl)
endif()

if (NOT DEFINED BUILD_FLOW_QT OR ${BUILD_FLOW_QT})
    add_subdirectory(ros2_image_qt)
endif()
