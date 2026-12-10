#include "./Memory.hpp"
#include <Arcane/Core/Result.hpp>

namespace Arcane {

	B8 IsValidMemoryAlignment(U64 alignment) {
		return
			alignment == 1 || 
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

	void CopyMemory(const U8* source, U8 *destination, U64 length) {
		__builtin_memcpy(destination, source, length);
	}

	void MoveMemory(U8* source, U8 *destination, U64 length) {
		__builtin_memmove(destination, source, length);
	}

	B8 CompareMemory(const U8 *a, const U8 *b, U64 length) {
		return __builtin_memcmp(a, b, length) == 0;
	}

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
		if (!IsValid()) return;
		Reset();
		DeallocateVirtual(mAddress, mCapacity);
	}

	void LinearAllocator::Reset() {
		ZeroMemory(mAddress, reinterpret_cast<U64>(mPointer) - reinterpret_cast<U64>(mAddress));
		mPointer = mAddress;
	}

	Result<U8*> LinearAllocator::Allocate(U64 length, U64 alignment) {
		if (!IsValid()) return Result<U8*>::Error(ErrorCode::INVALID_OBJECT, "This allocator is not valid.");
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
		if (!IsValid()) return;
		DeallocateVirtual(mAddress, mCapacity);
	}

	Result<U8*> PoolAllocator::Allocate(U64 length, U64 alignment) {
		if (!IsValid()) return Result<U8*>::Error(ErrorCode::INVALID_OBJECT, "This allocator is invalid.");
		if (length != mElementLength) return Result<U8*>::Error(ErrorCode::INVALID_ARGUMENT, "Requested length is not the same as element length.");
		if (alignment != mElementAlignment) return Result<U8*>::Error(ErrorCode::INVALID_ARGUMENT, "Requested alignment is not the same as element alignment.");
		if (*mFreeList == nullptr) return Result<U8*>::Error(ErrorCode::OUT_OF_MEMORY, "Out of memory.");

		U8* block = reinterpret_cast<U8*>(mFreeList);
		mFreeList = reinterpret_cast<U8**>(*mFreeList);	

		mAllocatedBytes += length;

		return Result<U8*>::Success(block);
	}

	Result<void> PoolAllocator::Deallocate(U8* pointer) {
		if (!IsValid()) return Result<void>::Error(ErrorCode::INVALID_OBJECT, "This allocator is invalid.");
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
		if (!IsValid()) return;
		DeallocateVirtual(mAddress, mCapacity);
	}

	Result<U8*> StackAllocator::Allocate(U64 length, U64 alignment) {
		if (!IsValid()) return Result<U8*>::Error(ErrorCode::INVALID_OBJECT, "This allocator is invalid.");
		if (length == 0) return Result<U8*>::Error(ErrorCode::INVALID_ARGUMENT, "Length must be greater than 0.");
		if (!IsValidMemoryAlignment(alignment)) return Result<U8*>::Error(ErrorCode::INVALID_ARGUMENT, "Alignment must be a valid memory alignment.");
		if (AlignAddress(mMarker, alignment) + length > mAddress + mCapacity) return Result<U8*>::Error(ErrorCode::OUT_OF_MEMORY, "This allocator does not have enough memory to allocate the given memory block.");

		U8* current = AlignAddress(mMarker, alignment);
		mMarker = current + length;

		return Result<U8*>::Success(current);
	}
	
	Result<void> StackAllocator::RollBack(Marker marker) {
		if (!IsValid()) return Result<void>::Error(ErrorCode::INVALID_OBJECT, "This allocator is invalid.");
		if (marker > mMarker) return Result<void>::Error(ErrorCode::INVALID_ARGUMENT, "Marker is out of bounds for this allocator.");
		if (marker < mAddress) return Result<void>::Error(ErrorCode::INVALID_ARGUMENT, "Marker is out of bounds for this allocator.");

		ZeroMemory(marker, mMarker - marker);
		mMarker = marker;

		return Result<void>::Success();
	}

	Result<HeapAllocator> HeapAllocator::Create(U64 length) {
		if (length == 0) return Result<HeapAllocator>::Error(ErrorCode::INVALID_ARGUMENT, "Length must be greater than 0.");

		HeapAllocator allocator{};
		allocator.mCapacity = length;

		Result<U8*> allocateResult = AllocateVirtual(allocator.mCapacity, MEMORY_ACCESS_READ | MEMORY_ACCESS_WRITE);
		if (allocateResult.IsError()) return Result<HeapAllocator>::FromError(allocateResult);

		allocator.mAddress = allocateResult.GetValue();
		allocator.mEntries = reinterpret_cast<Entry*>(allocator.mAddress);

		allocator.mEntries->Length = allocator.mCapacity - sizeof(Entry);
		allocator.mEntries->IsOccupied = false;

		return Result<HeapAllocator>::Success(allocator);
	}

	HeapAllocator::HeapAllocator()
		: mAddress(nullptr), mCapacity(0), mEntries(nullptr), mAllocatedBytes(0) { }

