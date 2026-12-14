#if !defined(ARCANE_CORE_TYPES_HPP_)
#define ARCANE_CORE_TYPES_HPP_

#include "./platform.hpp"
#include <new>

namespace arcane {

	template<typename T> class RemoveReference { public: using Type = T; };
	template<typename T> class RemoveReference<T&> { public: using Type = T; };
	template<typename T> class RemoveReference<T&&> { public: using Type = T; };

	template<typename T> class RemovePointer { public: using Type = T; };
	template<typename T> class RemovePointer<T*> { public: using Type = T; };
	template<typename T> class RemovePointer<T* const> { public: using Type = T; };
	template<typename T> class RemovePointer<T* volatile> { public: using Type = T; };
	template<typename T> class RemovePointer<T* const volatile> { public: using Type = T; };

	template<typename T> class RemoveVolatile { public: using Type = T; };
	template<typename T> class RemoveVolatile<volatile T> { public: using Type = T; };

	template<typename T> class RemoveConst { public: using Type = T; };
	template<typename T> class RemoveConst<const T> { public: using Type = T; };

	template<typename T> class IsPointerType { public: constexpr static b8 Value = false; };
	template<typename T> class IsPointerType<T*> { public: constexpr static b8 Value = true; };

	template<typename T> class IsIntegerType { public: constexpr static b8 Value = false; };
	template<> class IsIntegerType<i8> { public: constexpr static b8 Value = true; };
	template<> class IsIntegerType<i16> { public: constexpr static b8 Value = true; };
	template<> class IsIntegerType<i32> { public: constexpr static b8 Value = true; };
	template<> class IsIntegerType<i64> { public: constexpr static b8 Value = true; };
	template<> class IsIntegerType<u8> { public: constexpr static b8 Value = true; };
	template<> class IsIntegerType<u16> { public: constexpr static b8 Value = true; };
	template<> class IsIntegerType<u32> { public: constexpr static b8 Value = true; };
	template<> class IsIntegerType<u64> { public: constexpr static b8 Value = true; };

	template<typename A, typename B> class IsSameType { public: constexpr static b8 Value = false; };
	template<typename T> class IsSameType<T, T> { public: constexpr static b8 Value = true; };

	template<typename T>
	constexpr RemoveReference<T>::Type&& move(T&& value) noexcept;

	template<typename T>
	constexpr T&& forward(typename RemoveReference<T>::Type& value) noexcept;

	template<typename T>
	constexpr T&& forward(typename RemoveReference<T>::Type&& value) noexcept;

	template<typename T, typename... Args>
	constexpr T* construct_at(T* pointer, Args&&... args);

	template<typename T>
	constexpr void destroy_at(T* pointer);

	template<typename T>
	constexpr RemoveReference<T>::Type&& move(T&& value) noexcept {
		return static_cast<RemoveReference<T>::Type&&>(value);
	}

	template<typename T>
	constexpr T&& forward(typename RemoveReference<T>::Type& value) noexcept {
		return static_cast<T&&>(value);
	}

	template<typename T>
	constexpr T&& forward(typename RemoveReference<T>::Type&& value) noexcept {
		return static_cast<T&&>(value);
	}

	template<typename T, typename... Args>
	constexpr T* construct_at(T* pointer, Args&&... args) {
		return new (pointer) T(forward<Args>(args)...);
	}

	template<typename T>
	constexpr void destroy_at(T* pointer) {
		if (pointer == nullptr) return;
		pointer->~T();
	}

}

#endif // ARCANE_CORE_TYPES_HPP_
