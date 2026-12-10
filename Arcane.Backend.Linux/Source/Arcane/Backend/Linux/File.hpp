#ifndef ARCANE_BACKEND_LINUX_FILE_HPP_
#define ARCANE_BACKEND_LINUX_FILE_HPP_

#include <Arcane/Core/Platform.hpp>

#ifdef AR_PLATFORM_OS_LINUX

#include <Arcane/System/File.hpp>

namespace Arcane::Linux {


	class File : public IFile {
		public:
			File();
			File(int descriptor);
			~File();

			Result<U64> Read(const Slice<U8>& slice) override;
			Result<U64> Write(const View<U8>& view) override;
			Result<void> Sync() override;
			Result<void> Jump(JumpOrigin origin, I64 offset) override;
			Result<void> Close() override;

			inline B8 IsValid() const override { return mDescriptor != -1; }

			U64 GetLength() const override;
			U64 GetOffset() const override;

		private:
			int mDescriptor;
	};

}

#endif

#endif // ARCANE_BACKEND_LINUX_FILE_HPP_
