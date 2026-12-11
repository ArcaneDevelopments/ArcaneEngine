#ifndef ARCANE_CORE_SYSTEM_THREAD_HPP_
#define ARCANE_CORE_SYSTEM_THREAD_HPP_

#include <Arcane/Core/Platform.hpp>
#include <Arcane/Core/Result.hpp>
#include "./Memory.hpp"
#include "./Time.hpp"

namespace Arcane {

	class IMutex {
	public:
		static Result<UniquePtr<IMutex>> Create(IAllocator& allocator);

		virtual ~IMutex() = default;

		virtual Result<void> Destroy() = 0;
		virtual Result<void> Lock() = 0;
		virtual Result<B8> TryLock() = 0;
		virtual Result<void> Unlock() = 0;
	};

	class IBarrier {
	public:
		static Result<UniquePtr<IBarrier>> Create(IAllocator& allocator, U32 count);

		virtual ~IBarrier() = default;

		virtual Result<void> Destroy() = 0;
		virtual Result<void> Wait() = 0;
	};

	class IThread {
	public:
		using Func = I32(*)(void*);

		static IThread& Current();
		static void Exit(I32 exitCode);
		static void Sleep(Time time);
		static Result<UniquePtr<IThread>> Create(IAllocator& allocator, Func function, void* data);

		virtual ~IThread() = default;

		virtual Result<I32> Join() = 0;
	};

}

#endif // ARCANE_CORE_SYSTEM_THREAD_HPP_
