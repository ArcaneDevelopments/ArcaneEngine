#ifndef ARCANE_TESTS_ENTRY_HPP_
#define ARCANE_TESTS_ENTRY_HPP_

#include <Arcane/Core/Platform.hpp>
#include <Arcane/Core/Result.hpp>

#define AR_RUN_TEST(results, func) (::Arcane::Test{ (results), #func, (func) }).Run();

namespace Arcane {

	struct TestResults {
		U32 TestCount;
		U32 SucceededTests;
		U32 FailedTests;
	};

	class Test {
	public:
		constexpr static U64 MAX_TEST_NAME_LENGTH = 63;
		using Function = Result<void>(*)();

		Test();
		Test(TestResults& results, const C8* name, const Function& function);

		B8 Run();

		inline const C8* GetName() const { return mName; }

	private:
		TestResults* mResults;
		C8 mName[MAX_TEST_NAME_LENGTH + 1];
		Function mFunction;
	};

}

#endif // ARCANE_TESTS_ENTRY_HPP_
