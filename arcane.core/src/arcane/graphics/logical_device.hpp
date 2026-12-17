#if !defined(ARCANE_CORE_GRAPHICS_LOGICAL_DEVICE_HPP_)
#define ARCANE_CORE_GRAPHICS_LOGICAL_DEVICE_HPP_ 1

#include <arcane/core/core.hpp>
#include "./physical_device.hpp"

namespace arcane::graphics {

	class IDeviceQueue {
	public:
		virtual ~IDeviceQueue() = default;
	};

	class ILogicalDevice {
	public:
		static Result<UniquePtr<ILogicalDevice>> create(
				IAllocator& allocator,
				SharedPtr<IPhysicalDevice> const& physical_device,
				View<u32> const& queue_family_indices);

		virtual ~ILogicalDevice() = default;

		virtual IPhysicalDevice* physical_device() const = 0;
	};


}

#endif // ARCANE_CORE_GRAPHICS_LOGICAL_DEVICE_HPP_
