#ifndef ARCANE_TESTS_MEMORY_UTILS_HPP_
#define ARCANE_TESTS_MEMORY_UTILS_HPP_

#include <Arcane/Core/Platform.hpp>
#include <Arcane/Core/Result.hpp>
#include <Arcane/Test.hpp>

namespace Arcane::Tests {

	I32 RunMemoryUtilTests();

	namespace MemoryUtilTests {

		Result<void> AlignAddressAlignsCorrectly();

	}

}

#endif // ARCANE_TESTS_MEMORY_UTILS_HPP_
