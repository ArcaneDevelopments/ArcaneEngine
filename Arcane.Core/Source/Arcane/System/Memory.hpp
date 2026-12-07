#ifndef ARCANE_CORE_SYSTEM_MEMORY_HPP_
#define ARCANE_CORE_SYSTEM_MEMORY_HPP_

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
	Result<void*> AllocateVirtual(U64 length, MemoryAccessFlags accessFlags);
	
	/**
	 * Returns a region allocated using ```AllocateVirtual``` to the operating system. After this call the region must no longer be accessed.
	 * @param pointer The address returned by ```AllocateVirtual```. Must not be ```nullptr```.
	 * @param length The same length that was passed to ```AllocateVirtual```. Must be greater than 0.
	 */
	Result<void> DeallocateVirtual(void* pointer, U64 length);

	B8 IsValidMemoryAlignment(U64 alignment);

	void FillMemory(void* pointer, U64 length, U8 byte);
	void ZeroMemory(void* source, U64 length);
	void CopyMemory(const void* source, void *destination, U64 length);
	void MoveMemory(void* source, void *destination, U64 length);

	class IAllocator {
	public:
		~IAllocator() = default;

		virtual Result<void*> Allocate(U64 length, U64 alignment) = 0;
		virtual void Deallocate(void* pointer) = 0;

		virtual U64 GetTotalCapacity() const = 0;
		virtual U64 GetAllocatedBytes() const = 0;
	};

	/**
	 *
	 */
	class LinearAllocator : public IAllocator {
	public:
		/**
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

		/**
		 * Creates an empty allocator with no backing memory.
		 */
		LinearAllocator();
		LinearAllocator(const LinearAllocator& copy) = delete;
		LinearAllocator& operator=(const LinearAllocator& copy) = delete;
		LinearAllocator(LinearAllocator&& move);
		LinearAllocator& operator=(LinearAllocator&& move);

		/**
		 * Resets this allocator and returns its memory back to the operating system.
		 */
		~LinearAllocator();

		/**
		 * Rewinds the allocator to the start and erases all data allocated.
		 */
		void Reset();

		/**
		 * Returns the address of the next block
		 */
		virtual Result<void*> Allocate(U64 length, U64 alignment) override;
		virtual void Deallocate(void*) override { }

		inline virtual U64 GetTotalCapacity() const override { return mCapacity; }
		inline virtual U64 GetAllocatedBytes() const override { return mAllocatedBytes; }

	private:
		U8* mAddress;
		U64 mCapacity;

		U8* mPointer;
		U64 mAllocatedBytes;
	};

}

#endif // ARCANE_CORE_SYSTEM_MEMORY_HPP_
