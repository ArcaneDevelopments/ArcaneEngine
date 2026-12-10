#ifndef ARCANE_CORE_SYSTEM_MEMORY_HPP_
#define ARCANE_CORE_SYSTEM_MEMORY_HPP_

#include "Arcane/Core/Types.hpp"
#include <Arcane/Core/Result.hpp>
#include <Arcane/Core/Platform.hpp>

namespace Arcane {

	enum MemoryAccessFlagBits : U16 {
		/**
		 * Memory can be read.
		 */
		MEMORY_ACCESS_READ = 1 << 0,

		/**
		 * Memory can be written.
		 */
		MEMORY_ACCESS_WRITE = 1 << 1,

		/**
		 * Memory can be executed.
		 */
		MEMORY_ACCESS_EXECUTE = 1 << 2
	};

	/**
	 * A bitfield of ```MemoryAccessFlagBits``` values.
	 */
	using MemoryAccessFlags = U16;

	/**
	 * @returns The size of a memory page on the current system, in bytes.
	 */
	U64 GetPageSize();

	/**
	 * Allocates a new region of virtual memory with the requested access.
	 * @param length Size of the region in bytes. Must be greater than 0.
	 * @param accessFlags What the region may be used for. Must contain at least one ```MemoryAccess``` flag.
	 * @returns The start address of the memory region.
	 */
	Result<U8*> AllocateVirtual(U64 length, MemoryAccessFlags accessFlags);
	
	/**
	 * Returns a region allocated using ```AllocateVirtual``` to the operating system. After this call the region must no longer be accessed.
	 * @param pointer The address returned by ```AllocateVirtual```. Must not be ```nullptr```.
	 * @param length The same length that was passed to ```AllocateVirtual```. Must be greater than 0.
	 */
	Result<void> DeallocateVirtual(U8* pointer, U64 length);

	B8 IsValidMemoryAlignment(U64 alignment);
	U8* AlignAddress(U8* address, U64 alignment);

	void FillMemory(U8* pointer, U64 length, U8 byte);
	void ZeroMemory(U8* source, U64 length);
	void CopyMemory(const U8* source, U8 *destination, U64 length);
	void MoveMemory(U8* source, U8 *destination, U64 length);
	B8 CompareMemory(const U8* a, const U8 *b, U64 length);

	class IAllocator {
	public:
		virtual ~IAllocator() = default;

		template<typename T>
		Result<T*> Allocate(U64 count = 1) {
			Result<U8*> allocateResult = Allocate(count * sizeof(T), alignof(T));
			if (allocateResult.IsError()) return Result<T*>::FromError(allocateResult);
			return Result<T*>::Success(reinterpret_cast<T*>(allocateResult.GetValue()));
		}

		virtual Result<U8*> Allocate(U64 length, U64 alignment) = 0;
		virtual Result<void> Deallocate(U8* pointer) = 0;

		virtual B8 IsValid() const = 0;

		virtual U64 GetTotalCapacity() const = 0;
		virtual U64 GetAllocatedBytes() const = 0;
	};

	/**
	 * @brief
	 * An allocator that places allocations one after another in the order they are made. Individual allocations cannot be freed, ```Reset()``` erases all the data at once.  
	 *
	 * **Thread safe**: No
	 * **Type safe**: No
	 */
	class LinearAllocator : public IAllocator {
	public:
		/**
		 * @brief
		 * Reserves ```length``` bytes of read/write virtual memory.
		 *
		 * @param length Capacity of the allocator in bytes. 
		 * @returns The created allocator.
		 *
		 * **Errors**:
		 * * ```INVALID_ARGUMENT``` if ```length``` == 0.
		 * * ```OUT_OF_MEMORY``` if the process is out of memory.
		 */
		static Result<LinearAllocator> Create(U64 length);

