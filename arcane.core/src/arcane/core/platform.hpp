#if !defined(AR_CORE_PLATFORM_HPP_)
#define AR_CORE_PLATFORM_HPP_ 1

#if defined(__linux__)

/**
 * This macro is defined if the linux operating system is detected.
 */
#	define AR_PLATFORM_OS_LINUX 1
#else
#	error "Unsupported operating system."
#endif

#if defined(__GNUC__)

/**
 * This macro is defined if the GNU Compiler Collection is detected.
 */
#	define AR_PLATFORM_COMPILER_GNU 1
#else
#	error "Unsupported compiler."
#endif

#if defined(AR_PLATFORM_COMPILER_GNU)
#	if defined(__amd64__) || defined(__amd64) || defined(__x86_64__) || defined(__x86_64)

/**
 * This macro is defined if the x86-64 architecture is detected.
 */
#		define AR_PLATFORM_ARCHITECTURE_AMD64 1
#	elif defined(__aarch64__)
#		define AR_PLATFORM_ARCHITECTURE_ARM64 1
#	else
#		error "Unsupported architecture."
#	endif
#endif

#if defined(AR_PLATFORM_COMPILER_GNU)
#	define AR_UNUSED __attribute__((unused))
#	define AR_DISCARD(x) ((void)(x))
#endif

#if defined(__BYTE_ORDER__)
#	if __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
#		define AR_PLATFORM_BYTE_ORDER_LITTLE_ENDIAN 1
#	elif __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
#		define AR_PLATFORM_BYTE_ORDER_BIG_ENDIAN 1
#	else
#		error "Unknown byte order."
#	endif
#else
#	error "Unknown byte order."
#endif

namespace arcane {

#if defined(AR_PLATFORM_COMPILER_GNU)
	using i8 = __INT8_TYPE__;
	constexpr i8 I8_MAX = __INT8_MAX__;

	using i16 = __INT16_TYPE__;
	constexpr i16 I16_MAX = __INT16_MAX__;

	using i32 = __INT32_TYPE__;
	constexpr i32 I32_MAX = __INT32_MAX__;

	using i64 = __INT64_TYPE__;
	constexpr i64 I64_MAX = __INT64_MAX__;

	using u8 = __UINT8_TYPE__;
	constexpr u8 U8_MAX = __UINT8_MAX__;

	using u16 = __UINT16_TYPE__;
	constexpr u16 U16_MAX = __UINT16_MAX__;

	using u32 = __UINT32_TYPE__;
	constexpr u32 U32_MAX = __UINT32_MAX__;

	using u64 = __UINT64_TYPE__;
	constexpr u64 U64_MAX = __UINT64_MAX__;

	using c8 = char;
	using c16 = wchar_t;

	using b8 = __UINT8_TYPE__;
#endif

	using f32 = float;
	using f64 = double;

}

#endif // AR_CORE_PLATFORM_HPP_
