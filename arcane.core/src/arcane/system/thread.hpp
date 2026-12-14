#if !defined(ARCANE_CORE_SYSTEM_THREAD_HPP_)
#define ARCANE_CORE_SYSTEM_THREAD_HPP_ 1

#include <arcane/core/core.hpp>
#include <arcane/data/smart_pointer.hpp>
#include "./memory.hpp"
#include "./time.hpp"

namespace arcane {

	class IMutex {
	public:
		static Result<UniquePtr<IMutex>> create(IAllocator& allocator);

		virtual ~IMutex() = default;

		virtual Result<void> destroy() = 0;
		virtual Result<void> lock() = 0;
		virtual Result<b8> try_lock() = 0;
		virtual Result<void> unlock() = 0;
	};

	class IBarrier {
	public:
		static Result<UniquePtr<IBarrier>> create(IAllocator& allocator, u32 count);

		virtual ~IBarrier() = default;

		virtual Result<void> destroy() = 0;
		virtual Result<void> wait() = 0;
	};

	class IThread {
	public:
		using Func = i32(*)(void*);

		static IThread& current();
		static void exit(i32 exitCode);
		static void sleep(Time time);
		static Result<UniquePtr<IThread>> create(IAllocator& allocator, Func function, void* data);

		virtual ~IThread() = default;

		virtual Result<i32> join() = 0;
	};

}

#endif // ARCANE_CORE_SYSTEM_THREAD_HPP_
