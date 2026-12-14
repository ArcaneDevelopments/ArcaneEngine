#if !defined(ARCANE_TESTS_TESTS_POOL_ALLOCATOR_HPP_)
#define ARCANE_TESTS_TESTS_POOL_ALLOCATOR_HPP_ 1

#include <arcane/core/platform.hpp>
#include <arcane/test.hpp>

namespace arcane::tests {

	i32 run_pool_allocator_tests();

	namespace pool_allocator_tests {

		Result<void> normal_creation_succeeds();
		Result<void> creation_with_invalid_length_fails();
		Result<void> normal_allocation_succeeds();
		Result<void> allocation_with_invalid_length_fails();
		Result<void> allocation_with_invalid_alignment_fails();
		Result<void> allocation_with_full_allocator_fails();
		Result<void> normal_deallocation_succeeds();
		Result<void> deallocation_with_invalid_pointer_fails();
		Result<void> blocks_are_reused();

	}

}

#endif // ARCANE_TESTS_POOL_ALLOCATOR_HPP_
