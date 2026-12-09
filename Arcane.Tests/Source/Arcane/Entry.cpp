#include <Arcane/Tests/VirtualMemoryAllocation.hpp>
#include <Arcane/Tests/LinearAllocator.hpp>
#include <Arcane/Tests/PoolAllocator.hpp>
#include <Arcane/Tests/StackAllocator.hpp>
#include <Arcane/Tests/HeapAllocator.hpp>
#include <Arcane/Tests/MemoryUtils.hpp>
#include <Arcane/Test.hpp>

#include <csignal>
#include <signal.h>

namespace Arcane::Tests {

	void SetupSignalHandlers() {
		signal(SIGILL, Arcane::SignalHandler);
		signal(SIGTRAP, Arcane::SignalHandler);
		signal(SIGBUS, Arcane::SignalHandler);
		signal(SIGSEGV, Arcane::SignalHandler);
		signal(SIGSTKFLT, Arcane::SignalHandler);
		signal(SIGSYS, Arcane::SignalHandler);
	}

}


int main(void) {
	Arcane::Tests::SetupSignalHandlers();

	Arcane::I32 failedTestCount = 0;
	failedTestCount += Arcane::Tests::RunVirtualMemoryAllocationTests();
	failedTestCount += Arcane::Tests::RunLinearAllocatorTests();
	failedTestCount += Arcane::Tests::RunPoolAllocatorTests();
	failedTestCount += Arcane::Tests::RunStackAllocatorTests();
	failedTestCount += Arcane::Tests::RunHeapAllocatorTests();
	failedTestCount += Arcane::Tests::RunMemoryUtilTests();

	return (failedTestCount > 0) ? 1 : 0;
}
