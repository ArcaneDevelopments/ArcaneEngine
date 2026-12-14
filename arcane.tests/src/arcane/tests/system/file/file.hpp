#if !defined(ARCANE_TESTS_TESTS_SYSTEM_FILE_HPP_)
#define ARCANE_TESTS_TESTS_SYSTEM_FILE_HPP_

#include <arcane/core/core.hpp>
#include <arcane/test.hpp>

namespace arcane::tests {

	i32 run_file_tests();

	namespace file_tests {

		Result<void> normal_creation_and_deletion_succeeds();
		Result<void> creation_with_existent_file_fails();
		Result<void> normal_opening_succeeds();
		Result<void> opening_with_non_existent_file_fails();
		Result<void> normal_writing_and_reading_succeeds();
		Result<void> reading_with_invalid_access_fails();
		Result<void> writing_with_invalid_access_fails();
		Result<void> normal_jumping_succeeds();

	}

}

#endif // ARCANE_TESTS_TESTS_SYSTEM_FILE_HPP_
