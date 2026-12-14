#include "./virtual_memory_allocation.hpp"

#include <arcane/system/memory.hpp>

namespace arcane::tests {

	constexpr static u64 PAGE_COUNT = 4;

	i32 run_virtual_memory_allocation_tests() {
		using namespace virtual_memory_allocation_tests;

		TestGroup virtual_memory_allocation_tests{ "Virtual Memory Allocation" };

		virtual_memory_allocation_tests.begin();
		AR_RUN_TEST(virtual_memory_allocation_tests, virtual_allocation_and_deallocation_succeeds);
		AR_RUN_TEST(virtual_memory_allocation_tests, allocation_with_invalid_length_fails);
		AR_RUN_TEST(virtual_memory_allocation_tests, allocation_with_invalid_access_fails);
		AR_RUN_TEST(virtual_memory_allocation_tests, deallocation_with_invalid_pointer_fails);
		AR_RUN_TEST(virtual_memory_allocation_tests, deallocation_with_invalid_length_fails);
		virtual_memory_allocation_tests.end();

		return virtual_memory_allocation_tests.failed_test_count;
	}

	namespace virtual_memory_allocation_tests {

		Result<void> virtual_allocation_and_deallocation_succeeds() {
			const u64 page_size = ::arcane::page_size();
			AR_ASSERT(page_size != 0, ErrorCode::UNEXPECTED_VALUE);

			Result<u8*> allocate_result = allocate_virtual(PAGE_COUNT * page_size, MEMORY_ACCESS_READ | MEMORY_ACCESS_WRITE); 	
			AR_EXPECT_SUCCESS(allocate_result);

			Result<void> deallocate_result = deallocate_virtual(allocate_result.value(), PAGE_COUNT * page_size);	
			AR_EXPECT_SUCCESS(deallocate_result);

			return Result<void>::success();
		}

		Result<void> allocation_with_invalid_length_fails() {
			Result<u8*> allocate_result = allocate_virtual(0, MEMORY_ACCESS_READ | MEMORY_ACCESS_WRITE);
			AR_EXPECT_ERROR(allocate_result, ErrorCode::INVALID_ARGUMENT);

			return Result<void>::success();
		}

		Result<void> allocation_with_invalid_access_fails() {
			const u64 page_size = ::arcane::page_size();
			AR_ASSERT(page_size != 0, ErrorCode::UNEXPECTED_VALUE)

			Result<u8*> allocate_result = allocate_virtual(PAGE_COUNT * page_size, 0);
			AR_EXPECT_ERROR(allocate_result, ErrorCode::INVALID_ARGUMENT);

			return Result<void>::success();
		}

		Result<void> deallocation_with_invalid_pointer_fails() {
			const u64 page_size = ::arcane::page_size();
			AR_ASSERT(page_size != 0, ErrorCode::UNEXPECTED_VALUE)

			Result<void> deallocate_result = deallocate_virtual(nullptr, PAGE_COUNT * page_size);
			AR_EXPECT_ERROR(deallocate_result, ErrorCode::INVALID_ARGUMENT);

			return Result<void>::success();
		}

		Result<void> deallocation_with_invalid_length_fails() {
			const u64 page_size = ::arcane::page_size();
			AR_ASSERT(page_size != 0, ErrorCode::UNEXPECTED_VALUE)

			Result<u8*> allocate_result = allocate_virtual(PAGE_COUNT * page_size, MEMORY_ACCESS_READ | MEMORY_ACCESS_WRITE); 	
			AR_EXPECT_SUCCESS(allocate_result);

			Result<void> deallocate_result = deallocate_virtual(allocate_result.value(), 0);
			AR_EXPECT_ERROR(deallocate_result, ErrorCode::INVALID_ARGUMENT);

			return Result<void>::success();
		}

	}

}