		LinearAllocator();
		LinearAllocator(const LinearAllocator& copy) = delete;
		LinearAllocator& operator=(const LinearAllocator& copy) = delete;
		LinearAllocator(LinearAllocator&& move);
		LinearAllocator& operator=(LinearAllocator&& move) = delete;
		~LinearAllocator();

		/**
		 * @brief
		 * Rewinds the allocator to the start and erases all data allocated.
		 */
		void Reset();

		/**
		 * @brief
		 * Allocates ```length``` bytes from the block, starting at an address that is a multiple of ```alignment```.
		 * @param length The number of bytes to allocate.
		 * @param alignment Required alignment: 0, 2, 4, 8 or 16.
		 * @returns A ```Result<U8*>``` holding the start of the new block, or an error.
		 *
		 * **Errors:**
		 * * ```INVALID_OBJECT``` The allocator has no backing memory.
		 * * ```INVALID_ARGUMENT``` ```alignment``` is not a valid memory alignment.
		 * * ```OUT_OF_MEMORY``` the aligned start plus length is out of bounds for this allocator.
		 */
		Result<U8*> Allocate(U64 length, U64 alignment) override;

		/**
		 * @brief
		 * Does nothing. Memory is reclaimed only by ```Reset()```.
		 */
		Result<void> Deallocate(U8*) override { return Result<void>::Success(); }

		inline B8 IsValid() const override { return mAddress != nullptr; } 

		/**
		 * @brief
		 * Returns The capacity of this allocator. 
		 */
		inline virtual U64 GetTotalCapacity() const override { return mCapacity; }

		/**
		 * @brief
		 * Returns the amount of bytes dedicated to objects allocated using this allocator. This excludes memory alignment padding.
		 */
		inline virtual U64 GetAllocatedBytes() const override { return mPointer - mAddress; }

	private:
		U8* mAddress;
		U64 mCapacity;

		U8* mPointer;
	};

	/**
	 * @brief
	 * An allocator that hands out blocks of one fixed size and alignment from a pool reserved up front.
	 * Each block can be freed on its own and is reused by the next allocation.
	 *
	 * @details
	 * **Thread safe**: No
	 * **Type safe**: No 
	 */
	class PoolAllocator : public IAllocator {
	public:
		static constexpr U64 MINIMUM_ELEMENT_LENGTH = sizeof(void*); 

		/**
		 * @brief
		 * Reserves read/write virtual memory for ```count``` elements of ```elementLength``` bytes each.
		 *
		 * @param count The number of elements the pool can hold at the same time. Must be greater than 0.
		 * @param elementLength The size of one element in bytes. Must be at least ```MINIMUM_ELEMENT_LENGTH```.
		 * @param elementAlignment The alignment of every element: 0, 2, 4, 8 or 16.
		 * @returns A valid PoolAllocator on success, or an error on failure.
		 * 
		 * @details
		 * **Errors**:
		 * * ```INVALID_ARGUMENT``` if ```count``` is 0.
		 * * ```INVALID_ARGUMENT``` if ```elementLength``` is less than ```MINIMUM_ELEMENT_LENGTH```.
		 * * ```INVALID_ARGUMENT``` if ```elementAlignment``` is not a valid memory alignment.
		 * * ```OUT_OF_MEMORY``` if the process is out of memory.
		 */
		static Result<PoolAllocator> Create(U64 count, U64 elementLength, U64 elementAlignment);

		PoolAllocator();
		PoolAllocator(const PoolAllocator& allocator) = delete;
		PoolAllocator& operator=(const PoolAllocator& allocator) = delete;
		PoolAllocator(PoolAllocator&& allocator);
		PoolAllocator& operator=(PoolAllocator&& allocator) = delete;
		~PoolAllocator();

		/**
		 *
		 */
		Result<U8*> Allocate() { return Allocate(mElementLength, mElementAlignment); }
		Result<U8*> Allocate(U64 length, U64 alignment) override;
		Result<void> Deallocate(U8* pointer) override;

