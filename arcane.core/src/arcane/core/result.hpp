#if !defined(ARCANE_CORE_CORE_RESULTS_HPP_)
#define ARCANE_CORE_CORE_RESULTS_HPP_ 1

#include "./platform.hpp"
#include "./types.hpp"

namespace arcane {

	enum class ErrorCode {
		NO_ERROR = 0,

		INVALID_OBJECT,
		INVALID_ARGUMENT,

		UNREACHABLE,
		UNEXPECTED_VALUE,
		UNSUPPORTED,

		OUT_OF_MEMORY,
		SYSTEM_ERROR,

		NO_PERMISSION,
		FILE_EXISTS,
		FILE_IN_USE,

		DEADLOCK,

		ALREADY_IN_USE,
		NOT_FOUND,
		TIMED_OUT,
		ALREADY_CONNECTED,
		CONNECTION_REFUSED,
		CONNECTION_ABORTED
	};

	template<typename T>
	class Result {
	public:
		static Result<T> success(T&& value);
		static Result<T> success(T& value);
		static Result<T> error(ErrorCode code);

		template<typename U>
		static Result<T> error(Result<U>& other);

		template<typename U>
		static Result<T> error(Result<U>&& other);

		Result();
		Result(const Result<T>& copy) = delete;
		Result<T>& operator=(const Result<T>& copy) = delete;
		Result(Result<T>&& move);
		Result<T>& operator=(Result<T>&& move) = delete;
		~Result();

		inline b8 is_error() const { return _error_code != ErrorCode::NO_ERROR; }
		inline ErrorCode error_code() const { return _error_code; }

		inline const T& value() const { return _value; }
		inline T& value() { return _value; }

	private:
		Result(ErrorCode code, T&& value);
		Result(ErrorCode code);

		ErrorCode _error_code;
		T _value;
	};

	template<>
	class Result<void> {
	public:
		static Result<void> success();
		static Result<void> error(ErrorCode code);
		template<typename U>
		static Result<void> error(Result<U>& other);

		template<typename U>
		static Result<void> error(Result<U>&& other);

		Result() = default;
		~Result() = default;

		inline b8 is_error() const { return _error_code != ErrorCode::NO_ERROR; }
		inline ErrorCode error_code() const { return _error_code; }

	private:
		ErrorCode _error_code;
	};

	template<typename T>
	Result<T> Result<T>::success(T& value) {
		return Result<T>{ ErrorCode::NO_ERROR, move(value) };
	}

	template<typename T>
	Result<T> Result<T>::success(T&& value) {
		return Result<T>{ ErrorCode::NO_ERROR, move(value) };
	}

	template<typename T>
	Result<T> Result<T>::error(ErrorCode code) {
		return Result<T>{ code };
	}

	template<typename T>
	template<typename U>
	Result<T> Result<T>::error(Result<U>& other) {
		return Result<T>::error(other.error_code());
	}

	template<typename T>
	template<typename U>
	Result<T> Result<T>::error(Result<U>&& other) {
		return Result<T>::error(other.error_code());
	}

	template<typename T>
	Result<T>::Result() { }
	
	template<typename T>
	Result<T>::Result(ErrorCode code, T&& value)
		: _error_code(code), _value(move(value)) { }

	template<typename T>
	Result<T>::Result(ErrorCode code)
		: _error_code(code) { }

	template<typename T>
	Result<T>::Result(Result<T>&& move)
		: _error_code(move._error_code), _value(move(move._value)) { }

	template<typename T>
	Result<T>::~Result() {
		if (_error_code != ErrorCode::NO_ERROR) return;

		destroy_at<T>(&_value);
	}

	template<typename U>
	Result<void> Result<void>::error(Result<U>& other) {
		return Result<void>::error(other.error_code());
	}

	template<typename U>
	Result<void> Result<void>::error(Result<U>&& other) {
		return Result<void>::error(other.error_code());
	}

}

#endif // ARCANE_CORE_CORE_RESULTS_HPP_
