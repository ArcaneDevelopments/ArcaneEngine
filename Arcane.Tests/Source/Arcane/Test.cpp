#include "./Test.hpp"

#include <csetjmp>
#include <signal.h>
#include <chrono>

#include <cstdio>

#define OUTPUT_COLOR_YELLOW(str) "\033[33m" str "\033[0m"
#define OUTPUT_COLOR_GREEN(str) "\033[32m" str "\033[0m"
#define OUTPUT_COLOR_RED(str) "\033[31m" str "\033[0m"

namespace Arcane {

	std::jmp_buf RestorePoint; 

	void SignalHandler(int sig) {
		signal(sig, &SignalHandler);
		longjmp(RestorePoint, sig);
	}

	TestGroup::TestGroup(const C8* name) : TestCount(0), PassedTests(0), FailedTests(0) {
		U64 length = 0;
		for (; name[length] != 0; length++);

		if (length > MAX_TEST_GROUP_NAME_LENGTH) return;

		for (U64 i = 0; i < length; i++) Name[i] = name[i];
		Name[length] = 0;
	}

	void TestGroup::Begin() {
		std::printf("\n" OUTPUT_COLOR_YELLOW("TEST GROUP") ": %s\n", Name);
	}

	void TestGroup::End() {
		std::printf(OUTPUT_COLOR_YELLOW("TEST GROUP RESULTS") ": %u/%u tests passed.\n", PassedTests, TestCount);
	}

	Test::Test() { }

	Test::Test(TestGroup& group, const C8* name, const Function& function) {
		U64 length = 0;
		for (; name[length] != 0; length++);

		if (length > MAX_TEST_NAME_LENGTH) return; 

		for (U64 i = 0; i < length; i++) mName[i] = name[i];
		mName[length] = 0;

		mFunction = function;
		mGroup = &group;
		mGroup->TestCount += 1;
	}

	B8 Test::Run() {
		int faultCode = setjmp(RestorePoint);
		if (faultCode == 0) {
			std::chrono::time_point<std::chrono::high_resolution_clock> begin =
				std::chrono::high_resolution_clock::now();
			Result<void> result = mFunction();
			std::chrono::time_point<std::chrono::high_resolution_clock> end =
				std::chrono::high_resolution_clock::now();

			std::chrono::nanoseconds duration_ns = end - begin;
			F32 duration = static_cast<F32>(duration_ns.count()) / 1000000.0f;

			if (result.IsError()) {
				std::fprintf(stderr, "* TEST " OUTPUT_COLOR_RED("FAILED") ": %s (%.4fms)\n\t%s\n", mName, duration, result.GetErrorDescription());
				mGroup->FailedTests += 1;
				return false;
			}

			mGroup->PassedTests += 1;
			std::fprintf(stdout, "* TEST " OUTPUT_COLOR_GREEN("PASSED") ": %s (%.4fms)\n", mName, duration);

			return true;
		} else {
			mGroup->FailedTests += 1;
			switch (faultCode) {
				case SIGILL: { std::fprintf(stderr, "* TEST " OUTPUT_COLOR_RED("FAILED") ": %s -> SIGNAL: ILLEGAL INSTRUCTION!\n", mName); } break;
				case SIGTRAP: { std::fprintf(stderr, "* TEST " OUTPUT_COLOR_RED("FAILED") ":  %s -> SIGNAL: BREAKPOINT!\n", mName); } break;
				case SIGBUS: { std::fprintf(stderr, "* TEST " OUTPUT_COLOR_RED("FAILED") ":  %s -> SIGNAL: BUS ERROR!\n", mName); } break;
				case SIGSEGV: { std::fprintf(stderr, "* TEST " OUTPUT_COLOR_RED("FAILED") ":  %s -> SIGNAL: SEGMENTATION FAULT!\n", mName); } break;
				case SIGSTKFLT: { std::fprintf(stderr, "* TEST " OUTPUT_COLOR_RED("FAILED") ":  %s -> SIGNAL: STACK FAULT!\n", mName); } break;
				case SIGSYS: { std::fprintf(stderr, "* TEST " OUTPUT_COLOR_RED("FAILED") ":  %s -> SIGNAL: BAD SYSTEM CALL!\n", mName); } break;
				default: { std::fprintf(stderr, "* TEST " OUTPUT_COLOR_RED("FAILED") ":  %s -> UNKOWN SIGNAL: %d!\n", mName, faultCode); } break;
			}
			return false;
		}
	}

}
