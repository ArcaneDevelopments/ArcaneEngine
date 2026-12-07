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
			if (pageSize == 0) return Result<void>::Error("Page size is 0.");

			Result<void*> allocateResult = AllocateVirtual(AllocationPageCount * pageSize, MEMORY_ACCESS_READ | MEMORY_ACCESS_WRITE); 	
			if (allocateResult.IsError()) {
				return Result<void>::Error(allocateResult.GetErrorDescription());
			}

			Result<void> deallocateResult = DeallocateVirtual(allocateResult.GetValue(), AllocationPageCount * pageSize);	
			if (deallocateResult.IsError()) {
				return Result<void>::Error(deallocateResult.GetErrorDescription());
			}

			return Result<void>::Success();
		}

		Result<void> AllocationWithInvalidLengthFails() {
			Result<void*> result = AllocateVirtual(0, MEMORY_ACCESS_READ | MEMORY_ACCESS_WRITE);
			if (result.IsError()) {
				return Result<void>::Success();
			}

			return Result<void>::Error("");
		}

		Result<void> AllocationWithInvalidAccessFails() {
			const U64 pageSize = GetPageSize();
			if (pageSize == 0) return Result<void>::Error("Page size is 0.");

			Result<void*> result = AllocateVirtual(AllocationPageCount * pageSize, 0);
			if (result.IsError()) {
				return Result<void>::Success();
			}


			return Result<void>::Error("");
		}

		Result<void> DeallocationWithInvalidPointerFails() {
			const U64 pageSize = GetPageSize();
			if (pageSize == 0) return Result<void>::Error("Page size is 0.");

			Result<void> result = DeallocateVirtual(nullptr, AllocationPageCount * pageSize);
			if (result.IsError()) {
				return Result<void>::Success();
			}

			return Result<void>::Error("");
		}

		Result<void> DeallocationWithInvalidLengthFails() {
			const U64 pageSize = GetPageSize();
			if (pageSize == 0) return Result<void>::Error("Page size is 0.");

			Result<void*> pages = AllocateVirtual(AllocationPageCount * pageSize, MEMORY_ACCESS_READ | MEMORY_ACCESS_WRITE); 	
			if (pages.IsError()) {
				return Result<void>::Error(pages.GetErrorDescription());
			}

			Result<void> result = DeallocateVirtual(pages.GetValue(), 0);
			if (result.IsError()) {
				return Result<void>::Success();
			}

			return Result<void>::Error("");
		}

	}

}
