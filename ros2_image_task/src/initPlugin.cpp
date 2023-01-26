#include <ros2/flow/helper/Scheduler.h>
#include <ros2/flow/helper/PluginRepository.h>

namespace ros2::image {

static void initPlugin(void) __attribute__((constructor));
static void initPlugin(void) {

	std::filesystem::path filepathdata(ros2::flow::helper::PluginRepository::getPluginDirPath() + "/libros2_image_data.so");
	std::filesystem::path filepathwidget(ros2::flow::helper::PluginRepository::getPluginDirPath() + "/libros2_image_widget.so");

	if (filepathdata.empty()) return;
		flow::helper::PluginRepository::load_plugin(filepathdata);

	if (filepathwidget.empty()) return;
		flow::helper::PluginRepository::load_plugin(filepathwidget);

}

}
