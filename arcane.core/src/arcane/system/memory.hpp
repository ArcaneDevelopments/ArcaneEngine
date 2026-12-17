#ifndef ARCANE_CORE_SYSTEM_MEMORY_HPP_
#define ARCANE_CORE_SYSTEM_MEMORY_HPP_

#include <arcane/core/core.hpp>

namespace arcane {

	enum MemoryAccessFlagBits : u16 {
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
	using MemoryAccessFlags = u16;

	/**
	 * @returns The size of a memory page on the current system, in bytes.
	 */
	u64 page_size();

	/**
	 * Allocates a new region of virtual memory with the requested access.
	 * @param length Size of the region in bytes. Must be greater than 0.
	 * @param accessFlags What the region may be used for. Must contain at least one ```MemoryAccess``` flag.
	 * @returns The start address of the memory region.
	 */
	Result<u8*> allocate_virtual(u64 size, MemoryAccessFlags accessFlags);
	
	/**
	 * Returns a region allocated using ```AllocateVirtual``` to the operating system. After this call the region must no longer be accessed.
	 * @param pointer The address returned by ```AllocateVirtual```. Must not be ```nullptr```.
	 * @param length The same length that was passed to ```AllocateVirtual```. Must be greater than 0.
	 */
	Result<void> deallocate_virtual(u8* pointer, u64 length);

	b8 is_valid_memory_alignment(u64 alignment);
	u8* align_address(u8* address, u64 alignment);

	u16 byte_swap(u16 value);
	u32 byte_swap(u32 value);
	u64 byte_swap(u64 value);

	u32 leading_zeroes(u32 value);
	u32 leading_zeroes(u64 value);

	u32 trailing_zeroes(u32 value);
	u32 trailing_zeroes(u64 value);

	u32 pop_count(u32 value);
	u32 pop_count(u64 value);

	void fill_memory(u8* pointer, u64 length, u8 byte);
	void zero_memory(u8* source, u64 length);
	void copy_memory(const u8* source, u8 *destination, u64 length);
	void move_memory(u8* source, u8 *destination, u64 length);
	b8 compare_memory(const u8* a, const u8 *b, u64 length);

	class IAllocator {
	public:
		virtual ~IAllocator() = default;

		template<typename T>
		Result<T*> allocate(u64 count = 1) {
			Result<u8*> allocate_result = allocate(count * sizeof(T), alignof(T));
			if (allocate_result.is_error()) return Result<T*>::error(allocate_result);

			return Result<T*>::success(reinterpret_cast<T*>(move(allocate_result.value())));
		}

		virtual Result<u8*> allocate(u64 size, u64 alignment) = 0;
		virtual Result<u8*> reallocate(u8* pointer, u64 size, u64 alignment) = 0;
		virtual Result<void> deallocate(u8* pointer) = 0;

		virtual b8 is_valid() const = 0;

		virtual u64 capacity() const = 0;
		virtual u64 allocated_bytes() const = 0;
	};

}

#endif // ARCANE_CORE_SYSTEM_MEMORY_HPP_
