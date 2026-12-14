#include "./buffer.hpp"
#include <arcane/system/allocator.hpp>

#include <arcane/data/buffer.hpp>

namespace arcane::tests {

	i32 run_buffer_tests() {
		using namespace buffer_tests;
		TestGroup buffer_tests{ "Buffer" };

		buffer_tests.begin();
		AR_RUN_TEST(buffer_tests, normal_creation_succeeds);
		AR_RUN_TEST(buffer_tests, creation_with_invalid_allocator_fails);
		AR_RUN_TEST(buffer_tests, creation_with_invalid_length_fails);
		AR_RUN_TEST(buffer_tests, creation_with_invalid_alignment_fails);
		AR_RUN_TEST(buffer_tests, creation_with_full_allocator_fails);
		AR_RUN_TEST(buffer_tests, normal_deallocation_succeeds);
		buffer_tests.end();

		return buffer_tests.failed_test_count;
	}

	namespace buffer_tests {

		Result<void> normal_creation_succeeds() {
			Result<HeapAllocator> allocator_create_result = HeapAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			HeapAllocator allocator = move(allocator_create_result.value());

			Result<Buffer<u32>> buffer_create_result = Buffer<u32>::allocate(allocator, 256);
			AR_EXPECT_SUCCESS(buffer_create_result);

			return Result<void>::success();
		}
		
		Result<void> creation_with_invalid_allocator_fails() {
			HeapAllocator allocator{};

			Result<Buffer<u32>> buffer_create_result = Buffer<u32>::allocate(allocator, 256);
			AR_EXPECT_ERROR(buffer_create_result, ErrorCode::INVALID_ARGUMENT);

			Buffer<u32> buffer = move(buffer_create_result.value());
			AR_ASSERT(!buffer.is_valid(), ErrorCode::UNEXPECTED_VALUE);

			return Result<void>::success();
		}
		
		Result<void> creation_with_invalid_length_fails() {
			Result<HeapAllocator> allocator_create_result = HeapAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			HeapAllocator allocator = move(allocator_create_result.value());

			Result<Buffer<u32>> buffer_create_result = Buffer<u32>::allocate(allocator, 0);
			AR_EXPECT_ERROR(buffer_create_result, ErrorCode::INVALID_ARGUMENT);

			Buffer<u32> buffer = move(buffer_create_result.value());
			AR_ASSERT(!buffer.is_valid(), ErrorCode::UNEXPECTED_VALUE);

			return Result<void>::success();
		}
		
		Result<void> creation_with_invalid_alignment_fails() {
			Result<HeapAllocator> allocator_create_result = HeapAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			HeapAllocator allocator = move(allocator_create_result.value());

			Result<Buffer<u32>> buffer_create_result = Buffer<u32>::allocate(allocator, 256, 3);
			AR_EXPECT_ERROR(buffer_create_result, ErrorCode::INVALID_ARGUMENT);

			Buffer<u32> buffer = move(buffer_create_result.value());
			AR_ASSERT(!buffer.is_valid(), ErrorCode::UNEXPECTED_VALUE);

			return Result<void>::success();
		}

		Result<void> creation_with_full_allocator_fails() {
			Result<HeapAllocator> allocator_create_result = HeapAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			HeapAllocator allocator = move(allocator_create_result.value());

			Result<u8*> fill_result = allocator.allocate(512 * 1024, 16);
			AR_EXPECT_SUCCESS(fill_result);


			Result<Buffer<u32>> buffer_create_result = Buffer<u32>::allocate(allocator, 512 * 1024, 16);
			AR_EXPECT_ERROR(buffer_create_result, ErrorCode::OUT_OF_MEMORY);

			Buffer<u32> buffer = move(buffer_create_result.value());
			AR_ASSERT(!buffer.is_valid(), ErrorCode::UNEXPECTED_VALUE);

			return Result<void>::success();
		}
		
		Result<void> normal_deallocation_succeeds() {
			Result<HeapAllocator> allocator_create_result = HeapAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			HeapAllocator allocator = move(allocator_create_result.value());

			Result<Buffer<u32>> buffer_create_result = Buffer<u32>::allocate(allocator, 256);
			AR_EXPECT_SUCCESS(buffer_create_result);

			Buffer<u32> buffer = move(buffer_create_result.value());
			AR_EXPECT_SUCCESS(buffer.deallocate());

			AR_ASSERT(!buffer.is_valid(), ErrorCode::UNEXPECTED_VALUE);

			return Result<void>::success();
		}
		
	};

}
