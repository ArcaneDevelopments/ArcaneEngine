#include <Arcane/Core/Platform.hpp>

#ifdef AR_PLATFORM_OS_LINUX

#include "./File.hpp"
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <sys/stat.h>

namespace Arcane {

	Result<void> IFile::Delete(const StringView& path) {
		C8 filePathBuffer[MAX_FILEPATH_LENGTH + 1] = {};
		if (path.GetLength() > MAX_FILEPATH_LENGTH) return Result<void>::Error(ErrorCode::INVALID_ARGUMENT, "Filepath exceeds MAX_FILEPATH_LENGTH.");

		Copy(path, Slice<C8>{ filePathBuffer, path.GetLength() });
		filePathBuffer[path.GetLength()] = 0;

		int result = unlink(filePathBuffer);
		if (result == -1) {
			if (errno == EACCES || errno == EPERM || errno == EROFS) return Result<void>::Error(ErrorCode::NO_PERMISSION, "Delete access is denied.");
			if (errno == EBUSY) return Result<void>::Error(ErrorCode::FILE_IN_USE, "File is being used by another process.");	
			if (errno == ENOENT) return Result<void>::Error(ErrorCode::FILE_DOES_NOT_EXIST, "File does not exist.");
			return Result<void>::Error(ErrorCode::SYSTEM_ERROR, "An unknown system error occurred.");
		}

		return Result<void>::Success();
	}

