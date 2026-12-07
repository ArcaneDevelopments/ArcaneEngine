#ifndef ARCANE_CORE_CORE_RESULTS_HPP_
#define ARCANE_CORE_CORE_RESULTS_HPP_

#include "./Platform.hpp"
#include "./Types.hpp"

namespace Arcane {

	enum class ErrorCode {
		NO_ERROR = 0,

		INVALID_OBJECT,
		INVALID_ARGUMENT,

		UNREACHABLE,
		UNEXPECTED_RESULT,

		OUT_OF_MEMORY,
		SYSTEM_ERROR
	};

	template<typename T>
	class Result {
	public:
		static constexpr U64 MAX_ERROR_DESCRIPTION_LENGTH = 127;

		static Result<T> Success(T&& value);
		static Result<T> Success(T& value);
		static Result<T> Error(ErrorCode code, const C8* description);

		Result();
		Result(const Result<T>& copy) = delete;
		Result<T>& operator=(const Result<T>& copy) = delete;
		Result(Result<T>&& move);
		Result<T>& operator=(Result<T>&& move);
		~Result();

		inline B8 IsError() const { return mErrorCode != ErrorCode::NO_ERROR; }
		inline ErrorCode GetErrorCode() const { return mErrorCode; }
		inline const C8* GetErrorDescription() const { return mErrorDescription; }

		inline const T& GetValue() const { return mValue; }
		inline T& GetValue() { return mValue; }

	private:
		T mValue;
		C8 mErrorDescription[MAX_ERROR_DESCRIPTION_LENGTH + 1];
		ErrorCode mErrorCode;
	};

	template<>
	class Result<void> {
	public:
		static constexpr U64 MAX_ERROR_DESCRIPTION_LENGTH = 127;

		static Result<void> Success();
		static Result<void> Error(ErrorCode code, const C8* description);
		
		template<typename U>
		static Result<void> FromError(const Result<U>& other);

		Result() = default;
		~Result() = default;

		inline B8 IsError() const { return mErrorCode != ErrorCode::NO_ERROR; }
		inline ErrorCode GetErrorCode() const { return mErrorCode; }
		inline const C8* GetErrorDescription() const { return mErrorDescription; }

	private:
		C8 mErrorDescription[MAX_ERROR_DESCRIPTION_LENGTH + 1];
		ErrorCode mErrorCode;
	};

	template<typename T>
	Result<T> Result<T>::Success(T& value) {
		Result<T> result;
		result.mErrorCode = ErrorCode::NO_ERROR;
		result.mValue = Move(value);

		return result;
	}

	template<typename T>
	Result<T> Result<T>::Success(T&& value) {
		Result<T> result;
		result.mErrorCode = ErrorCode::NO_ERROR;
		result.mValue = Move(value);

		return result;
	}

	template<typename T>
	Result<T> Result<T>::Error(ErrorCode code, const C8* description) {
		U64 length = 0;
		for (length = 0; description[length] != 0; length++);
		if (length > MAX_ERROR_DESCRIPTION_LENGTH) length = MAX_ERROR_DESCRIPTION_LENGTH;

		Result<T> result;
		result.mErrorCode = code;
		for (U64 i = 0; i < length; i++) result.mErrorDescription[i] = description[i];	
		result.mErrorDescription[length] = 0;

		return result;
	}

	template<typename T>
	Result<T>::Result() { }

	template<typename T>
	Result<T>::Result(Result<T>&& move) : mErrorCode(move.mErrorCode) {
		if (mErrorCode == ErrorCode::NO_ERROR) {
			mValue = Move(move.mValue);
		} else {
			for (U64 i = 0; i < MAX_ERROR_DESCRIPTION_LENGTH; i++) mErrorDescription[i] = move.mErrorDescription[i];
		}
	}

	template<typename T>
	Result<T>& Result<T>::operator=(Result<T>&& move) {
		mErrorCode = move.mErrorCode;
		if (mErrorCode == ErrorCode::NO_ERROR) {
			mValue = Move(move.mValue);
		} else {
			for (U64 i = 0; i < MAX_ERROR_DESCRIPTION_LENGTH; i++) mErrorDescription[i] = move.mErrorDescription[i];
		}

		return *this;
	}

	template<typename T>
	Result<T>::~Result() {
		if (mErrorCode != ErrorCode::NO_ERROR) return;

		DestroyAt<T>(&mValue);
	}

}

#endif // ARCANE_CORE_CORE_RESULTS_HPP_
