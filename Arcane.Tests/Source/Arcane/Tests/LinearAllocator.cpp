#include "./LinearAllocator.hpp"
#include <Arcane/System/Memory.hpp>

#include <Arcane/Test.hpp>

namespace Arcane::Tests {

	I32 RunLinearAllocatorTests() {
		using namespace LinearAllocator;

		Arcane::TestGroup linearAllocatorTests{ "Linear Allocator" };

		linearAllocatorTests.Begin();
		AR_RUN_TEST(linearAllocatorTests, AllocationSucceeds);
		AR_RUN_TEST(linearAllocatorTests, AllocationWithAlignmentSucceeds);
		AR_RUN_TEST(linearAllocatorTests, OutOfMemoryFails);
		AR_RUN_TEST(linearAllocatorTests, AllocatorResetSucceeds);
		linearAllocatorTests.End();

		return linearAllocatorTests.FailedTests;
	}

	namespace LinearAllocator {

		Result<void> AllocationSucceeds() {
			Arcane::LinearAllocator allocator{ 1024 * 1024 };
			
			for (U64 i = 0; i < 3; i++) {
				Result<void*> allocationResult = allocator.Allocate(256, 0);	
				if (allocationResult.IsError()) {
					return Result<void>::Error(allocationResult.GetErrorDescription());
				}
			}

			if (allocator.GetAllocatedBytes() != 3 * 256) return Result<void>::Error("Allocated bytes is not correct.");	

			return Result<void>::Success();
		}

		Result<void> AllocationWithAlignmentSucceeds() {
			Arcane::LinearAllocator allocator{ 1024 * 1024 };

			Result<void*> paddingResult = allocator.Allocate(4, 0); 
			if (paddingResult.IsError()) return Result<void>::Error(paddingResult.GetErrorDescription());

			Result<void*> allocationResult = allocator.Allocate(16, 16);
			if (reinterpret_cast<U64>(allocationResult.GetValue()) % 16 != 0) return Result<void>::Error(allocationResult.GetErrorDescription());

			return Result<void>::Success();
		}

		Result<void> OutOfMemoryFails() {
			Arcane::LinearAllocator allocator{ 1024 * 1024 };

			Result<void*> fillResult = allocator.Allocate(900 * 1024, 0);
			if (fillResult.IsError()) return Result<void>::Error(fillResult.GetErrorDescription());

			Result<void*> allocationResult = allocator.Allocate(200 * 1024, 0);
			if (allocationResult.IsError()) return Result<void>::Success();

			return Result<void>::Error("");
		}

		Result<void> AllocatorResetSucceeds() {
			Arcane::LinearAllocator allocator{ 1024 * 1024 };

			Result<void*> firstAllocationResult = allocator.Allocate(256, 16); 
			if (firstAllocationResult.IsError()) return Result<void>::Error(firstAllocationResult.GetErrorDescription());

			allocator.Reset();
			if (allocator.GetAllocatedBytes() != 0) return Result<void>::Error("Allocator did not reset allocated bytes.");

			Result<void*> secondAllocationResult = allocator.Allocate(256, 16);
			if (secondAllocationResult.IsError()) return Result<void>::Error(secondAllocationResult.GetErrorDescription());
			if (firstAllocationResult.GetValue() != secondAllocationResult.GetValue()) return Result<void>::Error("Frist allocation pointer is not the same as second allocation pointer.");

			return Result<void>::Success();
		}

	}

}
