#include "./memory.hpp"

namespace arcane {

	b8 is_valid_memory_alignment(u64 alignment) {
		return
			alignment == 1 || 
			alignment == 2 || 
			alignment == 4 || 
			alignment == 8 || 
			alignment == 16; 
	}

	u8* align_address(u8* address, u64 alignment) {
		if (alignment == 0) return address;
		if (reinterpret_cast<u64>(address) % alignment == 0) return address;
		
		return address + alignment - (reinterpret_cast<u64>(address) % alignment);
	}

#ifdef AR_PLATFORM_COMPILER_GNU

	u16 byte_swap(u16 value) {
		return __builtin_bswap16(value);
	}

	u32 byte_swap(u32 value) {
		return __builtin_bswap32(value);
	}

	u64 byte_swap(u64 value) {
		return __builtin_bswap64(value);
	}

	u32 leading_zeroes(u32 value) {
		return __builtin_clz(value);
	}

	u32 leading_zeroes(u64 value) {
		return __builtin_clzl(value);
	}

	u32 trailing_zeroes(u32 value) {
		return __builtin_ctz(value);
	}

	u32 trailing_zeroes(u64 value) {
		return __builtin_ctzl(value);
	}

	u32 pop_count(u32 value) {
		return __builtin_popcount(value);
	}

	u32 pop_count(u64 value) {
		return __builtin_popcountl(value);
	}

	void fill_memory(u8* pointer, u64 length, u8 byte) {
		__builtin_memset(pointer, byte, length);
	}

	void zero_memory(u8* source, u64 length) {
		fill_memory(source, length, 0);
	}

	void copy_memory(const u8* source, u8 *destination, u64 length) {
		__builtin_memcpy(destination, source, length);
	}

	void move_memory(u8* source, u8 *destination, u64 length) {
		__builtin_memmove(destination, source, length);
	}

	b8 compare_memory(const u8 *a, const u8 *b, u64 length) {
		return __builtin_memcmp(a, b, length) == 0;
	}

#endif

}
