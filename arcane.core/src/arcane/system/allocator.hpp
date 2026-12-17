#if !defined(ARCANE_CORE_SYSTEM_ALLOCATOR_HPP_)
#define ARCANE_CORE_SYSTEM_ALLOCATOR_HPP_ 1

#include <arcane/core/core.hpp>
#include "./memory.hpp"
#include <arcane/system/thread.hpp>

namespace arcane {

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
		static Result<LinearAllocator> create(u64 capacity);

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
		void reset();

		/**
		 * @brief
		 * Allocates ```length``` bytes from the block, starting at an address that is a multiple of ```alignment```.
		 * @param length The number of bytes to allocate.
		 * @param alignment Required alignment: 0, 2, 4, 8 or 16.
		 * @returns A ```Result<u8*>``` holding the start of the new block, or an error.
		 *
		 * **Errors:**
		 * * ```INVALID_OBJECT``` The allocator has no backing memory.
		 * * ```INVALID_ARGUMENT``` ```alignment``` is not a valid memory alignment.
		 * * ```OUT_OF_MEMORY``` the aligned start plus length is out of bounds for this allocator.
		 */
		Result<u8*> allocate(u64 length, u64 alignment) override;

		/**
		 * @brief
		 * Does nothing. Memory is reclaimed only by ```Reset()```.
		 */
		Result<void> deallocate(u8*) override { return Result<void>::success(); }

		Result<u8*> reallocate(u8* old, u64 length, u64 alignment) override;

		inline b8 is_valid() const override { return _address != nullptr; } 

		/**
		 * @brief
		 * Returns The capacity of this allocator. 
		 */
		inline virtual u64 capacity() const override { return _capacity; }

		/**
		 * @brief
		 * Returns the amount of bytes dedicated to objects allocated using this allocator. This excludes memory alignment padding.
		 */
		inline virtual u64 allocated_bytes() const override { return _pointer - _address; }

	private:
		u8* _address;
		u64 _capacity;
		u8* _pointer;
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
		static constexpr u64 MINIMUM_ELEMENT_LENGTH = sizeof(void*); 

		/**
		 * @brief
		 * Reserves read/write virtual memory for ```count``` elements of ```element_size``` bytes each.
		 *
		 * @param count The number of elements the pool can hold at the same time. Must be greater than 0.
		 * @param element_size The size of one element in bytes. Must be at least ```MINIMUM_ELEMENT_LENGTH```.
		 * @param element_alignment The alignment of every element: 0, 2, 4, 8 or 16.
		 * @returns A valid PoolAllocator on success, or an error on failure.
		 * 
		 * @details
		 * **Errors**:
		 * * ```INVALID_ARGUMENT``` if ```count``` is 0.
		 * * ```INVALID_ARGUMENT``` if ```element_size``` is less than ```MINIMUM_ELEMENT_LENGTH```.
		 * * ```INVALID_ARGUMENT``` if ```element_alignment``` is not a valid memory alignment.
		 * * ```OUT_OF_MEMORY``` if the process is out of memory.
		 */
		static Result<PoolAllocator> create(u64 count, u64 element_size, u64 element_alignment);

		PoolAllocator();
		PoolAllocator(const PoolAllocator& allocator) = delete;
		PoolAllocator& operator=(const PoolAllocator& allocator) = delete;
		PoolAllocator(PoolAllocator&& allocator);
		PoolAllocator& operator=(PoolAllocator&& allocator) = delete;
		~PoolAllocator();

		/**
		 *
		 */
		Result<u8*> allocate() { return allocate(_element_size, _element_alignment); }
		Result<u8*> allocate(u64 length, u64 alignment) override;
		Result<u8*> reallocate(u8* pointer, u64 length, u64 alignment) override;
		Result<void> deallocate(u8* pointer) override;

		inline b8 is_valid() const override { return _address != nullptr; }

		inline u64 element_size() const { return _element_size; }
		inline u64 element_alignment() const { return _element_alignment; }

		inline u64 capacity() const override { return _capacity; }
		inline u64 allocated_bytes() const override { return _allocated_bytes; }

	private:
		u8* _address;
		u64 _capacity;
		u8** _free_list;
		u64 _element_size, _element_alignment;
		u64 _allocated_bytes;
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
		using Marker = u8*;

		static Result<StackAllocator> create(u64 length);

		StackAllocator();
		StackAllocator(const StackAllocator& copy) = delete;
		StackAllocator& operator=(const StackAllocator& copy) = delete;
		StackAllocator(StackAllocator&& move);
		StackAllocator& operator=(StackAllocator&& move) = delete;
		~StackAllocator();

		template<typename T>
		inline Result<T*> allocate(u64 count = 1) {
			Result<u8*> allocate_result = allocate(count * sizeof(T), alignof(T));
			if (allocate_result.is_error()) { return Result<T*>::error(allocate_result); }

			return Result<T*>::success(reinterpret_cast<T*>(allocate_result.value()));
		}

		Result<u8*> allocate(u64 length, u64 alignment) override;
		Result<u8*> reallocate(u8* pointer, u64 length, u64 alignment) override;
		Result<void> deallocate(u8*) override { return Result<void>::success(); }
		Result<void> roll_back(Marker marker);

		inline b8 is_valid() const override { return _address != nullptr; }

		inline Marker marker() const { return reinterpret_cast<Marker>(_marker); }

		inline u64 capacity() const override { return _capacity; }
		inline u64 allocated_bytes() const override { return _marker - _address; }

	private:
		u8* _address;
		u64 _capacity;

		Marker _marker;
	};

	/**
	 * @brief
	 * @details
	 * **Type safe**: No 
	 * **Thread safe**: No
	 */
	class HeapAllocator : public IAllocator {
	public:
		static constexpr u64 BLOCK_LENGTH = 16;

		static Result<HeapAllocator> create(u64 length);

		HeapAllocator();
		HeapAllocator(const HeapAllocator& copy) = delete;
		HeapAllocator& operator=(const HeapAllocator& copy) = delete;
		HeapAllocator(HeapAllocator&& move);
		HeapAllocator& operator=(HeapAllocator&& move) = delete;
		~HeapAllocator();

		template<typename T>
		inline Result<T*> allocate(u64 count = 1) {
			Result<u8*> allocate_result = allocate(count * sizeof(T), alignof(T));
			if (allocate_result.is_error()) { return Result<T*>::error(allocate_result); }

			return Result<T*>::success(reinterpret_cast<T*>(allocate_result.value()));
		}

		Result<u8*> allocate(u64 length, u64 alignment) override;
		Result<u8*> reallocate(u8* pointer, u64 length, u64 alignment) override;
		Result<void> deallocate(u8* pointer) override;

		void defragment();

		inline b8 is_valid() const override { return _address != nullptr; }

		inline u64 capacity() const override { return _capacity; }
		inline u64 allocated_bytes() const override { return _allocated_bytes; }

	private:
		struct Entry {
			u64 length;
			u64 is_occupied;
		};

		Entry* calculate_next_entry(Entry* current);
		Entry* find_available_entry(u64 length);
		b8 can_split_entry(Entry* entry, u64 length);
		Entry* split_entry(Entry* entry, u64 size);
		void merge_consecutive_entries(Entry* entry);
		b8 expand_to(Entry* entry, u64 length);

		u8* _address;
		u64 _capacity;

		Entry* _entries;
		u64 _allocated_bytes;
	};

}

#endif // ARCANE_CORE_SYSTEM_ALLOCATOR_HPP_
