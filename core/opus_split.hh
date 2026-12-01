#pragma once

#include <iterator>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

#include "opus_macros.hh"


namespace opus
{
    inline bool split_short(const std::string &current, std::string &name, std::string &rest);

    inline bool split_long(const std::string &current, std::string &name, std::string &value);

    inline bool split_windows_style(const std::string &current, std::string &name, std::string &value);

    inline std::vector<std::string> split_names(std::string current);

    inline std::vector<std::pair<std::string, std::string>> get_default_flag_values(const std::string &str);

    inline std::tuple<std::vector<std::string>, std::vector<std::string>, std::string> get_names(const std::vector<std::string> &input, bool allow_non_standard = false);
}















































