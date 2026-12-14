#include "./heap_allocator.hpp"

#include <arcane/system/allocator.hpp>

namespace arcane::tests {

	i32 run_heap_allocator_tests() {
		using namespace heap_allocator_tests;
		TestGroup heap_allocator_tests{ "Heap Allocator" };

		heap_allocator_tests.begin();
		AR_RUN_TEST(heap_allocator_tests, normal_creation_succeeds);
		AR_RUN_TEST(heap_allocator_tests, creation_with_invalid_length_fails);
		AR_RUN_TEST(heap_allocator_tests, normal_allocation_succeeds);
		AR_RUN_TEST(heap_allocator_tests, allocation_with_invalid_length_fails);
		AR_RUN_TEST(heap_allocator_tests, allocation_with_invalid_alignment_fails);
		AR_RUN_TEST(heap_allocator_tests, allocation_with_full_allocator_fails);
		AR_RUN_TEST(heap_allocator_tests, normal_deallocation_succeeds);
		AR_RUN_TEST(heap_allocator_tests, deallocation_with_invalid_pointer_fails);
		heap_allocator_tests.end();

		return heap_allocator_tests.failed_test_count;
	}

	namespace heap_allocator_tests {

		Result<void> normal_creation_succeeds() {
			Result<HeapAllocator> allocator_create_result = HeapAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			return Result<void>::success();
		}

		Result<void> creation_with_invalid_length_fails() {
			Result<HeapAllocator> allocator_create_result = HeapAllocator::create(0);
			AR_EXPECT_ERROR(allocator_create_result, ErrorCode::INVALID_ARGUMENT);

			return Result<void>::success();
		}

		Result<void> normal_allocation_succeeds() {
			Result<HeapAllocator> allocator_create_result = HeapAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			HeapAllocator allocator = move(allocator_create_result.value());

			Result<u8*> buffer_allocate_result = allocator.allocate(256 * 1024, 16);
			AR_EXPECT_SUCCESS(buffer_allocate_result);

			AR_ASSERT(reinterpret_cast<u64>(buffer_allocate_result.value()) % 16 == 0, ErrorCode::UNEXPECTED_VALUE);

			return Result<void>::success();
		}

		Result<void> allocation_with_invalid_length_fails() {
			Result<HeapAllocator> allocator_create_result = HeapAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			HeapAllocator allocator = move(allocator_create_result.value());

			Result<u8*> buffer_allocate_result = allocator.allocate(0, 16);
			AR_EXPECT_ERROR(buffer_allocate_result, ErrorCode::INVALID_ARGUMENT);

			return Result<void>::success();
		}

		Result<void> allocation_with_invalid_alignment_fails() {
			Result<HeapAllocator> allocator_create_result = HeapAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			HeapAllocator allocator = move(allocator_create_result.value());

			Result<u8*> buffer_allocate_result = allocator.allocate(256 * 1024, 7);
			AR_EXPECT_ERROR(buffer_allocate_result, ErrorCode::INVALID_ARGUMENT);

			return Result<void>::success();
		}

		Result<void> allocation_with_full_allocator_fails() {
			Result<HeapAllocator> allocator_create_result = HeapAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			HeapAllocator allocator = move(allocator_create_result.value());

			Result<u8*> first_buffer_allocate_result = allocator.allocate(256 * 1024, 16);
			AR_EXPECT_SUCCESS(first_buffer_allocate_result);
			
			Result<u8*> second_buffer_allocate_result = allocator.allocate(512 * 1024, 16);
			AR_EXPECT_SUCCESS(second_buffer_allocate_result);

			Result<u8*> third_buffer_allocate_result = allocator.allocate(512 * 1024, 16);
			AR_EXPECT_ERROR(third_buffer_allocate_result, ErrorCode::OUT_OF_MEMORY);

			return Result<void>::success();
		}

		Result<void> normal_deallocation_succeeds() {
			Result<HeapAllocator> allocator_create_result = HeapAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			HeapAllocator allocator = move(allocator_create_result.value());

			Result<u8*> buffer_allocate_result = allocator.allocate(256 * 1024, 16);
			AR_EXPECT_SUCCESS(buffer_allocate_result);

			Result<void> buffer_deallocate_result = allocator.deallocate(buffer_allocate_result.value());
			AR_EXPECT_SUCCESS(buffer_deallocate_result);

			return Result<void>::success();
		}

		Result<void> deallocation_with_invalid_pointer_fails() {
			Result<HeapAllocator> allocator_create_result = HeapAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			HeapAllocator allocator = move(allocator_create_result.value());

			Result<u8*> buffer_allocate_result = allocator.allocate(256 * 1024, 16);
			AR_EXPECT_SUCCESS(buffer_allocate_result);

			Result<void> buffer_deallocate_result = allocator.deallocate(nullptr);
			AR_EXPECT_ERROR(buffer_deallocate_result, ErrorCode::INVALID_ARGUMENT);

			return Result<void>::success();
		}

	}

}
