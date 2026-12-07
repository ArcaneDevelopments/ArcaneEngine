#include "./VirtualMemoryAllocation.hpp"
#include "Arcane/Core/Result.hpp"

#include <Arcane/Test.hpp>

#include <Arcane/System/Memory.hpp>

namespace Arcane::Tests {

	constexpr static U64 AllocationPageCount = 4;

	void RunVirtualMemoryAllocationTests() {
		using namespace VirtualMemoryAllocation;

		TestGroup virtualMemoryAllocationTests{ "Virtual Memory Allocation" };

		virtualMemoryAllocationTests.Begin();
		AR_RUN_TEST(virtualMemoryAllocationTests, AllocateAndDeallocateVirtual);
		AR_RUN_TEST(virtualMemoryAllocationTests, AllocationWithInvalidAccessFails);
		AR_RUN_TEST(virtualMemoryAllocationTests, AllocationWithInvalidAccessFails);
		AR_RUN_TEST(virtualMemoryAllocationTests, DeallocationWithInvalidPointerFails);
		AR_RUN_TEST(virtualMemoryAllocationTests, DeallocationWithInvalidLengthFails);
		virtualMemoryAllocationTests.End();
	}

	namespace VirtualMemoryAllocation {

		Result<void> AllocateAndDeallocateVirtual() {
			const U64 pageSize = GetPageSize();
			if (pageSize == 0) return Result<void>::Error("Page size is 0.");

			Result<void*> pages = AllocateVirtual(AllocationPageCount * pageSize, MEMORY_ACCESS_READ | MEMORY_ACCESS_WRITE); 	
			if (pages.IsError()) {
				return Result<void>::Error(pages.GetErrorDescription());
			}

			Result<void> deallocate_result = DeallocateVirtual(pages.GetValue(), AllocationPageCount * pageSize);	
			if (deallocate_result.IsError()) {
				return Result<void>::Error(deallocate_result.GetErrorDescription());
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
