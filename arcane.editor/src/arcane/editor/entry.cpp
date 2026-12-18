#include <arcane/core/core.hpp>
#include <arcane/system/networking.hpp>
#include <cstdio>
#include "arcane/system/thread.hpp"

namespace arcane {

	i32 general_main() {
		Result<HeapAllocator> allocator_create_result =
			HeapAllocator::create(1024 * 1024 * 8);

		if (allocator_create_result.is_error()) {
			return static_cast<int>(allocator_create_result.error_code());
		}

		HeapAllocator allocator = move(allocator_create_result.value());

		Result<UniquePtr<ISocket>> socket_create_result = 
			ISocket::create(
					allocator,
					ISocket::AddressFamily::IPV4,
					ISocket::Protocol::TCP);

		if (socket_create_result.is_error()) {
			std::fprintf(stderr, "ERROR: Failed to create socket: %d\n",
					static_cast<int>(socket_create_result.error_code()));
			return 1;
		}

		UniquePtr<ISocket> socket = move(socket_create_result.value());
		Result<void> connect_result = socket->connect(
				String<>::view_of("72.62.49.233"),
				4250);

		if (connect_result.is_error()) {
			std::fprintf(stderr, "ERROR: Failed to connect: %d\n",
					static_cast<int>(connect_result.error_code()));
			return 1;
		}

		IThread::sleep(Time::from_millis(1000));

		StaticBuffer<c8, 64> receive_buffer{};

		printf("Receiving...\n");
		Result<u64> receive_result =
			socket->receive(receive_buffer.slice(0, 13).as<u8>());

		if (receive_result.is_error()) {
			std::printf("ERROR: Failed to receive from socket: %d\n",
					static_cast<int>(receive_result.error_code()));	
			return 1;
		}

		u64 bytes_received = receive_result.value();

		std::printf("Received bytes: %zu\n", bytes_received);
		std::printf("Received: %.*s\n",
				static_cast<int>(bytes_received),
				receive_buffer.data());	

		socket->close();
		std::printf("Socket closed.\n");
			
		return 0;
	}

}

int main(int argc, char* argv[]) {
	AR_DISCARD(argc);
	AR_DISCARD(argv);

	arcane::i32 exit_code = arcane::general_main();	

	return exit_code;
}
