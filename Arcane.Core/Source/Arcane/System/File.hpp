#ifndef ARCANE_CORE_SYSTEM_FILE_HPP
#define ARCANE_CORE_SYSTEM_FILE_HPP

#include <Arcane/Core/Platform.hpp>
#include <Arcane/Data/String.hpp>
#include "./Time.hpp"

namespace Arcane {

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

		using FileOpenFlags = U32;

		enum class JumpOrigin {
			BEGIN,
			CURRENT,
			END
		};

		struct Info {
			U64 Length;
			Time LastModificationTime;	
		};

		static constexpr U64 MAX_FILEPATH_LENGTH = 255;

		static Result<void> Delete(const StringView& path);
		static Result<Info> GetInfo(const StringView& path);
		static Result<UniquePtr<IFile>> Open(IAllocator& allocator, const StringView& path, AccessRights rights, FileOpenFlags flags);

		virtual	~IFile() = default;

		virtual Result<U64> Read(const Slice<U8>& slice) = 0;
		virtual Result<U64> Write(const View<U8>& slice) = 0;
		virtual Result<void> Sync() = 0;
		virtual Result<void> Jump(JumpOrigin origin, I64 offset) = 0;
		virtual Result<void> Close() = 0;

		virtual B8 IsValid() const = 0;

		virtual U64 GetLength() const = 0;
		virtual U64 GetOffset() const = 0;
	};

	B8 IsFile(const StringView& path);

}

#endif // ARCANE_CORE_SYSTEM_FILE_HPP
