#include "./SharedPtr.hpp"

#include <Arcane/System/Memory.hpp>
#include <cstdio>

namespace Arcane::Tests {

	I32 RunSharedPtrTests() {
		using namespace SharedPtrTests;
		TestGroup sharedPtrTests{ "Shared Ptr" };

		sharedPtrTests.Begin();
		AR_RUN_TEST(sharedPtrTests, NormalCreationSucceeds);
		AR_RUN_TEST(sharedPtrTests, CreationWithInvalidAllocatorFails);
		AR_RUN_TEST(sharedPtrTests, CopyConstructorWorks);
		AR_RUN_TEST(sharedPtrTests, CopyAssignmentWorks);
		AR_RUN_TEST(sharedPtrTests, MoveConstructorWorks);
		AR_RUN_TEST(sharedPtrTests, MoveAssignmentWorks);
		AR_RUN_TEST(sharedPtrTests, NormalReleaseWorks);
		sharedPtrTests.End();

		return sharedPtrTests.FailedTests;
	}

	namespace SharedPtrTests {

		struct Player {
			I32 X, Y, Z;
		};

		Result<void> NormalCreationSucceeds() {
			Result<HeapAllocator> allocatorCreateResult = HeapAllocator::Create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocatorCreateResult);

			HeapAllocator allocator = Move(allocatorCreateResult.GetValue());

			Result<SharedPtr<Player>> playerCreateResult = SharedPtr<Player>::Create(allocator, -100, 64, 100);
			AR_EXPECT_SUCCESS(playerCreateResult);

			SharedPtr<Player>& player = playerCreateResult.GetValue();

			AR_ASSERT(player.GetReference().X == -100, ErrorCode::UNEXPECTED_RESULT, "Player X is not -100.");
			AR_ASSERT(player.GetReference().Y == 64, ErrorCode::UNEXPECTED_RESULT, "Player Y is not 64.");
			AR_ASSERT(player.GetReference().Z == 100, ErrorCode::UNEXPECTED_RESULT, "Player Z is not 100.");

			return Result<void>::Success();
		}

		Result<void> CreationWithInvalidAllocatorFails() {
			HeapAllocator allocator{};

			Result<SharedPtr<Player>> playerCreateResult = SharedPtr<Player>::Create(allocator, -100, 64, 100);
			AR_EXPECT_ERROR(playerCreateResult, ErrorCode::INVALID_ARGUMENT);

			return Result<void>::Success();
		}

		Result<void> CopyConstructorWorks() {
			Result<HeapAllocator> allocatorCreateResult = HeapAllocator::Create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocatorCreateResult);

			HeapAllocator allocator = Move(allocatorCreateResult.GetValue());

			Result<SharedPtr<Player>> playerCreateResult = SharedPtr<Player>::Create(allocator, -100, 64, 100);
			AR_EXPECT_SUCCESS(playerCreateResult);

			SharedPtr<Player>& playerA = playerCreateResult.GetValue();
			SharedPtr<Player> playerB{ playerA };

			AR_ASSERT(playerA.GetReference().X == playerB.GetReference().X, ErrorCode::UNEXPECTED_RESULT, "Player A X is not the same as player B X.");
			AR_ASSERT(playerA.GetReference().Y == playerB.GetReference().Y, ErrorCode::UNEXPECTED_RESULT, "Player A Y is not the same as player B Y.");
			AR_ASSERT(playerA.GetReference().Z == playerB.GetReference().Z, ErrorCode::UNEXPECTED_RESULT, "Player A Z is not the same as player B Z.");
			AR_ASSERT(playerB.GetReferenceCount() == 2, ErrorCode::UNEXPECTED_RESULT, "Player reference count is not correct.");

