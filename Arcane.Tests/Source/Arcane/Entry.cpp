#include <Arcane/Tests/VirtualMemoryAllocation.hpp>
#include <Arcane/Test.hpp>

#include <csignal>
#include <signal.h>

int main(void) {
	signal(SIGILL, Arcane::SignalHandler);
	signal(SIGTRAP, Arcane::SignalHandler);
	signal(SIGBUS, Arcane::SignalHandler);
	signal(SIGSEGV, Arcane::SignalHandler);
	signal(SIGSTKFLT, Arcane::SignalHandler);
	signal(SIGSYS, Arcane::SignalHandler);

	Arcane::Tests::RunVirtualMemoryAllocationTests();

	return 0;
}
