#ifndef ARCANE_CORE_CORE_RESULTS_HPP_
#define ARCANE_CORE_CORE_RESULTS_HPP_

#include "./Platform.hpp"
#include "./Types.hpp"

namespace Arcane {

	template<typename T>
	class Result {
	public:
		static constexpr U64 MAX_ERROR_DESCRIPTION_LENGTH = 127;

		static Result<T> Success(T&& value);
		static Result<T> Success(T& value);
		static Result<T> Error(const C8* description);

		Result();
		~Result();

		inline B8 IsError() const { return mIsError; }
		inline const T& GetValue() const { return mData.Value; }
		inline T& GetValue() { return mData.Value; }
		inline const C8* GetErrorDescription() const { return mData.ErrorDescription; }

	private:
		union {
			T Value;
			C8 ErrorDescription[MAX_ERROR_DESCRIPTION_LENGTH + 1];
		} mData;

		B8 mIsError;
	};

	template<>
	class Result<void> {
	public:
		static constexpr U64 MAX_ERROR_DESCRIPTION_LENGTH = 127;

		static Result<void> Success();
		static Result<void> Error(const C8* description);

		Result() = default;
		~Result() = default;

		inline B8 IsError() const { return mIsError; }
		inline const C8* GetErrorDescription() const { return ErrorDescription; }

	private:
		C8 ErrorDescription[MAX_ERROR_DESCRIPTION_LENGTH + 1];
		B8 mIsError;
	};

	template<typename T>
	Result<T> Result<T>::Success(T& value) {
		Result<T> result;
		result.mIsError = false;
		result.mData.Value = Move(value);

		return result;
	}

	template<typename T>
	Result<T> Result<T>::Success(T&& value) {
		Result<T> result;
		result.mIsError = false;
		result.mData.Value = Move(value);

		return result;
	}

	template<typename T>
	Result<T> Result<T>::Error(const C8* description) {
		U64 length = 0;
		for (length = 0; description[length] != 0; length++);
		if (length > MAX_ERROR_DESCRIPTION_LENGTH) length = MAX_ERROR_DESCRIPTION_LENGTH;

		Result<T> result;
		result.mIsError = true;
		for (U64 i = 0; i < length; i++) result.mData.ErrorDescription[i] = description[i];	
		result.mData.ErrorDescription[length] = 0;

		return result;
	}

	template<typename T>
	Result<T>::Result() { }

	template<typename T>
	Result<T>::~Result() {
		if (!mIsError) return;

		DestroyAt<T>(&mData.Value);
	}

}

#endif // ARCANE_CORE_CORE_RESULTS_HPP_
