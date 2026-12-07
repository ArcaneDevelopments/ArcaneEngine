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
	void* AlignAddress(void* address, U64 alignment);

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

		/**
		 * @brief
		 * Creates an empty allocator with no backing memory.
		 */
		LinearAllocator();
		LinearAllocator(const LinearAllocator& copy) = delete;
		LinearAllocator& operator=(const LinearAllocator& copy) = delete;
		LinearAllocator(LinearAllocator&& move);
		LinearAllocator& operator=(LinearAllocator&& move);

		/**
		 * @brief
		 * Resets this allocator and returns its memory back to the operating system.
		 */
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
		 * @returns A ```Result<void*>``` holding the start of the new block, or an error.
		 *
		 * **Errors:**
		 * * ```INVALID_OBJECT``` The allocator has no backing memory.
		 * * ```INVALID_ARGUMENT``` ```alignment``` is not a valid memory alignment.
		 * * ```OUT_OF_MEMORY``` the aligned start plus length is out of bounds for this allocator.
		 */
		virtual Result<void*> Allocate(U64 length, U64 alignment) override;

		/**
		 * @brief
		 * Does nothing. Memory is reclaimed only by ```Reset()```.
		 */
		virtual void Deallocate(void*) override { }

		/**
		 * @brief
		 * Returns The capacity of this allocator. 
		 */
		inline virtual U64 GetTotalCapacity() const override { return mCapacity; }

		/**
		 * @brief
		 * Returns the amount of bytes dedicated to objects allocated using this allocator. This excludes memory alignment padding.
		 */
		inline virtual U64 GetAllocatedBytes() const override { return mAllocatedBytes; }

	private:
		U8* mAddress;
		U64 mCapacity;

		U8* mPointer;
		U64 mAllocatedBytes;
	};

	/**
	 * @brief
	 * @details
	 * **Thread safe**: No
	 * **Type safe**: No 
	 */
	class PoolAllocator : public IAllocator {
	public:
		static constexpr U64 MINIMUM_ELEMENT_LENGTH = sizeof(void*); 

		static Result<PoolAllocator> Create(U64 count, U64 elementLength, U64 elementAlignment);

		PoolAllocator();
		PoolAllocator(const PoolAllocator& allocator) = delete;
		PoolAllocator& operator=(const PoolAllocator& allocator) = delete;
		PoolAllocator(PoolAllocator&& allocator);
		PoolAllocator& operator=(PoolAllocator&& allocator);
		~PoolAllocator();

		Result<void*> Allocate() { return Allocate(mElementLength, mElementAlignment); }
		virtual Result<void*> Allocate(U64 length, U64 alignment) override;
		void Deallocate(void* pointer) override;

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

}

#endif // ARCANE_CORE_SYSTEM_MEMORY_HPP_
