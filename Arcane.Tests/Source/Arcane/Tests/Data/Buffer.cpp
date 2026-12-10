#include "./Buffer.hpp"
#include "Arcane/Core/Result.hpp"
#include "Arcane/System/Memory.hpp"

#include <Arcane/Data/Buffer.hpp>

namespace Arcane::Tests {

	I32 RunBufferTests() {
		using namespace BufferTests;
		TestGroup bufferTests{ "Buffer" };

		bufferTests.Begin();
		AR_RUN_TEST(bufferTests, NormalCreationSucceeds);
		AR_RUN_TEST(bufferTests, CreationWithInvalidAllocatorFails);
		AR_RUN_TEST(bufferTests, CreationWithInvalidLengthFails);
		AR_RUN_TEST(bufferTests, CreationWithInvalidAlignmentFails);
		AR_RUN_TEST(bufferTests, CreationWithFullAllocatorFails);
		AR_RUN_TEST(bufferTests, NormalDeallocationSucceeds);
		bufferTests.End();

		return bufferTests.FailedTests;
	}

	namespace BufferTests {

		Result<void> NormalCreationSucceeds() {
			Result<HeapAllocator> allocatorCreateResult = HeapAllocator::Create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocatorCreateResult);

			HeapAllocator allocator = Move(allocatorCreateResult.GetValue());

			Result<Buffer<U32>> bufferCreateResult = Buffer<U32>::Allocate(allocator, 256);
			AR_EXPECT_SUCCESS(bufferCreateResult);

			return Result<void>::Success();
		}
		
		Result<void> CreationWithInvalidAllocatorFails() {
			HeapAllocator allocator{};

			Result<Buffer<U32>> bufferCreateResult = Buffer<U32>::Allocate(allocator, 256);
			AR_EXPECT_ERROR(bufferCreateResult, ErrorCode::INVALID_ARGUMENT);

			Buffer<U32> buffer = Move(bufferCreateResult.GetValue());
			AR_ASSERT(!buffer.IsValid(), ErrorCode::UNEXPECTED_VALUE, "Buffer is still valid.");

			return Result<void>::Success();
		}
		
		Result<void> CreationWithInvalidLengthFails() {
			Result<HeapAllocator> allocatorCreateResult = HeapAllocator::Create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocatorCreateResult);

			HeapAllocator allocator = Move(allocatorCreateResult.GetValue());

			Result<Buffer<U32>> bufferCreateResult = Buffer<U32>::Allocate(allocator, 0);
			AR_EXPECT_ERROR(bufferCreateResult, ErrorCode::INVALID_ARGUMENT);

			Buffer<U32> buffer = Move(bufferCreateResult.GetValue());
			AR_ASSERT(!buffer.IsValid(), ErrorCode::UNEXPECTED_VALUE, "Buffer is still valid.");

			return Result<void>::Success();
		}
		
		Result<void> CreationWithInvalidAlignmentFails() {
			Result<HeapAllocator> allocatorCreateResult = HeapAllocator::Create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocatorCreateResult);

			HeapAllocator allocator = Move(allocatorCreateResult.GetValue());

			Result<Buffer<U32>> bufferCreateResult = Buffer<U32>::Allocate(allocator, 256, 3);
			AR_EXPECT_ERROR(bufferCreateResult, ErrorCode::INVALID_ARGUMENT);

			Buffer<U32> buffer = Move(bufferCreateResult.GetValue());
			AR_ASSERT(!buffer.IsValid(), ErrorCode::UNEXPECTED_VALUE, "Buffer is still valid.");

			return Result<void>::Success();
		}

		Result<void> CreationWithFullAllocatorFails() {
			Result<HeapAllocator> allocatorCreateResult = HeapAllocator::Create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocatorCreateResult);

			HeapAllocator allocator = Move(allocatorCreateResult.GetValue());

			Result<U8*> fillResult = allocator.Allocate(512 * 1024, 16);
			AR_EXPECT_SUCCESS(fillResult);


			Result<Buffer<U32>> bufferCreateResult = Buffer<U32>::Allocate(allocator, 512 * 1024, 16);
			AR_EXPECT_ERROR(bufferCreateResult, ErrorCode::OUT_OF_MEMORY);

			Buffer<U32> buffer = Move(bufferCreateResult.GetValue());
			AR_ASSERT(!buffer.IsValid(), ErrorCode::UNEXPECTED_VALUE, "Buffer is still valid.");

			return Result<void>::Success();
		}
		
		Result<void> NormalDeallocationSucceeds() {
			Result<HeapAllocator> allocatorCreateResult = HeapAllocator::Create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocatorCreateResult);

			HeapAllocator allocator = Move(allocatorCreateResult.GetValue());

			Result<Buffer<U32>> bufferCreateResult = Buffer<U32>::Allocate(allocator, 256);
			AR_EXPECT_SUCCESS(bufferCreateResult);

			Buffer<U32> buffer = Move(bufferCreateResult.GetValue());
			AR_EXPECT_SUCCESS(buffer.Deallocate());

			AR_ASSERT(!buffer.IsValid(), ErrorCode::UNEXPECTED_VALUE, "Buffer is still valid.");

			return Result<void>::Success();
		}
		
	};

}