	HeapAllocator::HeapAllocator(HeapAllocator&& move)
		: mAddress(move.mAddress), mCapacity(move.mCapacity), mEntries(move.mEntries), mAllocatedBytes(move.mAllocatedBytes) {
		move.mAddress = nullptr;
		move.mCapacity = 0;
		move.mEntries = nullptr;
		move.mAllocatedBytes = 0;
	}

	HeapAllocator::~HeapAllocator() {
		if (!IsValid()) return; 
		DeallocateVirtual(mAddress, mCapacity);
	}

	Result<U8*> HeapAllocator::Allocate(U64 length, U64 alignment) {
		if (!IsValid()) return Result<U8*>::Error(ErrorCode::INVALID_OBJECT, "This allocator is invalid.");
		if (length == 0) return Result<U8*>::Error(ErrorCode::INVALID_ARGUMENT, "Length must be greater than 0.");
		if (!IsValidMemoryAlignment(alignment)) return Result<U8*>::Error(ErrorCode::INVALID_ARGUMENT, "Alignment must be a valid memory alignment.");

		// We ignore alignment because all allocations made by this allocator will be aligned to 16 bytes.
		((void)alignment);

		U64 roundedUpLength = (length % BLOCK_LENGTH == 0) ? length : length + (length - (length % BLOCK_LENGTH));

		Entry* entry = FindAvailableEntry(roundedUpLength);
		if (entry == nullptr) return Result<U8*>::Error(ErrorCode::OUT_OF_MEMORY, "This allocator is out of available memory.");
			
		if (CanSplitEntry(entry, roundedUpLength)) {
			SplitEntry(entry, roundedUpLength);
		}

		mAllocatedBytes += roundedUpLength + sizeof(Entry);

		entry->IsOccupied = true;

		return Result<U8*>::Success(reinterpret_cast<U8*>(entry + 1));
	}

	Result<void> HeapAllocator::Deallocate(U8* pointer) {
		if (!IsValid()) return Result<void>::Error(ErrorCode::INVALID_OBJECT, "This allocator is invalid.");
		if (pointer < mAddress || pointer >= mAddress + mCapacity) return Result<void>::Error(ErrorCode::INVALID_ARGUMENT, "Pointer is out of bounds for this allocator.");

		Entry* entry = reinterpret_cast<Entry*>(pointer) - 1;
		if (!entry->IsOccupied) return Result<void>::Error(ErrorCode::UNEXPECTED_VALUE, "Entry of pointer is not occupied.");

		ZeroMemory(pointer, entry->Length);

		mAllocatedBytes -= entry->Length + sizeof(Entry);
		entry->IsOccupied = false;

		Entry* nextEntry = CalculateNextEntry(entry);

		if (nextEntry != nullptr && !nextEntry->IsOccupied) {
			MergeConsecutiveEntries(entry);
		}

		return Result<void>::Success();
	}

	void HeapAllocator::Defragment() {
		if (!IsValid()) return;
		
		Entry* currentEntry = mEntries;

		while (currentEntry != nullptr) {
			Entry* nextEntry = CalculateNextEntry(currentEntry);
			if (nextEntry == nullptr) break;

			if (currentEntry->IsOccupied || nextEntry->IsOccupied) {
				currentEntry = CalculateNextEntry(nextEntry);
				continue;
			}

			MergeConsecutiveEntries(currentEntry);
		}
	}

	HeapAllocator::Entry* HeapAllocator::CalculateNextEntry(Entry* current) {
		Entry* next = reinterpret_cast<Entry*>(reinterpret_cast<U8*>(current + 1) + current->Length);
		if (reinterpret_cast<U8*>(next) >= mAddress + mCapacity) return nullptr;
		return next;
	}

	HeapAllocator::Entry* HeapAllocator::FindAvailableEntry(U64 length) {
		for (Entry* current = mEntries; current != nullptr; current = CalculateNextEntry(current)) {
			if (current->IsOccupied) continue;
			if (current->Length < length) continue;
			return current;
		}

		return nullptr;
	}

	B8 HeapAllocator::CanSplitEntry(Entry* entry, U64 length) {
		return entry->Length >= length + sizeof(Entry) + BLOCK_LENGTH;	
	}

	HeapAllocator::Entry* HeapAllocator::SplitEntry(Entry* entry, U64 length) {
		const U64 remainingLength = entry->Length - length - sizeof(Entry);

		Entry* newEntry = reinterpret_cast<Entry*>(reinterpret_cast<U8*>(entry + 1) + length);
		newEntry->Length = remainingLength;
		newEntry->IsOccupied = false;

		entry->Length = length;

		return newEntry;
	}

	void HeapAllocator::MergeConsecutiveEntries(Entry* entry) {
		Entry* nextEntry = CalculateNextEntry(entry);

		entry->Length += nextEntry->Length + sizeof(Entry);
		ZeroMemory(reinterpret_cast<U8*>(nextEntry), sizeof(Entry));
	}

}
