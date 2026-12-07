#ifndef ARCANE_TESTS_ENTRY_HPP_
#define ARCANE_TESTS_ENTRY_HPP_

#include <Arcane/Core/Platform.hpp>
#include <Arcane/Core/Result.hpp>

#define AR_RUN_TEST(group, func) (::Arcane::Test{ (group), #func, (func) }).Run();
#define AR_ASSERT(expr, error, desc) \
	if (!(expr)) { \
		return Result<void>::Error((error), (desc)); \
	}

#define AR_EXPECT_SUCCESS(result) \
	if ((result).IsError()) { \
		return Result<void>::Error((result).GetErrorCode(), (result).GetErrorDescription()); \
	} 

#define AR_EXPECT_ERROR(result, expected) \
	if ((result).IsError()) { \
		if ((result).GetErrorCode() != (expected)) { \
			return ::Arcane::Result<void>::Error((result).GetErrorCode(), (result).GetErrorDescription()); \
		} \
	} else { \
		return ::Arcane::Result<void>::Error(::Arcane::ErrorCode::UNEXPECTED_RESULT, ""); \
	}

namespace Arcane {

	void SignalHandler(int sig);

	class TestGroup {
	public:
		static constexpr U64 MAX_TEST_GROUP_NAME_LENGTH = 64;

		TestGroup(const C8* name);

		void Begin();
		void End();

		C8 Name[MAX_TEST_GROUP_NAME_LENGTH + 1];
		U32 TestCount;
		U32 PassedTests;
		U32 FailedTests;
	};

	class Test {
	public:
		static constexpr U64 MAX_TEST_NAME_LENGTH = 63;
		using Function = Result<void>(*)();

		Test();
		Test(TestGroup& group, const C8* name, const Function& function);

		B8 Run();

		inline const C8* GetName() const { return mName; }

	private:
		TestGroup* mGroup;
		C8 mName[MAX_TEST_NAME_LENGTH + 1];
		Function mFunction;
	};

}

#endif // ARCANE_TESTS_ENTRY_HPP_
