#include "./shared_ptr.hpp"

#include <arcane/data/smart_pointer.hpp>
#include <arcane/system/allocator.hpp>

namespace arcane::tests {

	i32 run_shared_ptr_tests() {
		using namespace shared_ptr_tests;
		TestGroup shared_ptr_tests{ "Shared Pointer" };

		shared_ptr_tests.begin();
		AR_RUN_TEST(shared_ptr_tests, normal_creation_succeeds);
		AR_RUN_TEST(shared_ptr_tests, creation_with_invalid_allocator_fails);
		AR_RUN_TEST(shared_ptr_tests, move_constructor_works);
		AR_RUN_TEST(shared_ptr_tests, move_assignment_works);
		AR_RUN_TEST(shared_ptr_tests, move_assignment_to_self_works);
		AR_RUN_TEST(shared_ptr_tests, move_assignment_works);
		AR_RUN_TEST(shared_ptr_tests, normal_release_works);
		shared_ptr_tests.end();

		return shared_ptr_tests.failed_test_count;
	}

	namespace shared_ptr_tests {

		struct Player {
			i32 X, Y, Z;
		};

		Result<void> normal_creation_succeeds() {
			Result<HeapAllocator> allocator_create_result = HeapAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			HeapAllocator allocator = move(allocator_create_result.value());

			Result<SharedPtr<Player>> player_create_result = SharedPtr<Player>::create(allocator, -100, 64, 100);
			AR_EXPECT_SUCCESS(player_create_result);

			SharedPtr<Player>& player = player_create_result.value();

			AR_ASSERT(player.reference().X == -100, ErrorCode::UNEXPECTED_VALUE);
			AR_ASSERT(player.reference().Y == 64, ErrorCode::UNEXPECTED_VALUE);
			AR_ASSERT(player.reference().Z == 100, ErrorCode::UNEXPECTED_VALUE);

			return Result<void>::success();
		}

		Result<void> creation_with_invalid_allocator_fails() {
			HeapAllocator allocator{};

			Result<SharedPtr<Player>> player_create_result = SharedPtr<Player>::create(allocator, -100, 64, 100);
			AR_EXPECT_ERROR(player_create_result, ErrorCode::INVALID_ARGUMENT);

			return Result<void>::success();
		}

		Result<void> share_succeeds() {
			Result<HeapAllocator> allocator_create_result = HeapAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			HeapAllocator allocator = move(allocator_create_result.value());

			Result<SharedPtr<Player>> player_create_result = SharedPtr<Player>::create(allocator, -100, 64, 100);
			AR_EXPECT_SUCCESS(player_create_result);

			SharedPtr<Player>& player_a = player_create_result.value();
			SharedPtr<Player> player_b{ player_a.share() };
			AR_ASSERT(player_b.is_valid(), ErrorCode::UNEXPECTED_VALUE);

			AR_ASSERT(player_a.reference().X == player_b.reference().X, ErrorCode::UNEXPECTED_VALUE);
			AR_ASSERT(player_a.reference().Y == player_b.reference().Y, ErrorCode::UNEXPECTED_VALUE);
			AR_ASSERT(player_a.reference().Z == player_b.reference().Z, ErrorCode::UNEXPECTED_VALUE);
			AR_ASSERT(player_b.reference_count() == 2, ErrorCode::UNEXPECTED_VALUE);

			return Result<void>::success();
		}

		Result<void> move_constructor_works() {
			Result<HeapAllocator> allocator_create_result = HeapAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			HeapAllocator allocator = move(allocator_create_result.value());

			Result<SharedPtr<Player>> player_create_result = SharedPtr<Player>::create(allocator, -100, 64, 100);
			AR_EXPECT_SUCCESS(player_create_result);

			SharedPtr<Player>& player_a = player_create_result.value();

			SharedPtr<Player> player_b{ move(player_a) };

			AR_ASSERT(player_b.reference().X == -100, ErrorCode::UNEXPECTED_VALUE);
			AR_ASSERT(player_b.reference().Y == 64, ErrorCode::UNEXPECTED_VALUE);
			AR_ASSERT(player_b.reference().Z == 100, ErrorCode::UNEXPECTED_VALUE);
			AR_ASSERT(!player_a.is_valid(), ErrorCode::UNEXPECTED_VALUE);

			return Result<void>::success();
		}

		Result<void> move_assignment_works() {
			Result<HeapAllocator> allocator_create_result = HeapAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			HeapAllocator allocator = move(allocator_create_result.value());

			Result<SharedPtr<Player>> player_create_result = SharedPtr<Player>::create(allocator, -100, 64, 100);
			AR_EXPECT_SUCCESS(player_create_result);

			SharedPtr<Player>& player_a = player_create_result.value();

			SharedPtr<Player> player_b{};
			player_b = move(player_a);

			AR_ASSERT(player_b.reference().X == -100, ErrorCode::UNEXPECTED_VALUE);
			AR_ASSERT(player_b.reference().Y == 64, ErrorCode::UNEXPECTED_VALUE);
			AR_ASSERT(player_b.reference().Z == 100, ErrorCode::UNEXPECTED_VALUE);
			AR_ASSERT(!player_a.is_valid(), ErrorCode::UNEXPECTED_VALUE);

			return Result<void>::success();
		}

		Result<void> move_assignment_to_self_works() {
			Result<HeapAllocator> allocator_create_result = HeapAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			HeapAllocator allocator = move(allocator_create_result.value());

			Result<SharedPtr<Player>> player_create_result = SharedPtr<Player>::create(allocator, -100, 64, 100);
			AR_EXPECT_SUCCESS(player_create_result);

			SharedPtr<Player>& player_a = player_create_result.value();
			player_a = move(player_a);

			AR_ASSERT(player_a.reference_count() == 1, ErrorCode::UNEXPECTED_VALUE);

			return Result<void>::success();
		}

		Result<void> normal_release_works() {
			Result<HeapAllocator> allocator_create_result = HeapAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			HeapAllocator allocator = move(allocator_create_result.value());

			Result<SharedPtr<Player>> player_create_result = SharedPtr<Player>::create(allocator, -100, 64, 100);
			AR_EXPECT_SUCCESS(player_create_result);

			SharedPtr<Player>& player_a = player_create_result.value();

			const u64 allocated_bytes_before = allocator.allocated_bytes(); 

			Result<void> release_result = player_a.release();
			AR_EXPECT_SUCCESS(release_result);

			const u64 allocated_bytes_after = allocator.allocated_bytes();

			AR_ASSERT(allocated_bytes_after < allocated_bytes_before, ErrorCode::UNEXPECTED_VALUE);
			AR_ASSERT(!player_a.is_valid(), ErrorCode::UNEXPECTED_VALUE);

			return Result<void>::success();
		}

	}

}
