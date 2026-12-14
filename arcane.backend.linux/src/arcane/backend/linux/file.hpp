#if !defined(ARCANE_BACKEND_LINUX_BACKEND_LINUX_FILE_HPP_)
#define ARCANE_BACKEND_LINUX_BACKEND_LINUX_FILE_HPP_ 1

#include <arcane/core/platform.hpp>

#if defined(AR_PLATFORM_OS_LINUX)

#include <arcane/system/file.hpp>

namespace arcane::linux {

	class File : public IFile {
		public:
			File();
			File(int descriptor);
			~File();

			Result<u64> read(const Slice<u8>& slice) override;
			Result<u64> write(const View<u8>& view) override;
			Result<void> sync() override;
			Result<void> jump(JumpOrigin origin, i64 offset) override;
			Result<void> close() override;

			inline b8 is_valid() const override { return _descriptor != -1; }

			u64 size() const override;
			u64 offset() const override;

		private:
			int _descriptor;
	};

}

#endif

#endif // ARCANE_BACKEND_LINUX_BACKEND_LINUX_FILE_HPP_
