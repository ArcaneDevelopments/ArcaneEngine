#if !defined(ARCANE_CORE_DATA_LIST_HPP_)
#define ARCANE_CORE_DATA_LIST_HPP_ 1

#include <arcane/core/core.hpp>
#include "./buffer.hpp"

#include <initializer_list>

namespace arcane {

	template<typename T>
	class List {
	public:
		template<typename... Args>
		static Result<List<T>> create(
				IAllocator& allocator,
				u32 count,
				Args&&...  args);

		List();
		List(IAllocator& allocator, const std::initializer_list<T>& init);
		List(const List<T>& copy) = delete;
		List<T>& operator=(const List<T>& copy) = delete;
		List(List<T>&& move);
		List<T>& operator=(List<T>&& move);
		~List();

		template<typename... Args>
		void resize(u64 length, Args&&... args);

		template<typename... Args>
		T& emplace(Args&&... args);

		template<typename... Args>
		T& emplace_at(u32 index, Args&&... args);

		void remove(u32 index);

		void destroy();

		inline T& at(u32 index) { return _buffer.data()[index]; }
		inline const T& at(u32 index) const { return _buffer.data()[index]; }

		inline Buffer<T>& buffer() { return _buffer; }
		inline const Buffer<T>& buffer() const { return _buffer; }
		inline u64 length() const { return _length; }

	private:
		Buffer<T> _buffer;
		u64 _length;
	};

}

// IMPLEMENTATION

namespace arcane {

	template<typename T>
	template<typename... Args>
	Result<List<T>> List<T>::create(
			IAllocator& allocator,
			u32 count,
			Args&&...  args) {

		if (!allocator.is_valid()) {
			return Result<List<T>>::error(ErrorCode::INVALID_ARGUMENT);
		}

		List<T> list;
		Result<Buffer<T>> buffer_allocate_result = Buffer<T>::allocate(
				allocator,
				count);

		if (buffer_allocate_result.is_error()) {
			return Result<List<T>>::error(buffer_allocate_result);
		}

		list._buffer = move(buffer_allocate_result.value());
		list._length = count;

		for (u32 i = 0; i < count; i++) {
			construct_at(&list._buffer.data()[i], forward<Args>(args)...);
		}

		return Result<List<T>>::success(move(list));
	}

	template<typename T>
	List<T>::List() 
		: _buffer(), _length(0) { }

	template<typename T>
	List<T>::List(IAllocator& allocator, const std::initializer_list<T>& list) {
		if (!allocator.is_valid()) {
			return;
		}

		Result<Buffer<T>> buffer_allocate_result = Buffer<T>::allocate(
				allocator,
				list.size());

		if (buffer_allocate_result.is_error()) {
			// FIXME: implement proper error handling in constructors
			return;
		}

		_buffer = move(buffer_allocate_result.value());
		_length = list.size();

		u32 index = 0;
		for (T& item : list) {
			_buffer.data()[index++] = move(item);
		}
	}

	template<typename T>
	List<T>::List(List<T>&& move) 
		: _buffer(move(move._buffer)), _length(move._length) { }

	template<typename T>
	List<T>& List<T>::operator=(List<T>&& move) {
		if (&move == *this) return *this;
		destroy();

		_buffer = move(move._buffer);
		_length = move._length;

		move._length = 0;

		return *this;
	}

	template<typename T>
	List<T>::~List() {
		destroy();
	}

	template<typename T>
	template<typename... Args>
	void List<T>::resize(u64 length, Args&&... args) {
		if (_length >= length) return;

		if (_buffer.length() < length) {
			_buffer.resize(length);	
		}

		for (u32 i = _length; i < length; i++) {
			construct_at(
					&_buffer.data()[i],
					forward<Args>(args)...);
		}
	}

	template<typename T>
	template<typename... Args>
	T& List<T>::emplace(Args&&... args) {
		if (_buffer.length() < _length + 1) {
			_buffer.resize(_length + 1);	
		}

		return *construct_at(
				&_buffer.data()[_length],
				forward<Args>(args)...);

	}

	template<typename T>
	template<typename... Args>
	T& List<T>::emplace_at(u32 index, Args&&... args) {
		if (_buffer.length() < _length + 1) {
			_buffer.resize(_length + 1);	
		}

		return *construct_at(
				&_buffer.data()[index],
				forward<Args>(args)...);

	}

	template<typename T>
	void List<T>::remove(u32 index) {
		if (_length <= index) return;

		destroy_at(_buffer.data()[index]);
	}

	template<typename T>
	void List<T>::destroy() {
		for (u32 i = 0; i < _length; i++) {
			destroy_at(&_buffer.data()[i]);
		}
	}

}

#endif // ARCANE_CORE_DATA_LIST_HPP_
