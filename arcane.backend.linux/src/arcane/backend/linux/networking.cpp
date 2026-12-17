#include "./networking.hpp"

#if defined(AR_PLATFORM_OS_LINUX)

#include <sys/types.h>
#include <sys/socket.h>
#include <errno.h>
#include <netdb.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

namespace arcane::linux {
	
	int address_family_to_domain(ISocket::AddressFamily protocol) {
		switch (protocol) {
			case ISocket::AddressFamily::IPV4: return AF_INET;
			case ISocket::AddressFamily::IPV6: return AF_INET6;
			default: return I32_MAX;
		}
	}

	int protocol_to_type(ISocket::Protocol protocol) {
		switch (protocol) {
			case ISocket::Protocol::TCP: return SOCK_STREAM;
			case ISocket::Protocol::UDP: return SOCK_DGRAM;
			default: return I32_MAX;
		}
	}

	Socket::Socket() :
		_descriptor(-1),
		_address_family(AddressFamily::NONE),
		_protocol(Protocol::NONE) { }

	Socket::Socket(
			int descriptor,
			AddressFamily address_family,
			Protocol protocol) :
		_descriptor(descriptor),
		_address_family(address_family),
		_protocol(protocol) { }

	Socket::~Socket() {
		Result<void> close_result = close();
		AR_DISCARD(close_result);
	}

	Result<void> Socket::connect(
			StringView const& address,
			u16 port) {

		if (!is_valid()) {
			return Result<void>::error(ErrorCode::INVALID_OBJECT);
		}

		StaticBuffer<c8, 64> address_buffer{};
		copy(address, address_buffer.slice(0, address.length()));

		struct sockaddr_in server_address{};
		server_address.sin_family = address_family_to_domain(_address_family);
		server_address.sin_addr.s_addr = inet_addr(address_buffer.data());
		server_address.sin_port = htons(port);

		int connect_result = ::connect(
				_descriptor,
				reinterpret_cast<struct sockaddr*>(&server_address),
				sizeof(sockaddr_in));

		if (connect_result == -1) {
			if (errno == EACCES || errno == EPERM) {
				return Result<void>::error(ErrorCode::NO_PERMISSION);
			} else if (errno == EADDRINUSE) {
				return Result<void>::error(ErrorCode::ALREADY_IN_USE);
			} else if (errno == EAFNOSUPPORT || errno == EPROTOTYPE) {
				return Result<void>::error(ErrorCode::UNSUPPORTED);
			} else if (errno == ECONNREFUSED) {
				return Result<void>::error(ErrorCode::CONNECTION_REFUSED);
			} else if (errno == EISCONN) {
				return Result<void>::error(ErrorCode::ALREADY_CONNECTED);
			} else if (errno == ETIMEDOUT) {
				return Result<void>::error(ErrorCode::TIMED_OUT);
			} else {
				return Result<void>::error(ErrorCode::SYSTEM_ERROR);
			}
		}

		return Result<void>::success();
	}

	Result<void> Socket::bind(
			StringView const& address,
			u16 port) {

		if (!is_valid()) {
			return Result<void>::error(ErrorCode::INVALID_OBJECT);
		}

		StaticBuffer<c8, 64> address_buffer{};
		copy(address, address_buffer.slice(0, address.length()));

		struct sockaddr_in server_address{};
		server_address.sin_family = address_family_to_domain(_address_family);
		server_address.sin_addr.s_addr = inet_addr(address_buffer.data());
		server_address.sin_port = htons(port);

		int bind_result = ::bind(
				_descriptor,
				reinterpret_cast<struct sockaddr*>(&server_address),
				sizeof(sockaddr_in));

		if (bind_result == -1) {
			switch (errno) {
				case EACCES:
					return Result<void>::error(ErrorCode::NO_PERMISSION);
				case EADDRINUSE:
					return Result<void>::error(ErrorCode::ALREADY_IN_USE);
				default:
					return Result<void>::error(ErrorCode::SYSTEM_ERROR);
			}
		}

		return Result<void>::success();
	}

	Result<void> Socket::listen(i32 backlog) {
		int listen_result = ::listen(_descriptor, backlog);

		if (listen_result == -1) {
			switch (errno) {
				case EADDRINUSE:
					return Result<void>::error(ErrorCode::ALREADY_IN_USE);
				case EOPNOTSUPP:
					return Result<void>::error(ErrorCode::UNSUPPORTED);
				default:
					return Result<void>::error(ErrorCode::SYSTEM_ERROR);
			}
		}

		return Result<void>::success();
	}