		inline B8 IsValid() const override { return mAddress != nullptr; }

		inline U64 GetElementLength() const { return mElementLength; }
		inline U64 GetElementAlignment() const { return mElementAlignment; }

		U64 GetTotalCapacity() const override { return mCapacity; }
		U64 GetAllocatedBytes() const override { return mAllocatedBytes; }

	private:
		U8* mAddress;	
		U8** mFreeList;
		U64 mCapacity;
		U64 mElementLength, mElementAlignment;
		U64 mAllocatedBytes;
	};

	/**
	 * @brief
	 *
	 * @details
	 * **Thread safe**: No
	 * **Type safe**: No
	 */
	class StackAllocator : public IAllocator {
	public:
		using Marker = U8*;

		static Result<StackAllocator> Create(U64 length);

		StackAllocator();
		StackAllocator(const StackAllocator& copy) = delete;
		StackAllocator& operator=(const StackAllocator& copy) = delete;
		StackAllocator(StackAllocator&& move);
		StackAllocator& operator=(StackAllocator&& move) = delete;
		~StackAllocator();

		template<typename T>
		inline Result<T*> Allocate(U64 count = 1) { return Result<T>::From(Allocate(count * sizeof(T), alignof(T))); }

		Result<U8*> Allocate(U64 length, U64 alignment) override;
		Result<void> Deallocate(U8*) override { return Result<void>::Success(); }
		Result<void> RollBack(Marker marker);

		inline B8 IsValid() const override { return mAddress != nullptr; }

		inline Marker GetMarker() const { return reinterpret_cast<Marker>(mMarker); }

		inline U64 GetAllocatedBytes() const override { return mMarker - mAddress; }
		inline U64 GetTotalCapacity() const override { return mCapacity; }

	private:
		U8* mAddress;
		U64 mCapacity;

		Marker mMarker;
	};

	/**
	 * @brief
	 * @details
	 * **Type safe**: No 
	 * **Thread safe**: No
	 */
	class HeapAllocator : public IAllocator {
	public:
		static constexpr U64 BLOCK_LENGTH = 16;

		static Result<HeapAllocator> Create(U64 length);

		HeapAllocator();
		HeapAllocator(const HeapAllocator& copy) = delete;
		HeapAllocator& operator=(const HeapAllocator& copy) = delete;
		HeapAllocator(HeapAllocator&& move);
		HeapAllocator& operator=(HeapAllocator&& move) = delete;
		~HeapAllocator();

		template<typename T>
		inline Result<T*> Allocate(U64 count = 1) { return Result<T>::From(Allocate(count * sizeof(T), alignof(T))); }

		Result<U8*> Allocate(U64 length, U64 alignment) override;
		Result<void> Deallocate(U8* pointer) override;

		void Defragment();

		inline B8 IsValid() const override { return mAddress != nullptr; }

		inline U64 GetAllocatedBytes() const override { return mAllocatedBytes; }
		inline U64 GetTotalCapacity() const override { return mCapacity; }

	private:
		struct Entry {
			U64 Length;
			U64 IsOccupied;
		};

		Entry* CalculateNextEntry(Entry* current);
		Entry* FindAvailableEntry(U64 length);
		B8 CanSplitEntry(Entry* entry, U64 length);
		Entry* SplitEntry(Entry* entry, U64 size);
		void MergeConsecutiveEntries(Entry* entry);

		U8* mAddress;
		U64 mCapacity;

		Entry* mEntries;
		U64 mAllocatedBytes;
	};

	template<typename T>
	class UniquePtr {
	public:
		template<typename U>
		friend class UniquePtr;

		template<typename... Args>
		static Result<UniquePtr<T>> Create(IAllocator& allocator, Args&&... args);

		template<typename U>
		static UniquePtr<T> From(UniquePtr<U>&& other);

