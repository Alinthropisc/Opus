cmake_minimum_required(VERSION 4.2)
project(opus)

set(CMAKE_CXX_STANDARD 23)

add_library(opus STATIC library.cpp
        core/opus_app.hh
        core/opus_argv.hh
        config/opus_config.hh
        core/opus_fwd.hh
        core/opus_errors.hh
        core/opus_encoding.hh
        core/opus.hh
        core/opus_validators.hh
        core/opus_formatter.hh
        core/opus_macros.hh
        core/opus_option.hh
        core/opus_tools.hh
        core/opus_split.hh
        core/opus_timer.hh
        core/opus_version.hh
        core/opus_type.hh
        core/opus_extra.hh)
