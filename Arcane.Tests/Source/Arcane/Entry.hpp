#ifndef ARCANE_TESTS_ENTRY_HPP_
#define ARCANE_TESTS_ENTRY_HPP_

#include <Arcane/Core/Platform.hpp>
#include <Arcane/Core/Result.hpp>

namespace Arcane {

	class Test {
	public:
		constexpr static U64 MAX_TEST_NAME_LENGTH = 63;
		using Function = Result<void>(*)();

		Test();
		Test(const C8* name, const Function& function);

		B8 Run();

		inline const C8* GetName() const { return mName; }

	private:
		C8 mName[MAX_TEST_NAME_LENGTH + 1];
		Function mFunction;
	};

}

#endif // ARCANE_TESTS_ENTRY_HPP_
