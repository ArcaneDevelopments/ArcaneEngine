#include <arcane/core/platform.hpp>

#if defined(AR_PLATFORM_OS_LINUX)

#include <arcane/system/networking.hpp>

namespace arcane::linux {

	class Socket : public ISocket {
	public:
		Socket();
		Socket(int socket, AddressFamily family, Protocol protocol);
		~Socket();

		Result<void> connect(
				StringView const& address,
				u16 port) override;
		Result<void> bind(
				StringView const& address,
				u16 port) override;
		Result<void> listen(i32 backlog) override;
		Result<UniquePtr<ISocket>> accept(IAllocator& allocator) override;

		Result<void> close() override;
		Result<u64> send(View<u8> const& data) override;
		Result<u64> receive(Slice<u8> const& data) override;

		inline b8 is_valid() const override { return _descriptor != -1; }

	private:
		int _descriptor;
		AddressFamily _address_family;
		Protocol _protocol;
	};

}

#endif // AR_PLATFORM_OS_LINUX
