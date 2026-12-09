#ifndef ARCANE_TESTS_STACK_ALLOCATOR_HPP_
#define ARCANE_TESTS_STACK_ALLOCATOR_HPP_

#include <Arcane/Core/Platform.hpp>
#include <Arcane/Test.hpp>

namespace Arcane::Tests {

	I32 RunStackAllocatorTests();

	namespace StackAllocatorTests {

		Result<void> NormalCreationSucceeds();
		Result<void> CreationWithInvalidLengthFails();
		Result<void> NormalAllocationSucceeds();
		Result<void> AllocationWithInvalidLengthFails();
		Result<void> AllocationWithInvalidAlignmentFails();
		Result<void> AllocationWithInvalidAllocatorFails();
		Result<void> RollBackToMarkerSucceeds();
		Result<void> RollBackToInvalidMarkerFails();
		Result<void> RollBackWithInvalidAllocatorFails();

	}

}

#endif // ARCANE_TESTS_STACK_ALLOCATOR_HPP_
