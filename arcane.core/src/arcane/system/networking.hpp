#include "arcane/system/memory.hpp"
#if !defined(ARCANE_CORE_SYSTEM_NETWORKING_HPP_)
#define ARCANE_CORE_SYSTEM_NETWORKING_HPP_ 1

#include <arcane/core/core.hpp>
#include <arcane/system/allocator.hpp>
#include <arcane/data/buffer.hpp>
#include <arcane/data/string.hpp>

namespace arcane {

	class ISocket {
	public:
		enum struct AddressFamily {
			NONE = 0,
			IPV4,
			IPV6
		};

		enum struct Protocol {
			NONE = 0,
			TCP,
			UDP,
		};

		static Result<UniquePtr<ISocket>> create(
				IAllocator& allocator,
				AddressFamily family,
				Protocol protocol);

		virtual ~ISocket() = default;

		virtual Result<void> connect(
				StringView const& address,
				u16 port) = 0;

		virtual Result<void> bind(
				StringView const& address,
				u16 port) = 0;
		virtual Result<void> listen(i32 backlog) = 0;
		virtual Result<UniquePtr<ISocket>> accept(IAllocator& allocator) = 0;
		virtual Result<void> close() = 0;

		virtual Result<u64> send(View<u8> const& data) = 0;
		virtual Result<u64> receive(Slice<u8> const& data) = 0;

		virtual b8 is_valid() const = 0;
	};

}

#endif // ARCANE_CORE_SYSTEM_NETWORKING_HPP_
