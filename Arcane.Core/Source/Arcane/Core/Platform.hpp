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
#		define AR_PLATFORM_ARCHITECTURE_X86_64 1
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
	using I16 = __INT16_TYPE__;
	using I32 = __INT32_TYPE__;
	using I64 = __INT64_TYPE__;

	using U8 = __UINT8_TYPE__;
	using U16 = __UINT16_TYPE__;
	using U32 = __UINT32_TYPE__;
	using U64 = __UINT64_TYPE__;

	using C8 = char;
	using C16 = wchar_t;

	using B8 = __UINT8_TYPE__;
#endif

	using F32 = float;
	using F64 = double;

}

#endif // AR_CORE_PLATFORM_HPP_