		UniquePtr();
		UniquePtr(const UniquePtr<T>& copy) = delete;
		UniquePtr<T>& operator=(const UniquePtr<T>& copy) = delete;
		UniquePtr(UniquePtr<T>&& move);
		UniquePtr<T>& operator=(UniquePtr<T>&& move);
		~UniquePtr();

		Result<void> Release();

		inline B8 IsValid() const { return mPointer != nullptr; }

		inline T* GetPointer() { return mPointer; }
		inline const T* GetPointer() const { return mPointer; }
		inline T& GetReference() { return *mPointer; }
		inline const T& GetReference() const { return *mPointer; }

		inline T* operator->() { return mPointer; }
		inline const T* operator->() const { return mPointer; }

		inline IAllocator* GetAllocator() const { return mAllocator; }
	private:
		IAllocator* mAllocator;
		T* mPointer;
	};

	template<typename T>
	class SharedPtr {
	public:
		template<typename... Args>
		static Result<SharedPtr<T>> Create(IAllocator& allocator, Args&&... args);

		SharedPtr();
		SharedPtr(const SharedPtr<T>& copy);
		SharedPtr<T>& operator=(const SharedPtr<T>& copy);
		SharedPtr(SharedPtr<T>&& move);
		SharedPtr<T>& operator=(SharedPtr<T>&& move);
		~SharedPtr();

		Result<void> Release();

		inline T* GetPointer() { return mBlock->Pointer; }
		inline const T* GetPointer() const { return mBlock->Pointer; }
		inline T& GetReference() { return *mBlock->Pointer; }
		inline const T& GetReference() const { return *mBlock->Pointer; }
		inline U64 GetReferenceCount() const { return mBlock->Count; }

		inline T* operator->() { return mBlock->Pointer; }
		inline const T* operator->() const { return mBlock->Pointer; }

		inline B8 IsValid() const { return mBlock != nullptr; }
	private:
		struct Block {
			U64 Count;
			T* Pointer;
		};

		IAllocator* mAllocator;
		Block* mBlock;
	};

	template<typename T>
	template<typename... Args>
	Result<UniquePtr<T>> UniquePtr<T>::Create(IAllocator& allocator, Args&&... args) {
		if (!allocator.IsValid()) return Result<UniquePtr<T>>::Error(ErrorCode::INVALID_ARGUMENT, "The given allocator is invalid.");

		UniquePtr<T> pointer;
		pointer.mAllocator = &allocator;

		Result<U8*> allocateResult = pointer.mAllocator->Allocate(sizeof(T), alignof(T));
		if (allocateResult.IsError()) return Result<UniquePtr<T>>::FromError(allocateResult);
		pointer.mPointer = reinterpret_cast<T*>(allocateResult.GetValue());

		pointer.mPointer = ConstructAt(pointer.mPointer, Forward<Args>(args)...);

		return Result<UniquePtr<T>>::Success(pointer);
	}

	template<typename T>
	template<typename U>
	UniquePtr<T> UniquePtr<T>::From(UniquePtr<U>&& other) {
		UniquePtr<T> pointer{};

		pointer.mAllocator = other.mAllocator;
		pointer.mPointer = reinterpret_cast<U*>(other.mPointer);

		other.mPointer = nullptr;

		return pointer;
	}

	template<typename T>
	UniquePtr<T>::UniquePtr()
		: mAllocator(nullptr), mPointer(nullptr) { }

	template<typename T>
	UniquePtr<T>::UniquePtr(UniquePtr<T>&& move)
		: mAllocator(move.mAllocator), mPointer(move.mPointer) {
		move.mAllocator = nullptr;
		move.mPointer = nullptr;
	}

	template<typename T>
	UniquePtr<T>& UniquePtr<T>::operator=(UniquePtr<T>&& move) {
		Release();

		mAllocator = move.mAllocator;
		mPointer = move.mPointer;

		move.mAllocator = nullptr;
		move.mPointer = nullptr;

		return *this;
	}

	template<typename T>
	UniquePtr<T>::~UniquePtr() {
		Release();
	}

