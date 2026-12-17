#include <arcane/core/core.hpp>
#include <arcane/system/networking.hpp>
#include <arcane/system/allocator.hpp>
#include <cstdio>

using namespace arcane;

int main(int argc, char* argv[]) {
	AR_DISCARD(argc);
	AR_DISCARD(argv);

	Result<HeapAllocator> allocator_create_result =
		HeapAllocator::create(4 * 1024 * 1024);

	if (allocator_create_result.is_error()) {
		std::fprintf(stderr, "ERROR: Failed to create heap allocator. %d\n",
				static_cast<int>(allocator_create_result.error_code()));
		return 1;
	}

	HeapAllocator allocator = move(allocator_create_result.value());

	Result<UniquePtr<ISocket>> socket_create_result = ISocket::create(
			allocator,
			ISocket::AddressFamily::IPV4,
			ISocket::Protocol::TCP);

	if (socket_create_result.is_error()) {
		std::fprintf(stderr, "ERROR: Failed to create socket: %d\n",
				static_cast<int>(socket_create_result.error_code()));
		return 1;
	}

	UniquePtr<ISocket> socket = move(socket_create_result.value());

	std::printf("Socket created\n");

	StringView address = String<>::view_of("0.0.0.0");

	Result<void> bind_result = socket->bind(
			address,
			4250);

	if (bind_result.is_error()) {
		std::fprintf(stderr, "ERROR: Failed to bind socket to address: %d\n",
				static_cast<int>(bind_result.error_code()));
		return 1;
	}

	std::printf("Socket bound to address %.*s at port %.*s\n",
			static_cast<int>(address.length()),
			address.data(),
			static_cast<int>(port.length()),
			port.data());

	Result<void> listen_result = socket->listen(5);

	if (listen_result.is_error()) {
		std::fprintf(stderr, "ERROR: Failed to listen on socket: %d\n",
				static_cast<int>(listen_result.error_code()));
		return 1;
	}

	std::printf("Listening...\n");

	UniquePtr<ISocket> accepted_socket{};
	while (!accepted_socket.is_valid()) {
		IThread::sleep(Time::from_millis(10));

		Result<UniquePtr<ISocket>> accept_result = socket->accept(allocator);

		if (accept_result.is_error()) {
			std::fprintf(stderr, "ERROR: Failed to accept socket: %d\n",
					static_cast<int>(accept_result.error_code()));
			return 1;
		}

		accepted_socket = move(accept_result.value());
	}
	std::printf("Socket accepted\n");

	StringView message = String<>::view_of("Hello World!");
	
	Result<u64> bytes_sent = accepted_socket->send(message.as<u8>());
	if (bytes_sent.is_error()) {
		std::fprintf(stderr, "ERROR: Failed to send message: %d\n",
				static_cast<int>(bytes_sent.error_code()));
		return 1;
	}

	std::printf("Sent bytes: %zu\n", bytes_sent.value());

	accepted_socket->close();
	std::printf("Socket closed.\n");

	return 0;
}
