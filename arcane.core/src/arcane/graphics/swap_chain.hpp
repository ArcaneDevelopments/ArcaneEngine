#if !defined(ARCANE_CORE_GRAPHICS_SWAP_CHAIN_HPP_)
#define ARCANE_CORE_GRAPHICS_SWAP_CHAIN_HPP_ 1

#include <arcane/system/window.hpp>
#include <arcane/graphics/context.hpp>
#include <arcane/graphics/logical_device.hpp>

namespace arcane::graphics {

	class ISurface {
	public:
		static Result<UniquePtr<ISurface>> create(
				IAllocator& allocator,
				SharedPtr<IContext> const& context,
				SharedPtr<IWindow> const& window);

		virtual ~ISurface() = default;

	};

	class ISwapChain {
	public:
		static Result<UniquePtr<ISwapChain>> create(
				IAllocator& allocator,
				SharedPtr<ILogicalDevice> const& logical_device);

		virtual ~ISwapChain() = default;

		virtual void swap_buffers() = 0;
	};

}

#endif // ARCANE_CORE_GRAPHICS_SWAP_CHAIN_HPP_
