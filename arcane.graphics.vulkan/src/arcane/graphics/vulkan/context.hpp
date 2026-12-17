#if !defined(ARCANE_GRAPHICS_VULKAN_GRAPHICS_VULKAN_CONTEXT_HPP_)
#define ARCANE_GRAPHICS_VULKAN_GRAPHICS_VULKAN_CONTEXT_HPP_ 1

#include <arcane/graphics/context.hpp>
#include <arcane/data/buffer.hpp>
#include <vulkan/vulkan.hpp>

namespace arcane::graphics::vulkan {

	VkAllocationCallbacks get_allocator_allocation_callbacks(
			IAllocator& allocator);

	ErrorCode result_to_error_code(VkResult result);

	class Context : public IContext {
	public:
		Context(
				VkAllocationCallbacks* allocator,
				VkInstance instance,
				Buffer<VkPhysicalDevice>&& physical_devices);
		~Context();

		inline View<VkPhysicalDevice> vulkan_physical_devices() const {
			return _physical_devices.view(); }

		inline VkInstance vulkan_instance() const { return _instance; }
		
	private:
		VkAllocationCallbacks* _allocator;
		VkInstance _instance;

		Buffer<VkPhysicalDevice> _physical_devices;
	};

}

#endif // ARCANE_GRAPHICS_VULKAN_GRAPHICS_VULKAN_CONTEXT_HPP_
