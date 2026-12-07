#include "./VirtualMemoryAllocation.hpp"
#include "Arcane/Core/Result.hpp"

#include <Arcane/Test.hpp>

#include <Arcane/System/Memory.hpp>

namespace Arcane::Tests {

	constexpr static U64 AllocationPageCount = 4;

	void RunVirtualMemoryAllocationTests(TestResults& results) {
		AR_RUN_TEST(results, VirtualMemoryAllocation_AllocateAndDeallocateVirtual);
	}

	Result<void> VirtualMemoryAllocation_AllocateAndDeallocateVirtual() {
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

}
