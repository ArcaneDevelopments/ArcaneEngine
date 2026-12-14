#if !defined(ARCANE_CORE_DATA_ALGORITHM_HPP)
#define ARCANE_CORE_DATA_ALGORITHM_HPP 1

#include "./buffer.hpp"

namespace arcane {

	template<typename T, typename Func>
	u32 find(const View<T>& view, Func func);

	template<typename T, typename Func>
	b8 all(const View<T>& view, Func func);

	template<typename T, typename Func>
	b8 any(const View<T>& view, Func func);

	template<typename T, typename Func>
	u32 find(const View<T>& view, Func func) {
		for (u64 i = 0; i < view.length(); i++) {
			if (func(view.at(i))) return i;
		}

		return U32_MAX;
	}

	template<typename T, typename Func>
	b8 all(const View<T>& view, Func func) {
		for (u64 i = 0; i < view.length(); i++) {
			if (!func(view[i])) return false;
		}

		return true;
	}

	template<typename T, typename Func>
	b8 any(const View<T>& view, Func func) {
		for (u64 i = 0; i < view.length(); i++) {
			if (!func(view[i])) return true;
		}

		return false;
	}

}

#endif // ARCANE_CORE_DATA_ALGORITHM_HPP
