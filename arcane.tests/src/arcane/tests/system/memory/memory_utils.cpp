#include "./memory_utils.hpp"

#include <arcane/system/memory.hpp>

namespace arcane::tests {

	i32 run_memory_utils_tests() {
		using namespace memory_utils_tests;
		TestGroup memory_utils_tests{ "Memory Utils" };

		memory_utils_tests.begin();
		AR_RUN_TEST(memory_utils_tests, align_address_aligns_correctly);
		memory_utils_tests.end();

		return memory_utils_tests.failed_test_count;
	}

	namespace memory_utils_tests {

		Result<void> align_address_aligns_correctly() {
			AR_ASSERT(align_address(
						reinterpret_cast<u8*>(0x04), 0) == reinterpret_cast<u8*>(0x04), 
						ErrorCode::UNEXPECTED_VALUE);

			AR_ASSERT(align_address(
						reinterpret_cast<u8*>(0x10), 0) == reinterpret_cast<u8*>(0x10),
						ErrorCode::UNEXPECTED_VALUE);

			AR_ASSERT(align_address(
						reinterpret_cast<u8*>(0x04), 2) == reinterpret_cast<u8*>(0x04), 
						ErrorCode::UNEXPECTED_VALUE);

			AR_ASSERT(align_address(
						reinterpret_cast<u8*>(0x10), 2) == reinterpret_cast<u8*>(0x10),
						ErrorCode::UNEXPECTED_VALUE);

			AR_ASSERT(align_address(
						reinterpret_cast<u8*>(0x04), 4) == reinterpret_cast<u8*>(0x04), 
						ErrorCode::UNEXPECTED_VALUE);

			AR_ASSERT(align_address(
						reinterpret_cast<u8*>(0x10), 4) == reinterpret_cast<u8*>(0x10),
						ErrorCode::UNEXPECTED_VALUE);

			AR_ASSERT(align_address(
						reinterpret_cast<u8*>(0x04), 8) == reinterpret_cast<u8*>(0x08), 
						ErrorCode::UNEXPECTED_VALUE);

			AR_ASSERT(align_address(
						reinterpret_cast<u8*>(0x10), 8) == reinterpret_cast<u8*>(0x10),
						ErrorCode::UNEXPECTED_VALUE);
			
			AR_ASSERT(align_address(
						reinterpret_cast<u8*>(0x04), 16) == reinterpret_cast<u8*>(0x10), 
						ErrorCode::UNEXPECTED_VALUE);

			AR_ASSERT(align_address(
						reinterpret_cast<u8*>(0x10), 16) == reinterpret_cast<u8*>(0x10),
						ErrorCode::UNEXPECTED_VALUE);

			return Result<void>::success();
		}

	}

}
