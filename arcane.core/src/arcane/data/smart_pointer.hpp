#if !defined(ARCANE_CORE_DATA_SMART_POINTER_HPP_)
#define ARCANE_CORE_DATA_SMART_POINTER_HPP_ 1

#include <arcane/core/core.hpp>
#include <arcane/system/memory.hpp>
#include <arcane/system/atomic.hpp>

namespace arcane {

	template<typename T>
	class UniquePtr {
	public:
		template<typename U>
		friend class UniquePtr;

		template<typename... Args>
		static Result<UniquePtr<T>> create(IAllocator& allocator, Args&&... args);

		template<typename U>
		static UniquePtr<T> from(UniquePtr<U>&& other);

		UniquePtr() = default;
		UniquePtr(const UniquePtr<T>& copy) = delete;
		UniquePtr<T>& operator=(const UniquePtr<T>& copy) = delete;
		UniquePtr(UniquePtr<T>&& move);
		UniquePtr<T>& operator=(UniquePtr<T>&& move);
		~UniquePtr();

		Result<void> release();

		inline b8 is_valid() const { return _pointer != nullptr; }

		inline T* pointer() { return _pointer; }
		inline const T* pointer() const { return _pointer; }
		inline T& reference() { return *_pointer; }
		inline const T& reference() const { return *_pointer; }

		inline T* operator->() { return _pointer; }
		inline const T* operator->() const { return _pointer; }

		inline IAllocator* allocator() const { return _allocator; }
	private:
		IAllocator* _allocator = nullptr;
		T* _pointer = nullptr;
	};

	template<typename T>
	class SharedPtr {
	public:
		template<typename... Args>
		static Result<SharedPtr<T>> create(IAllocator& allocator, Args&&... args);

		SharedPtr() = default;
		SharedPtr(const SharedPtr<T>& copy) = delete;
		SharedPtr<T>& operator=(const SharedPtr<T>& copy) = delete;
		SharedPtr(SharedPtr<T>&& move);
		SharedPtr<T>& operator=(SharedPtr<T>&& move);
		~SharedPtr();

		Result<void> release();
		SharedPtr<T> share();

		template<typename U>
		inline SharedPtr<U> share_as();

		inline T* pointer() { return _block->pointer; }
		inline const T* pointer() const { return _block->pointer; }
		inline T& reference() { return *_block->pointer; }
		inline const T& reference() const { return *_block->pointer; }
		inline u64 reference_count() const { return _block->count.load(LoadMemoryOrder::ACQUIRE); }

		inline T* operator->() { return _block->pointer; }
		inline const T* operator->() const { return _block->pointer; }

		inline b8 is_valid() const { return _block != nullptr; }
	private:
		struct Block {
			Block(u64 count, T* pointer)
				: count(count), pointer(pointer) { }

			Atomic<u64> count;
			T* pointer;
		};

		IAllocator* _allocator = nullptr;
		Block* _block = nullptr;
	};

	template<typename T>
	template<typename... Args>
	Result<UniquePtr<T>> UniquePtr<T>::create(IAllocator& allocator, Args&&... args) {
		if (!allocator.is_valid()) return Result<UniquePtr<T>>::error(ErrorCode::INVALID_ARGUMENT);

		UniquePtr<T> pointer;
		pointer._allocator = &allocator;

		Result<u8*> allocate_result = pointer._allocator->allocate(sizeof(T), alignof(T));
		if (allocate_result.is_error()) return Result<UniquePtr<T>>::error(allocate_result);
		pointer._pointer = reinterpret_cast<T*>(allocate_result.value());

		pointer._pointer = construct_at<T>(pointer._pointer, forward<Args>(args)...);

		return Result<UniquePtr<T>>::success(move(pointer));
	}

	template<typename T>
	template<typename U>
	UniquePtr<T> UniquePtr<T>::from(UniquePtr<U>&& other) {
		UniquePtr<T> pointer{};

		pointer._allocator = other._allocator;
		pointer._pointer = other._pointer;

		other._pointer = nullptr;
		other._allocator = nullptr;

		return pointer;
	}

	template<typename T>
	UniquePtr<T>::UniquePtr(UniquePtr<T>&& move)
		: _allocator(move._allocator), _pointer(move._pointer) {
		move._allocator = nullptr;
		move._pointer = nullptr;
	}

