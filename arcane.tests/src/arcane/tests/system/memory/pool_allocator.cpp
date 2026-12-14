#include "./pool_allocator.hpp"
#include "arcane/core/result.hpp"
#include "arcane/test.hpp"

#include <arcane/system/allocator.hpp>

namespace arcane::tests {

	i32 run_pool_allocator_tests() {
		using namespace pool_allocator_tests;
		TestGroup pool_allocator_tests{ "Pool Allocator" };

		pool_allocator_tests.begin();
		AR_RUN_TEST(pool_allocator_tests, normal_creation_succeeds);
		AR_RUN_TEST(pool_allocator_tests, creation_with_invalid_length_fails);
		AR_RUN_TEST(pool_allocator_tests, normal_allocation_succeeds);
		AR_RUN_TEST(pool_allocator_tests, allocation_with_invalid_length_fails);
		AR_RUN_TEST(pool_allocator_tests, allocation_with_invalid_alignment_fails);
		AR_RUN_TEST(pool_allocator_tests, allocation_with_full_allocator_fails);
		AR_RUN_TEST(pool_allocator_tests, normal_deallocation_succeeds);
		AR_RUN_TEST(pool_allocator_tests, deallocation_with_invalid_pointer_fails);
		AR_RUN_TEST(pool_allocator_tests, blocks_are_reused);
		pool_allocator_tests.end();

		return pool_allocator_tests.failed_test_count;
	}

	namespace pool_allocator_tests {

		struct Vector {
			f32 x, y;
		};

		Result<void> normal_creation_succeeds() {
			Result<PoolAllocator> allocator_create_result = PoolAllocator::create(64, sizeof(u64), alignof(u64));
			AR_EXPECT_SUCCESS(allocator_create_result);

			return Result<void>::success();
		}

		Result<void> creation_with_invalid_length_fails() {
			Result<PoolAllocator> allocator_create_result = PoolAllocator::create(64, sizeof(u8), alignof(u8));
			AR_EXPECT_ERROR(allocator_create_result, ErrorCode::INVALID_ARGUMENT);

			return Result<void>::success();
		}

		Result<void> normal_allocation_succeeds() {
			Result<PoolAllocator> allocator_create_result = PoolAllocator::create(64, sizeof(Vector), alignof(Vector));
			AR_EXPECT_SUCCESS(allocator_create_result);

			PoolAllocator allocator = move(allocator_create_result.value());

			Vector* vectors[64];

			for (u64 i = 0; i < 64; i++) {
				Result<u8*> allocate_result = allocator.allocate();
				AR_EXPECT_SUCCESS(allocate_result);

				vectors[i] = reinterpret_cast<Vector*>(allocate_result.value());
				AR_ASSERT(reinterpret_cast<u64>(vectors[i]) % alignof(Vector) == 0, ErrorCode::UNEXPECTED_VALUE);
			}

			for (u64 i = 0; i < 63; i++) {
				Vector* current_vector = vectors[i];
				Vector* next_vector = vectors[i + 1];
				AR_ASSERT(next_vector == current_vector + 1, ErrorCode::UNEXPECTED_VALUE);
			}

			return Result<void>::success();
		}

		Result<void> allocation_with_invalid_length_fails() {
			Result<PoolAllocator> allocator_create_result = PoolAllocator::create(64, sizeof(Vector), alignof(Vector));
			AR_EXPECT_SUCCESS(allocator_create_result);

			PoolAllocator allocator = move(allocator_create_result.value());

			Result<u8*> allocate_result = allocator.allocate(0, alignof(Vector));
			AR_EXPECT_ERROR(allocate_result, ErrorCode::INVALID_ARGUMENT);

			return Result<void>::success();
		}

		Result<void> allocation_with_invalid_alignment_fails() {
			Result<PoolAllocator> allocator_create_result = PoolAllocator::create(64, sizeof(Vector), alignof(Vector));
			AR_EXPECT_SUCCESS(allocator_create_result);

			PoolAllocator allocator = move(allocator_create_result.value());

			Result<u8*> allocate_result = allocator.allocate(sizeof(Vector), 7);
			AR_EXPECT_ERROR(allocate_result, ErrorCode::INVALID_ARGUMENT);

			return Result<void>::success();
		}

		Result<void> allocation_with_full_allocator_fails() {
			Result<PoolAllocator> allocator_create_result = PoolAllocator::create(64, sizeof(Vector), alignof(Vector));
			AR_EXPECT_SUCCESS(allocator_create_result);

			PoolAllocator allocator = move(allocator_create_result.value());

			for (u64 i = 0; i < 64; i++) {
				AR_EXPECT_SUCCESS(allocator.allocate());
			}

			Result<u8*> out_of_memory_result = allocator.allocate();
			AR_EXPECT_ERROR(out_of_memory_result, ErrorCode::OUT_OF_MEMORY);

			return Result<void>::success();
		}

		Result<void> normal_deallocation_succeeds() {
			Result<PoolAllocator> allocator_create_result = PoolAllocator::create(64, sizeof(Vector), alignof(Vector));
			AR_EXPECT_SUCCESS(allocator_create_result);

			PoolAllocator allocator = move(allocator_create_result.value());

			Result<u8*> allocate_result = allocator.allocate();
			AR_EXPECT_SUCCESS(allocate_result);

			AR_EXPECT_SUCCESS(allocator.deallocate(allocate_result.value()));

			return Result<void>::success();
		}

		Result<void> deallocation_with_invalid_pointer_fails() {
			Result<PoolAllocator> allocator_create_result = PoolAllocator::create(64, sizeof(Vector), alignof(Vector));
			AR_EXPECT_SUCCESS(allocator_create_result);

			PoolAllocator allocator = move(allocator_create_result.value());

			for (u64 i = 0; i < 32; i++) {
				AR_EXPECT_SUCCESS(allocator.allocate());
			}

			Result<void> result = allocator.deallocate(reinterpret_cast<u8*>(0xFFFFFFFFFFFFFFFF));
			AR_EXPECT_ERROR(result, ErrorCode::INVALID_ARGUMENT);

			return Result<void>::success();
		}

		Result<void> blocks_are_reused() {
			Result<PoolAllocator> allocator_create_result = PoolAllocator::create(64, sizeof(Vector), alignof(Vector));
			AR_EXPECT_SUCCESS(allocator_create_result);

			PoolAllocator allocator = move(allocator_create_result.value());

			u8* reused_block = nullptr;

			for (u64 i = 0; i < 64; i++) {
				if (i == 11) {
					Result<u8*> allocationResult = allocator.allocate();
					AR_EXPECT_SUCCESS(allocationResult);

					reused_block = allocationResult.value();
				} else {
					AR_EXPECT_SUCCESS(allocator.allocate());
				}
			}

			allocator.deallocate(reused_block);
			Result<u8*> reused_allocation_result = allocator.allocate();
			AR_EXPECT_SUCCESS(reused_allocation_result);

			AR_ASSERT(reused_allocation_result.value() == reused_block, ErrorCode::UNEXPECTED_VALUE);

			return Result<void>::success();
		}

	}

}
