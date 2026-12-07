#include "./MemoryUtils.hpp"

#include <Arcane/System/Memory.hpp>

namespace Arcane::Tests {

	I32 RunMemoryUtilTests() {
		using namespace MemoryUtilTests;
		TestGroup memoryUtilTestGroup{ "Memory Utils" };

		memoryUtilTestGroup.Begin();
		AR_RUN_TEST(memoryUtilTestGroup, AlignAddressAlignsCorrectly);
		memoryUtilTestGroup.End();

		return memoryUtilTestGroup.FailedTests;
	}

	namespace MemoryUtilTests {

		Result<void> AlignAddressAlignsCorrectly() {
			AR_ASSERT(AlignAddress(
						reinterpret_cast<void*>(0x04), 0) == reinterpret_cast<void*>(0x04), 
						ErrorCode::UNEXPECTED_RESULT, "AlignAddress did not correctly align.");

			AR_ASSERT(AlignAddress(
						reinterpret_cast<void*>(0x10), 0) == reinterpret_cast<void*>(0x10),
						ErrorCode::UNEXPECTED_RESULT, "AlignAddress did not correctly align.");

			AR_ASSERT(AlignAddress(
						reinterpret_cast<void*>(0x04), 2) == reinterpret_cast<void*>(0x04), 
						ErrorCode::UNEXPECTED_RESULT, "AlignAddress did not correctly align.");

			AR_ASSERT(AlignAddress(
						reinterpret_cast<void*>(0x10), 2) == reinterpret_cast<void*>(0x10),
						ErrorCode::UNEXPECTED_RESULT, "AlignAddress did not correctly align.");

			AR_ASSERT(AlignAddress(
						reinterpret_cast<void*>(0x04), 4) == reinterpret_cast<void*>(0x04), 
						ErrorCode::UNEXPECTED_RESULT, "AlignAddress did not correctly align.");

			AR_ASSERT(AlignAddress(
						reinterpret_cast<void*>(0x10), 4) == reinterpret_cast<void*>(0x10),
						ErrorCode::UNEXPECTED_RESULT, "AlignAddress did not correctly align.");

			AR_ASSERT(AlignAddress(
						reinterpret_cast<void*>(0x04), 8) == reinterpret_cast<void*>(0x08), 
						ErrorCode::UNEXPECTED_RESULT, "AlignAddress did not correctly align.");

			AR_ASSERT(AlignAddress(
						reinterpret_cast<void*>(0x10), 8) == reinterpret_cast<void*>(0x10),
						ErrorCode::UNEXPECTED_RESULT, "AlignAddress did not correctly align.");
			
			AR_ASSERT(AlignAddress(
						reinterpret_cast<void*>(0x04), 16) == reinterpret_cast<void*>(0x10), 
						ErrorCode::UNEXPECTED_RESULT, "AlignAddress did not correctly align.");

			AR_ASSERT(AlignAddress(
						reinterpret_cast<void*>(0x10), 16) == reinterpret_cast<void*>(0x10),
						ErrorCode::UNEXPECTED_RESULT, "AlignAddress did not correctly align.");

			return Result<void>::Success();
		}

	}

}
