#ifndef ARCANE_CORE_SYSTEM_MEMORY_HPP_
#define ARCANE_CORE_SYSTEM_MEMORY_HPP_

#include <Arcane/Core/Result.hpp>
#include <Arcane/Core/Platform.hpp>

namespace Arcane {

	enum MemoryAccess : U16 {
		MEMORY_ACCESS_READ = 1 << 0,
		MEMORY_ACCESS_WRITE = 1 << 1,
		MEMORY_ACCESS_EXECUTE = 1 << 2
	};

	using MemoryAccessFlags = U16;

	U64 GetPageSize();
	Result<void*> AllocateVirtual(U64 length, MemoryAccessFlags accessFlags);
	Result<void> DeallocateVirtual(void* pointer, U64 length);

}

#endif // ARCANE_CORE_SYSTEM_MEMORY_HPP_
