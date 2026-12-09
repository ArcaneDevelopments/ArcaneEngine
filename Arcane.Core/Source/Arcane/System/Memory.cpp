#include "./Memory.hpp"
#include <Arcane/Core/Result.hpp>

namespace Arcane {

	B8 IsValidMemoryAlignment(U64 alignment) {
		return
			alignment == 0 || 
			alignment == 2 || 
			alignment == 4 || 
			alignment == 8 || 
			alignment == 16; 
	}

	U8* AlignAddress(U8* address, U64 alignment) {
		if (alignment == 0) return address;
		if (reinterpret_cast<U64>(address) % alignment == 0) return address;
		
		return address + alignment - (reinterpret_cast<U64>(address) % alignment);
	}

	void FillMemory(U8* pointer, U64 length, U8 byte) {
		__builtin_memset(pointer, byte, length);
	}

	void ZeroMemory(U8* source, U64 length) {
		FillMemory(source, length, 0);
	}

	void CopyMemory(const U8* source, U8 *destination, U64 length);
	void MoveMemory(U8* source, U8 *destination, U64 length);
	

	Result<LinearAllocator> LinearAllocator::Create(U64 length) {
		LinearAllocator allocator{};
		allocator.mCapacity = length;

		Result<U8*> allocateResult = AllocateVirtual(allocator.mCapacity, MEMORY_ACCESS_READ | MEMORY_ACCESS_WRITE);
		if (allocateResult.IsError()) return Result<LinearAllocator>::FromError(allocateResult);

		allocator.mAddress = allocateResult.GetValue();
		allocator.mPointer = allocator.mAddress;

		return Result<LinearAllocator>::Success(allocator);
	}

	LinearAllocator::LinearAllocator()
		: mAddress(nullptr), mCapacity(0), mPointer(nullptr) { }

	LinearAllocator::LinearAllocator(LinearAllocator&& move)
		: mAddress(move.mAddress), mCapacity(move.mCapacity), mPointer(move.mPointer) {
		move.mAddress = nullptr;	
		move.mCapacity = 0;
		move.mPointer = nullptr;
	}

	LinearAllocator::~LinearAllocator() {
		Reset();
		DeallocateVirtual(mAddress, mCapacity);
	}

	void LinearAllocator::Reset() {
		ZeroMemory(mAddress, reinterpret_cast<U64>(mPointer) - reinterpret_cast<U64>(mAddress));
		mPointer = mAddress;
	}

	Result<U8*> LinearAllocator::Allocate(U64 length, U64 alignment) {
		if (mAddress == nullptr) return Result<U8*>::Error(ErrorCode::INVALID_OBJECT, "This allocator is not valid.");
		if (length == 0) return Result<U8*>::Error(ErrorCode::INVALID_ARGUMENT, "Length must be greater than 0.");
		if (!IsValidMemoryAlignment(alignment)) return Result<U8*>::Error(ErrorCode::INVALID_ARGUMENT, "Alignment must be a valid memory alignment");

		U8* newPointer = AlignAddress(mPointer, alignment);
		if (newPointer + length > mAddress + mCapacity) return Result<U8*>::Error(ErrorCode::OUT_OF_MEMORY, "Allocator does not have the enough space for this allocation.");

		mPointer = newPointer + length;

		return Result<U8*>::Success(newPointer);
	}

	Result<PoolAllocator> PoolAllocator::Create(U64 capacity, U64 elementLength, U64 elementAlignment) {
		if (capacity == 0) return Result<PoolAllocator>::Error(ErrorCode::INVALID_ARGUMENT, "Allocator element capacity must be greater than 0.");
		if (elementLength < MINIMUM_ELEMENT_LENGTH) return Result<PoolAllocator>::Error(ErrorCode::INVALID_ARGUMENT, "Element length must be less than or equal to MINIMUM_ELEMENT_LENGTH.");
		if (!IsValidMemoryAlignment(elementAlignment)) return Result<PoolAllocator>::Error(ErrorCode::INVALID_ARGUMENT, "Element alignment must be a valid memory alignment.");

		PoolAllocator allocator;
		allocator.mCapacity = capacity * elementLength;

		Result<U8*> allocateResult = AllocateVirtual(allocator.mCapacity, MEMORY_ACCESS_READ | MEMORY_ACCESS_WRITE);
		if (allocateResult.IsError()) return Result<PoolAllocator>::FromError(allocateResult);

		allocator.mAddress = allocateResult.GetValue();
		allocator.mFreeList = reinterpret_cast<U8**>(allocator.mAddress);
		allocator.mElementLength = elementLength;
		allocator.mElementAlignment = elementAlignment;

		U8** currentAddress = allocator.mFreeList;

		for (U64 i = 0; i < capacity; i++) {
			*currentAddress = AlignAddress(
						reinterpret_cast<U8*>(currentAddress) + allocator.mElementLength,
						allocator.mElementAlignment);
			currentAddress = reinterpret_cast<U8**>(*currentAddress);
		}

		*currentAddress = nullptr;

		return Result<PoolAllocator>::Success(allocator);
	}

