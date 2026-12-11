#include "./Thread.hpp"
#include "Arcane/System/Memory.hpp"
#include "Arcane/System/Thread.hpp"
#include <pthread.h>

#ifdef AR_PLATFORM_OS_LINUX

#include <time.h>
#include <errno.h>

namespace Arcane {

	struct ThreadInput {
		IThread::Func Function;	
		void *Data;
	};

	pthread_once_t gThreadCreateMutexAndBarrierOnce{ PTHREAD_ONCE_INIT };
	pthread_mutex_t gThreadCreateMutex{};
	pthread_barrier_t gThreadCreateBarrier{};

	thread_local Linux::Thread gCurrentThread{ pthread_self() };

	void CreateMutexAndBarrier() {
		int mutexInitResult = pthread_mutex_init(&gThreadCreateMutex, NULL);
		if (mutexInitResult != 0) return;

		int barrierInitResult = pthread_barrier_init(&gThreadCreateBarrier, NULL, 2);
		if (barrierInitResult != 0) return;
	}

	[[noreturn]] void* ThreadFunc(void* Data) {
		ThreadInput input = *reinterpret_cast<ThreadInput*>(Data);
		
		pthread_barrier_wait(&gThreadCreateBarrier);
		I32 result = input.Function(input.Data);
		pthread_exit(reinterpret_cast<void*>(static_cast<U64>(result)));
	}

	Result<UniquePtr<IMutex>> IMutex::Create(IAllocator& allocator) {
		if (!allocator.IsValid()) return Result<UniquePtr<IMutex>>::Error(ErrorCode::INVALID_ARGUMENT, "Allocator is not valid.");

		pthread_mutex_t mutex;
		int mutexInitResult = pthread_mutex_init(&mutex, NULL);
		if (mutexInitResult != 0) {
			return Result<UniquePtr<IMutex>>::Error(ErrorCode::SYSTEM_ERROR, "An unknown system error occurred.");
		}

		Result<UniquePtr<Linux::Mutex>> mutexCreateResult = UniquePtr<Linux::Mutex>::Create(allocator, mutex);
		if (mutexCreateResult.IsError()) return Result<UniquePtr<IMutex>>::FromError(mutexCreateResult);

		return Result<UniquePtr<IMutex>>::Success(
				UniquePtr<IMutex>::From(
					Move(mutexCreateResult.GetValue())));
	}

	Result<UniquePtr<IBarrier>> IBarrier::Create(IAllocator& allocator, U32 count) {
		if (!allocator.IsValid()) return Result<UniquePtr<IBarrier>>::Error(ErrorCode::INVALID_ARGUMENT, "Allocator is not valid.");
		if (count == 0) return Result<UniquePtr<IBarrier>>::Error(ErrorCode::INVALID_ARGUMENT, "Count must be greater than 0.");

		pthread_barrier_t barrier;
		int barrierInitResult = pthread_barrier_init(&barrier, NULL, count);
		if (barrierInitResult != 0) {
			if (barrierInitResult == ENOMEM) return Result<UniquePtr<IBarrier>>::Error(ErrorCode::OUT_OF_MEMORY, "The kernel is out of available memory.");
			return Result<UniquePtr<IBarrier>>::Error(ErrorCode::SYSTEM_ERROR, "An unknown system error occurred.");
		}

		Result<UniquePtr<Linux::Barrier>> barrierCreateResult = UniquePtr<Linux::Barrier>::Create(allocator, barrier);
		if (barrierCreateResult.IsError()) return Result<UniquePtr<IBarrier>>::FromError(barrierCreateResult);

		return Result<UniquePtr<IBarrier>>::Success(
				UniquePtr<IBarrier>::From(
					Move(barrierCreateResult.GetValue())));
	}

	IThread& IThread::Current() {
		return gCurrentThread;
	}

	void IThread::Sleep(Time time) {
		I64 seconds = time.ToSeconds();
		I64 nanoseconds = (time.ToMilliseconds() - seconds) * 1'000'000;

		timespec sleepTime = {
			.tv_sec = seconds,
			.tv_nsec = nanoseconds
		};

		int _ = nanosleep(&sleepTime, nullptr);
	}

	Result<UniquePtr<IThread>> IThread::Create(IAllocator& allocator, Func function, void* data) {
		if (!allocator.IsValid()) return Result<UniquePtr<IThread>>::Error(ErrorCode::INVALID_ARGUMENT, "Allocator is not valid.");
		if (function == nullptr) return Result<UniquePtr<IThread>>::Error(ErrorCode::INVALID_ARGUMENT, "Function is invalid.");

		ThreadInput threadInput = {
			.Function = function,
			.Data = data
		};

		pthread_once(&gThreadCreateMutexAndBarrierOnce, CreateMutexAndBarrier);

		pthread_mutex_lock(&gThreadCreateMutex);

		pthread_barrier_init(&gThreadCreateBarrier, NULL, 2);

		pthread_t threadID;
		int result = pthread_create(&threadID, NULL, ThreadFunc, &threadInput);
		if (result != 0) {
			pthread_barrier_destroy(&gThreadCreateBarrier);
			pthread_mutex_unlock(&gThreadCreateMutex);
			return Result<UniquePtr<IThread>>::Error(ErrorCode::SYSTEM_ERROR, "An unknown system error occurred.");
		}

		pthread_barrier_wait(&gThreadCreateBarrier);
		pthread_barrier_destroy(&gThreadCreateBarrier);

		pthread_mutex_unlock(&gThreadCreateMutex);

		Result<UniquePtr<Linux::Thread>> threadCreateResult = UniquePtr<Linux::Thread>::Create(allocator, threadID);
		if (threadCreateResult.IsError()) return Result<UniquePtr<IThread>>::FromError(threadCreateResult);

		return Result<UniquePtr<IThread>>::Success(
				UniquePtr<IThread>::From(
					Move(threadCreateResult.GetValue())));
	}

