#include "./linear_allocator.hpp"

#include <arcane/system/allocator.hpp>

namespace arcane::tests {

	i32 run_linear_allocator_tests() {
		using namespace linear_allocator_tests;

		TestGroup linear_allocator_tests{ "Linear Allocator" };

		linear_allocator_tests.begin();
		AR_RUN_TEST(linear_allocator_tests, normal_creation_succeeds);
		AR_RUN_TEST(linear_allocator_tests, creation_with_invalid_length_fails);
		AR_RUN_TEST(linear_allocator_tests, normal_allocation_succeeds);
		AR_RUN_TEST(linear_allocator_tests, normal_allocation_with_alignment_succeeds);
		AR_RUN_TEST(linear_allocator_tests, allocation_with_invalid_length_fails);
		AR_RUN_TEST(linear_allocator_tests, allocation_with_invalid_alignment_fails);
		AR_RUN_TEST(linear_allocator_tests, allocation_with_full_allocator_fails);
		AR_RUN_TEST(linear_allocator_tests, allocator_reset_succeeds);
		linear_allocator_tests.end();

		return linear_allocator_tests.failed_test_count;
	}

	namespace linear_allocator_tests {

		Result<void> normal_creation_succeeds() {
			Result<LinearAllocator> allocator_create_result = LinearAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			return Result<void>::success();
		}

		Result<void> creation_with_invalid_length_fails() {
			Result<LinearAllocator> allocator_create_result = LinearAllocator::create(0);
			AR_EXPECT_ERROR(allocator_create_result, ErrorCode::INVALID_ARGUMENT);

			return Result<void>::success();
		}

		Result<void> normal_allocation_succeeds() {
			Result<LinearAllocator> allocator_create_result = LinearAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			LinearAllocator allocator = move(allocator_create_result.value());
			
			for (u64 i = 0; i < 3; i++) {
				Result<u8*> buffer_allocate_result = allocator.allocate(256, 1);
				AR_EXPECT_SUCCESS(buffer_allocate_result);
			}

			return Result<void>::success();
		}

		Result<void> normal_allocation_with_alignment_succeeds() {
			Result<LinearAllocator> allocator_create_result = LinearAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			LinearAllocator allocator = move(allocator_create_result.value());
			
			for (u64 i = 0; i < 3; i++) {
				Result<u8*> buffer_allocate_result = allocator.allocate(256, 8);
				AR_EXPECT_SUCCESS(buffer_allocate_result);

				AR_ASSERT(reinterpret_cast<u64>(buffer_allocate_result.value())% 8 == 0, ErrorCode::UNEXPECTED_VALUE);
			}

			return Result<void>::success();
		}

		Result<void> allocation_with_invalid_length_fails() {
			Result<LinearAllocator> allocator_create_result = LinearAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			LinearAllocator allocator = move(allocator_create_result.value());

			Result<u8*> buffer_allocate_result = allocator.allocate(0, 8);
			AR_EXPECT_ERROR(buffer_allocate_result, ErrorCode::INVALID_ARGUMENT);

			return Result<void>::success();
		}

		Result<void> allocation_with_invalid_alignment_fails() {
			Result<LinearAllocator> allocator_create_result = LinearAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			LinearAllocator allocator = move(allocator_create_result.value());

			Result<u8*> buffer_allocate_result = allocator.allocate(256, 7);
			AR_EXPECT_ERROR(buffer_allocate_result, ErrorCode::INVALID_ARGUMENT);

			return Result<void>::success();
		}

		Result<void> allocation_with_invalid_allocator_fails() {
			LinearAllocator allocator{};

			Result<u8*> buffer_allocate_result = allocator.allocate(256, 1);
			AR_EXPECT_ERROR(buffer_allocate_result, ErrorCode::INVALID_OBJECT);

			return Result<void>::success();	
		}

		Result<void> allocation_with_full_allocator_fails() {
			Result<LinearAllocator> allocator_create_result = LinearAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			LinearAllocator allocator = move(allocator_create_result.value());

			Result<u8*> fillResult = allocator.allocate(900 * 1024, 1);
			AR_EXPECT_SUCCESS(fillResult);

			Result<u8*> buffer_allocate_result = allocator.allocate(200 * 1024, 1);
			AR_EXPECT_ERROR(buffer_allocate_result, ErrorCode::OUT_OF_MEMORY);

			return Result<void>::success();
		}

		Result<void> allocator_reset_succeeds() {
			Result<LinearAllocator> allocator_create_result = LinearAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			LinearAllocator allocator = move(allocator_create_result.value());

			Result<u8*> firstAllocationResult = allocator.allocate(256, 16); 
			AR_EXPECT_SUCCESS(firstAllocationResult);

			allocator.reset();
			AR_ASSERT(allocator.allocated_bytes() == 0, ErrorCode::UNEXPECTED_VALUE);

			Result<u8*> secondAllocationResult = allocator.allocate(256, 16);
			AR_EXPECT_SUCCESS(secondAllocationResult);
			AR_ASSERT(firstAllocationResult.value() == secondAllocationResult.value(), ErrorCode::UNEXPECTED_VALUE);

			return Result<void>::success();
		}

	}

}
