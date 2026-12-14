#if !defined(ARCANE_CORE_DATA_BUFFER_HPP_)
#define ARCANE_CORE_DATA_BUFFER_HPP_ 1

#include <arcane/system/memory.hpp>
#include <arcane/core/platform.hpp>
#include <arcane/core/result.hpp>

namespace arcane {

	template<typename T = u8>
	class View {
	public:
		constexpr View();
		constexpr View(const T* begin, const T* end);
		constexpr View(const T* data, u64 length);

		constexpr View<T> view(u64 offset, u64 length) const;

		template<typename U>
		constexpr View<U> as() const;

		constexpr inline const T& at(u32 index) const { return _data[index]; }
		constexpr inline const T& operator[](u32 index) const { return at(index); }

		constexpr inline View<T> view() const { return view(0, _length); }

		constexpr inline b8 is_valid() const { return _data != nullptr; }
		constexpr inline const T* begin() const { return _data; }
		constexpr inline const T* end() const { return _data + _length; }

		constexpr inline const T* data() const { return _data; }
		constexpr inline u64 length() const { return _length; }

	private:
		const T* _data;
		u64 _length;
	};

	template<typename T = u8>
	class Slice {
	public:
		constexpr Slice();
		constexpr Slice(T* begin, T* end);
		constexpr Slice(T* data, u64 length);

		constexpr View<T> view(u64 offset, u64 length) const;
		constexpr Slice<T> slice(u64 offset, u64 length) const;

		template<typename U>
		constexpr Slice<U> as() const;

		constexpr inline T& at(u32 index) const { return _data[index]; }
		constexpr inline T& operator[](u32 index) const { return at(index); }

		constexpr inline View<T> view() const { return view(0, _length); }
		constexpr inline Slice<T> slice() const { return slice(0, _length); }

		constexpr inline b8 is_valid() const { return _data != nullptr; }

		constexpr inline T* begin() const { return _data; }
		constexpr inline T* end() const { return _data + _length; }

		constexpr inline T* data() const { return _data; }
		constexpr inline u64 length() const { return _length; }

	private:
		T* _data;
		u64 _length;
	};


	template<typename T = u8>
	class Buffer {
	public:
		static Result<Buffer> allocate(IAllocator& allocator, u64 length, u64 alignment = alignof(T));

		Buffer();
		Buffer(const Buffer<T>& copy) = delete;
		Buffer<T>& operator=(const Buffer<T>& copy) = delete;
		Buffer(Buffer<T>&& move);
		Buffer<T>& operator=(Buffer<T>&& move);
		~Buffer();

		Result<void> deallocate();
		Result<void> resize(u64 length);

		View<T> view(u64 offset, u64 length) const; 
		Slice<T> slice(u64 offset, u64 length); 

		inline View<T> view() const { return view(0, _length); }
		inline Slice<T> slice() { return slice(0, _length); }
		inline b8 is_valid() const { return _data != nullptr; }

		inline u64 length() const { return _length; }
		inline T* data() { return _data; }
		inline const T* data() const { return _data; }
		inline IAllocator* allocator() const { return _allocator; }

	private:
		IAllocator* _allocator;
		T* _data;
		u64 _length;
	};

	template<typename T, u64 _length>
	class StaticBuffer {
	public:
		constexpr StaticBuffer();

		constexpr View<T> view(u64 offset, u64 length) const;
		constexpr Slice<T> slice(u64 offset, u64 length);

		constexpr inline View<T> view() const { return view(0, _length); }
		constexpr inline Slice<T> slice() { return slice(0, _length); }

		constexpr inline u64 length() const { return _length; }
		constexpr inline T* data() { return _data; }
		constexpr inline const T* data() const { return _data; }
	private:
		T _data[_length];
	};

	template<typename T>
	void copy(const View<T>& source, const Slice<T>& destination);
	
	template<typename T>
	void move(const Slice<T>& source, const Slice<T>& destination);

	template<typename T>
	void fill(const Slice<T>& slice, u8 byte);

	template<typename T>
	inline void zero(const Slice<T>& slice) { fill<T>(slice, 0); }

	template<typename T>
	b8 compare(const View<T>& a, const View<T>& b);

	template<typename T>
	constexpr View<T>::View()
		: _data(nullptr), _length(0) { }

	template<typename T>
	constexpr View<T>::View(const T* begin, const T* end)
		: _data(begin), _length(end - begin) { }

	template<typename T>
	constexpr View<T>::View(const T* data, u64 length)
		: _data(data), _length(length) { }

	template<typename T>
	constexpr View<T> View<T>::view(u64 offset, u64 length) const {
		if (offset + length > _length) return View<T>{};
		return View<T>{ _data + offset, length };
	}

	template<typename T>
	template<typename U>
	constexpr View<U> View<T>::as() const {
		const u64 byte_length = _length * sizeof(T);

		if (byte_length % sizeof(U) != 0) return View<U>{};
		return View<U>{ reinterpret_cast<const U*>(_data), byte_length / sizeof(U) };
	}

	template<typename T>
	constexpr Slice<T>::Slice()
		: _data(nullptr), _length(0) { }

	template<typename T>
	constexpr Slice<T>::Slice(T* begin, T* end)
		: _data(begin), _length(end - begin) { }

	template<typename T>
	constexpr Slice<T>::Slice(T* data, u64 length)
		: _data(data), _length(length) { }

	template<typename T>
	constexpr View<T> Slice<T>::view(u64 offset, u64 length) const {
		if (offset + length > _length) return View<T>{};
		return View<T>{ _data + offset, length };
	}

