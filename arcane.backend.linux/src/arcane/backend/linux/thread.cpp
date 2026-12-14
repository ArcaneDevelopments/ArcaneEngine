#include "./thread.hpp"

#if defined(AR_PLATFORM_OS_LINUX)

#include <pthread.h>
#include <time.h>
#include <errno.h>

namespace arcane {

	struct ThreadInput {
		IThread::Func function;	
		void *data;
	};

	pthread_once_t g_thread_create_mutex_and_barrier_once{ PTHREAD_ONCE_INIT };
	pthread_mutex_t g_thread_create_mutex{};
	pthread_barrier_t g_thread_create_barrier{};

	thread_local linux::Thread g_current_thread{ pthread_self() };

	void create_mutex_and_barrier() {
		int mutex_init_result = pthread_mutex_init(&g_thread_create_mutex, NULL);
		if (mutex_init_result != 0) return;

		int barrier_init_result = pthread_barrier_init(&g_thread_create_barrier, NULL, 2);
		if (barrier_init_result != 0) return;
	}

	[[noreturn]] void* thread_func(void* Data) {
		ThreadInput input = *reinterpret_cast<ThreadInput*>(Data);
		
		pthread_barrier_wait(&g_thread_create_barrier);
		i32 result = input.function(input.data);
		pthread_exit(reinterpret_cast<void*>(static_cast<u64>(result)));
	}

	Result<UniquePtr<IMutex>> IMutex::create(IAllocator& allocator) {
		if (!allocator.is_valid()) return Result<UniquePtr<IMutex>>::error(ErrorCode::INVALID_ARGUMENT);

		pthread_mutex_t mutex;
		int mutex_init_result = pthread_mutex_init(&mutex, NULL);
		if (mutex_init_result != 0) {
			return Result<UniquePtr<IMutex>>::error(ErrorCode::SYSTEM_ERROR);
		}

		Result<UniquePtr<linux::Mutex>> mutex_create_result = UniquePtr<linux::Mutex>::create(allocator, mutex);
		if (mutex_create_result.is_error()) return Result<UniquePtr<IMutex>>::error(mutex_create_result);

		return Result<UniquePtr<IMutex>>::success(
				UniquePtr<IMutex>::from(
					move(mutex_create_result.value())));
	}

	Result<UniquePtr<IBarrier>> IBarrier::create(IAllocator& allocator, u32 count) {
		if (!allocator.is_valid()) return Result<UniquePtr<IBarrier>>::error(ErrorCode::INVALID_ARGUMENT);
		if (count == 0) return Result<UniquePtr<IBarrier>>::error(ErrorCode::INVALID_ARGUMENT);

		pthread_barrier_t barrier;
		int barrier_init_result = pthread_barrier_init(&barrier, NULL, count);
		if (barrier_init_result != 0) {
			if (barrier_init_result == ENOMEM) return Result<UniquePtr<IBarrier>>::error(ErrorCode::OUT_OF_MEMORY);
			return Result<UniquePtr<IBarrier>>::error(ErrorCode::SYSTEM_ERROR);
		}

		Result<UniquePtr<linux::Barrier>> barrier_create_result = UniquePtr<linux::Barrier>::create(allocator, barrier);
		if (barrier_create_result.is_error()) return Result<UniquePtr<IBarrier>>::error(barrier_create_result);

		return Result<UniquePtr<IBarrier>>::success(
				UniquePtr<IBarrier>::from(
					move(barrier_create_result.value())));
	}

	IThread& IThread::current() {
		return g_current_thread;
	}

	void IThread::sleep(Time time) {
		i64 seconds = time.to_seconds();
		i64 nanoseconds = (time.to_millis() - seconds) * 1'000'000;

		timespec sleepTime = {
			.tv_sec = seconds,
			.tv_nsec = nanoseconds
		};

		int _ = nanosleep(&sleepTime, nullptr);
	}

