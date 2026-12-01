#ifndef AR_CORE_PLATFORM_HPP_
#define AR_CORE_PLATFORM_HPP_

#if defined(__linux__)
#	define AR_PLATFORM_OS_LINUX 1
#else
#	error "Unsupported operating system."
#endif

#if defined(__GNUC__)
#	define AR_PLATFORM_COMPILER_GNU 1
#else
#	error "Unsupported compiler."
#endif

#if defined(AR_PLATFORM_COMPILER_GNU)
#	if defined(__amd64__) || defined(__amd64) || defined(__x86_64__) || defined(__x86_64)
#		define AR_PLATFORM_ARCHITECTURE_AMD64 1
#	else
#		error "Unsupported architecture."
#	endif
#endif

namespace Arcane { }

#endif // AR_CORE_PLATFORM_HPP_
