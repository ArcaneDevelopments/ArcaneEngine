#ifndef ARCANE_TESTS_SYSTEM_FILE_HPP_
#define ARCANE_TESTS_SYSTEM_FILE_HPP_

#include <Arcane/Core/Platform.hpp>
#include <Arcane/Test.hpp>

namespace Arcane::Tests {

	I32 RunFileTests();

	namespace FileTests {

		Result<void> NormalCreationAndDeletionSucceeds();
		Result<void> CreationWithExistentFileFails();
		Result<void> NormalOpeningSucceeds();
		Result<void> OpeningWithNonExistentFileFails();
		Result<void> NormalWritingAndReadingSucceeds();
		Result<void> NormalJumpingSucceeds();

	}

}

#endif // ARCANE_TESTS_SYSTEM_FILE_HPP_
