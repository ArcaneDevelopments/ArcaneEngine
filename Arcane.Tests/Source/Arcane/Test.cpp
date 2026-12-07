#include "./Test.hpp"

#include <cstdio>

namespace Arcane {

	Test::Test() { }

	Test::Test(TestResults& results, const C8* name, const Function& function) {
		U64 length = 0;
		for (; name[length] != 0; length++);

		if (length > MAX_TEST_NAME_LENGTH) return; 

		for (U64 i = 0; i < length; i++) mName[i] = name[i];
		mName[length] = 0;

		mFunction = function;
		mResults = &results;
		mResults->TestCount += 1;
	}

	B8 Test::Run() {
		std::printf("* TEST %s:\n", mName);
		Result<void> result = mFunction();

		if (result.IsError()) {
			std::fprintf(stderr, "\t-> FAILED: %s\n", result.GetErrorDescription());
			mResults->FailedTests += 1;
			return false;
		}

		mResults->SucceededTests += 1;
		std::printf("\t-> SUCCEEDED.\n");

		return true;
	}

}
