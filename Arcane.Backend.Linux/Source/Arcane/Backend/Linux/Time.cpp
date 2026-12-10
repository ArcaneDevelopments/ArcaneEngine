#include <Arcane/Core/Platform.hpp>

#ifdef AR_PLATFORM_OS_LINUX

#include <Arcane/System/Time.hpp>
#include <time.h>

namespace Arcane {

	Time Time::Now() {
		timespec timespec{};

		int result = clock_gettime(CLOCK_REALTIME, &timespec);
		if (result == -1) return Time{};

		return Time{ static_cast<F64>(timespec.tv_nsec) / 1'000'000'000.0 + timespec.tv_sec }; 
	}

}

#endif // AR_PLATFORM_OS_LINUX 