			return Result<void>::Success();
		}

		Result<void> CopyAssignmentWorks() {
			Result<HeapAllocator> allocatorCreateResult = HeapAllocator::Create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocatorCreateResult);

			HeapAllocator allocator = Move(allocatorCreateResult.GetValue());

			Result<SharedPtr<Player>> playerCreateResult = SharedPtr<Player>::Create(allocator, -100, 64, 100);
			AR_EXPECT_SUCCESS(playerCreateResult);

			SharedPtr<Player>& playerA = playerCreateResult.GetValue();
			SharedPtr<Player> playerB{};
			playerB = playerA;

			AR_ASSERT(playerA.GetReference().X == playerB.GetReference().X, ErrorCode::UNEXPECTED_RESULT, "Player A X is not the same as player B X.");
			AR_ASSERT(playerA.GetReference().Y == playerB.GetReference().Y, ErrorCode::UNEXPECTED_RESULT, "Player A Y is not the same as player B Y.");
			AR_ASSERT(playerA.GetReference().Z == playerB.GetReference().Z, ErrorCode::UNEXPECTED_RESULT, "Player A Z is not the same as player B Z.");
			AR_ASSERT(playerB.GetReferenceCount() == 2, ErrorCode::UNEXPECTED_RESULT, "Player reference count is not correct.");

			return Result<void>::Success();
		}

		Result<void> MoveConstructorWorks() {
			Result<HeapAllocator> allocatorCreateResult = HeapAllocator::Create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocatorCreateResult);

			HeapAllocator allocator = Move(allocatorCreateResult.GetValue());

			Result<SharedPtr<Player>> playerCreateResult = SharedPtr<Player>::Create(allocator, -100, 64, 100);
			AR_EXPECT_SUCCESS(playerCreateResult);

			SharedPtr<Player>& playerA = playerCreateResult.GetValue();

			SharedPtr<Player> playerB{ Move(playerA) };

			AR_ASSERT(playerB.GetReference().X == -100, ErrorCode::UNEXPECTED_RESULT, "Player X is not -100.");
			AR_ASSERT(playerB.GetReference().Y == 64, ErrorCode::UNEXPECTED_RESULT, "Player Y is not 64.");
			AR_ASSERT(playerB.GetReference().Z == 100, ErrorCode::UNEXPECTED_RESULT, "Player Z is not 100.");
			AR_ASSERT(!playerA.IsValid(), ErrorCode::UNEXPECTED_RESULT, "Player A is still valid.");

			return Result<void>::Success();
		}

		Result<void> MoveAssignmentWorks() {
			Result<HeapAllocator> allocatorCreateResult = HeapAllocator::Create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocatorCreateResult);

			HeapAllocator allocator = Move(allocatorCreateResult.GetValue());

			Result<SharedPtr<Player>> playerCreateResult = SharedPtr<Player>::Create(allocator, -100, 64, 100);
			AR_EXPECT_SUCCESS(playerCreateResult);

			SharedPtr<Player>& playerA = playerCreateResult.GetValue();

			SharedPtr<Player> playerB{};
			playerB = Move(playerA);

			AR_ASSERT(playerB.GetReference().X == -100, ErrorCode::UNEXPECTED_RESULT, "Player X is not -100.");
			AR_ASSERT(playerB.GetReference().Y == 64, ErrorCode::UNEXPECTED_RESULT, "Player Y is not 64.");
			AR_ASSERT(playerB.GetReference().Z == 100, ErrorCode::UNEXPECTED_RESULT, "Player Z is not 100.");
			AR_ASSERT(!playerA.IsValid(), ErrorCode::UNEXPECTED_RESULT, "Player A is still valid.");

			return Result<void>::Success();
		}

		Result<void> NormalReleaseWorks() {
			Result<HeapAllocator> allocatorCreateResult = HeapAllocator::Create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocatorCreateResult);

			HeapAllocator allocator = Move(allocatorCreateResult.GetValue());

			Result<SharedPtr<Player>> playerCreateResult = SharedPtr<Player>::Create(allocator, -100, 64, 100);
			AR_EXPECT_SUCCESS(playerCreateResult);

			SharedPtr<Player>& playerA = playerCreateResult.GetValue();

			const U64 allocatedBytesBefore = allocator.GetAllocatedBytes(); 
			Result<void> releaseResult = playerA.Release();
			AR_EXPECT_SUCCESS(releaseResult);
			const U64 allocatedBytesAfter = allocator.GetAllocatedBytes();

			AR_ASSERT(allocatedBytesAfter < allocatedBytesBefore, ErrorCode::UNEXPECTED_RESULT, "Allocated bytes after is not less than allocated bytes before.");
			AR_ASSERT(!playerA.IsValid(), ErrorCode::UNEXPECTED_RESULT, "Player A is still valid.");

			return Result<void>::Success();
		}

	}

}