	template<typename T>
	constexpr Slice<T> Slice<T>::slice(u64 offset, u64 length) const {
		if (offset + length > _length) return Slice<T>{};
		return Slice<T>{ _data + offset, length };
	}

	template<typename T>
	template<typename U>
	constexpr Slice<U> Slice<T>::as() const {
		const u64 byte_length = _length * sizeof(T);

		if (byte_length % sizeof(U) != 0) return Slice<U>{};
		return Slice<U>{ reinterpret_cast<U*>(_data), byte_length / sizeof(U) };
	}

	template<typename T>
	Result<Buffer<T>> Buffer<T>::allocate(IAllocator &allocator, u64 length, u64 alignment) {
		if (!allocator.is_valid()) return Result<Buffer<T>>::error(ErrorCode::INVALID_ARGUMENT);

		Buffer<T> buffer{};
		buffer._allocator = &allocator;
		buffer._length = length;

		Result<u8*> allocate_result = buffer._allocator->allocate(length * sizeof(T), alignment);
		if (allocate_result.is_error()) return Result<Buffer<T>>::error(allocate_result);

		buffer._data = reinterpret_cast<T*>(allocate_result.value());

		return Result<Buffer<T>>::success(buffer);
	}

	template<typename T>
	Buffer<T>::Buffer()
		: _allocator(nullptr), _data(nullptr), _length(0) { }

	template<typename T>
	Buffer<T>::Buffer(Buffer<T>&& move)
		: _allocator(move._allocator), _data(move._data), _length(move._length) {
		move._allocator = nullptr;
		move._data = nullptr;
		move._length = 0;
	}

	template<typename T>
	Buffer<T>& Buffer<T>::operator=(Buffer<T>&& move) {
		_allocator = move._allocator;
		_data = move._data;
		_length = move._length;

		if (&move == this) return *this;
		move._allocator = nullptr;
		move._data = nullptr;
		move._length = 0;

		return *this;
	}

	template<typename T>
	Buffer<T>::~Buffer() {
		deallocate();
	}

	template<typename T>
	Result<void> Buffer<T>::deallocate() {
		if (!is_valid()) return Result<void>::success();

		Result<void> deallocate_result = _allocator->deallocate(reinterpret_cast<u8*>(_data));
		if (deallocate_result.is_error()) return Result<void>::error(deallocate_result);

		_allocator = nullptr;
		_data = nullptr;
		_length = 0;

		return Result<void>::success();
	}

	template<typename T>
	Result<void> Buffer<T>::resize(u64 length) {
		if (!is_valid()) return Result<void>::error(ErrorCode::INVALID_OBJECT);
		if (_length >= length) return Result<void>::success();

		_length = length;

		Result<T*> allocate_result = _allocator->allocate<T>(_length);
		if (allocate_result.is_error()) return Result<void>::error(allocate_result);

		Result<void> deallocate_result = _allocator->deallocate(reinterpret_cast<u8*>(_data));
		if (deallocate_result.is_error()) return Result<void>::error(deallocate_result);

		_data = move(allocate_result.value());

		return Result<void>::success();
	}

	template<typename T>
	View<T> Buffer<T>::view(u64 offset, u64 length) const {
		if (offset + length > _length) return View<T>{};
		return View<T>{ _data + offset, length };
	}

	template<typename T>
	Slice<T> Buffer<T>::slice(u64 offset, u64 length) {
		if (offset + length > _length) return Slice<T>{};
		return Slice<T>{ _data + offset, length };
	}

	template<typename T>
	void copy(const View<T>& source, const Slice<T>& destination) {
		if (!source.is_valid() || !destination.is_valid()) return;
		if (source.length() != destination.length()) return;	

		copy_memory(
				reinterpret_cast<const u8*>(source.data()),
				reinterpret_cast<u8*>(destination.data()),
				source.length() * sizeof(T));
	}
	
	template<typename T>
	void move(const Slice<T>& source, const Slice<T>& destination) {
		if (!source.is_valid() || !destination.is_valid()) return;
		if (source.length() != destination.length()) return;	

		move_memory(
				reinterpret_cast<u8*>(source.data()),
				reinterpret_cast<u8*>(destination.data()),
				source.length() * sizeof(T));
	}

	template<typename T>
	b8 compare(const View<T>& a, const View<T>& b) {
		if (!a.is_valid() || !b.is_valid()) return false;
		if (a.length() != b.length()) return false;

		return compare_memory(
				reinterpret_cast<const u8*>(a.data()),
				reinterpret_cast<const u8*>(b.data()),
				a.length() * sizeof(T));
	}

	template<typename T>
	void fill(const Slice<T>& slice, u8 byte) {
		if (!slice.is_valid()) return;
		fill_memory(
				reinterpret_cast<u8*>(slice.data()),
				slice.length(),
				byte);
	}

	template<typename T, u64 _length>
	constexpr StaticBuffer<T, _length>::StaticBuffer() : _data() { }

	template<typename T, u64 _length>
	constexpr View<T> StaticBuffer<T, _length>::view(u64 offset, u64 length) const {
		if (offset + length > _length) return View<T>{};
		return View<T>{ _data + offset, length };
	}

	template<typename T, u64 _length>
	constexpr Slice<T> StaticBuffer<T, _length>::slice(u64 offset, u64 length) {
		if (offset + length > _length) return Slice<T>{};
		return Slice<T>{ _data + offset, length };
	}

}

#endif // ARCANE_CORE_DATA_BUFFER_HPP_
