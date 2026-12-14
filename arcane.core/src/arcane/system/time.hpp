#if !defined(ARCANE_CORE_SYSTEM_TIME_HPP_)
#define ARCANE_CORE_SYSTEM_TIME_HPP_ 1

#include <arcane/core/core.hpp>

namespace arcane {

	struct Time {
	public:
		static Time now();

		inline static Time from_millis(f64 milliseconds);
		inline static Time from_seconds(f64 seconds);
		inline static Time from_minutes(f64 minutes);
		inline static Time from_hours(f64 hours);

		Time() : _seconds(0) { }
		explicit Time(f64 seconds) : _seconds(seconds) { }

		inline f64 to_millis() const { return _seconds * 1'000.0; }
		inline f64 to_seconds() const { return _seconds; }
		inline f64 to_minutes() const { return _seconds / 60.0; }
		inline f64 to_hours() const { return _seconds / 3'600.0; }

	private:
		f64 _seconds;
	};

	namespace Literals {

		inline Time operator""_ms(long double count) { return Time::from_millis(count); }
		inline Time operator""_s(long double count) { return Time::from_seconds(count); }
		inline Time operator""_min(long double count) { return Time::from_minutes(count); }
		inline Time operator""_hr(long double count) { return Time::from_hours(count); }

	}

	Time Time::from_millis(f64 milliseconds) {
		return Time{ milliseconds / 1'000.0f };
	}
	
	Time Time::from_seconds(f64 seconds) {
		return Time{ seconds };
	}

	Time Time::from_minutes(f64 minutes) {
		return Time{ minutes * 60.0 };
	}

	Time Time::from_hours(f64 hours) {
		return Time{ hours * 3'600.0 };
	}

}

#endif // ARCANE_CORE_SYSTEM_TIME_HPP_
