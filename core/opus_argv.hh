#pragma once

#include <string>
#include <vector>

#include "opus_macros.hh"

namespace opus
{
#ifdef _WIN32
    inline std::vector<std::string> compute_win32_argv();
#endif
}


















