	Result<IFile::Info> IFile::GetInfo(const StringView& path) {
		C8 filePathBuffer[MAX_FILEPATH_LENGTH + 1] = {};
		if (path.GetLength() > MAX_FILEPATH_LENGTH) return Result<IFile::Info>::Error(ErrorCode::INVALID_ARGUMENT, "Filepath exceeds MAX_FILEPATH_LENGTH.");

		Copy(path, Slice<C8>{ filePathBuffer, path.GetLength() });
		filePathBuffer[path.GetLength()] = 0;

		struct stat fileStatus{};
		int result = stat(filePathBuffer, &fileStatus);	
		if (result == -1) {
			if (errno == EACCES) return Result<IFile::Info>::Error(ErrorCode::NO_PERMISSION, "Search permission is denied.");
			if (errno == ENOENT) return Result<IFile::Info>::Error(ErrorCode::FILE_DOES_NOT_EXIST, "File does not exist.");
			if (errno == ENOMEM) return Result<IFile::Info>::Error(ErrorCode::OUT_OF_MEMORY, "The kernel is out of available memory.");
			return Result<IFile::Info>::Error(ErrorCode::SYSTEM_ERROR, "An unknown system error occurred.");
		}
		
		IFile::Info info = {
			.Length = static_cast<U64>(fileStatus.st_size),
			.LastModificationTime = Time{ fileStatus.st_mtim.tv_nsec / 1'000'000'000.0 + fileStatus.st_mtim.tv_sec }
		};

		return Result<IFile::Info>::Success(info);
	}

	Result<UniquePtr<IFile>> IFile::Open(IAllocator &allocator, const StringView &path, AccessRights rights, FileOpenFlags flags) {
		C8 filePathBuffer[MAX_FILEPATH_LENGTH + 1];
		if (path.GetLength() > MAX_FILEPATH_LENGTH) return Result<UniquePtr<IFile>>::Error(ErrorCode::INVALID_ARGUMENT, "Filepath exceeds MAX_FILEPATH_LENGTH.");

		Copy(path, Slice<C8>{ filePathBuffer, path.GetLength() });
		filePathBuffer[path.GetLength()] = 0;

		int openFlags = 0;
		if (rights == AccessRights::READ_ONLY) openFlags = O_RDONLY;
		if (rights == AccessRights::WRITE_ONLY) openFlags = O_WRONLY;
		if (rights == AccessRights::READ_WRITE) openFlags = O_RDWR;

		if (flags & IFile::CREATE_NEW) openFlags |= (O_CREAT | O_EXCL);
		if (flags & IFile::APPEND_ONLY) openFlags |= O_APPEND;
		if (flags & IFile::TRUNCATE) openFlags |= O_TRUNC;

		int descriptor = open(filePathBuffer, openFlags, S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH);
		if (descriptor == -1) {
			if (errno == EACCES) return Result<UniquePtr<IFile>>::Error(ErrorCode::NO_PERMISSION, "Requested file access is denied.");
			if (errno == EEXIST) return Result<UniquePtr<IFile>>::Error(ErrorCode::FILE_EXISTS, "File already exists.");
			if (errno == EINVAL) return Result<UniquePtr<IFile>>::Error(ErrorCode::INVALID_ARGUMENT, "An input argument is invalid.");
			if (errno == ENOENT) return Result<UniquePtr<IFile>>::Error(ErrorCode::FILE_DOES_NOT_EXIST, "File does not exist.");
			if (errno == ENOMEM) return Result<UniquePtr<IFile>>::Error(ErrorCode::OUT_OF_MEMORY, "The kernel is out of memory.");
			return Result<UniquePtr<IFile>>::Error(ErrorCode::SYSTEM_ERROR, "An unknown system error occurred.");
		}

		Result<UniquePtr<Linux::File>> fileCreateResult = UniquePtr<Linux::File>::Create(allocator, descriptor);		
		if (fileCreateResult.IsError()) return Result<UniquePtr<IFile>>::FromError(fileCreateResult);

		return Result<UniquePtr<IFile>>::Success(
				UniquePtr<IFile>::From<Linux::File>(
					Move(fileCreateResult.GetValue())));
	}

	B8 IsFile(const StringView& path) {
		C8 filePathBuffer[IFile::MAX_FILEPATH_LENGTH + 1];
		if (path.GetLength() > IFile::MAX_FILEPATH_LENGTH) return false;

		Copy(path, Slice<C8>{ filePathBuffer, path.GetLength() });
		filePathBuffer[path.GetLength()] = 0;
		
		int result = access(filePathBuffer, F_OK);
		return result == 0;
	}

	namespace Linux {

		File::File()
			: mDescriptor(-1) { }

		File::File(int descriptor)
			: mDescriptor(descriptor) { }

		File::~File() {
			Close();
		}

		Result<U64> File::Read(const Slice<U8>& slice) {
			if (!IsValid()) return Result<U64>::Error(ErrorCode::INVALID_OBJECT, "This file is invalid.");
			if (!slice.IsValid()) return Result<U64>::Error(ErrorCode::INVALID_ARGUMENT, "Slice is invalid.");

			const ssize_t bytesRead = read(
					mDescriptor,
					slice.GetData(),
					slice.GetLength());

			if (bytesRead == -1) {
				if (errno == EINVAL) return Result<U64>::Error(ErrorCode::NO_PERMISSION, "File does not have read access.");
				return Result<U64>::Error(ErrorCode::SYSTEM_ERROR, "An unknown system error occurred.");
			}

			return Result<U64>::Success(static_cast<U64>(bytesRead));
		}

		Result<U64> File::Write(const View<U8>& view) {
			if (!IsValid()) return Result<U64>::Error(ErrorCode::INVALID_OBJECT, "This file is invalid.");
			if (!view.IsValid()) return Result<U64>::Error(ErrorCode::INVALID_ARGUMENT, "View is invalid.");

			const ssize_t bytesWritten = write(
					mDescriptor,
					view.GetData(),
					view.GetLength());

			if (bytesWritten == -1) {
				if (errno == EINVAL) return Result<U64>::Error(ErrorCode::NO_PERMISSION, "File does not have write access.");
				return Result<U64>::Error(ErrorCode::SYSTEM_ERROR, "An unknown system error occurred.");
			}

			return Result<U64>::Success(static_cast<U64>(bytesWritten));
		}

		Result<void> File::Sync() {
			if (!IsValid()) return Result<void>::Error(ErrorCode::INVALID_OBJECT, "This file is invalid.");
	
			int result = fsync(mDescriptor);
			if (result == -1) {
				if (errno == ENOSPC) return Result<void>::Error(ErrorCode::OUT_OF_MEMORY, "No disk space is available.");
				return Result<void>::Error(ErrorCode::SYSTEM_ERROR, "An unknown system error occurred.");
			}

			return Result<void>::Success();
		}

		Result<void> File::Jump(JumpOrigin origin, I64 offset) {
			if (!IsValid()) return Result<void>::Error(ErrorCode::INVALID_OBJECT, "This file is invalid.");
			if (origin != JumpOrigin::BEGIN && origin != JumpOrigin::CURRENT && origin != JumpOrigin::END) return Result<void>::Error(ErrorCode::INVALID_ARGUMENT, "Jump origin is invalid."); 

			int whence = 0;
			switch (origin) {
				case JumpOrigin::BEGIN: whence = SEEK_SET; break;
				case JumpOrigin::CURRENT: whence = SEEK_CUR; break;
				case JumpOrigin::END: whence = SEEK_END; break;
				default: whence = -1;
			}

			off_t resultingOffset = lseek(mDescriptor, offset, whence);
			if (resultingOffset == -1) {
				return Result<void>::Error(ErrorCode::SYSTEM_ERROR, "An unknown system error occurred.");
			}

			return Result<void>::Success();
		}

		Result<void> File::Close() {
			if (!IsValid()) return Result<void>::Error(ErrorCode::INVALID_OBJECT, "This file is invalid.");

			int result = close(mDescriptor);
			if (result == -1) {
				return Result<void>::Error(ErrorCode::SYSTEM_ERROR, "An unknown system error occurred.");
			}

			mDescriptor = -1;

			return Result<void>::Success();
		}

		U64 File::GetLength() const {
			if (!IsValid()) return U64_MAX;

			const off_t current = lseek(mDescriptor, 0, SEEK_CUR);

			const off_t begin = lseek(mDescriptor, 0, SEEK_SET);
			const off_t end = lseek(mDescriptor, 0, SEEK_END);

			lseek(mDescriptor, current, SEEK_SET);

			return static_cast<U64>(end - begin);
		}

		U64 File::GetOffset() const {
			if (!IsValid()) return U64_MAX;
			return lseek(mDescriptor, 0, SEEK_CUR);
		}

	}

}

#endif
