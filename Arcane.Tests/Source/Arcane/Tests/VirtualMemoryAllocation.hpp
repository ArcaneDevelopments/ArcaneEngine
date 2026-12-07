#ifndef ARCANE_TESTS_VIRTUAL_MEMORY_ALLOCATION_HPP_
#define ARCANE_TESTS_VIRTUAL_MEMORY_ALLOCATION_HPP_

#include <Arcane/Core/Result.hpp>
#include <Arcane/Test.hpp>

namespace Arcane::Tests {

	void RunVirtualMemoryAllocationTests(TestResults& results);

	Result<void> VirtualMemoryAllocation_AllocateAndDeallocateVirtual();

}

#endif // ARCANE_TESTS_VIRTUAL_MEMORY_ALLOCATION_HPP_
