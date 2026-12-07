#include "./VirtualMemoryAllocation.hpp"
#include "Arcane/Core/Result.hpp"

#include <Arcane/Test.hpp>

#include <Arcane/System/Memory.hpp>

namespace Arcane::Tests {

	constexpr static U64 AllocationPageCount = 4;

	I32 RunVirtualMemoryAllocationTests() {
		using namespace VirtualMemoryAllocation;

		TestGroup virtualMemoryAllocationTests{ "Virtual Memory Allocation" };

		virtualMemoryAllocationTests.Begin();
		AR_RUN_TEST(virtualMemoryAllocationTests, VirtualAllocationAndDeallocationSucceeds);
		AR_RUN_TEST(virtualMemoryAllocationTests, AllocationWithInvalidLengthFails);
		AR_RUN_TEST(virtualMemoryAllocationTests, AllocationWithInvalidAccessFails);
		AR_RUN_TEST(virtualMemoryAllocationTests, DeallocationWithInvalidPointerFails);
		AR_RUN_TEST(virtualMemoryAllocationTests, DeallocationWithInvalidLengthFails);
		virtualMemoryAllocationTests.End();

		return virtualMemoryAllocationTests.FailedTests;
	}

	namespace VirtualMemoryAllocation {

		Result<void> VirtualAllocationAndDeallocationSucceeds() {
			const U64 pageSize = GetPageSize();
			AR_ASSERT(pageSize != 0, ErrorCode::UNEXPECTED_RESULT, "Page size is 0.");

			Result<void*> allocateResult = AllocateVirtual(AllocationPageCount * pageSize, MEMORY_ACCESS_READ | MEMORY_ACCESS_WRITE); 	
			AR_EXPECT_SUCCESS(allocateResult);

			Result<void> deallocateResult = DeallocateVirtual(allocateResult.GetValue(), AllocationPageCount * pageSize);	
			AR_EXPECT_SUCCESS(deallocateResult);

			return Result<void>::Success();
		}

		Result<void> AllocationWithInvalidLengthFails() {
			Result<void*> result = AllocateVirtual(0, MEMORY_ACCESS_READ | MEMORY_ACCESS_WRITE);
			AR_EXPECT_ERROR(result, ErrorCode::INVALID_ARGUMENT);

			return Result<void>::Success();
		}

		Result<void> AllocationWithInvalidAccessFails() {
			const U64 pageSize = GetPageSize();
			AR_ASSERT(pageSize != 0, ErrorCode::UNEXPECTED_RESULT, "Page size is 0.")

			Result<void*> result = AllocateVirtual(AllocationPageCount * pageSize, 0);
			AR_EXPECT_ERROR(result, ErrorCode::INVALID_ARGUMENT);

			return Result<void>::Success();
		}

		Result<void> DeallocationWithInvalidPointerFails() {
			const U64 pageSize = GetPageSize();
			AR_ASSERT(pageSize != 0, ErrorCode::UNEXPECTED_RESULT, "Page size is 0.")

			Result<void> result = DeallocateVirtual(nullptr, AllocationPageCount * pageSize);
			AR_EXPECT_ERROR(result, ErrorCode::INVALID_ARGUMENT);

			return Result<void>::Success();
		}

		Result<void> DeallocationWithInvalidLengthFails() {
			const U64 pageSize = GetPageSize();
			AR_ASSERT(pageSize != 0, ErrorCode::UNEXPECTED_RESULT, "Page size is 0.")

			Result<void*> pages = AllocateVirtual(AllocationPageCount * pageSize, MEMORY_ACCESS_READ | MEMORY_ACCESS_WRITE); 	
			AR_EXPECT_SUCCESS(pages);

			Result<void> result = DeallocateVirtual(pages.GetValue(), 0);
			AR_EXPECT_ERROR(result, ErrorCode::INVALID_ARGUMENT);

			return Result<void>::Success();
		}

	}

}
