#pragma once

#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <functional>
#include <iterator>
#include <limits>
#include <sstream>
#include <string>
#include <type_traits>
#include <utility>

#include "opus_errors.hh"
#include "opus_macros.hh"
#include "opus_type.hh"
#include "opus_tools.hh"

#if defined OPUS_HAS_FILESYSTEM && OPUS_HAS_FILESYSTEM > 0
#include <filesystem>
#else
#include <sys/stat.h>
#include <sys/types.h>
#endif


namespace opus
{
    class OpusOption;

    class OpusValidator
    {
        protected:
            std::function<std::string()> desc_function_{[]() {
                return std::string{};
            }};
            std::function<std::string(std::string &)> func_{[](std::string &) {
                return std::string{};
            }};
            std::string name_{};
            int application_index_ = -1;
            bool active_{true};
            bool non_modifying_{false};

            OpusValidator(std::string validator_desc, std::function<std::string(std::string &)> func);

        public:
            OpusValidator() = default;

            explicit OpusValidator(std::string validator_desc): desc_function_([validator_desc]() {
                return validator_desc;
            }){}

            OpusValidator(std::function<std::string(std::string &)> op, std::string validator_desc, std::string validator_name = "");

            OpusValidator &operation(std::function<std::string(std::string &)> op)
            {
                func_ = std::move(op);
                return *this;
            }

            std::string operator()(std::string &str) const;

            std::string operator()(const std::string &str) const;

            OpusValidator &description(std::string validator_desc)
            {
                desc_function_ = [validator_desc]() {
                    return validator_desc;
                };
                return *this;
            }

            [[nodiscard]]
            OpusValidator description(std::string validator_desc) const;

            [[nodiscard]]
            std::string get_description() const;

            OpusValidator &name(std::string validator_name)
            {
                name_ = std::move(validator_name);
                return *this;
            }

        [[nodiscard]]
        OpusValidator name(std::string validator_name) const;
        /// Get the name of the Validator
        [[nodiscard]]
        const std::string &get_name() const
        {
            return name_;
        }
        /// Specify whether the Validator is active or not
        OpusValidator &active(bool active_val = true)
        {
            active_ = active_val;
            return *this;
        }
        /// Specify whether the Validator is active or not
        [[nodiscard]]
        OpusValidator active(bool active_val = true) const;

        /// Specify whether the Validator can be modifying or not
        OpusValidator &non_modifying(bool no_modify = true)
        {
            non_modifying_ = no_modify;
            return *this;
        }
        /// Specify the application index of a validator
        OpusValidator &application_index(int app_index)
        {
            application_index_ = app_index;
            return *this;
        }

        [[nodiscard]]
        OpusValidator application_index(int app_index) const;

        [[nodiscard]]
        int get_application_index() const
        {
            return application_index_;
        }

        [[nodiscard]]
        bool get_active() const
        {
            return active_;
        }

        [[nodiscard]]
        bool get_modifying() const
        {
            return !non_modifying_;
        }

        OpusValidator operator&(const OpusValidator &other) const;

        OpusValidator operator|(const OpusValidator &other) const;

        OpusValidator operator!() const;

        private:
            void _merge_description(const OpusValidator &val1, const OpusValidator &val2, const std::string &merger);
    };

    using OpusCustomValidator = OpusValidator;

    enum class OpusPathType : std::uint8_t {
        nonexistent,
        file,
        directory,
    };

    inline OpusPathType check_path(const char *file) noexcept;


    class OpusExistingFileValidator : public OpusValidator
    {
        public:
            OpusExistingFileValidator();
    };

    class OpusExistingDirectoryValidator : public OpusValidator
    {
        public:
            OpusExistingDirectoryValidator();
    };

    class OpusExistingPathValidator : public OpusValidator
    {
        public:
            OpusExistingPathValidator();
    };

    class OpusNonexistentPathValidator : public OpusValidator
    {
        public:
            OpusNonexistentPathValidator();
    };

