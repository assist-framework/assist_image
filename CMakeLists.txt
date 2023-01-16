add_subdirectory(ros2_image_data)

if(DEFINED COMPILE_WIDET)
    add_subdirectory(ros2_image_data_widget)
endif()

if (${ros2_image_TASK})
    add_subdirectory(ros2_image_task)
endif()
