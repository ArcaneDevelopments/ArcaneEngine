#include "./LinearAllocator.hpp"
#include <Arcane/System/Memory.hpp>

#include <Arcane/Test.hpp>

namespace Arcane::Tests {

	I32 RunLinearAllocatorTests() {
		using namespace LinearAllocatorTests;

		TestGroup linearAllocatorTests{ "Linear Allocator" };

		linearAllocatorTests.Begin();
		AR_RUN_TEST(linearAllocatorTests, AllocationSucceeds);
		AR_RUN_TEST(linearAllocatorTests, AllocationWithAlignmentSucceeds);
		AR_RUN_TEST(linearAllocatorTests, AllocationWithInvalidAllocatorFails);
		AR_RUN_TEST(linearAllocatorTests, OutOfMemoryFails);
		AR_RUN_TEST(linearAllocatorTests, AllocatorResetSucceeds);
		linearAllocatorTests.End();

		return linearAllocatorTests.FailedTests;
	}

	namespace LinearAllocatorTests {

		Result<void> AllocationSucceeds() {
			Result<LinearAllocator> allocatorCreateResult = LinearAllocator::Create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocatorCreateResult);

			LinearAllocator allocator = Move(allocatorCreateResult.GetValue());
			
			for (U64 i = 0; i < 3; i++) {
				Result<U8*> allocationResult = allocator.Allocate(256, 0);	
				AR_EXPECT_SUCCESS(allocationResult);
			}

			AR_ASSERT(allocator.GetAllocatedBytes() == 3 * 256, ErrorCode::UNEXPECTED_RESULT, "Allocated bytes is not correct.")

			return Result<void>::Success();
		}

		Result<void> AllocationWithAlignmentSucceeds() {
			Result<LinearAllocator> allocatorCreateResult = LinearAllocator::Create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocatorCreateResult);

			LinearAllocator allocator = Move(allocatorCreateResult.GetValue());

			Result<U8*> paddingResult = allocator.Allocate(4, 0); 
			AR_EXPECT_SUCCESS(paddingResult);

			Result<U8*> allocationResult = allocator.Allocate(16, 16);
			AR_EXPECT_SUCCESS(allocationResult);
			AR_ASSERT(
					reinterpret_cast<U64>(allocationResult.GetValue()) % 16 == 0,
					ErrorCode::UNEXPECTED_RESULT, "Allocation alignment is not correct.");

			return Result<void>::Success();
		}

		Result<void> AllocationWithInvalidAllocatorFails() {
			LinearAllocator allocator{};

			Result<U8*> allocationResult = allocator.Allocate(256, 0);
			AR_EXPECT_ERROR(allocationResult, ErrorCode::INVALID_OBJECT);

			return Result<void>::Success();	
		}

		Result<void> OutOfMemoryFails() {
			Result<LinearAllocator> allocatorCreateResult = LinearAllocator::Create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocatorCreateResult);

			LinearAllocator allocator = Move(allocatorCreateResult.GetValue());

			Result<U8*> fillResult = allocator.Allocate(900 * 1024, 0);
			AR_EXPECT_SUCCESS(fillResult);

			Result<U8*> allocationResult = allocator.Allocate(200 * 1024, 0);
			AR_EXPECT_ERROR(allocationResult, ErrorCode::OUT_OF_MEMORY);

			return Result<void>::Success();
		}

		Result<void> AllocatorResetSucceeds() {
			Result<LinearAllocator> allocatorCreateResult = LinearAllocator::Create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocatorCreateResult);

			LinearAllocator allocator = Move(allocatorCreateResult.GetValue());

			Result<U8*> firstAllocationResult = allocator.Allocate(256, 16); 
			AR_EXPECT_SUCCESS(firstAllocationResult);

			allocator.Reset();
			AR_ASSERT(allocator.GetAllocatedBytes() == 0, ErrorCode::UNEXPECTED_RESULT, "Allocator did not reset allocated bytes.");

			Result<U8*> secondAllocationResult = allocator.Allocate(256, 16);
			AR_EXPECT_SUCCESS(secondAllocationResult);
			AR_ASSERT(firstAllocationResult.GetValue() == secondAllocationResult.GetValue(),
					ErrorCode::UNEXPECTED_RESULT, "First allocation pointer is not the same as second allocation pointer.");

			return Result<void>::Success();
		}

	}

}