	namespace Linux {

		Mutex::Mutex()
			: mMutex() { }

		Mutex::Mutex(pthread_mutex_t mutex)
			: mMutex(mutex) { }

		Mutex::~Mutex() {
			Destroy();
		}

		Result<void> Mutex::Destroy() {
			int destroyResult = pthread_mutex_destroy(&mMutex);
			if (destroyResult != 0) {
				if (destroyResult == EBUSY) return Result<void>::Error(ErrorCode::INVALID_OBJECT, "This mutex is currently locked.");
				return Result<void>::Error(ErrorCode::SYSTEM_ERROR, "An unknown system error occurred.");
			}

			return Result<void>::Success();
		}

		Result<void> Mutex::Lock() {
			int result = pthread_mutex_lock(&mMutex);
			if (result != 0) {
				if (result == EINVAL) return Result<void>::Error(ErrorCode::INVALID_OBJECT, "This mutex is not valid.");
				if (result == EDEADLK) return Result<void>::Error(ErrorCode::DEADLOCK, "This mutex is already locked by this thread.");
				return Result<void>::Error(ErrorCode::SYSTEM_ERROR, "An unknown system error occurred.");
			}

			return Result<void>::Success();
		}

		Result<B8> Mutex::TryLock() {
			int result = pthread_mutex_trylock(&mMutex);
			if (result != 0) {
				if (result == EBUSY) return Result<B8>::Success(false);
				if (result == EINVAL) return Result<B8>::Error(ErrorCode::INVALID_OBJECT, "This mutex is invalid."); 
				return Result<B8>::Error(ErrorCode::SYSTEM_ERROR, "An unknown system error occurred.");
			}

			return Result<B8>::Success(true);
		}

		Result<void> Mutex::Unlock() {
			int result = pthread_mutex_unlock(&mMutex);
			if (result != 0) {
				if (result == EINVAL) return Result<void>::Error(ErrorCode::INVALID_OBJECT, "This mutex is not valid.");
				if (result == EPERM) return Result<void>::Error(ErrorCode::NO_PERMISSION, "This thread does not own this mutex.");
				return Result<void>::Error(ErrorCode::SYSTEM_ERROR, "An unknown system error occurred.");
			}

			return Result<void>::Success();
		}

		Barrier::Barrier()
			: mBarrier() { }

		Barrier::Barrier(pthread_barrier_t barrier)
			: mBarrier(barrier) { }

		Barrier::~Barrier() {
			Destroy();
		}

		Result<void> Barrier::Destroy() {
			int result = pthread_barrier_destroy(&mBarrier);
			if (result != 0) {
				if (result == EBUSY) return Result<void>::Error(ErrorCode::NO_PERMISSION, "This barrier is currently in use.");
				if (result == EINVAL) return Result<void>::Error(ErrorCode::INVALID_OBJECT, "This barrier is invalid.");
				return Result<void>::Error(ErrorCode::SYSTEM_ERROR, "An unknown system error occurred.");
			}

			return Result<void>::Success();
		}

		Result<void> Barrier::Wait() {
			int result = pthread_barrier_wait(&mBarrier);
			if (result != 0 && result != PTHREAD_BARRIER_SERIAL_THREAD) {
				if (result == EINVAL) return Result<void>::Error(ErrorCode::INVALID_OBJECT, "This barrier is invalid.");
				return Result<void>::Error(ErrorCode::SYSTEM_ERROR, "An unknown system error occurred.");
			}

			return Result<void>::Success();
		}

		Thread::Thread()
			: mThreadID() { }
		
		Thread::Thread(pthread_t thread)
			: mThreadID(thread) { }

		Thread::~Thread() { }

		Result<I32> Thread::Join() {
			void* exitCode = nullptr;
			int result = pthread_join(mThreadID, &exitCode);
			if (result != 0) {
				if (result == EDEADLK) return Result<I32>::Error(ErrorCode::DEADLOCK, "A deadlock was detected.");
				if (result == ESRCH) return Result<I32>::Error(ErrorCode::INVALID_OBJECT, "This thread is invalid.");
				return Result<I32>::Error(ErrorCode::SYSTEM_ERROR, "An unknown system error occurred.");
			}

			return Result<I32>::Success(static_cast<I32>(reinterpret_cast<U64>(exitCode)));
		}

	}

}

#endif // AR_PLATFORM_OS_LINUX
