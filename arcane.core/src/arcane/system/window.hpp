#if !defined(AR_CORE_SYSTEM_WINDOW_HPP_)
#define AR_CORE_SYSTEM_WINDOW_HPP_ 1

#include <arcane/core/core.hpp>
#include <arcane/system/allocator.hpp>
#include <arcane/data/smart_pointer.hpp>
#include <arcane/data/string.hpp>

namespace arcane {

	class IWindow {
	public:
		struct Info {
			StringView title;
			u32 width, height;
		};

		static Result<UniquePtr<IWindow>> create(
				IAllocator& allocator,
				const Info& info);

		virtual ~IWindow() = default;
	};

}

#endif // AR_CORE_SYSTEM_WINDOW_HPP_
