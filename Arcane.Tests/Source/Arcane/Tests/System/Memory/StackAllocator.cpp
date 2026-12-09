#include "./StackAllocator.hpp"

#include <Arcane/System/Memory.hpp>

namespace Arcane::Tests {

	I32 RunStackAllocatorTests() {
		using namespace StackAllocatorTests;
		TestGroup stackAllocatorTests{ "Stack Allocator" };

		stackAllocatorTests.Begin();
		AR_RUN_TEST(stackAllocatorTests, NormalCreationSucceeds);
		AR_RUN_TEST(stackAllocatorTests, CreationWithInvalidLengthFails);
		AR_RUN_TEST(stackAllocatorTests, NormalAllocationSucceeds);
		AR_RUN_TEST(stackAllocatorTests, AllocationWithInvalidLengthFails);
		AR_RUN_TEST(stackAllocatorTests, AllocationWithInvalidAlignmentFails);
		AR_RUN_TEST(stackAllocatorTests, AllocationWithInvalidAllocatorFails);
		stackAllocatorTests.End();

		return stackAllocatorTests.FailedTests;
	}

	namespace StackAllocatorTests {

		Result<void> NormalCreationSucceeds() {
			Result<StackAllocator> allocatorCreateResult = StackAllocator::Create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocatorCreateResult);

			return Result<void>::Success();
		}

		Result<void> CreationWithInvalidLengthFails() {
			Result<StackAllocator> allocatorCreateResult = StackAllocator::Create(0);
			AR_EXPECT_ERROR(allocatorCreateResult, ErrorCode::INVALID_ARGUMENT);

			return Result<void>::Success();
		}

		Result<void> NormalAllocationSucceeds() {
			Result<StackAllocator> allocatorCreateResult = StackAllocator::Create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocatorCreateResult);

			StackAllocator allocator = Move(allocatorCreateResult.GetValue());

			Result<U8*> bufferAllocateResult = allocator.Allocate(256 * 1024, 16);
			AR_EXPECT_SUCCESS(bufferAllocateResult);

			return Result<void>::Success();
		}

		Result<void> AllocationWithInvalidLengthFails() {
			Result<StackAllocator> allocatorCreateResult = StackAllocator::Create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocatorCreateResult);

			StackAllocator allocator = Move(allocatorCreateResult.GetValue());

			Result<U8*> bufferAllocateResult = allocator.Allocate(0, 16);
			AR_EXPECT_ERROR(bufferAllocateResult, ErrorCode::INVALID_ARGUMENT);

			return Result<void>::Success();

		}

		Result<void> AllocationWithInvalidAlignmentFails() {
			Result<StackAllocator> allocatorCreateResult = StackAllocator::Create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocatorCreateResult);

			StackAllocator allocator = Move(allocatorCreateResult.GetValue());

			Result<U8*> bufferAllocateResult = allocator.Allocate(256 * 1024, 7);
			AR_EXPECT_ERROR(bufferAllocateResult, ErrorCode::INVALID_ARGUMENT);

			return Result<void>::Success();
		}

		Result<void> AllocationWithInvalidAllocatorFails() {
			StackAllocator allocator{};

			Result<U8*> bufferAllocateResult = allocator.Allocate(256 * 1024, 7);
			AR_EXPECT_ERROR(bufferAllocateResult, ErrorCode::INVALID_OBJECT);

			return Result<void>::Success();
		}

		Result<void> RollBackToMarkerSucceeds() {
			Result<StackAllocator> allocatorCreateResult = StackAllocator::Create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocatorCreateResult);

			StackAllocator allocator = Move(allocatorCreateResult.GetValue());

			Result<U8*> bufferAllocateResult = allocator.Allocate(256 * 1024, 16);
			AR_EXPECT_SUCCESS(bufferAllocateResult);
			
			const StackAllocator::Marker marker = allocator.GetMarker();

			Result<U8*> secondBufferAllocateResult = allocator.Allocate(256 * 1024, 16);
			AR_EXPECT_SUCCESS(secondBufferAllocateResult);

			Result<void> rollBackResult = allocator.RollBack(marker);
			AR_EXPECT_ERROR(rollBackResult, ErrorCode::INVALID_ARGUMENT);

			return Result<void>::Success();
		}

		Result<void> RollBackToInvalidMarkerFails() {
			Result<StackAllocator> allocatorCreateResult = StackAllocator::Create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocatorCreateResult);

			StackAllocator allocator = Move(allocatorCreateResult.GetValue());

			Result<U8*> bufferAllocateResult = allocator.Allocate(256 * 1024, 16);
			AR_EXPECT_SUCCESS(bufferAllocateResult);
			
			const StackAllocator::Marker _ = allocator.GetMarker();

			Result<U8*> secondBufferAllocateResult = allocator.Allocate(256 * 1024, 16);
			AR_EXPECT_SUCCESS(secondBufferAllocateResult);

			Result<void> rollBackResult = allocator.RollBack(nullptr);
			AR_EXPECT_ERROR(rollBackResult, ErrorCode::INVALID_ARGUMENT);

			return Result<void>::Success();
		}

		Result<void> RollBackWithInvalidAllocatorFails() {
			StackAllocator allocator{};

			Result<void> rollBackResult = allocator.RollBack(nullptr);
			AR_EXPECT_ERROR(rollBackResult, ErrorCode::INVALID_OBJECT);

			return Result<void>::Success();
		}

	}

}
