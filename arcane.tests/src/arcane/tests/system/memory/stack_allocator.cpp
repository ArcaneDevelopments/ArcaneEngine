#include "./stack_allocator.hpp"
#include "arcane/test.hpp"

#include <arcane/system/allocator.hpp>

namespace arcane::tests {

	i32 run_stack_allocator_tests() {
		using namespace stack_allocator_tests;
		TestGroup stack_allocator_tests{ "Stack Allocator" };

		stack_allocator_tests.begin();
		AR_RUN_TEST(stack_allocator_tests, normal_creation_succeeds);
		AR_RUN_TEST(stack_allocator_tests, creation_with_invalid_length_fails);
		AR_RUN_TEST(stack_allocator_tests, normal_allocation_succeeds);
		AR_RUN_TEST(stack_allocator_tests, allocation_with_invalid_length_fails);
		AR_RUN_TEST(stack_allocator_tests, allocation_with_invalid_alignment_fails);
		AR_RUN_TEST(stack_allocator_tests, allocation_with_full_allocator_fails);
		AR_RUN_TEST(stack_allocator_tests, roll_back_to_marker_succeeds);
		AR_RUN_TEST(stack_allocator_tests, roll_back_to_invalid_marker_fails);
		AR_RUN_TEST(stack_allocator_tests, roll_back_with_invalid_allocator_fails);
		stack_allocator_tests.end();

		return stack_allocator_tests.failed_test_count;
	}

	namespace stack_allocator_tests {

		Result<void> normal_creation_succeeds() {
			Result<StackAllocator> allocator_create_result = StackAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			return Result<void>::success();
		}

		Result<void> creation_with_invalid_length_fails() {
			Result<StackAllocator> allocator_create_result = StackAllocator::create(0);
			AR_EXPECT_ERROR(allocator_create_result, ErrorCode::INVALID_ARGUMENT);

			return Result<void>::success();
		}

		Result<void> normal_allocation_succeeds() {
			Result<StackAllocator> allocator_create_result = StackAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			StackAllocator allocator = move(allocator_create_result.value());

			Result<u8*> buffer_allocate_result = allocator.allocate(256 * 1024, 16);
			AR_EXPECT_SUCCESS(buffer_allocate_result);

			return Result<void>::success();
		}

		Result<void> allocation_with_invalid_length_fails() {
			Result<StackAllocator> allocator_create_result = StackAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			StackAllocator allocator = move(allocator_create_result.value());

			Result<u8*> buffer_allocate_result = allocator.allocate(0, 16);
			AR_EXPECT_ERROR(buffer_allocate_result, ErrorCode::INVALID_ARGUMENT);

			return Result<void>::success();

		}

		Result<void> allocation_with_invalid_alignment_fails() {
			Result<StackAllocator> allocator_create_result = StackAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			StackAllocator allocator = move(allocator_create_result.value());

			Result<u8*> buffer_allocate_result = allocator.allocate(256 * 1024, 7);
			AR_EXPECT_ERROR(buffer_allocate_result, ErrorCode::INVALID_ARGUMENT);

			return Result<void>::success();
		}

		Result<void> allocation_with_full_allocator_fails() {
			Result<StackAllocator> allocator_create_result = StackAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			StackAllocator allocator = move(allocator_create_result.value());

			Result<u8*> buffer_allocate_result = allocator.allocate(768 * 1024, 16);
			AR_EXPECT_SUCCESS(buffer_allocate_result);

			Result<u8*> second_buffer_allocate_result = allocator.allocate(512 * 1024, 16);
			AR_EXPECT_ERROR(second_buffer_allocate_result, ErrorCode::OUT_OF_MEMORY);

			return Result<void>::success();
		}

		Result<void> roll_back_to_marker_succeeds() {
			Result<StackAllocator> allocator_create_result = StackAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			StackAllocator allocator = move(allocator_create_result.value());

			Result<u8*> buffer_allocate_result = allocator.allocate(256 * 1024, 16);
			AR_EXPECT_SUCCESS(buffer_allocate_result);
			
			const StackAllocator::Marker marker = allocator.marker();

			Result<u8*> second_buffer_allocate_result = allocator.allocate(256 * 1024, 16);
			AR_EXPECT_SUCCESS(second_buffer_allocate_result);

			Result<void> roll_back_result = allocator.roll_back(marker);
			AR_EXPECT_SUCCESS(roll_back_result);

			return Result<void>::success();
		}

		Result<void> roll_back_to_invalid_marker_fails() {
			Result<StackAllocator> allocator_create_result = StackAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			StackAllocator allocator = move(allocator_create_result.value());

			Result<u8*> buffer_allocate_result = allocator.allocate(256 * 1024, 16);
			AR_EXPECT_SUCCESS(buffer_allocate_result);
			
			const StackAllocator::Marker _ = allocator.marker();

			Result<u8*> second_buffer_allocate_result = allocator.allocate(256 * 1024, 16);
			AR_EXPECT_SUCCESS(second_buffer_allocate_result);

			Result<void> roll_back_result = allocator.roll_back(nullptr);
			AR_EXPECT_ERROR(roll_back_result, ErrorCode::INVALID_ARGUMENT);

			return Result<void>::success();
		}

		Result<void> roll_back_with_invalid_allocator_fails() {
			StackAllocator allocator{};

			Result<void> roll_back_result = allocator.roll_back(nullptr);
			AR_EXPECT_ERROR(roll_back_result, ErrorCode::INVALID_OBJECT);

			return Result<void>::success();
		}

	}

}
