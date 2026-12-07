#include <Arcane/Core/Platform.hpp>

#ifdef AR_PLATFORM_OS_LINUX

#include <Arcane/System/Memory.hpp>
#include <sys/mman.h>
#include <unistd.h>
#include <errno.h>

namespace Arcane {

	U64 GetPageSize() {
		return static_cast<U64>(sysconf(_SC_PAGESIZE));
	}

	Result<void*> AllocateVirtual(U64 length, MemoryAccessFlags accessFlags) {
		if (length == 0) return Result<void*>::Error("Requested length is 0.");
		if (accessFlags == 0) return Result<void*>::Error("Requested memory access is 0.");

		const U64 pageSize = GetPageSize();
		
		const size_t actualLength = (length % pageSize) == 0 ? length : (length + (pageSize - (length % pageSize)));

		int protectionFlags = 0;
		if (accessFlags & MEMORY_ACCESS_READ) protectionFlags |= PROT_READ;
		if (accessFlags & MEMORY_ACCESS_WRITE) protectionFlags |= PROT_WRITE;
		if (accessFlags & MEMORY_ACCESS_EXECUTE) protectionFlags |= PROT_EXEC;

		void* pointer = mmap(nullptr, actualLength, protectionFlags, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
		if (pointer == nullptr) {
			if (errno == ENOMEM) return Result<void*>::Error("No memory is available.");
			return Result<void*>::Error("An unknown internal system error occurred.");
		}

		return Result<void*>::Success(pointer);
	}

	Result<void> DeallocateVirtual(void* pointer, U64 length) {
		if (pointer == nullptr) return Result<void>::Error("Region pointer is invalid.");
		if (length == 0) return Result<void>::Error("Region length is 0.");

		int result = munmap(pointer, length);
		if (result == -1) {
			if (errno == EINVAL) return Result<void>::Error("The given memory region is out of bounds for the current process.");
			return Result<void>::Error("An unknown internal system error occurred");
		}
		return Result<void>::Success();
	}

}

#endif // AR_PLATFORM_OS_LINUX