	template<typename T>
	UniquePtr<T>& UniquePtr<T>::operator=(UniquePtr<T>&& move) {
		if (&move == this) return *this;
		release();

		_allocator = move._allocator;
		_pointer = move._pointer;

		move._allocator = nullptr;
		move._pointer = nullptr;

		return *this;
	}

	template<typename T>
	UniquePtr<T>::~UniquePtr() {
		release();
	}

	template<typename T>
	Result<void> UniquePtr<T>::release() {
		if (!is_valid()) return Result<void>::success();

		destroy_at(_pointer);

		Result<void> deallocate_result = _allocator->deallocate(reinterpret_cast<u8*>(_pointer));

		_allocator = nullptr;
		_pointer = nullptr;

		if (deallocate_result.is_error()) return deallocate_result;

		return Result<void>::success();
	}

	template<typename T>
	template<typename... Args>
	Result<SharedPtr<T>> SharedPtr<T>::create(IAllocator& allocator, Args&&... args) {
		if (!allocator.is_valid()) return Result<SharedPtr<T>>::error(ErrorCode::INVALID_ARGUMENT);

		SharedPtr<T> pointer{};
		pointer._allocator = &allocator;

		Result<Block*> block_allocate_result = pointer._allocator->allocate<Block>();
		if (block_allocate_result.is_error()) return Result<SharedPtr<T>>::error(block_allocate_result);

		Result<T*> value_allocate_result = pointer._allocator->allocate<T>();
		if (value_allocate_result.is_error()) {
			pointer._allocator->deallocate(reinterpret_cast<u8*>(value_allocate_result.value()));
			return Result<SharedPtr<T>>::error(value_allocate_result);
		}

		pointer._block =
			construct_at(
				block_allocate_result.value(),
				1,
				construct_at(value_allocate_result.value(), forward<Args>(args)...));

		return Result<SharedPtr<T>>::success(move(pointer));
	}

	template<typename T>
	SharedPtr<T>::SharedPtr(SharedPtr<T>&& move)
		: _allocator(move._allocator), _block(move._block) {
		
		move._allocator = nullptr;
		move._block = nullptr;
	}

	template<typename T>
	SharedPtr<T>& SharedPtr<T>::operator=(SharedPtr<T>&& move) {
		if (&move == this) return *this;
		release();

		_allocator = move._allocator;
		_block = move._block;

		move._allocator = nullptr;
		move._block = nullptr;

		return *this;
	}

	template<typename T>
	SharedPtr<T>::~SharedPtr() {
		release();
	}

	template<typename T>
	Result<void> SharedPtr<T>::release() {
		if (!is_valid()) return Result<void>::success();	

		const u64 reference_count = _block->count.sub_fetch(1, MemoryOrder::ACQUIRE_RELEASE);

		if (reference_count == 0) {
			T* pointer = _block->pointer;
			_block->pointer = nullptr;

			destroy_at(pointer);
			destroy_at(_block);

			Result<void> value_deallocate_result = _allocator->deallocate(reinterpret_cast<u8*>(pointer));
			Result<void> block_deallocate_result = _allocator->deallocate(reinterpret_cast<u8*>(_block));

			_allocator = nullptr;
			_block = nullptr;

			if (value_deallocate_result.is_error()) { return value_deallocate_result; }
			if (block_deallocate_result.is_error()) { return block_deallocate_result; }

			return Result<void>::success();
		}

		_allocator = nullptr;
		_block = nullptr;

		return Result<void>::success();
	}

	template<typename T>
	SharedPtr<T> SharedPtr<T>::share() {
		if (!is_valid()) return SharedPtr<T>{};	

		SharedPtr<T> pointer{};
		pointer._allocator = _allocator;
		pointer._block = _block;
		pointer._block->count.add_fetch(1, MemoryOrder::RELAXED);

		return move(pointer);
	}

	template<typename T>
	template<typename U>
	SharedPtr<U> SharedPtr<T>::share_as() {
		SharedPtr<U> pointer;
		pointer._block = _block;
		pointer._allocator = _allocator;

		pointer._block->count.add_fetch(1, MemoryOrder::RELAXED);

		return pointer;
	}

}

#endif // ARCANE_CORE_DATA_SMART_POINTER_HPP_
