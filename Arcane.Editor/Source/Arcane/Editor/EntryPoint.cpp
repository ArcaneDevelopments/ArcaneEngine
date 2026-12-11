#include <Arcane/System/Memory.hpp>
#include <Arcane/System/Thread.hpp>

namespace Arcane {

	I32 ThreadFunc() {

	}

	I32 GeneralMain() {
		Result<HeapAllocator> heapAllocatorCreateResult = HeapAllocator::Create(1024 * 1024);
		Result<UniquePtr<IThread>> threadCreateResult = IThread::Create();
		return 0;
	}

}

int main(int argc, char* argv[]) {
	static_cast<void>(argc);
	static_cast<void>(argv);

	Arcane::I32 exitCode = Arcane::GeneralMain();	

	return exitCode;
}
