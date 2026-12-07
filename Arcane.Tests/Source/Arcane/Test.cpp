#include "./Test.hpp"

#include <csetjmp>
#include <signal.h>

#include <cstdio>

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
		std::printf("TEST GROUP: %s\n", Name);
	}

	void TestGroup::End() {
		std::printf("TEST GROUP RESULTS: %u/%u tests passed.\n", PassedTests, TestCount);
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
			Result<void> result = mFunction();

			if (result.IsError()) {
				std::fprintf(stderr, "* TEST \033[31mFAILED\033[0m: %s.\n\t%s\n", mName, result.GetErrorDescription());
				mGroup->FailedTests += 1;
				return false;
			}

			mGroup->PassedTests += 1;
			std::fprintf(stdout, "* TEST \033[32mPASSED\033[0m: %s.\n", mName);

			return true;
		} else {
			mGroup->FailedTests += 1;
			switch (faultCode) {
				case SIGILL: { std::fprintf(stderr, "* TEST \033[31mFAILED\033[0m: %s -> SIGNAL: ILLEGAL INSTRUCTION!\n", mName); } break;
				case SIGTRAP: { std::fprintf(stderr, "* TEST \033[31mFAILED\033[0m:  %s -> SIGNAL: BREAKPOINT!\n", mName); } break;
				case SIGBUS: { std::fprintf(stderr, "* TEST \033[31mFAILED\033[0m:  %s -> SIGNAL: BUS ERROR!\n", mName); } break;
				case SIGSEGV: { std::fprintf(stderr, "* TEST \033[31mFAILED\033[0m:  %s -> SIGNAL: SEGMENTATION FAULT!\n", mName); } break;
				case SIGSTKFLT: { std::fprintf(stderr, "* TEST \033[31mFAILED\033[0m:  %s -> SIGNAL: STACK FAULT!\n", mName); } break;
				case SIGSYS: { std::fprintf(stderr, "* TEST \033[31mFAILED\033[0m:  %s -> SIGNAL: BAD SYSTEM CALL!\n", mName); } break;
				default: { std::fprintf(stderr, "* TEST \033[31mFAILED\033[0m:  %s -> UNKOWN SIGNAL: %d!\n", mName, faultCode); } break;
			}
			return false;
		}
	}

}
