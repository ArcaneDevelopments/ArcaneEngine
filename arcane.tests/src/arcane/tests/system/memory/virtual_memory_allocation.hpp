#if !defined(ARCANE_TESTS_TESTS_VIRTUAL_MEMORY_ALLOCATION_HPP_)
#define ARCANE_TESTS_TESTS_VIRTUAL_MEMORY_ALLOCATION_HPP_ 1

#include <arcane/core/core.hpp>
#include <arcane/test.hpp>

namespace arcane::tests {

	i32 run_virtual_memory_allocation_tests();

	namespace virtual_memory_allocation_tests {

		Result<void> virtual_allocation_and_deallocation_succeeds();
		Result<void> allocation_with_invalid_length_fails();
		Result<void> allocation_with_invalid_access_fails();
		Result<void> deallocation_with_invalid_pointer_fails();
		Result<void> deallocation_with_invalid_length_fails();

	}

}

#endif // ARCANE_TESTS_TESTS_VIRTUAL_MEMORY_ALLOCATION_HPP_
