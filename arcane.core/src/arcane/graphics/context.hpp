#if !defined(ARCANE_CORE_GRAPHICS_CONTEXT_HPP_)
#define ARCANE_CORE_GRAPHICS_CONTEXT_HPP_ 1

#include <arcane/core/core.hpp>
#include <arcane/data/smart_pointer.hpp>

namespace arcane::graphics {

	class IContext {
	public:
		static Result<UniquePtr<IContext>> create(IAllocator& allocator);

		virtual ~IContext() = default;
	};

}

#endif // ARCANE_CORE_GRAPHICS_CONTEXT_HPP_
