#ifndef ARCANE_TESTS_HEAP_ALLOCATOR_HPP_
#define ARCANE_TESTS_HEAP_ALLOCATOR_HPP_

#include <Arcane/Core/Platform.hpp>
#include <Arcane/Test.hpp>

namespace Arcane::Tests {

	I32 RunHeapAllocatorTests();

	namespace HeapAllocatorTests {

		Result<void> NormalCreationSucceeds();
		Result<void> CreationWithInvalidLengthFails();
		Result<void> NormalAllocationSucceeds();
		Result<void> AllocationWithInvalidLengthFails();
		Result<void> AllocationWithInvalidAlignmentFails();
		Result<void> AllocationWithFullAllocatorFails();
		Result<void> NormalDeallocationSucceeds();
		Result<void> DeallocationWithInvalidPointerFails();

	}

}

#endif // ARCANE_TESTS_HEAP_ALLOCATOR_HPP_
