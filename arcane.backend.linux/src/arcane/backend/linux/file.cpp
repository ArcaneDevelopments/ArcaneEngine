#include <arcane/core/platform.hpp>

#if defined(AR_PLATFORM_OS_LINUX)

#include "./file.hpp"
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <sys/stat.h>

namespace arcane {

	linux::File g_standard_output;
	linux::File g_standard_input;
	linux::File g_standard_error;

	IFile& IFile::standard_output() { return g_standard_output; }
	IFile& IFile::standard_input() { return g_standard_input; }
	IFile& IFile::standard_error() { return g_standard_error; }

	Result<void> IFile::remove(const StringView& path) {
		if (path.length() > MAX_PATH_LENGTH) return Result<void>::error(ErrorCode::INVALID_ARGUMENT);

		c8 path_buffer[MAX_PATH_LENGTH + 1] = {};
		copy(path, Slice<c8>{ path_buffer, path.length() });
		path_buffer[path.length()] = 0;

		int result = unlink(path_buffer);
		if (result == -1) {
			if (errno == EACCES || errno == EPERM || errno == EROFS) return Result<void>::error(ErrorCode::NO_PERMISSION);
			if (errno == EBUSY) return Result<void>::error(ErrorCode::FILE_IN_USE);	
			if (errno == ENOENT) return Result<void>::error(ErrorCode::NOT_FOUND);
			return Result<void>::error(ErrorCode::SYSTEM_ERROR);
		}

		return Result<void>::success();
	}

