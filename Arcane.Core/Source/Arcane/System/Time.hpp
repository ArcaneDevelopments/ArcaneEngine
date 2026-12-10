#ifndef ARCANE_CORE_SYSTEM_TIME_HPP_
#define ARCANE_CORE_SYSTEM_TIME_HPP_

#include <Arcane/Core/Platform.hpp>

namespace Arcane {

	struct Time {
	public:
		static Time Now();

		inline static Time FromMilliseconds(F64 milliseconds);
		inline static Time FromSeconds(F64 seconds);
		inline static Time FromMinutes(F64 minutes);
		inline static Time FromHours(F64 hours);

		Time() : mSeconds(0) { }
		explicit Time(F64 seconds) : mSeconds(seconds) { }

		inline F64 ToMilliseconds() const { return mSeconds * 1'000.0; }
		inline F64 ToSeconds() const { return mSeconds; }
		inline F64 ToMinutes() const { return mSeconds / 60.0; }
		inline F64 ToHours() const { return mSeconds / 3'600.0; }

	private:
		F64 mSeconds;
	};

	namespace Literals {

		inline Time operator""_ms(long double count) { return Time::FromMilliseconds(count); }
		inline Time operator""_s(long double count) { return Time::FromSeconds(count); }
		inline Time operator""_min(long double count) { return Time::FromMinutes(count); }
		inline Time operator""_hr(long double count) { return Time::FromHours(count); }

	}

	Time Time::FromMilliseconds(F64 milliseconds) {
		return Time{ milliseconds / 1'000.0f };
	}
	
	Time Time::FromSeconds(F64 seconds) {
		return Time{ seconds };
	}

	Time Time::FromMinutes(F64 minutes) {
		return Time{ minutes * 60.0 };
	}

	Time Time::FromHours(F64 hours) {
		return Time{ hours * 3'600.0 };
	}

}

#endif // ARCANE_CORE_SYSTEM_TIME_HPP_
