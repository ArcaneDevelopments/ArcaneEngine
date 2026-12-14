#include <arcane/core/core.hpp>

namespace arcane {

	i32 general_main() {
		return 0;
	}

}

int main(int argc, char* argv[]) {
	AR_DISCARD(argc);
	AR_DISCARD(argv);

	arcane::i32 exit_code = arcane::general_main();	

	return exit_code;
}
