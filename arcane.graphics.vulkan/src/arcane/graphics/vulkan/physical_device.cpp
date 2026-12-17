#include <vulkan/vulkan_core.h>
#include "./physical_device.hpp"
#include "arcane/graphics/physical_device.hpp"

namespace arcane::graphics {

	Result<List<UniquePtr<IPhysicalDevice>>> IPhysicalDevice::enumerate(
			IAllocator& allocator,
			SharedPtr<IContext>& context) {

		View<VkPhysicalDevice> vulkan_physical_devices =
			context.share_as<vulkan::Context>()->vulkan_physical_devices();

		Result<List<UniquePtr<IPhysicalDevice>>>
			physical_device_list_create_result =
			List<UniquePtr<IPhysicalDevice>>::create(
					allocator,
					vulkan_physical_devices.length());

		if (physical_device_list_create_result.is_error()) {
			return Result<List<UniquePtr<IPhysicalDevice>>>::error(
				physical_device_list_create_result);
		}

		List<UniquePtr<IPhysicalDevice>> physical_devices =
			move(physical_device_list_create_result.value());

		for (u32 i = 0; i < physical_devices.length(); i++) {
			VkPhysicalDevice physical_device =
				vulkan_physical_devices.at(i);

			VkPhysicalDeviceFeatures features{};
			vkGetPhysicalDeviceFeatures(
					physical_device,
					&features);

			VkPhysicalDeviceProperties properties{};
			vkGetPhysicalDeviceProperties(
					physical_device,
					&properties);

			VkPhysicalDeviceMemoryProperties memory_properties{};

			vkGetPhysicalDeviceMemoryProperties(
					physical_device,
					&memory_properties);

			uint32_t queue_family_count = 0;

			vkGetPhysicalDeviceQueueFamilyProperties(
					physical_device,
					&queue_family_count,
					nullptr);

			Result<List<VkQueueFamilyProperties>>
				queue_family_properties_list_create_result =
				List<VkQueueFamilyProperties>::create(
						allocator,
						queue_family_count);

			if (queue_family_properties_list_create_result.is_error()) {
				return Result<List<UniquePtr<IPhysicalDevice>>>::error(
						queue_family_properties_list_create_result);
			}

			List<VkQueueFamilyProperties> queue_family_properties_list =
				move(queue_family_properties_list_create_result.value());

			vkGetPhysicalDeviceQueueFamilyProperties(
					physical_device,
					&queue_family_count,
					queue_family_properties_list.buffer().data());

			Result<UniquePtr<vulkan::PhysicalDevice>>
				vulkan_physical_device_create_result =
				UniquePtr<vulkan::PhysicalDevice>::create(
						allocator,
						context.share_as<vulkan::Context>(),
						physical_device,
						properties,
						features,
						memory_properties,
						queue_family_properties_list);

			if (vulkan_physical_device_create_result.is_error()) {
				return Result<List<UniquePtr<IPhysicalDevice>>>::error(
						vulkan_physical_device_create_result);
			}

			physical_devices.emplace(
					UniquePtr<IPhysicalDevice>::from(
						move(vulkan_physical_device_create_result.value())));

		}

		return Result<List<UniquePtr<IPhysicalDevice>>>::success(
				move(physical_devices));

	}

}

namespace arcane::graphics::vulkan {

	PhysicalDevice::PhysicalDevice() {

	}

	PhysicalDevice::PhysicalDevice(
			SharedPtr<Context>& context,
			VkPhysicalDevice physical_device,
			VkPhysicalDeviceProperties const& properties,
			VkPhysicalDeviceFeatures const& features,
			VkPhysicalDeviceMemoryProperties const& memory_properties,
			List<VkQueueFamilyProperties>&& queue_family_properties) :
		_context(context.share()),
		_physical_device(physical_device),
		_properties(properties),
		_features(features),
		_memory_properties(memory_properties),
		_queue_family_properties(move(queue_family_properties)) { }

}
