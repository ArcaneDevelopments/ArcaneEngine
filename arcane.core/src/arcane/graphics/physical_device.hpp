#include "arcane/system/memory.hpp"
#if !defined(ARCANE_CORE_GRAPHICS_PHYSICAL_DEVICE_HPP_)
#define ARCANE_CORE_GRAPHICS_PHYSICAL_DEVICE_HPP_ 1

#include <arcane/core/core.hpp>
#include <arcane/data/list.hpp>

#include "./context.hpp"

namespace arcane::graphics {

	enum QueueCapabilityBits {
		AR_QUEUE_CAPABILITY_GRAPHICS_BIT = 1 << 0,
		AR_QUEUE_CAPABILITY_COMPUTE_BIT = 1 << 1,
		AR_QUEUE_CAPABILITY_TRANSFER_BIT = 1 << 2,
		AR_QUEUE_CAPABILITY_SPARSE_BINDING_BIT = 1 << 3,
		AR_QUEUE_CAPABILITY_VIDEO_ENCODE_BIT = 1 << 4,
		AR_QUEUE_CAPABILITY_VIDEO_DECODE_BIT = 1 << 5
	};

	using QueueCapabilities = u32;

	struct QueueFamily {
		QueueCapabilities capabilities;
		u32 count;
	};

	class IPhysicalDevice {
	public:
		enum struct Type {
			OTHER,
			INTEGRATED,
			DISCRETE,
			VIRTUAL,
			CPU
		};

		static Result<List<UniquePtr<IPhysicalDevice>>> enumerate(
				IAllocator& allocator,
				SharedPtr<IContext>& context); 

		virtual ~IPhysicalDevice() = default;

		virtual Type type() const = 0; 
		virtual View<QueueFamily> queue_families() const = 0;
		virtual IContext* context() const = 0;
	};

}

#endif // ARCANE_CORE_GRAPHICS_PHYSICAL_DEVICE_HPP_
