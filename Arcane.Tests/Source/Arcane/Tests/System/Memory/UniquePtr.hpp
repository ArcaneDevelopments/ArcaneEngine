#ifndef ARCANE_TESTS_UNIQUE_PTR_HPP_
#define ARCANE_TESTS_UNIQUE_PTR_HPP_

#include <Arcane/Core/Platform.hpp>
#include <Arcane/Test.hpp>

namespace Arcane::Tests {

	I32 RunUniquePtrTests();

	namespace UniquePtrTests {

		Result<void> NormalCreationWorks();
		Result<void> CreationWithInvalidAllocatorFails();
		Result<void> MoveConstructorWorks();
		Result<void> MoveAssignmentWorks();
		Result<void> NormalReleaseWorks();

	}

}

#endif // ARCANE_TESTS_UNIQUE_PTR_HPP_
