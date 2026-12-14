#include <arcane/core/platform.hpp>

#if defined(AR_PLATFORM_OS_LINUX)

#include <arcane/system/time.hpp>
#include <time.h>

namespace arcane {

	Time Time::now() {
		timespec timespec{};

		int result = clock_gettime(CLOCK_REALTIME, &timespec);
		if (result == -1) return Time{};

		return Time{ static_cast<f64>(timespec.tv_nsec) / 1'000'000'000.0 + timespec.tv_sec }; 
	}

}

#endif // AR_PLATFORM_OS_LINUX 