    class OpusEscapedStringTransformer : public OpusValidator
    {
        public:
            OpusEscapedStringTransformer();
    };

    template <typename T> inline bool is_nan(T value, std::true_type)
    {
        return std::isnan(value);
    }

    template <typename T> inline bool is_nan(const T &, std::false_type)
    {
        return false;
    }

    template <typename T> inline bool is_nan(const T &value)
    {
        return is_nan(value, std::is_floating_point<T>{});
    }

    inline const OpusExistingFileValidator ExistingFile;

    inline const OpusExistingDirectoryValidator ExistingDirectory;

    inline const OpusExistingPathValidator ExistingPath;

    inline const OpusNonexistentPathValidator NonexistentPath;

    inline const OpusEscapedStringTransformer EscapedString;

    class OpusFileOnDefaultPath : public OpusValidator
    {
        public:
            explicit OpusFileOnDefaultPath(std::string default_path, bool enableErrorReturn = true);
    };

    class OpusRange : public OpusValidator
    {
        public:
            template <typename T> OpusRange(T min_val, T max_val, const std::string &validator_name = std::string{}) : OpusValidator(validator_name)
            {
                if(is_nan(min_val) || is_nan(max_val))
                {
                    throw OpusValidationError("Range endpoints must not be NaN");
                }
                if(validator_name.empty())
                {
                    std::stringstream out;
                    out << type_name<T>() << " in [" << min_val << " - " << max_val << "]";
                    description(out.str());
                }

                func_ = [min_val, max_val](std::string &input) {
                    T val;
                    bool converted = lexical_cast(input, val);

                    if((!converted) || is_nan(val) || (val < min_val || val > max_val))
                    {
                        std::stringstream out;
                        out << "Value " << input << " not in range [";
                        out << min_val << " - " << max_val << "]";
                        return out.str();
                    }
                    return std::string{};
                };
            }

            template <typename T> explicit OpusRange(T max_val, const std::string &validator_name = std::string{}): OpusRange(static_cast<T>(0), max_val, validator_name)
            {

            }
    };


    inline const OpusRange OpusNonNegativeNumber((std::numeric_limits<double>::max)(), "NONNEGATIVE");

    inline const OpusRange OpusPositiveNumber((std::numeric_limits<double>::denorm_min)(), (std::numeric_limits<double>::max)(), "POSITIVE");

    template <typename T> inline typename std::enable_if<std::is_signed<T>::value, bool>::type overflowCheck(const T &a, const T &b)
    {
        if((a > 0) == (b > 0))
        {
            return ((std::numeric_limits<T>::max)() / (std::abs)(a) < (std::abs)(b));
        }
        return ((std::numeric_limits<T>::min)() / (std::abs)(a) > -(std::abs)(b));
    }

    template <typename T> inline typename std::enable_if<!std::is_signed<T>::value, bool>::type overflowCheck(const T &a, const T &b)
    {
        return ((std::numeric_limits<T>::max)() / a < b);
    }

    template <typename T> typename std::enable_if<std::is_integral<T>::value, bool>::type checked_multiply(T &a, T b)
    {
        if(a == 0 || b == 0 || a == 1 || b == 1)
        {
            a *= b;
            return true;
        }

        if(a == (std::numeric_limits<T>::min)() || b == (std::numeric_limits<T>::min)())
        {
            return false;
        }

        if(overflowCheck(a, b))
        {
            return false;
        }
        a *= b;
        return true;
    }

    template <typename T> typename std::enable_if<std::is_floating_point<T>::value, bool>::type checked_multiply(T &a, T b)
    {
        T c = a * b;

        if(std::isinf(c) && !std::isinf(a) && !std::isinf(b))
        {
            return false;
        }
        a = c;
        return true;
    }

    inline std::pair<std::string, std::string> split_program_name(std::string commandline);
}














































