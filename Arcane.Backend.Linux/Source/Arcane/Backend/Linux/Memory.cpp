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

	Result<U8*> AllocateVirtual(U64 length, MemoryAccessFlags accessFlags) {
		if (length == 0) return Result<U8*>::Error(ErrorCode::INVALID_ARGUMENT, "Requested length is 0.");
		if (accessFlags == 0) return Result<U8*>::Error(ErrorCode::INVALID_ARGUMENT, "Requested memory access is 0.");

		const U64 pageSize = GetPageSize();
		
		const size_t actualLength = (length % pageSize) == 0 ? length : (length + (pageSize - (length % pageSize)));

		int protectionFlags = 0;
		if (accessFlags & MEMORY_ACCESS_READ) protectionFlags |= PROT_READ;
		if (accessFlags & MEMORY_ACCESS_WRITE) protectionFlags |= PROT_WRITE;
		if (accessFlags & MEMORY_ACCESS_EXECUTE) protectionFlags |= PROT_EXEC;

		U8* pointer = reinterpret_cast<U8*>(
				mmap(
					nullptr,
					actualLength,
					protectionFlags,
					MAP_PRIVATE | MAP_ANONYMOUS,
					-1, 0));
		if (pointer == MAP_FAILED) {
			if (errno == ENOMEM) return Result<U8*>::Error(ErrorCode::OUT_OF_MEMORY, "Out of memory.");
			return Result<U8*>::Error(ErrorCode::SYSTEM_ERROR, "An unknown internal system error occurred.");
		}

		return Result<U8*>::Success(pointer);
	}

	Result<void> DeallocateVirtual(U8* pointer, U64 length) {
		if (pointer == nullptr) return Result<void>::Error(ErrorCode::INVALID_ARGUMENT, "Region pointer is invalid.");
		if (length == 0) return Result<void>::Error(ErrorCode::INVALID_ARGUMENT, "Region length is 0.");

		int result = munmap(pointer, length);
		if (result != 0) {
			if (errno == EINVAL) return Result<void>::Error(ErrorCode::SYSTEM_ERROR, "The given memory region is out of bounds for the current process.");
			return Result<void>::Error(ErrorCode::SYSTEM_ERROR, "An unknown internal system error occurred");
		}
		return Result<void>::Success();
	}

}

#endif // AR_PLATFORM_OS_LINUX
