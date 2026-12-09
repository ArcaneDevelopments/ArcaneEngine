#ifndef ARCANE_TESTS_DATA_BUFFER_HPP_
#define ARCANE_TESTS_DATA_BUFFER_HPP_

#include <Arcane/Core/Platform.hpp>
#include <Arcane/Test.hpp>

namespace Arcane::Tests {

	I32 RunBufferTests();

	namespace BufferTests {

		Result<void> NormalCreationSucceeds();
		Result<void> CreationWithInvalidAllocatorFails();
		Result<void> CreationWithInvalidLengthFails();
		Result<void> CreationWithInvalidAlignmentFails();
		Result<void> CreationWithFullAllocatorFails();
		Result<void> NormalDeallocationSucceeds();

	};

}

#endif // ARCANE_TESTS_DATA_VIEW_HPP_