	Result<UniquePtr<IThread>> IThread::create(IAllocator& allocator, Func function, void* data) {
		if (!allocator.is_valid()) return Result<UniquePtr<IThread>>::error(ErrorCode::INVALID_ARGUMENT);
		if (function == nullptr) return Result<UniquePtr<IThread>>::error(ErrorCode::INVALID_ARGUMENT);

		ThreadInput thread_input = {
			.function = function,
			.data = data
		};

		pthread_once(&g_thread_create_mutex_and_barrier_once, create_mutex_and_barrier);

		pthread_mutex_lock(&g_thread_create_mutex);

		pthread_t threadID;
		int result = pthread_create(&threadID, NULL, thread_func, &thread_input);
		if (result != 0) {
			pthread_mutex_unlock(&g_thread_create_mutex);
			return Result<UniquePtr<IThread>>::error(ErrorCode::SYSTEM_ERROR);
		}

		pthread_barrier_wait(&g_thread_create_barrier);

		pthread_mutex_unlock(&g_thread_create_mutex);

		Result<UniquePtr<linux::Thread>> thread_create_result = UniquePtr<linux::Thread>::create(allocator, threadID);
		if (thread_create_result.is_error()) return Result<UniquePtr<IThread>>::error(thread_create_result);

		return Result<UniquePtr<IThread>>::success(
				UniquePtr<IThread>::from(
					move(thread_create_result.value())));
	}

	namespace linux {

		Mutex::Mutex()
			: _mutex() { }

		Mutex::Mutex(pthread_mutex_t mutex)
			: _mutex(mutex) { }

		Mutex::~Mutex() {
			destroy();
		}

		Result<void> Mutex::destroy() {
			int destroyResult = pthread_mutex_destroy(&_mutex);
			if (destroyResult != 0) {
				if (destroyResult == EBUSY) return Result<void>::error(ErrorCode::INVALID_OBJECT);
				return Result<void>::error(ErrorCode::SYSTEM_ERROR);
			}

			return Result<void>::success();
		}

		Result<void> Mutex::lock() {
			int result = pthread_mutex_lock(&_mutex);
			if (result != 0) {
				if (result == EINVAL) return Result<void>::error(ErrorCode::INVALID_OBJECT);
				if (result == EDEADLK) return Result<void>::error(ErrorCode::DEADLOCK);
				return Result<void>::error(ErrorCode::SYSTEM_ERROR);
			}

			return Result<void>::success();
		}

		Result<b8> Mutex::try_lock() {
			int result = pthread_mutex_trylock(&_mutex);
			if (result != 0) {
				if (result == EBUSY) return Result<b8>::success(false);
				if (result == EINVAL) return Result<b8>::error(ErrorCode::INVALID_OBJECT); 
				return Result<b8>::error(ErrorCode::SYSTEM_ERROR);
			}

			return Result<b8>::success(true);
		}

		Result<void> Mutex::unlock() {
			int result = pthread_mutex_unlock(&_mutex);
			if (result != 0) {
				if (result == EINVAL) return Result<void>::error(ErrorCode::INVALID_OBJECT);
				if (result == EPERM) return Result<void>::error(ErrorCode::NO_PERMISSION);
				return Result<void>::error(ErrorCode::SYSTEM_ERROR);
			}

			return Result<void>::success();
		}

		Barrier::Barrier()
			: _barrier() { }

		Barrier::Barrier(pthread_barrier_t barrier)
			: _barrier(barrier) { }

		Barrier::~Barrier() {
			destroy();
		}

		Result<void> Barrier::destroy() {
			int result = pthread_barrier_destroy(&_barrier);
			if (result != 0) {
				if (result == EBUSY) return Result<void>::error(ErrorCode::NO_PERMISSION);
				if (result == EINVAL) return Result<void>::error(ErrorCode::INVALID_OBJECT);
				return Result<void>::error(ErrorCode::SYSTEM_ERROR);
			}

			return Result<void>::success();
		}

		Result<void> Barrier::wait() {
			int result = pthread_barrier_wait(&_barrier);
			if (result != 0 && result != PTHREAD_BARRIER_SERIAL_THREAD) {
				if (result == EINVAL) return Result<void>::error(ErrorCode::INVALID_OBJECT);
				return Result<void>::error(ErrorCode::SYSTEM_ERROR);
			}

			return Result<void>::success();
		}

		Thread::Thread()
			: _thread() { }
		
		Thread::Thread(pthread_t thread)
			: _thread(thread) { }

		Thread::~Thread() { }

		Result<i32> Thread::join() {
			void* exit_data = nullptr;
			int result = pthread_join(_thread, &exit_data);

			if (result != 0) {
				if (result == EDEADLK) return Result<i32>::error(ErrorCode::DEADLOCK);
				if (result == ESRCH) return Result<i32>::error(ErrorCode::INVALID_OBJECT);
				return Result<i32>::error(ErrorCode::SYSTEM_ERROR);
			}

			return Result<i32>::success(static_cast<i32>(reinterpret_cast<u64>(exit_data)));
		}

	}

}

#endif // AR_PLATFORM_OS_LINUX
