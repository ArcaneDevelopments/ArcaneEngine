#include "./allocator.hpp"
#include "arcane/core/result.hpp"

namespace arcane {

	Result<LinearAllocator> LinearAllocator::create(u64 length) {
		LinearAllocator allocator{};
		allocator._capacity = length;

		Result<u8*> allocate_result = allocate_virtual(allocator._capacity, MEMORY_ACCESS_READ | MEMORY_ACCESS_WRITE);
		if (allocate_result.is_error()) return Result<LinearAllocator>::error(allocate_result);

		allocator._address = move(allocate_result.value());
		allocator._pointer = allocator._address;

		return Result<LinearAllocator>::success(allocator);
	}

	LinearAllocator::LinearAllocator()
		: _address(nullptr), _capacity(0), _pointer(nullptr) { }

	LinearAllocator::LinearAllocator(LinearAllocator&& move)
		: _address(move._address), _capacity(move._capacity), _pointer(move._pointer) {
		move._address = nullptr;	
		move._capacity = 0;
		move._pointer = nullptr;
	}

	LinearAllocator::~LinearAllocator() {
		if (!is_valid()) return;
		reset();
		deallocate_virtual(_address, _capacity);
	}

	void LinearAllocator::reset() {
		zero_memory(_address, reinterpret_cast<u64>(_pointer) - reinterpret_cast<u64>(_address));
		_pointer = _address;
	}

	Result<u8*> LinearAllocator::allocate(u64 length, u64 alignment) {
		if (!is_valid()) return Result<u8*>::error(ErrorCode::INVALID_OBJECT);
		if (length == 0) return Result<u8*>::error(ErrorCode::INVALID_ARGUMENT);
		if (!is_valid_memory_alignment(alignment)) return Result<u8*>::error(ErrorCode::INVALID_ARGUMENT);

		u8* new_pointer = align_address(_pointer, alignment);
		if (new_pointer + length > _address + _capacity) return Result<u8*>::error(ErrorCode::OUT_OF_MEMORY);

		_pointer = new_pointer + length;

		return Result<u8*>::success(new_pointer);
	}

	Result<u8*> LinearAllocator::reallocate(
			u8* old,
			u64 length,
			u64 alignment) {

		AR_DISCARD(old);
		AR_DISCARD(length);
		AR_DISCARD(alignment);

		return Result<u8*>::error(ErrorCode::UNSUPPORTED);
	}

	Result<PoolAllocator> PoolAllocator::create(u64 capacity, u64 elementLength, u64 elementAlignment) {
		if (capacity == 0) return Result<PoolAllocator>::error(ErrorCode::INVALID_ARGUMENT);
		if (elementLength < MINIMUM_ELEMENT_LENGTH) return Result<PoolAllocator>::error(ErrorCode::INVALID_ARGUMENT);
		if (!is_valid_memory_alignment(elementAlignment)) return Result<PoolAllocator>::error(ErrorCode::INVALID_ARGUMENT);

		PoolAllocator allocator;
		allocator._capacity = capacity * elementLength;

		Result<u8*> allocate_result = allocate_virtual(allocator._capacity, MEMORY_ACCESS_READ | MEMORY_ACCESS_WRITE);
		if (allocate_result.is_error()) return Result<PoolAllocator>::error(allocate_result);

		allocator._address = allocate_result.value();
		allocator._free_list = reinterpret_cast<u8**>(allocator._address);
		allocator._element_size = elementLength;
		allocator._element_alignment = elementAlignment;

		u8** currentAddress = allocator._free_list;

		for (u64 i = 0; i < capacity; i++) {
			*currentAddress = align_address(
						reinterpret_cast<u8*>(currentAddress) + allocator._element_size,
						allocator._element_alignment);
			currentAddress = reinterpret_cast<u8**>(*currentAddress);
		}

		*currentAddress = nullptr;

		return Result<PoolAllocator>::success(allocator);
	}

	PoolAllocator::PoolAllocator() : _address(nullptr), _capacity(0), _free_list(nullptr), _element_size(0), _element_alignment(0) { }

	PoolAllocator::PoolAllocator(PoolAllocator&& move) : _address(move._address), _capacity(move._capacity), _free_list(move._free_list), _element_size(move._element_size), _element_alignment(move._element_alignment) {
		move._address = nullptr;
		move._free_list = nullptr;
		move._capacity = 0;
		move._element_size = 0;
		move._element_alignment = 0;
	}

	PoolAllocator::~PoolAllocator() {
		if (!is_valid()) return;
		deallocate_virtual(_address, _capacity);
	}

	Result<u8*> PoolAllocator::allocate(u64 length, u64 alignment) {
		if (!is_valid()) return Result<u8*>::error(ErrorCode::INVALID_OBJECT);
		if (length != _element_size) return Result<u8*>::error(ErrorCode::INVALID_ARGUMENT);
		if (alignment != _element_alignment) return Result<u8*>::error(ErrorCode::INVALID_ARGUMENT);
		if (*_free_list == nullptr) return Result<u8*>::error(ErrorCode::OUT_OF_MEMORY);

		u8* block = reinterpret_cast<u8*>(_free_list);
		_free_list = reinterpret_cast<u8**>(*_free_list);	

		_allocated_bytes += length;

		return Result<u8*>::success(block);
	}

