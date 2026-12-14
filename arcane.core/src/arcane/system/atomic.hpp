#if !defined(ARCANE_CORE_SYSTEM_ATOMIC_HPP_)
#define ARCANE_CORE_SYSTEM_ATOMIC_HPP_ 1
 
#include <arcane/core/core.hpp>

namespace arcane {

	enum class MemoryOrder {
	#ifdef AR_PLATFORM_COMPILER_GNU
		RELAXED = __ATOMIC_RELAXED,
		RELEASE = __ATOMIC_RELEASE,
		ACQUIRE = __ATOMIC_ACQUIRE,
		ACQUIRE_RELEASE = __ATOMIC_ACQ_REL,
		SEQUENTIALLY_CONSISTENT = __ATOMIC_SEQ_CST
	#endif
	};

	enum class LoadMemoryOrder {
	#ifdef AR_PLATFORM_COMPILER_GNU
		RELAXED = __ATOMIC_RELAXED,
		ACQUIRE = __ATOMIC_ACQUIRE,
		SEQUENTIALLY_CONSISTENT = __ATOMIC_SEQ_CST
	#endif
	};

	enum class StoreMemoryOrder {
	#ifdef AR_PLATFORM_COMPILER_GNU
		RELAXED = __ATOMIC_RELAXED,
		RELEASE = __ATOMIC_RELEASE,
		SEQUENTIALLY_CONSISTENT = __ATOMIC_SEQ_CST
	#endif
	};

	template<typename T>
	class Atomic {
	public:
		static_assert(IsIntegerType<T>::Value);

		Atomic();
		Atomic(T value);
		Atomic(const Atomic<T>& copy) = delete;
		Atomic<T>& operator=(const Atomic<T>& copy) = delete;
		~Atomic();

		inline T load(LoadMemoryOrder order = LoadMemoryOrder::ACQUIRE) const;
		inline void store(T value, StoreMemoryOrder order = StoreMemoryOrder::RELEASE);
		inline T add_fetch(T value, MemoryOrder order);
		inline T fetch_add(T value, MemoryOrder order);
		inline T sub_fetch(T value, MemoryOrder order);
		inline T fetch_sub(T value, MemoryOrder order);

	private:
		alignas(8) T _value;
	};

	template<typename T>
	class Atomic<T*> {
	public:
		static_assert(!IsSameType<typename RemoveConst<typename RemoveVolatile<T>::Type>::Type*, void*>::Value);

		Atomic();
		Atomic(T* value);
		Atomic(const Atomic<T*>& copy) = delete;
		Atomic<T*>& operator=(const Atomic<T*>& copy) = delete;
		~Atomic();

		inline T* load(LoadMemoryOrder order = LoadMemoryOrder::ACQUIRE) const;
		inline void store(T* value, StoreMemoryOrder order = StoreMemoryOrder::RELEASE);
		inline T* add_fetch(i64 value, MemoryOrder order);
		inline T* fetch_add(i64 value, MemoryOrder order);
		inline T* sub_fetch(i64 value, MemoryOrder order);
		inline T* fetch_sub(i64 value, MemoryOrder order);

	private:
		alignas(8) T* _value;
	};

#ifdef AR_PLATFORM_COMPILER_GNU

	template<typename T>
	Atomic<T>::Atomic() : _value(0) { }

	template<typename T>
	Atomic<T>::Atomic(T value) : _value(value) { }

	template<typename T>
	Atomic<T>::~Atomic() { }

	template<typename T>
	T Atomic<T>::load(LoadMemoryOrder order) const {
		return __atomic_load_n(&_value, static_cast<int>(order));
	}

	template<typename T>
	void Atomic<T>::store(T value, StoreMemoryOrder order) {
		__atomic_store_n(&_value, value, static_cast<int>(order));
	}

	template<typename T>
	T Atomic<T>::add_fetch(T value, MemoryOrder order) {
		return __atomic_add_fetch(&_value, value, static_cast<int>(order));
	}

	template<typename T>
	T Atomic<T>::fetch_add(T value, MemoryOrder order) {
		return __atomic_fetch_add(&_value, value, static_cast<int>(order));
	}

	template<typename T>
	T Atomic<T>::sub_fetch(T value, MemoryOrder order) {
		return __atomic_sub_fetch(&_value, value, static_cast<int>(order));
	}

	template<typename T>
	T Atomic<T>::fetch_sub(T value, MemoryOrder order) {
		return __atomic_fetch_sub(&_value, value, static_cast<int>(order));
	}

	template<typename T>
	Atomic<T*>::Atomic() : _value(nullptr) { }

	template<typename T>
	Atomic<T*>::Atomic(T* value) : _value(value) { }

	template<typename T>
	Atomic<T*>::~Atomic() { }

	template<typename T>
	T* Atomic<T*>::load(LoadMemoryOrder order) const {
		return __atomic_load_n(&_value, static_cast<int>(order));	
	}
	
	template<typename T>
	void Atomic<T*>::store(T* value, StoreMemoryOrder order) {
		__atomic_store_n(&_value, value, static_cast<int>(order));
	}

	template<typename T>
	T* Atomic<T*>::add_fetch(i64 value, MemoryOrder order) {
		return __atomic_add_fetch(&_value, value * sizeof(T), static_cast<int>(order));
	}

	template<typename T>
	T* Atomic<T*>::fetch_add(i64 value, MemoryOrder order) {
		return __atomic_fetch_add(&_value, value * sizeof(T), static_cast<int>(order));
	}

	template<typename T>
	T* Atomic<T*>::sub_fetch(i64 value, MemoryOrder order) {
		return __atomic_sub_fetch(&_value, value * sizeof(T), static_cast<int>(order));
	}

	template<typename T>
	T* Atomic<T*>::fetch_sub(i64 value, MemoryOrder order) {
		return __atomic_fetch_sub(&_value, value * sizeof(T), static_cast<int>(order));
	}

#endif

}

#endif // ARCANE_CORE_SYSTEM_ATOMIC_HPP_
