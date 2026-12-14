#if !defined(ARCANE_TESTS_TESTS_SHARED_PTR_HPP_)
#define ARCANE_TESTS_TESTS_SHARED_PTR_HPP_

#include <arcane/core/core.hpp>
#include <arcane/test.hpp>

namespace arcane::tests {

	i32 run_shared_ptr_tests();

	namespace shared_ptr_tests {

		Result<void> normal_creation_succeeds();
		Result<void> creation_with_invalid_allocator_fails();
		Result<void> share_succeeds();
		Result<void> move_constructor_works();
		Result<void> move_assignment_works();
		Result<void> move_assignment_to_self_works();
		Result<void> normal_release_works();

	}

}

#endif // ARCANE_TESTS_SHARED_PTR_HPP_
