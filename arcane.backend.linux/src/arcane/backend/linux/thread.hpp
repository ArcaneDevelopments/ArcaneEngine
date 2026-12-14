#if !defined(ARCANE_BACKEND_LINUX_BACKEND_LINUX_THREAD_HPP_)
#define ARCANE_BACKEND_LINUX_BACKEND_LINUX_THREAD_HPP_

#include <arcane/core/platform.hpp>

#if defined(AR_PLATFORM_OS_LINUX)

#include <arcane/system/thread.hpp>
#include <pthread.h>

namespace arcane::linux {

	class Mutex : public IMutex {
	public:
		Mutex();
		Mutex(pthread_mutex_t mutex);
		~Mutex();

		Result<void> destroy() override;

		Result<void> lock() override;
		Result<b8> try_lock() override;
		Result<void> unlock() override;

	private:
		pthread_mutex_t _mutex;
	};

	class Barrier : public IBarrier {
	public:
		Barrier();
		Barrier(pthread_barrier_t barrier);
		~Barrier();

		Result<void> destroy() override;
		Result<void> wait() override;

	private:
		pthread_barrier_t _barrier;
	};

	class Thread : public IThread {
	public:
		Thread();
		Thread(pthread_t thread);
		~Thread();

		Result<i32> join() override;

	private:
		pthread_t _thread;
	};

}

#endif // AR_PLATFORM_OS_LINUX

#endif // ARCANE_BACKEND_LINUX_BACKEND_LINUX_THREAD_HPP_
