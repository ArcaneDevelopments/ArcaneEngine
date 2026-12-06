#include <Arcane/System/Memory.hpp>
#include <cstdio>

int main(int argc, char* argv[]) {
	static_cast<void>(argc);
	static_cast<void>(argv);

	const Arcane::U64 pageSize = Arcane::GetPageSize();
	const Arcane::U64 totalSize = 4 * pageSize;

	Arcane::Result<void*> pages = Arcane::AllocateVirtual(totalSize, Arcane::MEMORY_ACCESS_READ | Arcane::MEMORY_ACCESS_WRITE);
	if (pages.IsError()) {
		std::fprintf(stderr, "ERROR: %s\n", pages.GetErrorDescription());
		return 1;
	}

	Arcane::Result<void> deallocate_result = Arcane::DeallocateVirtual(pages.GetValue(), totalSize);
	if (deallocate_result.IsError()) {
		std::fprintf(stderr, "ERROR: %s\n", deallocate_result.GetErrorDescription());
		return 1;
	}

	return 0;
}