	PoolAllocator::PoolAllocator() : mAddress(nullptr), mFreeList(nullptr), mCapacity(0), mElementLength(0), mElementAlignment(0) { }

	PoolAllocator::PoolAllocator(PoolAllocator&& move) : mAddress(move.mAddress), mFreeList(move.mFreeList), mCapacity(move.mCapacity), mElementLength(move.mElementLength), mElementAlignment(move.mElementAlignment) {
		move.mAddress = nullptr;
		move.mFreeList = nullptr;
		move.mCapacity = 0;
		move.mElementLength = 0;
		move.mElementAlignment = 0;
	}

	PoolAllocator::~PoolAllocator() {
		DeallocateVirtual(mAddress, mCapacity);
	}

	Result<U8*> PoolAllocator::Allocate(U64 length, U64 alignment) {
		if (mAddress == nullptr) return Result<U8*>::Error(ErrorCode::INVALID_OBJECT, "This allocator is invalid.");
		if (length != mElementLength) return Result<U8*>::Error(ErrorCode::INVALID_ARGUMENT, "Requested length is not the same as element length.");
		if (alignment != mElementAlignment) return Result<U8*>::Error(ErrorCode::INVALID_ARGUMENT, "Requested alignment is not the same as element alignment.");
		if (*mFreeList == nullptr) return Result<U8*>::Error(ErrorCode::OUT_OF_MEMORY, "Out of memory.");

		U8* block = reinterpret_cast<U8*>(mFreeList);
		mFreeList = reinterpret_cast<U8**>(*mFreeList);	

		mAllocatedBytes += length;

		return Result<U8*>::Success(block);
	}

	Result<void> PoolAllocator::Deallocate(U8* pointer) {
		if (mAddress == nullptr) return Result<void>::Error(ErrorCode::INVALID_OBJECT, "This allocator is invalid.");
		if (mAddress > pointer || pointer >= mAddress + mCapacity) return Result<void>::Error(ErrorCode::INVALID_ARGUMENT, "Pointer is out of bounds for this allocator.");

		U8* freeList = reinterpret_cast<U8*>(mFreeList);
		mFreeList = reinterpret_cast<U8**>(pointer);
		*reinterpret_cast<U8**>(pointer) = freeList;

		mAllocatedBytes -= mElementLength;

		return Result<void>::Success();
	}

	Result<StackAllocator> StackAllocator::Create(U64 length) {
		if (length == 0) return Result<StackAllocator>::Error(ErrorCode::INVALID_ARGUMENT, "Length must be greater than 0.");

		StackAllocator allocator{};
		allocator.mCapacity = length;

		Result<U8*> allocateResult = AllocateVirtual(length, MEMORY_ACCESS_READ | MEMORY_ACCESS_WRITE);
		if (allocateResult.IsError()) return Result<StackAllocator>::FromError(allocateResult);

		allocator.mAddress = allocateResult.GetValue();
		allocator.mMarker = allocator.mAddress;

		return Result<StackAllocator>::Success(allocator);
	}

	StackAllocator::StackAllocator()
		: mAddress(nullptr), mCapacity(0), mMarker(nullptr) {
		
	}
	StackAllocator::StackAllocator(StackAllocator&& move)
		: mAddress(move.mAddress), mCapacity(move.mCapacity), mMarker(move.mMarker) {
		
		move.mAddress = nullptr;
		move.mCapacity = 0;
		move.mMarker = nullptr;
	}

	StackAllocator::~StackAllocator() {
		DeallocateVirtual(mAddress, mCapacity);
	}

	Result<U8*> StackAllocator::Allocate(U64 length, U64 alignment) {
		if (mAddress == nullptr) return Result<U8*>::Error(ErrorCode::INVALID_OBJECT, "This allocator is invalid.");
		if (length == 0) return Result<U8*>::Error(ErrorCode::INVALID_ARGUMENT, "Length must be greater than 0.");
		if (!IsValidMemoryAlignment(alignment)) return Result<U8*>::Error(ErrorCode::INVALID_ARGUMENT, "Alignment must be a valid memory alignment.");
		if (AlignAddress(mMarker, alignment) + length > mAddress + mCapacity) return Result<U8*>::Error(ErrorCode::OUT_OF_MEMORY, "This allocator does not have enough memory to allocate the given memory block.");

		U8* current = mMarker;

		return Result<U8*>::Success(current);
	}
	
	Result<void> StackAllocator::RollBack(Marker marker) {
		if (mAddress == nullptr) return Result<void>::Error(ErrorCode::INVALID_OBJECT, "This allocator is invalid.");
		if (marker > mMarker) return Result<void>::Error(ErrorCode::INVALID_ARGUMENT, "Marker is out of bounds for this allocator.");
		if (marker < mAddress) return Result<void>::Error(ErrorCode::INVALID_ARGUMENT, "Marker is out of bounds for this allocator.");

		ZeroMemory(marker, mMarker - marker);
		mMarker = marker;

		return Result<void>::Success();
	}

}
