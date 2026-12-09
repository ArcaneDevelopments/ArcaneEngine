#include "./HeapAllocator.hpp"

#include <Arcane/System/Memory.hpp>

namespace Arcane::Tests {

	I32 RunHeapAllocatorTests() {
		using namespace HeapAllocatorTests;
		TestGroup heapAllocatorTests{ "Heap Allocator" };

		heapAllocatorTests.Begin();
		AR_RUN_TEST(heapAllocatorTests, NormalCreationSucceeds);
		AR_RUN_TEST(heapAllocatorTests, CreationWithInvalidLengthFails);
		AR_RUN_TEST(heapAllocatorTests, NormalAllocationSucceeds);
		AR_RUN_TEST(heapAllocatorTests, AllocationWithInvalidLengthFails);
		AR_RUN_TEST(heapAllocatorTests, AllocationWithInvalidAlignmentFails);
		AR_RUN_TEST(heapAllocatorTests, AllocationWithFullAllocatorFails);
		AR_RUN_TEST(heapAllocatorTests, NormalDeallocationSucceeds);
		AR_RUN_TEST(heapAllocatorTests, DeallocationWithInvalidPointerFails);
		heapAllocatorTests.End();

		return heapAllocatorTests.FailedTests;
	}

	namespace HeapAllocatorTests {

		Result<void> NormalCreationSucceeds() {
			Result<HeapAllocator> allocatorCreateResult = HeapAllocator::Create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocatorCreateResult);

			return Result<void>::Success();
		}

		Result<void> CreationWithInvalidLengthFails() {
			Result<HeapAllocator> allocatorCreateResult = HeapAllocator::Create(0);
			AR_EXPECT_ERROR(allocatorCreateResult, ErrorCode::INVALID_ARGUMENT);

			return Result<void>::Success();
		}

		Result<void> NormalAllocationSucceeds() {
			Result<HeapAllocator> allocatorCreateResult = HeapAllocator::Create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocatorCreateResult);

			HeapAllocator allocator = Move(allocatorCreateResult.GetValue());

			Result<U8*> bufferAllocateResult = allocator.Allocate(256 * 1024, 16);
			AR_EXPECT_SUCCESS(bufferAllocateResult);

			return Result<void>::Success();
		}

		Result<void> AllocationWithInvalidLengthFails() {
			Result<HeapAllocator> allocatorCreateResult = HeapAllocator::Create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocatorCreateResult);

			HeapAllocator allocator = Move(allocatorCreateResult.GetValue());

			Result<U8*> bufferAllocateResult = allocator.Allocate(0, 16);
			AR_EXPECT_ERROR(bufferAllocateResult, ErrorCode::INVALID_ARGUMENT);

			return Result<void>::Success();
		}

		Result<void> AllocationWithInvalidAlignmentFails() {
			Result<HeapAllocator> allocatorCreateResult = HeapAllocator::Create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocatorCreateResult);

			HeapAllocator allocator = Move(allocatorCreateResult.GetValue());

			Result<U8*> bufferAllocateResult = allocator.Allocate(256 * 1024, 7);
			AR_EXPECT_ERROR(bufferAllocateResult, ErrorCode::INVALID_ARGUMENT);

			return Result<void>::Success();
		}

		Result<void> AllocationWithFullAllocatorFails() {
			Result<HeapAllocator> allocatorCreateResult = HeapAllocator::Create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocatorCreateResult);

			HeapAllocator allocator = Move(allocatorCreateResult.GetValue());

			Result<U8*> firstBufferAllocateResult = allocator.Allocate(256 * 1024, 16);
			AR_EXPECT_SUCCESS(firstBufferAllocateResult);
			
			Result<U8*> secondBufferAllocateResult = allocator.Allocate(512 * 1024, 16);
			AR_EXPECT_SUCCESS(secondBufferAllocateResult);

			Result<U8*> thirdBufferAllocateResult = allocator.Allocate(512 * 1024, 16);
			AR_EXPECT_ERROR(thirdBufferAllocateResult, ErrorCode::OUT_OF_MEMORY);

			return Result<void>::Success();
		}

		Result<void> NormalDeallocationSucceeds() {
			Result<HeapAllocator> allocatorCreateResult = HeapAllocator::Create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocatorCreateResult);

			HeapAllocator allocator = Move(allocatorCreateResult.GetValue());

			Result<U8*> bufferAllocateResult = allocator.Allocate(256 * 1024, 16);
			AR_EXPECT_SUCCESS(bufferAllocateResult);

			Result<void> bufferDeallocateResult = allocator.Deallocate(bufferAllocateResult.GetValue());
			AR_EXPECT_SUCCESS(bufferDeallocateResult);

			return Result<void>::Success();
		}

		Result<void> DeallocationWithInvalidPointerFails() {
			Result<HeapAllocator> allocatorCreateResult = HeapAllocator::Create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocatorCreateResult);

			HeapAllocator allocator = Move(allocatorCreateResult.GetValue());

			Result<U8*> bufferAllocateResult = allocator.Allocate(256 * 1024, 16);
			AR_EXPECT_SUCCESS(bufferAllocateResult);

			Result<void> bufferDeallocateResult = allocator.Deallocate(nullptr);
			AR_EXPECT_ERROR(bufferDeallocateResult, ErrorCode::INVALID_ARGUMENT);

			return Result<void>::Success();
		}

	}

}
