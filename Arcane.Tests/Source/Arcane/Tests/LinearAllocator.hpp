#ifndef ARCANE_TESTS_LINEAR_ALLOCATOR_HPP_
#define ARCANE_TESTS_LINEAR_ALLOCATOR_HPP_

#include <Arcane/Core/Platform.hpp>
#include <Arcane/System/Memory.hpp>

namespace Arcane::Tests {

	I32 RunLinearAllocatorTests();

	namespace LinearAllocatorTests {

		Result<void> AllocationSucceeds();
		Result<void> AllocationWithAlignmentSucceeds();
		Result<void> AllocationWithInvalidAllocatorFails();
		Result<void> OutOfMemoryFails();
		Result<void> AllocatorResetSucceeds();

	}

}

#endif // ARCANE_TESTS_LINEAR_ALLOCATOR_HPP_
