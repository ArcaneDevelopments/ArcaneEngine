#include "./unique_ptr.hpp"

#include <arcane/data/smart_pointer.hpp>
#include <arcane/system/allocator.hpp>

namespace arcane::tests {

	i32 run_unique_ptr_tests() {
		using namespace unique_ptr_tests;
		TestGroup unique_ptr_tests{ "Unique Pointer" };

		unique_ptr_tests.begin();
		AR_RUN_TEST(unique_ptr_tests, normal_creation_works);
		AR_RUN_TEST(unique_ptr_tests, creation_with_invalid_allocator_fails);
		AR_RUN_TEST(unique_ptr_tests, move_constructor_works);
		AR_RUN_TEST(unique_ptr_tests, move_assignment_works);
		AR_RUN_TEST(unique_ptr_tests, move_assignment_to_self_works);
		AR_RUN_TEST(unique_ptr_tests, normal_release_works);
		unique_ptr_tests.end();

		return unique_ptr_tests.failed_test_count;
	}

	namespace unique_ptr_tests {

		struct Player {
			Player(i32 x, i32 y, i32 z)
				: x(x), y(y), z(z) { }

			i32 x, y, z;
		};

		Result<void> normal_creation_works() {
			Result<HeapAllocator> allocator_create_result = HeapAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			HeapAllocator allocator = move(allocator_create_result.value());

			Result<UniquePtr<Player>> player_create_result = UniquePtr<Player>::create(allocator, -100, 64, 100);
			AR_EXPECT_SUCCESS(player_create_result);

			UniquePtr<Player> player = move(player_create_result.value());
			AR_ASSERT(player->x == -100, ErrorCode::UNEXPECTED_VALUE);
			AR_ASSERT(player->y == 64, ErrorCode::UNEXPECTED_VALUE);
			AR_ASSERT(player->z == 100, ErrorCode::UNEXPECTED_VALUE);

			return Result<void>::success();
		}

		Result<void> creation_with_invalid_allocator_fails() {
			HeapAllocator allocator{};

			Result<UniquePtr<Player>> player_create_result = UniquePtr<Player>::create(allocator, -100, 64, 100);
			AR_EXPECT_ERROR(player_create_result, ErrorCode::INVALID_ARGUMENT);

			return Result<void>::success();
		}

		Result<void> move_constructor_works() {
			Result<HeapAllocator> allocator_create_result = HeapAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			HeapAllocator allocator = move(allocator_create_result.value());

			Result<UniquePtr<Player>> player_create_result = UniquePtr<Player>::create(allocator, -100, 64, 100);
			AR_EXPECT_SUCCESS(player_create_result);

			UniquePtr<Player>& a = player_create_result.value();
			Player* player_a = a.pointer();

			UniquePtr<Player> b{ move(a) };
			Player* player_b = b.pointer();

			AR_ASSERT(player_a == player_b, ErrorCode::UNEXPECTED_VALUE);
			AR_ASSERT(a.is_valid() == false, ErrorCode::UNEXPECTED_VALUE);
			AR_ASSERT(b.is_valid() == true, ErrorCode::UNEXPECTED_VALUE);

			return Result<void>::success();
		}

		Result<void> move_assignment_works() {
			Result<HeapAllocator> allocator_create_result = HeapAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			HeapAllocator allocator = move(allocator_create_result.value());

			Result<UniquePtr<Player>> player_create_result = UniquePtr<Player>::create(allocator, -100, 64, 100);
			AR_EXPECT_SUCCESS(player_create_result);

			UniquePtr<Player>& a = player_create_result.value();
			Player* player_a = a.pointer();

			UniquePtr<Player> b{};

			b = move(a);
			Player* player_b = b.pointer();

			AR_ASSERT(player_a == player_b, ErrorCode::UNEXPECTED_VALUE);
			AR_ASSERT(a.is_valid() == false, ErrorCode::UNEXPECTED_VALUE);
			AR_ASSERT(b.is_valid() == true, ErrorCode::UNEXPECTED_VALUE);

			return Result<void>::success();
		}

		Result<void> move_assignment_to_self_works() {
			Result<HeapAllocator> allocator_create_result = HeapAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			HeapAllocator allocator = move(allocator_create_result.value());

			Result<UniquePtr<Player>> player_create_result = UniquePtr<Player>::create(allocator, -100, 64, 100);
			AR_EXPECT_SUCCESS(player_create_result);

			UniquePtr<Player> player_a = move(player_create_result.value());
			player_a = move(player_a);

			AR_ASSERT(player_a->x == -100, ErrorCode::UNEXPECTED_VALUE);
			AR_ASSERT(player_a->y == 64, ErrorCode::UNEXPECTED_VALUE);
			AR_ASSERT(player_a->z == 100, ErrorCode::UNEXPECTED_VALUE);

			return Result<void>::success();
		}

		Result<void> normal_release_works() {
			Result<HeapAllocator> allocator_create_result = HeapAllocator::create(1024 * 1024);
			AR_EXPECT_SUCCESS(allocator_create_result);

			HeapAllocator allocator = move(allocator_create_result.value());

			Result<UniquePtr<Player>> player_create_result = UniquePtr<Player>::create(allocator, -100, 64, 100);
			AR_EXPECT_SUCCESS(player_create_result);

			UniquePtr<Player> player = move(player_create_result.value());
			AR_ASSERT(player.is_valid(), ErrorCode::UNEXPECTED_VALUE);
			
			const u64 allocatedBytesBefore = allocator.allocated_bytes();
			player.release();
			const u64 allocatedBytesAfter = allocator.allocated_bytes();

			AR_ASSERT(!player.is_valid(), ErrorCode::UNEXPECTED_VALUE);
			AR_ASSERT(allocatedBytesAfter < allocatedBytesBefore, ErrorCode::UNEXPECTED_VALUE);

			return Result<void>::success();
		}

	}

}
