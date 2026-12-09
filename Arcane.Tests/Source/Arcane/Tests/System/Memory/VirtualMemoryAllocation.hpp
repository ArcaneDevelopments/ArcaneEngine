#ifndef ARCANE_TESTS_VIRTUAL_MEMORY_ALLOCATION_HPP_
#define ARCANE_TESTS_VIRTUAL_MEMORY_ALLOCATION_HPP_

#include <Arcane/Core/Result.hpp>
#include <Arcane/Test.hpp>

namespace Arcane::Tests {

	I32 RunVirtualMemoryAllocationTests();

	namespace VirtualMemoryAllocation {

		Result<void> VirtualAllocationAndDeallocationSucceeds();
		Result<void> AllocationWithInvalidLengthFails();
		Result<void> AllocationWithInvalidAccessFails();
		Result<void> DeallocationWithInvalidPointerFails();
		Result<void> DeallocationWithInvalidLengthFails();

	}

}

#endif // ARCANE_TESTS_VIRTUAL_MEMORY_ALLOCATION_HPP_