	Result<IFile::Info> IFile::info(const StringView& path) {
		if (path.length() > MAX_PATH_LENGTH) return Result<IFile::Info>::error(ErrorCode::INVALID_ARGUMENT);

		c8 path_buffer[MAX_PATH_LENGTH + 1] = {};
		copy(path, Slice<c8>{ path_buffer, path.length() });
		path_buffer[path.length()] = 0;

		struct stat file_status{};
		int result = stat(path_buffer, &file_status);	
		if (result == -1) {
			if (errno == EACCES)
				return Result<IFile::Info>::error(ErrorCode::NO_PERMISSION);
			if (errno == ENOENT)
				return Result<IFile::Info>::error(ErrorCode::NOT_FOUND);
			if (errno == ENOMEM)
				return Result<IFile::Info>::error(ErrorCode::OUT_OF_MEMORY);
			return Result<IFile::Info>::error(ErrorCode::SYSTEM_ERROR);
		}
		
		IFile::Info info = {
			.length = static_cast<u64>(file_status.st_size),
			.last_modification_time = Time{ file_status.st_mtim.tv_nsec / 1'000'000'000.0 + file_status.st_mtim.tv_sec }
		};

		return Result<IFile::Info>::success(info);
	}

	Result<UniquePtr<IFile>> IFile::open(IAllocator &allocator, const StringView &path, AccessRights rights, FileOpenFlags flags) {
		if (path.length() > MAX_PATH_LENGTH) return Result<UniquePtr<IFile>>::error(ErrorCode::INVALID_ARGUMENT);

		StaticBuffer<c8, MAX_PATH_LENGTH> path_buffer{};
		copy(path, path_buffer.slice(0, path.length()));

		int open_flags = 0;
		if (rights == AccessRights::READ_ONLY) open_flags = O_RDONLY;
		else if (rights == AccessRights::WRITE_ONLY) open_flags = O_WRONLY;
		else if (rights == AccessRights::READ_WRITE) open_flags = O_RDWR;

		if (flags & IFile::CREATE_NEW) open_flags |= (O_CREAT | O_EXCL);
		if (flags & IFile::APPEND_ONLY) open_flags |= O_APPEND;
		if (flags & IFile::TRUNCATE) open_flags |= O_TRUNC;

		mode_t mode = 0;
		if (flags & IFile::CREATE_NEW) {
			if (rights == AccessRights::READ_ONLY) mode = S_IRUSR | S_IRGRP | S_IROTH;
			if (rights == AccessRights::WRITE_ONLY) mode = S_IWUSR | S_IWGRP;
			if (rights == AccessRights::READ_WRITE) mode = S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH;
		}

		int descriptor = ::open(path_buffer.data(), open_flags, mode);
		if (descriptor == -1) {
			if (errno == EACCES) 
				return Result<UniquePtr<IFile>>::error(ErrorCode::NO_PERMISSION);
			if (errno == EEXIST) 
				return Result<UniquePtr<IFile>>::error(ErrorCode::FILE_EXISTS);
			if (errno == EINVAL) 
				return Result<UniquePtr<IFile>>::error(ErrorCode::INVALID_ARGUMENT);
			if (errno == ENOENT) 
				return Result<UniquePtr<IFile>>::error(ErrorCode::NOT_FOUND);
			if (errno == ENOMEM) 
				return Result<UniquePtr<IFile>>::error(ErrorCode::OUT_OF_MEMORY);
			return Result<UniquePtr<IFile>>::error(ErrorCode::SYSTEM_ERROR);
		}

		Result<UniquePtr<linux::File>> file_create_result = UniquePtr<linux::File>::create(allocator, descriptor);
		if (file_create_result.is_error()) return Result<UniquePtr<IFile>>::error(file_create_result);

		return Result<UniquePtr<IFile>>::success(
				UniquePtr<IFile>::from<linux::File>(
					move(file_create_result.value())));
	}

	b8 is_file(const StringView& path) {
		if (path.length() > IFile::MAX_PATH_LENGTH) return false;

		c8 path_buffer[IFile::MAX_PATH_LENGTH + 1];
		copy(path, Slice<c8>{ path_buffer, path.length() });
		path_buffer[path.length()] = 0;
		
		int result = access(path_buffer, F_OK);
		return result == 0;
	}

	namespace linux {

		File::File()
			: _descriptor(-1) { }

		File::File(int descriptor)
			: _descriptor(descriptor) { }

		File::~File() {
			close();
		}

		Result<u64> File::read(const Slice<u8>& slice) {
			if (!is_valid()) return Result<u64>::error(ErrorCode::INVALID_OBJECT);
			if (!slice.is_valid()) return Result<u64>::error(ErrorCode::INVALID_ARGUMENT);

			const ssize_t bytes_read = ::read(
					_descriptor,
					slice.data(),
					slice.length());

			if (bytes_read == -1) {
				if (errno == EBADF) return Result<u64>::error(ErrorCode::NO_PERMISSION);
				return Result<u64>::error(ErrorCode::SYSTEM_ERROR);
			}

			return Result<u64>::success(static_cast<u64>(bytes_read));
		}

		Result<u64> File::write(const View<u8>& view) {
			if (!is_valid()) return Result<u64>::error(ErrorCode::INVALID_OBJECT);
			if (!view.is_valid()) return Result<u64>::error(ErrorCode::INVALID_ARGUMENT);

			const ssize_t bytes_written = ::write(
					_descriptor,
					view.data(),
					view.length());

			if (bytes_written == -1) {
				if (errno == EBADF) return Result<u64>::error(ErrorCode::NO_PERMISSION);
				return Result<u64>::error(ErrorCode::SYSTEM_ERROR);
			}

			return Result<u64>::success(static_cast<u64>(bytes_written));
		}

		Result<void> File::sync() {
			if (!is_valid()) return Result<void>::error(ErrorCode::INVALID_OBJECT);
	
			int result = fsync(_descriptor);
			if (result == -1) {
				if (errno == ENOSPC) return Result<void>::error(ErrorCode::OUT_OF_MEMORY);
				return Result<void>::error(ErrorCode::SYSTEM_ERROR);
			}

			return Result<void>::success();
		}

		Result<void> File::jump(JumpOrigin origin, i64 offset) {
			if (!is_valid()) return Result<void>::error(ErrorCode::INVALID_OBJECT);
			if (origin != JumpOrigin::BEGIN && origin != JumpOrigin::CURRENT && origin != JumpOrigin::END) return Result<void>::error(ErrorCode::INVALID_ARGUMENT); 

			int whence = 0;
			switch (origin) {
				case JumpOrigin::BEGIN: whence = SEEK_SET; break;
				case JumpOrigin::CURRENT: whence = SEEK_CUR; break;
				case JumpOrigin::END: whence = SEEK_END; break;
				default: whence = -1;
			}

			off_t resulting_offset = lseek(_descriptor, offset, whence);
			if (resulting_offset == -1) {
				return Result<void>::error(ErrorCode::SYSTEM_ERROR);
			}

			return Result<void>::success();
		}

		Result<void> File::close() {
			if (!is_valid()) return Result<void>::error(ErrorCode::INVALID_OBJECT);

			int result = ::close(_descriptor);
			if (result == -1) {
				return Result<void>::error(ErrorCode::SYSTEM_ERROR);
			}

			_descriptor = -1;

			return Result<void>::success();
		}

		u64 File::size() const {
			if (!is_valid()) return U64_MAX;

			const off_t current = lseek(_descriptor, 0, SEEK_CUR);

			const off_t begin = lseek(_descriptor, 0, SEEK_SET);
			const off_t end = lseek(_descriptor, 0, SEEK_END);

			lseek(_descriptor, current, SEEK_SET);

			return static_cast<u64>(end - begin);
		}

		u64 File::offset() const {
			if (!is_valid()) return U64_MAX;
			return lseek(_descriptor, 0, SEEK_CUR);
		}

	}

}

#endif