	Result<u8*> PoolAllocator::reallocate(
			u8* pointer,
			u64 length,
			u64 alignment) {

		AR_DISCARD(pointer);
		AR_DISCARD(length);
		AR_DISCARD(alignment);

		return Result<u8*>::error(ErrorCode::UNSUPPORTED);
	}

	Result<void> PoolAllocator::deallocate(u8* pointer) {
		if (!is_valid()) {
			return Result<void>::error(ErrorCode::INVALID_OBJECT);
		}

		if (_address > pointer || pointer >= _address + _capacity) {
			return Result<void>::error(ErrorCode::INVALID_ARGUMENT);
		}

		u8* free_list = reinterpret_cast<u8*>(_free_list);
		_free_list = reinterpret_cast<u8**>(pointer);
		*reinterpret_cast<u8**>(pointer) = free_list;

		_allocated_bytes -= _element_size;

		return Result<void>::success();
	}

	Result<StackAllocator> StackAllocator::create(u64 length) {
		if (length == 0) {
			return Result<StackAllocator>::error(ErrorCode::INVALID_ARGUMENT);
		}

		StackAllocator allocator{};
		allocator._capacity = length;

		Result<u8*> allocate_result =
			allocate_virtual(length, MEMORY_ACCESS_READ | MEMORY_ACCESS_WRITE);

		if (allocate_result.is_error()) {
			return Result<StackAllocator>::error(allocate_result);
		}

		allocator._address = allocate_result.value();
		allocator._marker = allocator._address;

		return Result<StackAllocator>::success(allocator);
	}

	StackAllocator::StackAllocator()
		: _address(nullptr), _capacity(0), _marker(nullptr) {
		
	}
	StackAllocator::StackAllocator(StackAllocator&& move)
		: _address(move._address), _capacity(move._capacity), _marker(move._marker) {
		
		move._address = nullptr;
		move._capacity = 0;
		move._marker = nullptr;
	}

	StackAllocator::~StackAllocator() {
		if (!is_valid()) return;
		deallocate_virtual(_address, _capacity);
	}

	Result<u8*> StackAllocator::allocate(u64 length, u64 alignment) {
		if (!is_valid()) return Result<u8*>::error(ErrorCode::INVALID_OBJECT);
		if (length == 0) return Result<u8*>::error(ErrorCode::INVALID_ARGUMENT);
		if (!is_valid_memory_alignment(alignment)) return Result<u8*>::error(ErrorCode::INVALID_ARGUMENT);
		
		u8* aligned_address = align_address(_marker, alignment); 
		if (aligned_address + length > _address + _capacity) return Result<u8*>::error(ErrorCode::OUT_OF_MEMORY);

		_marker = aligned_address + length;

		return Result<u8*>::success(aligned_address);
	}

	Result<u8*> StackAllocator::reallocate(
			u8* pointer,
			u64 length,
			u64 alignment) {

		AR_DISCARD(pointer);
		AR_DISCARD(length);
		AR_DISCARD(alignment);

		return Result<u8*>::error(ErrorCode::UNSUPPORTED);
	}
	
	Result<void> StackAllocator::roll_back(Marker marker) {
		if (!is_valid()) return Result<void>::error(ErrorCode::INVALID_OBJECT);
		if (marker > _marker || marker < _address) return Result<void>::error(ErrorCode::INVALID_ARGUMENT);

		zero_memory(marker, _marker - marker);
		_marker = marker;

		return Result<void>::success();
	}

	Result<HeapAllocator> HeapAllocator::create(u64 length) {
		if (length == 0) return Result<HeapAllocator>::error(ErrorCode::INVALID_ARGUMENT);

		HeapAllocator allocator{};
		allocator._capacity = length;

		Result<u8*> allocate_result = allocate_virtual(allocator._capacity, MEMORY_ACCESS_READ | MEMORY_ACCESS_WRITE);
		if (allocate_result.is_error()) return Result<HeapAllocator>::error(allocate_result);

		allocator._address = allocate_result.value();
		allocator._entries = reinterpret_cast<Entry*>(allocator._address);

		allocator._entries->length = allocator._capacity - sizeof(Entry);
		allocator._entries->is_occupied = false;

		return Result<HeapAllocator>::success(allocator);
	}

	HeapAllocator::HeapAllocator()
		: _address(nullptr), _capacity(0), _entries(nullptr), _allocated_bytes(0) { }

	HeapAllocator::HeapAllocator(HeapAllocator&& move)
		: _address(move._address), _capacity(move._capacity), _entries(move._entries), _allocated_bytes(move._allocated_bytes) {
		move._address = nullptr;
		move._capacity = 0;
		move._entries = nullptr;
		move._allocated_bytes = 0;
	}

	HeapAllocator::~HeapAllocator() {
		if (!is_valid()) return; 
		deallocate_virtual(_address, _capacity);
	}

