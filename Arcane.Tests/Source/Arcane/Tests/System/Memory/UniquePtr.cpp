#include "./UniquePtr.hpp"

#include <Arcane/System/Memory.hpp>

namespace Arcane::Tests {

	I32 RunUniquePtrTests() {
		using namespace UniquePtrTests;
		TestGroup uniquePtrTests{ "Unique Ptr" };

		uniquePtrTests.Begin();
		AR_RUN_TEST(uniquePtrTests, NormalCreationWorks);
		AR_RUN_TEST(uniquePtrTests, CreationWithInvalidAllocatorFails);
		AR_RUN_TEST(uniquePtrTests, MoveConstructorWorks);
		AR_RUN_TEST(uniquePtrTests, MoveAssignmentWorks);
		AR_RUN_TEST(uniquePtrTests, NormalReleaseWorks);
		uniquePtrTests.End();

		return uniquePtrTests.FailedTests;
	}

	namespace UniquePtrTests {

		struct Player {
			Player(I32 x, I32 y, I32 z)
				: X(x), Y(y), Z(z) { }

			I32 X, Y, Z;
		};

		Result<void> NormalCreationWorks() {
			Result<HeapAllocator> heapAllocatorCreateResult = HeapAllocator::Create(1024 * 1024);
			AR_EXPECT_SUCCESS(heapAllocatorCreateResult);

			HeapAllocator allocator = Move(heapAllocatorCreateResult.GetValue());

			Result<UniquePtr<Player>> uniquePtrCreateResult = UniquePtr<Player>::Create(allocator, -100, 64, 100);
			AR_EXPECT_SUCCESS(uniquePtrCreateResult);

			UniquePtr<Player> player = Move(uniquePtrCreateResult.GetValue());
			AR_ASSERT(player.GetReference().X == -100, ErrorCode::UNEXPECTED_RESULT, "Player X is not -100.");
			AR_ASSERT(player.GetReference().Y == 64, ErrorCode::UNEXPECTED_RESULT, "Player Y is not 64.");
			AR_ASSERT(player.GetReference().Z == 100, ErrorCode::UNEXPECTED_RESULT, "Player Z is not 100.");

			return Result<void>::Success();
		}

		Result<void> CreationWithInvalidAllocatorFails() {
			HeapAllocator allocator{};

			Result<UniquePtr<Player>> uniquePtrCreateResult = UniquePtr<Player>::Create(allocator, -100, 64, 100);
			AR_EXPECT_ERROR(uniquePtrCreateResult, ErrorCode::INVALID_ARGUMENT);

			return Result<void>::Success();
		}

		Result<void> MoveConstructorWorks() {
			Result<HeapAllocator> heapAllocatorCreateResult = HeapAllocator::Create(1024 * 1024);
			AR_EXPECT_SUCCESS(heapAllocatorCreateResult);

			HeapAllocator allocator = Move(heapAllocatorCreateResult.GetValue());

			Result<UniquePtr<Player>> uniquePtrCreateResult = UniquePtr<Player>::Create(allocator, -100, 64, 100);
			AR_EXPECT_SUCCESS(uniquePtrCreateResult);

			UniquePtr<Player>& a = uniquePtrCreateResult.GetValue();
			Player* pointerA = a.GetPointer();

			UniquePtr<Player> b{ Move(a) };
			Player* pointerB = b.GetPointer();

			AR_ASSERT(pointerA == pointerB, ErrorCode::UNEXPECTED_RESULT, "Pointer A is not the same as pointer B.");
			AR_ASSERT(a.IsValid() == false, ErrorCode::UNEXPECTED_RESULT, "Pointer A is still valid.");
			AR_ASSERT(b.IsValid() == true, ErrorCode::UNEXPECTED_RESULT, "Pointer B is not valid.");

			return Result<void>::Success();
		}

		Result<void> MoveAssignmentWorks() {
			Result<HeapAllocator> heapAllocatorCreateResult = HeapAllocator::Create(1024 * 1024);
			AR_EXPECT_SUCCESS(heapAllocatorCreateResult);

			HeapAllocator allocator = Move(heapAllocatorCreateResult.GetValue());

			Result<UniquePtr<Player>> uniquePtrCreateResult = UniquePtr<Player>::Create(allocator, -100, 64, 100);
			AR_EXPECT_SUCCESS(uniquePtrCreateResult);

			UniquePtr<Player>& a = uniquePtrCreateResult.GetValue();
			Player* pointerA = a.GetPointer();

			UniquePtr<Player> b{};

			b = Move(a);
			Player* pointerB = b.GetPointer();

			AR_ASSERT(pointerA == pointerB, ErrorCode::UNEXPECTED_RESULT, "Pointer A is not the same as pointer B.");
			AR_ASSERT(a.IsValid() == false, ErrorCode::UNEXPECTED_RESULT, "Pointer A is still valid.");
			AR_ASSERT(b.IsValid() == true, ErrorCode::UNEXPECTED_RESULT, "Pointer B is not valid.");

			return Result<void>::Success();
		}

		Result<void> NormalReleaseWorks() {
			Result<HeapAllocator> heapAllocatorCreateResult = HeapAllocator::Create(1024 * 1024);
			AR_EXPECT_SUCCESS(heapAllocatorCreateResult);

			HeapAllocator allocator = Move(heapAllocatorCreateResult.GetValue());

			Result<UniquePtr<Player>> uniquePtrCreateResult = UniquePtr<Player>::Create(allocator, -100, 64, 100);
			AR_EXPECT_SUCCESS(uniquePtrCreateResult);

			UniquePtr<Player> player = Move(uniquePtrCreateResult.GetValue());
			AR_ASSERT(player.IsValid(), ErrorCode::UNEXPECTED_RESULT, "Player is not valid.");
			
			const U64 allocatedBytesBefore = allocator.GetAllocatedBytes();
			player.Release();
			const U64 allocatedBytesAfter = allocator.GetAllocatedBytes();

			AR_ASSERT(!player.IsValid(), ErrorCode::UNEXPECTED_RESULT, "Player is still valid.");
			AR_ASSERT(allocatedBytesAfter < allocatedBytesBefore, ErrorCode::UNEXPECTED_RESULT, "Allocated bytes did not change.");

			return Result<void>::Success();
		}

	}

}
