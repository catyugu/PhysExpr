#pragma once

// CEXPR_SHARED is published by the build system when the library is built
// as a shared library; CEXPR_EXPORTS only while compiling its own sources.
//
// Public headers must stay ASCII-only: MSVC parses a source file in the system
// code page unless /utf-8 is given, and consumers do not inherit our own flags,
// so a non-ASCII comment here breaks their build.
#if defined(_WIN32) && defined(CEXPR_SHARED)
#if defined(CEXPR_EXPORTS)
#define CEXPR_API __declspec(dllexport)
#else
#define CEXPR_API __declspec(dllimport)
#endif
#elif defined(CEXPR_SHARED) && (defined(__GNUC__) || defined(__clang__))
// ELF/Mach-O export every symbol by default; the CXX_VISIBILITY_PRESET hidden
// target property flips that, so every public type and function must carry
// CEXPR_API.
#define CEXPR_API __attribute__((visibility("default")))
#else
#define CEXPR_API
#endif