	Result<u8*> HeapAllocator::allocate(u64 length, u64 alignment) {
		if (!is_valid()) return Result<u8*>::error(ErrorCode::INVALID_OBJECT);
		if (length == 0) return Result<u8*>::error(ErrorCode::INVALID_ARGUMENT);
		if (!is_valid_memory_alignment(alignment)) return Result<u8*>::error(ErrorCode::INVALID_ARGUMENT);

		// We ignore alignment because all allocations made by this allocator will be aligned to 16 bytes.
		AR_DISCARD(alignment);

		const u64 aligned_length = (length % BLOCK_LENGTH == 0) ? length : length + (length - (length % BLOCK_LENGTH));

		Entry* entry = find_available_entry(aligned_length);
		if (entry == nullptr) return Result<u8*>::error(ErrorCode::OUT_OF_MEMORY);
			
		if (can_split_entry(entry, aligned_length)) {
			split_entry(entry, aligned_length);
		}

		_allocated_bytes += aligned_length + sizeof(Entry);

		entry->is_occupied = true;

		return Result<u8*>::success(reinterpret_cast<u8*>(entry + 1));
	}

	Result<u8*> HeapAllocator::reallocate(
			u8* pointer,
			u64 length,
			u64 alignment) {

		if (!is_valid()) {
			return Result<u8*>::error(ErrorCode::INVALID_OBJECT);
		}

		AR_DISCARD(alignment);

		Entry* current_entry = reinterpret_cast<Entry*>(pointer) - 1;

		Entry* available_entry = find_available_entry(length);
		if (available_entry == nullptr) {
			return Result<u8*>::error(ErrorCode::OUT_OF_MEMORY);
		}

		u8* new_data = reinterpret_cast<u8*>(available_entry + 1);

		copy_memory(
				pointer,
				new_data,	
				current_entry->length);

		zero_memory(
				reinterpret_cast<u8*>(pointer),
				current_entry->length);

		current_entry->is_occupied = false;

		Entry* next_entry = calculate_next_entry(current_entry);

		if (next_entry != nullptr && !next_entry->is_occupied) {
			merge_consecutive_entries(current_entry);
		}

		return Result<u8*>::success(new_data);
		
	}

	Result<void> HeapAllocator::deallocate(u8* pointer) {
		if (!is_valid()) {
			return Result<void>::error(ErrorCode::INVALID_OBJECT);
		}

		if (pointer < _address || pointer >= _address + _capacity) {
			return Result<void>::error(ErrorCode::INVALID_ARGUMENT);
		}

		Entry* entry = reinterpret_cast<Entry*>(pointer) - 1;
		if (!entry->is_occupied) {
			return Result<void>::error(ErrorCode::UNEXPECTED_VALUE);
		}

		zero_memory(pointer, entry->length);

		_allocated_bytes -= entry->length + sizeof(Entry);
		entry->is_occupied = false;

		Entry* next_entry = calculate_next_entry(entry);

		if (next_entry != nullptr && !next_entry->is_occupied) {
			merge_consecutive_entries(entry);
		}

		return Result<void>::success();
	}

	void HeapAllocator::defragment() {
		if (!is_valid()) return;
		
		Entry* current_entry = _entries;

		while (current_entry != nullptr) {
			Entry* next_entry = calculate_next_entry(current_entry);
			if (next_entry == nullptr) break;

			if (current_entry->is_occupied || next_entry->is_occupied) {
				current_entry = calculate_next_entry(next_entry);
				continue;
			}

			merge_consecutive_entries(current_entry);
		}
	}

	HeapAllocator::Entry* HeapAllocator::calculate_next_entry(Entry* current) {
		Entry* next = reinterpret_cast<Entry*>(reinterpret_cast<u8*>(current + 1) + current->length);
		if (reinterpret_cast<u8*>(next) >= _address + _capacity) return nullptr;
		return next;
	}

	HeapAllocator::Entry* HeapAllocator::find_available_entry(u64 length) {
		for (Entry* current = _entries; current != nullptr; current = calculate_next_entry(current)) {
			if (current->is_occupied) continue;
			if (current->length < length) continue;
			return current;
		}

		return nullptr;
	}

	b8 HeapAllocator::can_split_entry(Entry* entry, u64 length) {
		return entry->length >= length + sizeof(Entry) + BLOCK_LENGTH;	
	}

	HeapAllocator::Entry* HeapAllocator::split_entry(Entry* entry, u64 length) {
		const u64 remaining_length = entry->length - length - sizeof(Entry);

		Entry* new_entry = reinterpret_cast<Entry*>(reinterpret_cast<u8*>(entry + 1) + length);
		new_entry->length = remaining_length;
		new_entry->is_occupied = false;

		entry->length = length;

		return new_entry;
	}

	void HeapAllocator::merge_consecutive_entries(Entry* entry) {
		Entry* next_entry = calculate_next_entry(entry);

		entry->length += next_entry->length + sizeof(Entry);
		zero_memory(reinterpret_cast<u8*>(next_entry), sizeof(Entry));
	}

}
