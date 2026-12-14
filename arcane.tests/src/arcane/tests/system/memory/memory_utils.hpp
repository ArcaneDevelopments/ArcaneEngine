#if !defined(ARCANE_TESTS_TESTS_MEMORY_UTILS_HPP_)
#define ARCANE_TESTS_TESTS_MEMORY_UTILS_HPP_ 1

#include <arcane/core/platform.hpp>
#include <arcane/core/result.hpp>
#include <arcane/test.hpp>

namespace arcane::tests {

	i32 run_memory_utils_tests();

	namespace memory_utils_tests {

		Result<void> align_address_aligns_correctly();

	}

}

#endif // ARCANE_TESTS_MEMORY_UTILS_HPP_
