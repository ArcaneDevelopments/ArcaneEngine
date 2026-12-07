#include "./Memory.hpp"
#include "Arcane/Core/Result.hpp"

namespace Arcane {

	B8 IsValidMemoryAlignment(U64 alignment) {
		return
			alignment == 0 || 
			alignment == 2 || 
			alignment == 4 || 
			alignment == 8 || 
			alignment == 16; 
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

		U8* newPointer = CalculateNextPointer(alignment);
		if (newPointer + length > mAddress + mCapacity) return Result<void*>::Error(ErrorCode::OUT_OF_MEMORY, "Out of memory.");

		mAllocatedBytes += length;
		mPointer = newPointer + length;

		return Result<void*>::Success(newPointer);
	}

	U8* LinearAllocator::CalculateNextPointer(U64 alignment) {
		if (alignment == 0) return mPointer;
		if (reinterpret_cast<U64>(mPointer) % alignment == 0) return mPointer;
		
		return mPointer + (alignment - (reinterpret_cast<U64>(mPointer) % alignment));
	}

}
