#include <Arcane/Tests/System/Memory/VirtualMemoryAllocation.hpp>
#include <Arcane/Tests/System/Memory/MemoryUtils.hpp>
#include <Arcane/Tests/System/Memory/LinearAllocator.hpp>
#include <Arcane/Tests/System/Memory/PoolAllocator.hpp>
#include <Arcane/Tests/System/Memory/StackAllocator.hpp>
#include <Arcane/Tests/System/Memory/HeapAllocator.hpp>
#include <Arcane/Tests/System/Memory/UniquePtr.hpp>
#include <Arcane/Tests/System/Memory/SharedPtr.hpp>

#include <Arcane/Tests/System/File/File.hpp>
#include <Arcane/Tests/Data/Buffer.hpp>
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

	// Memory System Tests
	failedTestCount += Arcane::Tests::RunVirtualMemoryAllocationTests();
	failedTestCount += Arcane::Tests::RunMemoryUtilTests();
	failedTestCount += Arcane::Tests::RunLinearAllocatorTests();
	failedTestCount += Arcane::Tests::RunPoolAllocatorTests();
	failedTestCount += Arcane::Tests::RunStackAllocatorTests();
	failedTestCount += Arcane::Tests::RunHeapAllocatorTests();
	failedTestCount += Arcane::Tests::RunUniquePtrTests();
	failedTestCount += Arcane::Tests::RunSharedPtrTests();

	failedTestCount += Arcane::Tests::RunBufferTests();

	failedTestCount += Arcane::Tests::RunFileTests();


	return (failedTestCount > 0) ? 1 : 0;
}
