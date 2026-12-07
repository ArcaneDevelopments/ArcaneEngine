#include <Arcane/Tests/VirtualMemoryAllocation.hpp>

#include <csignal>
#include <signal.h>
#include <cstdlib>
#include <cstdio>

void HandleSignals(int signal) {
	static_cast<void>(signal);
	std::fprintf(stderr, "!! SEGFAULT !!\n");
	std::exit(1);
}

int main(void) {
	Arcane::TestResults results{};
	signal(SIGSEGV, HandleSignals);
	signal(SIGBUS, HandleSignals);

	Arcane::Tests::RunVirtualMemoryAllocationTests(results);

	std::printf("Results: %u/%u tests succeeded.\n", results.SucceededTests, results.TestCount);
	return 0;
}
