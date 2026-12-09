#ifndef ARCANE_TESTS_POOL_ALLOCATOR_HPP_
#define ARCANE_TESTS_POOL_ALLOCATOR_HPP_

#include <Arcane/Core/Platform.hpp>
#include <Arcane/Core/Result.hpp>

namespace Arcane::Tests {

	I32 RunPoolAllocatorTests();

	namespace PoolAllocatorTests {

		Result<void> CreationWithInvalidLengthFails();
		Result<void> NormalAllocationSucceeds();
		Result<void> OutOfMemoryFails();
		Result<void> BlocksAreReused();
		Result<void> DeallocationWithInvalidPointerFails();

	}

}

#endif // ARCANE_TESTS_POOL_ALLOCATOR_HPP_
