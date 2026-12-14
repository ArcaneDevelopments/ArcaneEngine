#if !defined(ARCANE_CORE_SYSTEM_FILE_HPP_)
#define ARCANE_CORE_SYSTEM_FILE_HPP_ 1

#include <arcane/core/core.hpp>
#include <arcane/data/string.hpp>
#include <arcane/data/smart_pointer.hpp>
#include "./time.hpp"

namespace arcane {

	class IFile {
	public:
		enum class AccessRights {
			NONE = 0,
			READ_ONLY,
			WRITE_ONLY,
			READ_WRITE
		};

		enum FileOpenFlagBits {
			NONE = 0,
			CREATE_NEW = 1 << 0,
			APPEND_ONLY = 1 << 1,
			TRUNCATE = 1 << 2
		};

		using FileOpenFlags = u32;

		enum class JumpOrigin {
			BEGIN,
			CURRENT,
			END
		};

		struct Info {
			u64 length;
			Time last_modification_time;	
		};

		static constexpr u64 MAX_PATH_LENGTH = 255;

		static Result<void> remove(const StringView& path);
		static Result<Info> info(const StringView& path);
		static IFile& standard_input();
		static IFile& standard_output();
		static IFile& standard_error();
		static Result<UniquePtr<IFile>> open(IAllocator& allocator, const StringView& path, AccessRights rights, FileOpenFlags flags);

		virtual	~IFile() = default;

		virtual Result<u64> read(const Slice<u8>& slice) = 0;
		virtual Result<u64> write(const View<u8>& slice) = 0;
		virtual Result<void> sync() = 0;
		virtual Result<void> jump(JumpOrigin origin, i64 offset) = 0;
		virtual Result<void> close() = 0;

		virtual b8 is_valid() const = 0;

		virtual u64 size() const = 0;
		virtual u64 offset() const = 0;
	};

	b8 is_file(const StringView& path);

}

#endif // ARCANE_CORE_SYSTEM_FILE_HPP_