	Result<UniquePtr<ISocket>> Socket::accept(IAllocator& allocator) {
		if (!is_valid()) {
			return Result<UniquePtr<ISocket>>::error(
					ErrorCode::INVALID_OBJECT);
		}

		if (!allocator.is_valid()) {
			return Result<UniquePtr<ISocket>>::error(
					ErrorCode::INVALID_ARGUMENT);
		}

		int accept_result = ::accept(_descriptor, nullptr, nullptr);

		if (accept_result == -1) {
			switch (errno) {
				case EPERM:
					return Result<UniquePtr<ISocket>>::error(
							ErrorCode::NO_PERMISSION);
				case ENOBUFS:
				case ENOMEM:
					return Result<UniquePtr<ISocket>>::error(
							ErrorCode::OUT_OF_MEMORY);
				case EOPNOTSUPP:
					return Result<UniquePtr<ISocket>>::error(
							ErrorCode::UNSUPPORTED);
				case EAGAIN:
					return Result<UniquePtr<ISocket>>::success(
							UniquePtr<ISocket>{});
				default:
					return Result<UniquePtr<ISocket>>::error(
							ErrorCode::SYSTEM_ERROR);
			}
		}

		Result<UniquePtr<linux::Socket>> socket_create_result =
			UniquePtr<linux::Socket>::create(
					allocator, 
					accept_result,
					_address_family,
					_protocol);

		if (socket_create_result.is_error()) {
			return Result<UniquePtr<ISocket>>::error(socket_create_result);
		}

		return Result<UniquePtr<ISocket>>::success(
				UniquePtr<ISocket>::from(
					move(socket_create_result.value())));

	}


	Result<void> Socket::close() {
		if (!is_valid()) {
			return Result<void>::error(ErrorCode::INVALID_OBJECT);
		}

		int close_result = ::close(_descriptor);
		if (close_result == -1) {
			_descriptor = -1;
			return Result<void>::error(ErrorCode::SYSTEM_ERROR);
		}

		_descriptor = -1;

		return Result<void>::success();
	}

	Result<u64> Socket::send(View<u8> const& data) {
		if (!is_valid()) {
			return Result<u64>::error(ErrorCode::INVALID_OBJECT);
		}

		int send_result = ::send(
				_descriptor,
				data.data(),
				data.length(),
				0);

		if (send_result == -1) {
			switch (errno) {
				case EACCES:
					return Result<u64>::error(ErrorCode::NO_PERMISSION);
				case ENOMEM:
					return Result<u64>::error(ErrorCode::OUT_OF_MEMORY);
				case EOPNOTSUPP:
					return Result<u64>::error(ErrorCode::UNSUPPORTED);
				default:
					return Result<u64>::error(ErrorCode::SYSTEM_ERROR);
			}
		}

		return Result<u64>::success(
				static_cast<u64>(send_result));
	}

	Result<u64> Socket::receive(Slice<u8> const& data) {
		if (!is_valid()) {
			return Result<u64>::error(ErrorCode::INVALID_OBJECT);
		}

		int receive_result = recv(
				_descriptor,
				data.data(),
				data.length(),
				0);

		if (receive_result == -1) {
			switch (errno) {
				case ECONNREFUSED:
					return Result<u64>::error(ErrorCode::CONNECTION_REFUSED);

				default:
					return Result<u64>::error(ErrorCode::SYSTEM_ERROR);
			}
		}

		return Result<u64>::success(static_cast<u64>(receive_result));
	}

}

namespace arcane {


	Result<UniquePtr<ISocket>> ISocket::create(
			IAllocator& allocator,
			AddressFamily address_family,
			Protocol protocol) {
		
		if (!allocator.is_valid()) {
			return Result<UniquePtr<ISocket>>::error(
					ErrorCode::INVALID_ARGUMENT);
		}

		int socket_descriptor = socket(
				linux::address_family_to_domain(address_family),
				linux::protocol_to_type(protocol),
				0);

		if (socket_descriptor == -1) {
			if (errno == EACCES) {
				return Result<UniquePtr<ISocket>>::error(
						ErrorCode::NO_PERMISSION);
			} else if (errno == ENOBUFS) {
				return Result<UniquePtr<ISocket>>::error(
						ErrorCode::OUT_OF_MEMORY);
			} else if (errno == ENOMEM) {
				return Result<UniquePtr<ISocket>>::error(
						ErrorCode::OUT_OF_MEMORY);
			} else {
				return Result<UniquePtr<ISocket>>::error(
						ErrorCode::SYSTEM_ERROR);
			}
		}

		Result<UniquePtr<linux::Socket>> linux_socket_create_result = 
			UniquePtr<linux::Socket>::create(
					allocator,
					socket_descriptor,
					address_family,
					protocol);

		if (linux_socket_create_result.is_error()) {
			return Result<UniquePtr<ISocket>>::error(
					linux_socket_create_result);
		}

		return Result<UniquePtr<ISocket>>::success(
				UniquePtr<ISocket>::from(
					move(linux_socket_create_result.value())));
	}

}

#endif // AR_PLATFORM_OS_LINUX
