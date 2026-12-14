#if !defined(ARCANE_CORE_DATA_STRING_HPP_)
#define ARCANE_CORE_DATA_STRING_HPP_ 1

#include <arcane/core/core.hpp>
#include "./buffer.hpp"

namespace arcane {

	template<typename T = c8>
	class String {
	public:
		static constexpr u64 length_of(const T* string);

		static constexpr View<T> view_of(const T* literal);

		static Result<String<T>> allocate(IAllocator& allocator, u64 length);
		static Result<String<T>> from(IAllocator& allocator, const T* string);

		String();
		String(const String<T>& string) = delete;
		String<T>& operator=(const String<T>& string) = delete;
		String(String<T>&& string);
		String<T>& operator=(String<T>&& string);
		~String();

		Result<void> deallocate();

		Result<void> resize(u64 length);

		View<T> view(u64 offset, u64 length) const;
		Slice<T> slice(u64 offset, u64 length);

		b8 operator==(const String<T>& other) const;
		b8 operator!=(const String<T>& other) const;

		inline View<T> view() const { return view(0, _length); }
		inline Slice<T> slice() { return slice(0, _length); }

		inline b8 is_valid() const { return _buffer.is_valid(); }

		inline Buffer<T>& buffer() { return _buffer; }
		inline const Buffer<T>& buffer() const { return _buffer; }
		inline u64 length() const { return _length; }

	private:
		Buffer<T> _buffer;
		u64 _length;
	};

	using WideString = String<c16>;

	using StringView = View<c8>;
	using WideStringView = View<c16>;

	using StringSlice = Slice<c8>;
	using WideStringSlice = Slice<c16>;

	template<typename T>
	constexpr u64 String<T>::length_of(const T* string) {
		if (string == nullptr) return U64_MAX;

		u64 length = 0;
		for (; string[length] != 0; length++);
		return length;
	}

	template<typename T>
	constexpr View<T> String<T>::view_of(const T* literal) {
		if (literal == nullptr) return View<T>{};

		const u64 length = length_of(literal);	

		return View<T>{ literal, length };
	}

	template<typename T>
	Result<String<T>> String<T>::allocate(IAllocator& allocator, u64 length) {
		String<T> string{};
		string._length = 0;

		Result<Buffer<T>> buffer_allocate_result = Buffer<T>::allocate(allocator, length);
		if (buffer_allocate_result.is_error()) return Result<String<T>>::error(buffer_allocate_result);

		string._buffer = move(buffer_allocate_result.value());

		return Result<String<T>>::success(move(string));
	}

	template<typename T>
	Result<String<T>> String<T>::from(IAllocator& allocator, const T* data) {
		if (!allocator.is_valid()) return Result<String<T>>::error(ErrorCode::INVALID_ARGUMENT);
		if (data == nullptr) return Result<String<T>>::error(ErrorCode::INVALID_ARGUMENT);

		String<T> string{};
		string._length = GetLength(data);

		Result<Buffer<T>> buffer_allocate_result = Buffer<T>::Allocate(allocator, string._length);
		if (buffer_allocate_result.is_error()) return Result<String<T>>::error(buffer_allocate_result);

		string._buffer = move(buffer_allocate_result.value());

		copy(View<T>{ data, string._length }, string._buffer.slice());

		return Result<String<T>>::success(string);
	}

	template<typename T>
	String<T>::String()
		: _buffer(), _length(0) { }

	template<typename T>
	String<T>::String(String<T>&& move)
		: _buffer(arcane::move(move._buffer)), _length(move._length) {
		move._length = 0;
	}

	template<typename T>
	String<T>& String<T>::operator=(String<T>&& move) {
		deallocate();

		_buffer = move(move._buffer);
		_length = move._length;

		move._length = 0;
	}

	template<typename T>
	String<T>::~String() {
		deallocate();
	}

	template<typename T>
	Result<void> String<T>::deallocate() {
		Result<void> buffer_deallocate_result = _buffer.deallocate();
		if (buffer_deallocate_result.is_error()) return Result<void>::error(buffer_deallocate_result);

		_length = 0;

		return Result<void>::success();
	}

	template<typename T>
	Result<void> String<T>::resize(u64 length) {
		if (!is_valid()) return Result<void>::error(ErrorCode::INVALID_OBJECT);
		if (_length >= length) return Result<void>::success();

		Result<void> buffer_resize_result = _buffer.resize(length);
		if (buffer_resize_result.is_error()) return buffer_resize_result;

		_length = length;
		zero(slice());

		return Result<void>::success();
	}

	template<typename T>
	View<T> String<T>::view(u64 offset, u64 length) const {
		if (offset + length > _length) return View<T>{};
		return _buffer.view(offset, length);
	}

	template<typename T>
	Slice<T> String<T>::slice(u64 offset, u64 length) {
		if (offset + length > _length) return Slice<T>{};
		return _buffer.slice(offset, length);
	}

	template<typename T>
	b8 String<T>::operator==(const String<T>& other) const {
		return compare(view(), other.view());	
	}

	template<typename T>
	b8 String<T>::operator!=(const String<T>& other) const {
		return !compare(view(), other.view());
	}

}

#endif // ARCANE_CORE_DATA_STRING_HPP_
