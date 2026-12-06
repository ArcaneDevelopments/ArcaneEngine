#ifndef ARCANE_CORE_TYPES_HPP_
#define ARCANE_CORE_TYPES_HPP_

namespace Arcane {

	template<typename T> class RemoveReference { public: using Type = T; };
	template<typename T> class RemoveReference<T&> { public: using Type = T; };
	template<typename T> class RemoveReference<T&&> { public: using Type = T; };

	template<typename T>
	constexpr RemoveReference<T>::Type&& Move(T&& value) noexcept;

	template<typename T>
	constexpr void DestroyAt(T* pointer);

	template<typename T>
	constexpr RemoveReference<T>::Type&& Move(T&& value) noexcept {
		return static_cast<RemoveReference<T>::Type&&>(value);
	}

	template<typename T>
	constexpr void DestroyAt(T* pointer) {
		if (pointer == nullptr) return;
		pointer->~T();
	}

}

#endif // ARCANE_CORE_TYPES_HPP_
