#ifndef ARCANE_CORE_DATA_BUFFER_HPP_
#define ARCANE_CORE_DATA_BUFFER_HPP_

#include <Arcane/System/Memory.hpp>
#include <Arcane/Core/Platform.hpp>
#include <Arcane/Core/Result.hpp>

namespace Arcane {

	template<typename T = U8>
	class View {
	public:
		constexpr View();
		constexpr View(const T* begin, const T* end);
		constexpr View(const T* data, U64 length);

		constexpr View<T> GetView(U64 offset, U64 length) const;

		template<typename U>
		constexpr View<U> As() const;

		constexpr inline B8 IsValid() const { return mData != nullptr; }
		constexpr inline const T* GetBegin() const { return mData; }
		constexpr inline const T* GetEnd() const { return mData + mLength; }

		constexpr inline const T* GetData() const { return mData; }
		constexpr inline U64 GetLength() const { return mLength; }

	private:
		const T* mData;
		U64 mLength;
	};

	template<typename T = U8>
	class Slice {
	public:
		Slice();
		Slice(T* begin, T* end);
		Slice(T* data, U64 length);

		View<T> GetView(U64 offset, U64 length) const;
		Slice<T> GetSlice(U64 offset, U64 length) const;

		template<typename U>
		Slice<U> As() const;

		inline View<T> GetView() const { return GetView(0, mLength); }

		inline B8 IsValid() const { return mData != nullptr; }

		inline T* GetBegin() const { return mData; }
		inline T* GetEnd() const { return mData + mLength; }

		inline T* GetData() const { return mData; }
		inline U64 GetLength() const { return mLength; }

	private:
		T* mData;
		U64 mLength;
	};


	template<typename T = U8>
	class Buffer {
	public:
		static Result<Buffer> Allocate(IAllocator& allocator, U64 length, U64 alignment = alignof(T));

		Buffer();
		Buffer(const Buffer<T>& copy) = delete;
		Buffer<T>& operator=(const Buffer<T>& copy) = delete;
		Buffer(Buffer<T>&& move);
		Buffer<T>& operator=(Buffer<T>&& move);
		~Buffer();

		Result<void> Deallocate();
		Result<void> Resize(U64 length);

		View<T> GetView(U64 offset, U64 length) const; 
		Slice<T> GetSlice(U64 offset, U64 length); 

		inline View<T> GetView() const { return GetView(0, mLength); }
		inline Slice<T> GetSlice() { return GetSlice(0, mLength); }
		inline B8 IsValid() const { return mData != nullptr; }

		inline U64 GetLength() const { return mLength; }
		inline T* GetData() { return mData; }
		inline const T* GetData() const { return mData; }
		inline IAllocator* GetAllocator() const { return mAllocator; }

	private:
		IAllocator* mAllocator;
		T* mData;
		U64 mLength;
	};

	template<typename T>
	void Copy(const View<T>& source, const Slice<T>& destination);
	
	template<typename T>
	void Move(const Slice<T>& source, const Slice<T>& destination);

	template<typename T>
	void Fill(const Slice<T>& slice, U8 byte);

	template<typename T>
	inline void Zero(const Slice<T>& slice) { Fill<T>(slice, 0); }

	template<typename T>
	B8 Compare(const View<T>& a, const View<T>& b);

	template<typename T>
	constexpr View<T>::View()
		: mData(nullptr), mLength(0) { }

	template<typename T>
	constexpr View<T>::View(const T* begin, const T* end)
		: mData(begin), mLength(end - begin) { }

	template<typename T>
	constexpr View<T>::View(const T* data, U64 length)
		: mData(data), mLength(length) { }

	template<typename T>
	constexpr View<T> View<T>::GetView(U64 offset, U64 length) const {
		if (offset + length > mLength) return View<T>{};
		return View<T>{ mData + offset, length };
	}

	template<typename T>
	template<typename U>
	constexpr View<U> View<T>::As() const {
		const U64 byteLength = mLength * sizeof(T);
		if (byteLength % sizeof(U) != 0) return View<U>{};
		return View<U>{ reinterpret_cast<const U*>(mData), byteLength / sizeof(U) };
	}

	template<typename T>
	Slice<T>::Slice()
		: mData(nullptr), mLength(0) { }

	template<typename T>
	Slice<T>::Slice(T* begin, T* end)
		: mData(begin), mLength(end - begin) { }

	template<typename T>
	Slice<T>::Slice(T* data, U64 length)
		: mData(data), mLength(length) { }

	template<typename T>
	View<T> Slice<T>::GetView(U64 offset, U64 length) const {
		if (offset + length > mLength) return View<T>{};
		return View<T>{ mData + offset, length };
	}

	template<typename T>
	Slice<T> Slice<T>::GetSlice(U64 offset, U64 length) const {
		if (offset + length > mLength) return Slice<T>{};
		return Slice<T>{ mData + offset, length };
	}

