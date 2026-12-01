#pragma once

#include <cstddef>
#include <string>

#if defined(OPUS_CPP17) || (defined(OPUS_HAS_FILESYSTEM) && OPUS_HAS_FILESYSTEM > 0)
#include <string_view>
#if defined OPUS_HAS_FILESYSTEM && OPUS_HAS_FILESYSTEM > 0
#include <filesystem>
#endif
#endif

#include "opus_macros.hh"


namespace opus
{
    inline std::string narrow(const std::wstring &str);
    inline std::string narrow(const wchar_t *str);
    inline std::string narrow(const wchar_t *str, std::size_t size);

    inline std::wstring widen(const std::string &str);
    inline std::wstring widen(const char *str);
    inline std::wstring widen(const char *str, std::size_t size);

#ifdef OPUS_CPP17
    inline std::string narrow(std::wstring_view str);
    inline std::wstring widen(std::string_view str);
#endif

#if defined OPUS_HAS_FILESYSTEM && OPUS_HAS_FILESYSTEM > 0
    inline std::filesystem::path to_path(std::string_view str);
#endif

}

















































