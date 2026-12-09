#ifndef ARCANE_TESTS_SHARED_PTR_HPP_
#define ARCANE_TESTS_SHARED_PTR_HPP_

#include <Arcane/Core/Platform.hpp>
#include <Arcane/Test.hpp>

namespace Arcane::Tests {

	I32 RunSharedPtrTests();

	namespace SharedPtrTests {

		Result<void> NormalCreationSucceeds();
		Result<void> CreationWithInvalidAllocatorFails();
		Result<void> CopyConstructorWorks();
		Result<void> CopyAssignmentWorks();
		Result<void> MoveConstructorWorks();
		Result<void> MoveAssignmentWorks();
		Result<void> NormalReleaseWorks();

	}

}

#endif // ARCANE_TESTS_SHARED_PTR_HPP_
