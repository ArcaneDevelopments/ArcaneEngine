#ifndef ARCANE_CORE_DATA_STRING_HPP_
#define ARCANE_CORE_DATA_STRING_HPP_

#include <Arcane/Core/Platform.hpp>
#include "./Buffer.hpp"
#include "Arcane/Core/Result.hpp"
#include "Arcane/System/Memory.hpp"

namespace Arcane {

	template<typename T = C8>
	class String {
	public:
		static constexpr U64 GetLength(const T* string);

		static constexpr View<T> CreateView(const T* literal);

		static Result<String<T>> Allocate(IAllocator& allocator, U64 length);
		static Result<String<T>> From(IAllocator& allocator, const T* string);

		String();
		String(const String<T>& string) = delete;
		String<T>& operator=(const String<T>& string) = delete;
		String(String<T>&& string);
		String<T>& operator=(String<T>&& string);
		~String();

		Result<void> Deallocate();

		Result<void> Resize(U64 length);

		View<T> GetView(U64 offset, U64 length) const;
		Slice<T> GetSlice(U64 offset, U64 length);

		B8 operator==(const String<T>& other) const;
		B8 operator!=(const String<T>& other) const;

		inline View<T> GetView() const { return GetView(0, mLength); }
		inline Slice<T> GetSlice() { return GetSlice(0, mLength); }

		inline B8 IsValid() const { return mBuffer.IsValid(); }

		inline Buffer<T>& GetBuffer() { return mBuffer; }
		inline const Buffer<T>& GetBuffer() const { return mBuffer; }
		inline U64 GetLength() const { return mLength; }

	private:
		Buffer<T> mBuffer;
		U64 mLength;
	};

	using WideString = String<C16>;

	using StringView = View<C8>;
	using WideStringView = View<C16>;

	using StringSlice = Slice<C8>;
	using WideStringSlice = Slice<C16>;

	template<typename T>
	constexpr U64 String<T>::GetLength(const T* string) {
		if (string == nullptr) return U64_MAX;

		U64 length = 0;
		for (; string[length] != 0; length++);
		return length;
	}

	template<typename T>
	constexpr View<T> String<T>::CreateView(const T* literal) {
		if (literal == nullptr) return View<T>{};

		const U64 length = GetLength(literal);	

		return View<T>{ literal, length };
	}

	template<typename T>
	Result<String<T>> String<T>::Allocate(IAllocator& allocator, U64 length) {
		String<T> string{};
		string.mLength = 0;

		Result<Buffer<T>> bufferAllocateResult = Buffer<T>::Allocate(allocator, length);
		if (bufferAllocateResult.IsError()) return Result<String<T>>::FromError(bufferAllocateResult);

		string.mBuffer = Move(bufferAllocateResult.GetValue());

		return Result<String<T>>::Success(string);
	}

	template<typename T>
	Result<String<T>> String<T>::From(IAllocator& allocator, const T* data) {
		if (!allocator.IsValid()) return Result<String<T>>::Error(ErrorCode::INVALID_ARGUMENT, "Allocator is not valid.");
		if (data == nullptr) return Result<String<T>>::Error(ErrorCode::INVALID_ARGUMENT, "String data is not valid.");

		String<T> string{};
		string.mLength = GetLength(data);

		Result<Buffer<T>> bufferAllocateResult = Buffer<T>::Allocate(allocator, string.mLength);
		if (bufferAllocateResult.IsError()) return Result<String<T>>::FromError(bufferAllocateResult);

		string.mBuffer = Move(bufferAllocateResult.GetValue());

		Copy(View<T>{ data, string.mLength }, string.mBuffer.GetSlice());

		return Result<String<T>>::Success(string);
	}

	template<typename T>
	String<T>::String()
		: mBuffer(), mLength(0) { }

	template<typename T>
	String<T>::String(String<T>&& move)
		: mBuffer(Move(move.mBuffer)), mLength(move.mLength) {
		move.mLength = 0;
	}

	template<typename T>
	String<T>& String<T>::operator=(String<T>&& move) {
		Deallocate();

		mBuffer = Move(move.mBuffer);
		mLength = move.mLength;

		move.mLength = 0;
	}

	template<typename T>
	String<T>::~String() {
		Deallocate();
	}

	template<typename T>
	Result<void> String<T>::Deallocate() {
		Result<void> bufferDeallocateResult = mBuffer.Deallocate();
		if (bufferDeallocateResult.IsError()) return bufferDeallocateResult;

		mLength = 0;

		return Result<void>::Success();
	}

	template<typename T>
	Result<void> String<T>::Resize(U64 length) {
		if (!IsValid()) return Result<void>::Error(ErrorCode::INVALID_OBJECT, "This string is invalid.");
		if (mLength >= length) return Result<void>::Success();

		Result<void> bufferResizeResult = mBuffer.Resize(length);
		if (bufferResizeResult.IsError()) return bufferResizeResult;

		mLength = length;
		Zero(GetSlice());

		return Result<void>::Success();
	}

	template<typename T>
	View<T> String<T>::GetView(U64 offset, U64 length) const {
		if (offset + length > mLength) return View<T>{};
		return mBuffer.GetView(offset, length);
	}

	template<typename T>
	Slice<T> String<T>::GetSlice(U64 offset, U64 length) {
		if (offset + length > mLength) return Slice<T>{};
		return mBuffer.GetSlice(offset, length);
	}

	template<typename T>
	B8 String<T>::operator==(const String<T>& other) const {
		return Compare(GetView(), other.GetView());	
	}

	template<typename T>
	B8 String<T>::operator!=(const String<T>& other) const {
		return !Compare(GetView(), other.GetView());
	}

}

#endif // ARCANE_CORE_DATA_STRING_HPP_
