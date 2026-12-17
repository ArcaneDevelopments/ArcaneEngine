#include <arcane/tests/system/memory/virtual_memory_allocation.hpp>
#include <arcane/tests/system/memory/memory_utils.hpp>
#include <arcane/tests/system/memory/linear_allocator.hpp>
#include <arcane/tests/system/memory/pool_allocator.hpp>
#include <arcane/tests/system/memory/stack_allocator.hpp>
#include <arcane/tests/system/memory/heap_allocator.hpp>
#include <arcane/tests/system/memory/unique_ptr.hpp>
#include <arcane/tests/system/memory/shared_ptr.hpp>

#include <arcane/tests/system/file/file.hpp>
#include <arcane/tests/data/buffer.hpp>
#include <arcane/test.hpp>

#include <signal.h>

namespace arcane::tests {

	void setup_signal_handlers() {
		signal(SIGILL, arcane::signal_handler);
		signal(SIGTRAP, arcane::signal_handler);
		signal(SIGBUS, arcane::signal_handler);
		signal(SIGSEGV, arcane::signal_handler);
		signal(SIGSTKFLT, arcane::signal_handler);
		signal(SIGSYS, arcane::signal_handler);
	}

}


int main(void) {
	arcane::tests::setup_signal_handlers();

	arcane::i32 failed_test_count = 0;

	// Memory system tests
	failed_test_count += arcane::tests::run_virtual_memory_allocation_tests();
	failed_test_count += arcane::tests::run_memory_utils_tests();
	failed_test_count += arcane::tests::run_linear_allocator_tests();
	failed_test_count += arcane::tests::run_pool_allocator_tests();
	failed_test_count += arcane::tests::run_stack_allocator_tests();
	failed_test_count += arcane::tests::run_heap_allocator_tests();
	failed_test_count += arcane::tests::run_unique_ptr_tests();
	failed_test_count += arcane::tests::run_shared_ptr_tests();

	// Data tests
	failed_test_count += arcane::tests::run_buffer_tests();

	// File tests
	failed_test_count += arcane::tests::run_file_tests();

	return (failed_test_count > 0) ? 1 : 0;
}
