#include "./PoolAllocator.hpp"

#include <Arcane/Test.hpp>
#include <Arcane/System/Memory.hpp>

#include <cstdio>

namespace Arcane::Tests {

	I32 RunPoolAllocatorTests() {
		using namespace PoolAllocatorTests;
		TestGroup poolAllocatorTests{ "Pool Allocator" };

		poolAllocatorTests.Begin();
		AR_RUN_TEST(poolAllocatorTests, CreationWithInvalidLengthFails);
		AR_RUN_TEST(poolAllocatorTests, NormalAllocationSucceeds);
		AR_RUN_TEST(poolAllocatorTests, OutOfMemoryFails);
		AR_RUN_TEST(poolAllocatorTests, BlocksAreReused);
		AR_RUN_TEST(poolAllocatorTests, DeallocationWithInvalidPointerFails);
		poolAllocatorTests.End();

		return poolAllocatorTests.FailedTests;
	}

	namespace PoolAllocatorTests {

		struct Vector {
			F32 x, y;
		};

		Result<void> CreationWithInvalidLengthFails() {
			Result<PoolAllocator> poolAllocatorCreateResult = PoolAllocator::Create(64, sizeof(U8), alignof(U8));
			AR_EXPECT_ERROR(poolAllocatorCreateResult, ErrorCode::INVALID_ARGUMENT);

			return Result<void>::Success();
		}

		Result<void> NormalAllocationSucceeds() {
			Result<PoolAllocator> poolAllocatorCreateResult = PoolAllocator::Create(64, sizeof(Vector), alignof(Vector));
			AR_EXPECT_SUCCESS(poolAllocatorCreateResult);

			PoolAllocator allocator = Move(poolAllocatorCreateResult.GetValue());

			Vector* vectors[64];

			for (U64 i = 0; i < 64; i++) {
				Result<void*> allocateResult = allocator.Allocate();
				AR_EXPECT_SUCCESS(allocateResult);

				vectors[i] = reinterpret_cast<Vector*>(allocateResult.GetValue());
			}

			for (U64 i = 0; i < 63; i++) {
				Vector* currentVector = vectors[i];
				Vector* nextVector = vectors[i + 1];
				AR_ASSERT(nextVector == currentVector + 1, ErrorCode::UNEXPECTED_RESULT, "Vectors are not correctly allocated.");
			}

			return Result<void>::Success();
		}

		Result<void> OutOfMemoryFails() {
			Result<PoolAllocator> poolAllocatorCreateResult = PoolAllocator::Create(64, sizeof(Vector), alignof(Vector));
			AR_EXPECT_SUCCESS(poolAllocatorCreateResult);

			PoolAllocator allocator = Move(poolAllocatorCreateResult.GetValue());

			for (U64 i = 0; i < 64; i++) {
				AR_EXPECT_SUCCESS(allocator.Allocate());
			}

			Result<void*> outOfMemoryResult = allocator.Allocate();
			AR_EXPECT_ERROR(outOfMemoryResult, ErrorCode::OUT_OF_MEMORY);

			return Result<void>::Success();
		}

		Result<void> BlocksAreReused() {
			Result<PoolAllocator> poolAllocatorCreateResult = PoolAllocator::Create(64, sizeof(Vector), alignof(Vector));
			AR_EXPECT_SUCCESS(poolAllocatorCreateResult);

			PoolAllocator allocator = Move(poolAllocatorCreateResult.GetValue());

			void* reusedBlock = nullptr;

			for (U64 i = 0; i < 64; i++) {
				if (i == 11) {
					Result<void*> allocationResult = allocator.Allocate();
					AR_EXPECT_SUCCESS(allocationResult);

					reusedBlock = allocationResult.GetValue();
				} else {
					AR_EXPECT_SUCCESS(allocator.Allocate());
				}
			}

			allocator.Deallocate(reusedBlock);
			Result<void*> reusedAllocationResult = allocator.Allocate();
			AR_EXPECT_SUCCESS(reusedAllocationResult);

			AR_ASSERT(reusedAllocationResult.GetValue() == reusedBlock, ErrorCode::UNEXPECTED_RESULT, "Newly allocated block is not the same as deallocated block.");

			return Result<void>::Success();
		}
		
		Result<void> DeallocationWithInvalidPointerFails() {
			Result<PoolAllocator> poolAllocatorCreateResult = PoolAllocator::Create(64, sizeof(Vector), alignof(Vector));
			AR_EXPECT_SUCCESS(poolAllocatorCreateResult);

			PoolAllocator allocator = Move(poolAllocatorCreateResult.GetValue());

			for (U64 i = 0; i < 32; i++) {
				AR_EXPECT_SUCCESS(allocator.Allocate());
			}

			const U64 allocatedBytesBefore = allocator.GetAllocatedBytes();
			allocator.Deallocate(reinterpret_cast<void*>(0xFFFFFFFFFFFFFFFF));
			const U64 allocatedBytesAfter = allocator.GetAllocatedBytes();

			AR_ASSERT(allocatedBytesAfter == allocatedBytesBefore, ErrorCode::UNEXPECTED_RESULT, "");

			return Result<void>::Success();
		}

	}

}
