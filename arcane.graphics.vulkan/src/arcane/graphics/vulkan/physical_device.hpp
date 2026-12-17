#if !defined(ARCANE_GRAPHICS_VULKAN_GRAPHICS_VULKAN_PHYSICAL_DEVICE_HPP_)
#define ARCANE_GRAPHICS_VULKAN_GRAPHICS_VULKAN_PHYSICAL_DEVICE_HPP_ 1

#include "./context.hpp"

#include <arcane/graphics/physical_device.hpp>

#include <vulkan/vulkan.hpp>

namespace arcane::graphics::vulkan {

	class PhysicalDevice : public IPhysicalDevice {
	public:
		PhysicalDevice();
		PhysicalDevice(
				SharedPtr<Context>& context,
				VkPhysicalDevice physical_device,
				VkPhysicalDeviceProperties const& properties,
				VkPhysicalDeviceFeatures const& features,
				VkPhysicalDeviceMemoryProperties const& memory_properties,
				List<VkQueueFamilyProperties>&& queue_family_properties);
		~PhysicalDevice();

		IPhysicalDevice::Type type() const override;
		View<QueueFamily> queue_families() const override;
		inline IContext* context() const override { return _context.pointer(); }

	private:
		mutable SharedPtr<Context> _context;
		VkPhysicalDevice _physical_device;
		VkPhysicalDeviceProperties _properties;
		VkPhysicalDeviceFeatures _features;
		VkPhysicalDeviceMemoryProperties _memory_properties;
		List<VkQueueFamilyProperties> _queue_family_properties;
	};

}

#endif // ARCANE_GRAPHICS_VULKAN_GRAPHICS_VULKAN_PHYSICAL_DEVICE_HPP_
