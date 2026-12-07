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

	void* AlignAddress(void* address, U64 alignment) {
		if (alignment == 0) return address;
		if (reinterpret_cast<U64>(address) % alignment == 0) return address;
		
		return reinterpret_cast<void*>(
				reinterpret_cast<U64>(address) + (alignment - (reinterpret_cast<U64>(address) % alignment)));
	}

	void FillMemory(void* pointer, U64 length, U8 byte) {
		__builtin_memset(pointer, byte, length);
	}

	void ZeroMemory(void* source, U64 length) {
		FillMemory(source, length, 0);
	}

	void CopyMemory(const void* source, void *destination, U64 length);
	void MoveMemory(void* source, void *destination, U64 length);
	
	LinearAllocator::LinearAllocator() : mAddress(nullptr), mCapacity(0), mPointer(nullptr), mAllocatedBytes(0) { }

	Result<LinearAllocator> LinearAllocator::Create(U64 length) {
		LinearAllocator allocator{};

		Result<void*> result = AllocateVirtual(length, MEMORY_ACCESS_READ | MEMORY_ACCESS_WRITE);
		if (result.IsError()) { return Result<LinearAllocator>::Error(result.GetErrorCode(), result.GetErrorDescription()); }

		allocator.mAddress = reinterpret_cast<U8*>(result.GetValue());
		allocator.mCapacity = length;
		allocator.mPointer = allocator.mAddress;
		allocator.mAllocatedBytes = 0;

		return Result<LinearAllocator>::Success(allocator);
	}

	LinearAllocator::LinearAllocator(LinearAllocator&& move) : mAddress(move.mAddress), mCapacity(move.mCapacity), mPointer(move.mPointer), mAllocatedBytes(move.mAllocatedBytes) {
		move.mAddress = nullptr;	
		move.mCapacity = 0;
		move.mPointer = nullptr;
		move.mAllocatedBytes = 0;
	}

	LinearAllocator& LinearAllocator::operator=(LinearAllocator&& move) {
		mAddress = move.mAddress;
		mCapacity = move.mCapacity;
		mPointer = move.mPointer;
		mAllocatedBytes = move.mAllocatedBytes;

		move.mAddress = nullptr;	
		move.mCapacity = 0;
		move.mPointer = nullptr;
		move.mAllocatedBytes = 0;

		return *this;
	}

	LinearAllocator::~LinearAllocator() {
		Reset();
		DeallocateVirtual(mAddress, mCapacity);
	}

	void LinearAllocator::Reset() {
		ZeroMemory(mAddress, reinterpret_cast<U64>(mPointer) - reinterpret_cast<U64>(mAddress));
		mPointer = mAddress;
		mAllocatedBytes = 0;
	}

	Result<void*> LinearAllocator::Allocate(U64 length, U64 alignment) {
		if (mAddress == nullptr) return Result<void*>::Error(ErrorCode::INVALID_OBJECT, "Allocator is not initialized.");
		if (length == 0) return Result<void*>::Success(nullptr);
		if (!IsValidMemoryAlignment(alignment)) return Result<void*>::Error(ErrorCode::INVALID_ARGUMENT, "Alignment is not a valid memory alignment");

		U8* newPointer = reinterpret_cast<U8*>(AlignAddress(mPointer, alignment));
		if (newPointer + length > mAddress + mCapacity) return Result<void*>::Error(ErrorCode::OUT_OF_MEMORY, "Out of memory.");

		mAllocatedBytes += length;
		mPointer = newPointer + length;

		return Result<void*>::Success(newPointer);
	}

	Result<PoolAllocator> PoolAllocator::Create(U64 capacity, U64 elementLength, U64 elementAlignment) {
		if (capacity == 0) return Result<PoolAllocator>::Error(ErrorCode::INVALID_ARGUMENT, "Allocator element capacity cannot be 0.");
		if (elementLength < MINIMUM_ELEMENT_LENGTH) return Result<PoolAllocator>::Error(ErrorCode::INVALID_ARGUMENT, "Element length must be less than or equal to MINIMUM_ELEMENT_LENGTH.");

		PoolAllocator allocator;
		allocator.mCapacity = capacity * elementLength;

		Result<void*> address = AllocateVirtual(allocator.mCapacity, MEMORY_ACCESS_READ | MEMORY_ACCESS_WRITE);
		if (address.IsError()) return Result<PoolAllocator>::Error(address.GetErrorCode(), address.GetErrorDescription());

		allocator.mAddress = reinterpret_cast<U8*>(address.GetValue());
		allocator.mFreeList = reinterpret_cast<U8**>(allocator.mAddress);
		allocator.mElementLength = elementLength;
		allocator.mElementAlignment = elementAlignment;

		U8** currentAddress = allocator.mFreeList;

		for (U64 i = 0; i < capacity; i++) {
			*currentAddress = reinterpret_cast<U8*>(
					AlignAddress(
						reinterpret_cast<U8*>(currentAddress) + allocator.mElementLength,
						allocator.mElementAlignment));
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

	PoolAllocator& PoolAllocator::operator=(PoolAllocator&& move) {
		mAddress = move.mAddress;
		mFreeList = move.mFreeList;
		mCapacity = move.mCapacity;
		mElementLength = move.mElementLength;
		mElementAlignment = move.mElementAlignment;

		move.mAddress = nullptr;
		move.mFreeList = nullptr;
		move.mCapacity = 0;
		move.mElementLength = 0;
		move.mElementAlignment = 0;

		return *this;
	}

	PoolAllocator::~PoolAllocator() {
		DeallocateVirtual(mAddress, mCapacity);
	}

	Result<void*> PoolAllocator::Allocate(U64 length, U64 alignment) {
		if (mAddress == nullptr) return Result<void*>::Error(ErrorCode::INVALID_OBJECT, "This allocator is invalid.");
		if (length != mElementLength) return Result<void*>::Error(ErrorCode::INVALID_ARGUMENT, "Requested length is not the same as element length.");
		if (alignment != mElementAlignment) return Result<void*>::Error(ErrorCode::INVALID_ARGUMENT, "Requested alignment is not the same as element alignment.");
		if (*mFreeList == nullptr) return Result<void*>::Error(ErrorCode::OUT_OF_MEMORY, "Out of memory.");

		U8* block = reinterpret_cast<U8*>(mFreeList);
		mFreeList = reinterpret_cast<U8**>(*mFreeList);	

		mAllocatedBytes += length;

		return Result<void*>::Success(block);
	}

	void PoolAllocator::Deallocate(void* pointer) {
		if (mAddress == nullptr) return;
		if (mAddress > pointer || pointer >= mAddress + mCapacity) return;

		U8* freeList = reinterpret_cast<U8*>(mFreeList);
		mFreeList = reinterpret_cast<U8**>(pointer);
		*reinterpret_cast<U8**>(pointer) = freeList;

		mAllocatedBytes -= mElementLength;
	}

}
