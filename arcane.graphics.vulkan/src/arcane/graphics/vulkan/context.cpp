#include "./context.hpp"

#include <vulkan/vulkan_core.h>

namespace arcane::graphics {

	Result<UniquePtr<IContext>> IContext::create(IAllocator& allocator) {
		if (!allocator.is_valid()) {
			return Result<UniquePtr<IContext>>::error(
					ErrorCode::INVALID_ARGUMENT);
		}

		VkApplicationInfo application_info = {
			.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO,
			.pNext = nullptr, 
			.pApplicationName = "Application",
			.applicationVersion = VK_MAKE_API_VERSION(0, 0, 0, 1),
			.pEngineName = "Arcane Engine",
			.engineVersion = VK_MAKE_API_VERSION(0, 0, 0, 1),
			.apiVersion = VK_API_VERSION_1_4,
		};

		VkInstanceCreateInfo instance_create_info = {
			.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
			.pNext = nullptr,
			.flags = 0,
			.pApplicationInfo = &application_info,
			.enabledLayerCount = 0,
			.ppEnabledLayerNames = nullptr,
			.enabledExtensionCount = 0,
			.ppEnabledExtensionNames = nullptr
		};

		VkAllocationCallbacks allocation_callbacks =
			vulkan::get_allocator_allocation_callbacks(allocator);

		VkInstance vulkan_instance = VK_NULL_HANDLE;

		VkResult instance_create_result =
			vkCreateInstance(
					&instance_create_info,
					nullptr,
					&vulkan_instance);

		if (instance_create_result != VK_SUCCESS) {
			return Result<UniquePtr<IContext>>::error(
					vulkan::result_to_error_code(instance_create_result));
		}

		uint32_t physical_device_count = 0;
		VkResult query_physical_device_count_result =
			vkEnumeratePhysicalDevices(
				vulkan_instance,
				&physical_device_count,
				nullptr);

		if (query_physical_device_count_result != VK_SUCCESS) {
			return Result<UniquePtr<IContext>>::error(
					vulkan::result_to_error_code(
						query_physical_device_count_result));
		}

		Result<Buffer<VkPhysicalDevice>>
			vulkan_physical_device_buffer_allocate_result =
			Buffer<VkPhysicalDevice>::allocate(
					allocator,
					physical_device_count);

		if (vulkan_physical_device_buffer_allocate_result.is_error()) {
			return Result<UniquePtr<IContext>>::error(
					vulkan_physical_device_buffer_allocate_result);
		}

		Buffer<VkPhysicalDevice> physical_device_buffer = move(
				vulkan_physical_device_buffer_allocate_result.value());
	
		VkResult enumerate_physical_devices_result = 
			vkEnumeratePhysicalDevices(
					vulkan_instance,
					&physical_device_count,
					physical_device_buffer.data());

		if (enumerate_physical_devices_result != VK_SUCCESS) {
			return Result<UniquePtr<IContext>>::error(
					vulkan::result_to_error_code(
						enumerate_physical_devices_result));
		}

		Result<UniquePtr<vulkan::Context>> context_create_result = 
			UniquePtr<vulkan::Context>::create(
					allocator,
					&allocation_callbacks,
					vulkan_instance,
					move(physical_device_buffer));

		return Result<UniquePtr<IContext>>::success(
				UniquePtr<IContext>::from(
					move(context_create_result.value())));
	}

}

namespace arcane::graphics::vulkan {

	void* on_allocator_allocate(
			void* user_data,
			size_t size,
			size_t alignment,
			VkSystemAllocationScope scope) {

		AR_DISCARD(scope);

		IAllocator* allocator = reinterpret_cast<IAllocator*>(user_data);

		Result<u8*> allocate_result = allocator->allocate(size, alignment);
		if (allocate_result.is_error()) return nullptr;
		
		return reinterpret_cast<void*>(allocate_result.value());
	}

	void* on_allocator_reallocate(
			void* user_data,
			void* pointer,
			size_t size,
			size_t alignment,
			VkSystemAllocationScope scope) {

		AR_DISCARD(scope);

		IAllocator* allocator = reinterpret_cast<IAllocator*>(user_data);

		if (pointer == nullptr) {
			Result<u8*> allocate_result = allocator->allocate(size, alignment);
			if (allocate_result.is_error()) {
				return nullptr;
			}

			return reinterpret_cast<void*>(allocate_result.value());
		}

		Result<u8*> reallocate_result = allocator->reallocate(
				reinterpret_cast<u8*>(pointer), size, alignment);

		if (reallocate_result.is_error()) {
			return nullptr;
		}
		
		return reinterpret_cast<void*>(reallocate_result.value());
	}
	
	void on_allocator_deallocate(void* user_data, void* memory) {
		IAllocator* allocator = reinterpret_cast<IAllocator*>(user_data);

		allocator->deallocate(reinterpret_cast<u8*>(memory));
	}

	VkAllocationCallbacks get_allocator_allocation_callbacks(
			IAllocator& allocator) {

		VkAllocationCallbacks callbacks = {
			.pUserData = &allocator,
			.pfnAllocation = on_allocator_allocate,
			.pfnReallocation = on_allocator_reallocate,
			.pfnFree = on_allocator_deallocate,
			.pfnInternalAllocation = nullptr,
			.pfnInternalFree = nullptr
		};

		return callbacks;
	}

	ErrorCode result_to_error_code(VkResult result) {
			switch (result) {
				case VK_ERROR_OUT_OF_DEVICE_MEMORY:
					return ErrorCode::OUT_OF_MEMORY;

				case VK_ERROR_OUT_OF_HOST_MEMORY:
					return ErrorCode::OUT_OF_MEMORY;

				default:
					return ErrorCode::SYSTEM_ERROR;
			}
	}

	Context::Context(
			VkAllocationCallbacks* allocator,
			VkInstance instance,
			Buffer<VkPhysicalDevice>&& physical_devices) :
		_allocator(allocator),
		_instance(instance),
		_physical_devices(move(physical_devices)) {}

	Context::~Context() {
		Result<void> physical_device_deallocate_result = 
			_physical_devices.deallocate();

		AR_DISCARD(physical_device_deallocate_result); // for now

		vkDestroyInstance(_instance, nullptr);
	}

}
