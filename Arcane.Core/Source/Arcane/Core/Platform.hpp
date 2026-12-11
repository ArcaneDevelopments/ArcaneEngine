#ifndef AR_CORE_PLATFORM_HPP_
#define AR_CORE_PLATFORM_HPP_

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
#endif

namespace Arcane {

#if defined(AR_PLATFORM_COMPILER_GNU)
	using I8 = __INT8_TYPE__;
	constexpr I8 I8_MAX = __INT8_MAX__;

	using I16 = __INT16_TYPE__;
	constexpr I16 I16_MAX = __INT16_MAX__;

	using I32 = __INT32_TYPE__;
	constexpr I32 I32_MAX = __INT32_MAX__;

	using I64 = __INT64_TYPE__;
	constexpr I64 I64_MAX = __INT64_MAX__;

	using U8 = __UINT8_TYPE__;
	constexpr U8 U8_MAX = __UINT8_MAX__;

	using U16 = __UINT16_TYPE__;
	constexpr U16 U16_MAX = __UINT16_MAX__;

	using U32 = __UINT32_TYPE__;
	constexpr U32 U32_MAX = __UINT32_MAX__;

	using U64 = __UINT64_TYPE__;
	constexpr U64 U64_MAX = __UINT64_MAX__;

	using C8 = char;
	using C16 = wchar_t;

	using B8 = __UINT8_TYPE__;
#endif

	using F32 = float;
	using F64 = double;

}

#endif // AR_CORE_PLATFORM_HPP_
