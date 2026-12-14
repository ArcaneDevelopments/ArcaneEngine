#if !defined(ARCANE_TESTS_TESTS_DATA_BUFFER_HPP_)
#define ARCANE_TESTS_TESTS_DATA_BUFFER_HPP_

#include <arcane/core/core.hpp>
#include <arcane/test.hpp>

namespace arcane::tests {

	i32 run_buffer_tests();

	namespace buffer_tests {

		Result<void> normal_creation_succeeds();
		Result<void> creation_with_invalid_allocator_fails();
		Result<void> creation_with_invalid_length_fails();
		Result<void> creation_with_invalid_alignment_fails();
		Result<void> creation_with_full_allocator_fails();
		Result<void> normal_deallocation_succeeds();

	};

}

#endif // ARCANE_TESTS_TESTS_DATA_BUFFER_HPP_
