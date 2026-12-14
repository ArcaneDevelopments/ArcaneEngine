#if !defined(ARCANE_TESTS_ENTRY_HPP_)
#define ARCANE_TESTS_ENTRY_HPP_ 1

#include <arcane/core/core.hpp>

#define AR_RUN_TEST(group, func) (::arcane::Test{ (group), #func, (func) }).run();
#define AR_ASSERT(expr, code) \
	if (!(expr)) { \
		return Result<void>::error(code); \
	}

#define AR_EXPECT_SUCCESS(result) \
	if ((result).is_error()) { \
		return Result<void>::error((result)); \
	} 

#define AR_EXPECT_ERROR(result, expected) \
	if ((result).is_error()) { \
		if ((result).error_code() != (expected)) { \
			return ::arcane::Result<void>::error((result)); \
		} \
	} else { \
		return ::arcane::Result<void>::error(::arcane::ErrorCode::UNEXPECTED_VALUE); \
	}

namespace arcane {

	void signal_handler(int sig);

	class TestGroup {
	public:
		static constexpr u64 MAX_TEST_GROUP_NAME_LENGTH = 64;

		TestGroup(const c8* name);

		void begin();
		void end();

		c8 name[MAX_TEST_GROUP_NAME_LENGTH + 1];
		u32 test_count;
		u32 passed_test_count;
		u32 failed_test_count;
	};

	class Test {
	public:
		static constexpr u64 MAX_TEST_NAME_LENGTH = 63;
		using Function = Result<void>(*)();

		Test();
		Test(TestGroup& group, const c8* name, const Function& function);

		Result<void> run();

		inline const c8* name() const { return _name; }

	private:
		TestGroup* _group;
		c8 _name[MAX_TEST_NAME_LENGTH + 1];
		Function _function;
	};

}

#endif // ARCANE_TESTS_ENTRY_HPP_
