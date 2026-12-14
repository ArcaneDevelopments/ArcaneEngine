#include <arcane/core/platform.hpp>

#if defined(AR_PLATFORM_OS_LINUX)

#include <arcane/system/memory.hpp>
#include <sys/mman.h>
#include <unistd.h>
#include <errno.h>

namespace arcane {

	u64 page_size() {
		return static_cast<u64>(sysconf(_SC_PAGESIZE));
	}

	Result<u8*> allocate_virtual(u64 size, MemoryAccessFlags access_flags) {
		if (size == 0) return Result<u8*>::error(ErrorCode::INVALID_ARGUMENT);
		if (access_flags == 0) return Result<u8*>::error(ErrorCode::INVALID_ARGUMENT);

		const u64 page_size = ::arcane::page_size();
		
		const size_t aligned_size = (size % page_size) == 0 ? size : (size + (page_size - (size % page_size)));

		int protection_flags = 0;
		if (access_flags & MEMORY_ACCESS_READ) protection_flags |= PROT_READ;
		if (access_flags & MEMORY_ACCESS_WRITE) protection_flags |= PROT_WRITE;
		if (access_flags & MEMORY_ACCESS_EXECUTE) protection_flags |= PROT_EXEC;

		u8* pointer = reinterpret_cast<u8*>(
				mmap(
					nullptr,
					aligned_size,
					protection_flags,
					MAP_PRIVATE | MAP_ANONYMOUS,
					-1, 0));

		if (pointer == MAP_FAILED) {
			if (errno == ENOMEM) return Result<u8*>::error(ErrorCode::OUT_OF_MEMORY);
			return Result<u8*>::error(ErrorCode::SYSTEM_ERROR);
		}

		return Result<u8*>::success(pointer);
	}

	Result<void> deallocate_virtual(u8* pointer, u64 length) {
		if (pointer == nullptr) return Result<void>::error(ErrorCode::INVALID_ARGUMENT);
		if (length == 0) return Result<void>::error(ErrorCode::INVALID_ARGUMENT);

		int result = munmap(pointer, length);
		if (result != 0) {
			if (errno == EINVAL) return Result<void>::error(ErrorCode::SYSTEM_ERROR);
			return Result<void>::error(ErrorCode::SYSTEM_ERROR);
		}

		return Result<void>::success();
	}

}

#endif // AR_PLATFORM_OS_LINUX
