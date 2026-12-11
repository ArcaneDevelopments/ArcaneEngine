#include <Arcane/System/Memory.hpp>
#include <Arcane/System/Thread.hpp>

namespace Arcane {

	I32 GeneralMain() {
		return 0;
	}

}

int main(int argc, char* argv[]) {
	static_cast<void>(argc);
	static_cast<void>(argv);

	Arcane::I32 exitCode = Arcane::GeneralMain();	

	return exitCode;
}