	template<typename T>
	Result<void> UniquePtr<T>::Release() {
		if (!IsValid()) return Result<void>::Error(ErrorCode::INVALID_OBJECT, "This pointer is invalid.");

		DestroyAt(mPointer);

		Result<void> deallocateResult = mAllocator->Deallocate(reinterpret_cast<U8*>(mPointer));
		if (deallocateResult.IsError()) return deallocateResult;

		mAllocator = nullptr;
		mPointer = nullptr;

		return Result<void>::Success();
	}

	template<typename T>
	template<typename... Args>
	Result<SharedPtr<T>> SharedPtr<T>::Create(IAllocator& allocator, Args&&... args) {
		if (!allocator.IsValid()) return Result<SharedPtr<T>>::Error(ErrorCode::INVALID_ARGUMENT, "Allocator is not valid.");

		SharedPtr<T> pointer{};
		pointer.mAllocator = &allocator;

		Result<Block*> blockAllocateResult = pointer.mAllocator->Allocate<Block>();
		if (blockAllocateResult.IsError()) return Result<SharedPtr<T>>::FromError(blockAllocateResult);

		Result<T*> valueAllocateResult = pointer.mAllocator->Allocate<T>();
		if (valueAllocateResult.IsError()) return Result<SharedPtr<T>>::FromError(valueAllocateResult);

		pointer.mBlock = blockAllocateResult.GetValue();
		pointer.mBlock->Pointer = valueAllocateResult.GetValue();
		pointer.mBlock->Count = 1;

		ConstructAt(pointer.mBlock->Pointer, Forward<Args>(args)...);

		return Result<SharedPtr<T>>::Success(pointer);
	}

	template<typename T>
	SharedPtr<T>::SharedPtr()
		: mAllocator(nullptr), mBlock(nullptr) { }

	template<typename T>
	SharedPtr<T>::SharedPtr(const SharedPtr<T>& copy)
		: mAllocator(copy.mAllocator), mBlock(copy.mBlock) {
		if (!copy.IsValid()) return;

		mBlock->Count++;
	}

	template<typename T>
	SharedPtr<T>& SharedPtr<T>::operator=(const SharedPtr<T>& copy) {
		Release();

		mAllocator = copy.mAllocator;
		mBlock = copy.mBlock;

		mBlock->Count++;

		return *this;
	}

	template<typename T>
	SharedPtr<T>::SharedPtr(SharedPtr<T>&& move)
		: mAllocator(move.mAllocator), mBlock(move.mBlock) {
		
		move.mAllocator = nullptr;
		move.mBlock = nullptr;
	}

	template<typename T>
	SharedPtr<T>& SharedPtr<T>::operator=(SharedPtr<T>&& move) {
		Release();

		mAllocator = move.mAllocator;
		mBlock = move.mBlock;

		move.mAllocator = nullptr;
		move.mBlock = nullptr;

		return *this;
	}

	template<typename T>
	SharedPtr<T>::~SharedPtr() {
		Release();
	}

	template<typename T>
	Result<void> SharedPtr<T>::Release() {
		if (!IsValid()) return Result<void>::Success();	

		mBlock->Count--;

		if (mBlock->Count == 0) {
			DestroyAt(mBlock->Pointer);
			Result<void> valueDeallocateResult = mAllocator->Deallocate(reinterpret_cast<U8*>(mBlock->Pointer));
			if (valueDeallocateResult.IsError()) return valueDeallocateResult;

			mBlock->Pointer = nullptr;

			Result<void> blockDeallocateResult = mAllocator->Deallocate(reinterpret_cast<U8*>(mBlock));
			if (blockDeallocateResult.IsError()) return blockDeallocateResult;
		}

		mAllocator = nullptr;
		mBlock = nullptr;

		return Result<void>::Success();
	}

}

#endif // ARCANE_CORE_SYSTEM_MEMORY_HPP_
