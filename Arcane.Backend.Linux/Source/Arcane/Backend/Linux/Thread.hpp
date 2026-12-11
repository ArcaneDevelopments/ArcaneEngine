#ifndef ARCANE_BACKEND_LINUX_THREAD_HPP_
#define ARCANE_BACKEND_LINUX_THREAD_HPP_

#include <Arcane/Core/Platform.hpp>

#ifdef AR_PLATFORM_OS_LINUX

#include <Arcane/System/Thread.hpp>
#include <pthread.h>

namespace Arcane::Linux {

	class Mutex : public IMutex {
	public:
		Mutex();
		Mutex(pthread_mutex_t mutex);
		~Mutex();

		Result<void> Destroy();

		Result<void> Lock();
		Result<B8> TryLock();
		Result<void> Unlock();

	private:
		pthread_mutex_t mMutex;
	};

	class Barrier : public IBarrier {
	public:
		Barrier();
		Barrier(pthread_barrier_t barrier);
		~Barrier();

		Result<void> Destroy() override;

		Result<void> Wait() override;

	private:
		pthread_barrier_t mBarrier;
	};

	class Thread : public IThread {
	public:
		Thread();
		Thread(pthread_t thread);
		~Thread();

		Result<I32> Join() override;

	private:
		pthread_t mThreadID;
	};

}

#endif // AR_PLATFORM_OS_LINUX

#endif // ARCANE_BACKEND_LINUX_THREAD_HPP_
