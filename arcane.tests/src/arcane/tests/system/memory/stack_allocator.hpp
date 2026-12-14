#if !defined(ARCANE_TESTS_TESTS_STACK_ALLOCATOR_HPP_)
#define ARCANE_TESTS_TESTS_STACK_ALLOCATOR_HPP_ 1

#include <arcane/core/core.hpp>
#include <arcane/test.hpp>

namespace arcane::tests {

	i32 run_stack_allocator_tests();

	namespace stack_allocator_tests {

		Result<void> normal_creation_succeeds();
		Result<void> creation_with_invalid_length_fails();
		Result<void> normal_allocation_succeeds();
		Result<void> allocation_with_invalid_length_fails();
		Result<void> allocation_with_invalid_alignment_fails();
		Result<void> allocation_with_full_allocator_fails();
		Result<void> roll_back_to_marker_succeeds();
		Result<void> roll_back_to_invalid_marker_fails();
		Result<void> roll_back_with_invalid_allocator_fails();

	}

}

#endif // ARCANE_TESTS_TESTS_STACK_ALLOCATOR_HPP_
