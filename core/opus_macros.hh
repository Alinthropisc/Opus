#pragma once



// The following version macro is very similar to the one in pybind11
#if !(defined(_MSC_VER) && __cplusplus == 199711L) && !defined(__INTEL_COMPILER)
#if __cplusplus >= 201402L
#define OPUS_CPP14
#if __cplusplus >= 201703L
#define OPUS_CPP17
#if __cplusplus > 201703L
#define OPUS_CPP20
#if __cplusplus > 202002L
#define OPUS_CPP23
#if __cplusplus > 202302L
#define OPUS_CPP26
#endif
#endif
#endif
#endif
#endif
#elif defined(_MSC_VER) && __cplusplus == 199711L
// MSVC sets _MSVC_LANG rather than __cplusplus (supposedly until the standard was fully implemented)
// Unless you use the /Zc:__cplusplus flag on Visual Studio 2017 15.7 Preview 3 or newer
#if _MSVC_LANG >= 201402L
#define OPUS_CPP14
#if _MSVC_LANG > 201402L && _MSC_VER >= 1910
#define OPUS_CPP17
#if _MSVC_LANG > 201703L && _MSC_VER >= 1910
#define OPUS_CPP20
#if _MSVC_LANG > 202002L && _MSC_VER >= 1922
#define OPUS_CPP23
#endif
#endif
#endif
#endif
#endif

#if defined(OPUS_CPP14)
#define OPUS_DEPRECATED(reason) [[deprecated(reason)]]
#elif defined(_MSC_VER)
#define OPUS_DEPRECATED(reason) __declspec(deprecated(reason))
#else
#define OPUS_DEPRECATED(reason) __attribute__((deprecated(reason)))
#endif

// GCC < 10 doesn't ignore this in unevaluated contexts
#if !defined(OPUS_CPP17) || (defined(__GNUC__) && !defined(__llvm__) && !defined(__INTEL_COMPILER) && __GNUC__ < 10 && __GNUC__ > 4)
#define OPUS_NODISCARD
#else
#define OPUS_NODISCARD [[nodiscard]]
#endif

/** detection of rtti */
#ifndef OPUS_USE_STATIC_RTTI
#if defined(_MSC_VER)
#if defined(_CPPRTTI)
#define OPUS_USE_STATIC_RTTI 0
#else
#define OPUS_USE_STATIC_RTTI 1
#endif
#elif defined(__cpp_rtti)
#define OPUS_USE_STATIC_RTTI 0
#elif defined(__GXX_RTTI)
#define OPUS_USE_STATIC_RTTI 0
#else
#define OPUS_USE_STATIC_RTTI 1
#endif
#endif

/** <filesystem> availability */
#if defined OPUS_CPP17 && defined __has_include && !defined OPUS_HAS_FILESYSTEM
#if __has_include(<filesystem>)
// Filesystem cannot be used if targeting macOS < 10.15
#if defined __MAC_OS_X_VERSION_MIN_REQUIRED && __MAC_OS_X_VERSION_MIN_REQUIRED < 101500
#define OPUS_HAS_FILESYSTEM 0
#elif defined(__wasi__)
// As of wasi-sdk-14, filesystem is not implemented
#define OPUS_HAS_FILESYSTEM 0
#else
#include <filesystem>
#if defined __cpp_lib_filesystem && __cpp_lib_filesystem >= 201703
#if defined _GLIBCXX_RELEASE && _GLIBCXX_RELEASE >= 9
#define OPUS_HAS_FILESYSTEM 1
#elif defined(__GLIBCXX__)
// if we are using gcc and Version <9 default to no filesystem
#define OPUS_HAS_FILESYSTEM 0
#else
#define OPUS_HAS_FILESYSTEM 1
#endif
#else
#define OPUS_HAS_FILESYSTEM 0
#endif
#endif
#endif
#endif

/** <codecvt> availability (the header is only included where it is used) */
#ifndef OPUS_HAS_CODECVT
#if defined OPUS_CPP17 && defined __has_include
#if __has_include(<version>)
#include <version>
#endif
#endif
#if defined(OPUS_CPP26)
#define OPUS_HAS_CODECVT 0
// libc++ reports the wstring_convert deprecation inside its own header, where a pragma cannot silence it
#elif defined(OPUS_CPP17) && defined(_LIBCPP_VERSION)
#define OPUS_HAS_CODECVT 0
#elif defined(__GNUC__) && !defined(__llvm__) && !defined(__INTEL_COMPILER) && __GNUC__ < 5
#define OPUS_HAS_CODECVT 0
#else
#define OPUS_HAS_CODECVT 1
#endif
#endif

/** rtti enabled */
#ifndef OPUS_HAS_RTTI
#if defined(__GXX_RTTI) && __GXX_RTTI == 1
// gcc
#define OPUS_HAS_RTTI 1
#elif defined(_CPPRTTI) && _CPPRTTI == 1
// msvc
#define OPUS_HAS_RTTI 1
#elif defined(__NO_RTTI__) && __NO_RTTI__ == 1
// intel
#define OPUS_HAS_RTTI 0
#elif defined(__has_feature)
// clang and other newer compilers
#if __has_feature(cxx_rtti)
#define OPUS_HAS_RTTI 1
#else
#define OPUS_HAS_RTTI 0
#endif
#elif defined(__RTTI) || defined(__INTEL_RTTI__)
// more intel and some other compilers
#define OPUS_HAS_RTTI 1
#else
#define OPUS_HAS_RTTI 0
#endif
#endif

/** disable deprecations */
#if defined(__GNUC__)  // GCC or clang
#define OPUS_DIAGNOSTIC_PUSH _Pragma("GCC diagnostic push")
#define OPUS_DIAGNOSTIC_POP _Pragma("GCC diagnostic pop")

#define OPUS_DIAGNOSTIC_IGNORE_DEPRECATED _Pragma("GCC diagnostic ignored \"-Wdeprecated-declarations\"")

#elif defined(_MSC_VER)
#define OPUS_DIAGNOSTIC_PUSH __pragma(warning(push))
#define OPUS_DIAGNOSTIC_POP __pragma(warning(pop))

#define OPUS_DIAGNOSTIC_IGNORE_DEPRECATED __pragma(warning(disable : 4996))

#else
#define OPUS_DIAGNOSTIC_PUSH
#define OPUS_DIAGNOSTIC_POP

#define OPUS_DIAGNOSTIC_IGNORE_DEPRECATED

#endif

/** Inline macro **/
#ifdef OPUS_COMPILE
#define OPUS_INLINE
#else
#define OPUS_INLINE inline
#endif

/** Module inline to support module operations**/
#if defined OPUS_CPP17
#define OPUS_MODULE_INLINE inline
#else
#define OPUS_MODULE_INLINE static
#endif

















