	template<typename T>
	template<typename U>
	Slice<U> Slice<T>::As() const {
		const U64 byteLength = mLength * sizeof(T);
		if (byteLength % sizeof(U) != 0) return Slice<U>{};
		return Slice<U>{ reinterpret_cast<U*>(mData), byteLength / sizeof(U) };
	}

	template<typename T>
	Result<Buffer<T>> Buffer<T>::Allocate(IAllocator &allocator, U64 length, U64 alignment) {
		if (!allocator.IsValid()) return Result<Buffer<T>>::Error(ErrorCode::INVALID_ARGUMENT, "Allocator is not valid.");

		Buffer<T> buffer{};
		buffer.mAllocator = &allocator;
		buffer.mLength = length;

		Result<U8*> allocationResult = buffer.mAllocator->Allocate(length * sizeof(T), alignment);
		if (allocationResult.IsError()) return Result<Buffer<T>>::FromError(allocationResult);

		buffer.mData = reinterpret_cast<T*>(allocationResult.GetValue());

		return Result<Buffer<T>>::Success(buffer);
	}

	template<typename T>
	Buffer<T>::Buffer()
		: mAllocator(nullptr), mData(nullptr), mLength(0) { }

	template<typename T>
	Buffer<T>::Buffer(Buffer<T>&& move)
		: mAllocator(move.mAllocator), mData(move.mData), mLength(move.mLength) {
		move.mAllocator = nullptr;
		move.mData = nullptr;
		move.mLength = 0;
	}

	template<typename T>
	Buffer<T>& Buffer<T>::operator=(Buffer<T>&& move) {
		mAllocator = move.mAllocator;
		mData = move.mData;
		mLength = move.mLength;

		move.mAllocator = nullptr;
		move.mData = nullptr;
		move.mLength = 0;

		return *this;
	}

	template<typename T>
	Buffer<T>::~Buffer() {
		Deallocate();
	}

	template<typename T>
	Result<void> Buffer<T>::Deallocate() {
		if (!IsValid()) return Result<void>::Success();

		Result<void> deallocateResult = mAllocator->Deallocate(reinterpret_cast<U8*>(mData));
		if (deallocateResult.IsError()) return deallocateResult;

		mAllocator = nullptr;
		mData = nullptr;
		mLength = 0;

		return Result<void>::Success();
	}

	template<typename T>
	Result<void> Buffer<T>::Resize(U64 length) {
		if (!IsValid()) return Result<void>::Error(ErrorCode::INVALID_OBJECT, "This buffer is invalid.");
		if (mLength >= length) return Result<void>::Success();

		mLength = length;

		Result<T*> allocationResult = mAllocator->Allocate<T>(mLength);
		if (allocationResult.IsError()) return Result<void>::FromError(allocationResult);

		Result<void> deallocationResult = mAllocator->Deallocate(reinterpret_cast<U8*>(mData));
		if (deallocationResult.IsError()) return Result<void>::FromError(deallocationResult);

		mData = allocationResult.GetValue();

		return Result<void>::Success();
	}

	template<typename T>
	View<T> Buffer<T>::GetView(U64 offset, U64 length) const {
		if (offset + length > mLength) return View<T>{};
		return View<T>{ mData + offset, length };
	}

	template<typename T>
	Slice<T> Buffer<T>::GetSlice(U64 offset, U64 length) {
		if (offset + length > mLength) return Slice<T>{};
		return Slice<T>{ mData + offset, length };
	}

	template<typename T>
	void Copy(const View<T>& source, const Slice<T>& destination) {
		if (!source.IsValid() || !destination.IsValid()) return;
		if (source.GetLength() != destination.GetLength()) return;	
		CopyMemory(
				reinterpret_cast<const U8*>(source.GetData()),
				reinterpret_cast<U8*>(destination.GetData()),
				source.GetLength() * sizeof(T));
	}
	
	template<typename T>
	void Move(const Slice<T>& source, const Slice<T>& destination) {
		if (!source.IsValid() || !destination.IsValid()) return;
		if (source.GetLength() != destination.GetLength()) return;	
		MoveMemory(
				reinterpret_cast<U8*>(source.GetData()),
				reinterpret_cast<U8*>(destination.GetData()),
				source.GetLength() * sizeof(T));
	}

	template<typename T>
	B8 Compare(const View<T>& a, const View<T>& b) {
		if (!a.IsValid() || !b.IsValid()) return false;
		if (a.GetLength() != b.GetLength()) return false;
		return CompareMemory(
				reinterpret_cast<const U8*>(a.GetData()),
				reinterpret_cast<const U8*>(b.GetData()),
				a.GetLength() * sizeof(T));
	}

	template<typename T>
	void Fill(const Slice<T>& slice, U8 byte) {
		if (!slice.IsValid()) return;
		FillMemory(
				reinterpret_cast<U8*>(slice.GetData()),
				slice.GetLength(),
				byte);
	}

}

#endif // ARCANE_CORE_DATA_BUFFER_HPP_
