#pragma once

#include <cstddef>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "opus_macros.hh"
#include "opus_tools.hh"

namespace opus
{
#define OPUS_ERROR_DEF(parent, name)                                                                                  \
  protected:                                                                                                           \
    name(std::string ename, std::string msg, int exit_code) : parent(std::move(ename), std::move(msg), exit_code) {}   \
    name(std::string ename, std::string msg, ExitCodes exit_code) : parent(std::move(ename), std::move(msg), exit_code) {} \
                                                                                                                       \
  public:                                                                                                              \
    name(std::string msg, ExitCodes exit_code) : parent(#name, std::move(msg), exit_code) {}                           \
    name(std::string msg, int exit_code) : parent(#name, std::move(msg), exit_code) {}

#define OPUS_ERROR_SIMPLE(name) explicit name(std::string msg) : name(#name, std::move(msg), ExitCodes::name) {}

    enum class OpusExitCodes : int {
        Success = 0,
        IncorrectConstruction = 100,
        BadNameString,
        OptionAlreadyAdded,
        FileError,
        ConversionError,
        ValidationError,
        RequiredError,
        RequiresError,
        ExcludesError,
        ExtrasError,
        ConfigError,
        InvalidError,
        HorribleError,
        OptionNotFound,
        ArgumentMismatch,
        BaseClass = 127
    };


    class OpusError : public std::runtime_error
    {
            int actual_exit_code;
            std::string error_name{"Error"};

        public:
            [[nodiscard]]
            int get_exit_code() const
            {
                return actual_exit_code;
            }
            [[nodiscard]]
            std::string get_name() const
            {
                return error_name;
            }

            OpusError(std::string name, std::string msg, int exit_code = static_cast<int>(OpusExitCodes::BaseClass)) : runtime_error(msg), actual_exit_code(exit_code), error_name(std::move(name))
            {

            }

            OpusError(std::string name, std::string msg, OpusExitCodes exit_code) : OpusError(std::move(name), std::move(msg), static_cast<int>(exit_code))
            {

            }
    };

    class OpusConstructionError : public OpusError
    {
        OPUS_ERROR_DEF(OpusError, OpusConstructionError)
    };

    class OpusIncorrectConstruction : public OpusConstructionError
   {
        OPUS_ERROR_DEF(OpusConstructionError, OpusIncorrectConstruction)
        OPUS_ERROR_SIMPLE(OpusIncorrectConstruction)

        static OpusIncorrectConstruction PositionalFlag(std::string name)
        {
            return OpusIncorrectConstruction("[ ETA ]:" + name + ": Flags cannot be positional");
        }
        static OpusIncorrectConstruction Set0Opt(std::string name)
        {
            return OpusIncorrectConstruction("[ ETA ]:" + name + ": Cannot set 0 expected, use a flag instead");
        }
        static OpusIncorrectConstruction SetFlag(std::string name)
        {
            return OpusIncorrectConstruction("[ ETA ]:" + name + ": Cannot set an expected number for flags");
        }
        static OpusIncorrectConstruction ChangeNotVector(std::string name)
        {
            return OpusIncorrectConstruction("[ ETA ]:" + name + ": You can only change the expected arguments for vectors");
        }
        static OpusIncorrectConstruction AfterMultiOpt(std::string name)
        {
            return OpusIncorrectConstruction("[ ETA ]:" + name + ": You can't change expected arguments after you've changed the multi option policy!");
        }
        static OpusIncorrectConstruction MissingOption(std::string name)
        {
            return OpusIncorrectConstruction("Option " + name + " is not defined");
        }
        static OpusIncorrectConstruction MultiOptionPolicy(std::string name)
        {
            return OpusIncorrectConstruction("[ ETA ]:" + name + ": multi_option_policy only works for flags and exact value options");
        }
    };

    class OpusBadNameString : public OpusConstructionError
    {
        CLI11_ERROR_DEF(OpusConstructionError, OpusBadNameString)
        CLI11_ERROR_SIMPLE(OpusBadNameString)

        static OpusBadNameString OneCharName(std::string name)
        {
            return OpusBadNameString("Invalid one char name: " + name);
        }
        static OpusBadNameString MissingDash(std::string name)
        {
            return OpusBadNameString("Long names strings require 2 dashes " + name);
        }
        static OpusBadNameString BadLongName(std::string name)
        {
            return OpusBadNameString("Bad long name: " + name);
        }
        static OpusBadNameString BadPositionalName(std::string name)
        {
            return OpusBadNameString("Invalid positional Name: " + name);
        }
        static OpusBadNameString ReservedName(std::string name)
        {
            return OpusBadNameString("Names '-','--','++' are reserved and not allowed as option names " + name);
        }
        static OpusBadNameString MultiPositionalNames(std::string name)
        {
            return OpusBadNameString("Only one positional name allowed, remove: " + name);
        }
    };

    class OpusOptionAlreadyAdded : public OpusConstructionError
    {
        OPUS_ERROR_DEF(OpusConstructionError, OpusOptionAlreadyAdded)

        explicit OpusOptionAlreadyAdded(std::string name): OpusOptionAlreadyAdded(name + " is already added", OpusExitCodes::OptionAlreadyAdded)
        {

        }
        static OpusOptionAlreadyAdded Requires(std::string name, std::string other)
        {
            return {name + " requires " + other, OpusExitCodes::OptionAlreadyAdded};
        }

        static OpusOptionAlreadyAdded Excludes(std::string name, std::string other)
        {
            return {name + " excludes " + other, OpusExitCodes::OptionAlreadyAdded};
        }
    };


    class OpusParseError : public OpusError
    {
        OPUS_ERROR_DEF(OpusError, OpusParseError)
    };


    class OpusSuccess : public OpusParseError
    {
        OPUS_ERROR_DEF(OpusParseError, OpusSuccess)
        OpusSuccess() : OpusSuccess("Successfully completed, should be caught and quit", OpusExitCodes::Success)
        {

        }
    };

    class OpusCallForHelp : public OpusSuccess
    {
        OPUS_ERROR_DEF(OpusSuccess, OpusCallForHelp)
        OpusCallForHelp() : OpusCallForHelp("This should be caught in your main function, see examples", OpusExitCodes::Success)
        {

        }
    };

    class OpusCallForAllHelp : public OpusSuccess
    {
        OPUS_ERROR_DEF(OpusSuccess, OpusCallForAllHelp)
        OpusCallForAllHelp(): OpusCallForAllHelp("This should be caught in your main function, see examples", OpusExitCodes::Success)
        {

        }
    };

    class OpusCallForVersion : public OpusSuccess
    {
        OPUS_ERROR_DEF(OpusSuccess, OpusCallForVersion)
        OpusCallForVersion(): OpusCallForVersion("This should be caught in your main function, see examples", OpusExitCodes::Success)
        {

        }
    };

    class OpusRuntimeError : public OpusParseError
    {
        OPUS_ERROR_DEF(OpusParseError, OpusRuntimeError)
        explicit OpusRuntimeError(int exit_code = 1) : OpusRuntimeError("Runtime error", exit_code)
        {

        }
    };

    class OpusFileError : public OpusParseError
    {
        OPUS_ERROR_DEF(OpusParseError, OpusFileError)
        OPUS_ERROR_SIMPLE(OpusFileError)

        static OpusFileError Missing(std::string name)
        {
            return OpusFileError(name + " was not readable (missing?)");
        }
    };

    class OpusConversionError : public OpusParseError
    {
        OPUS_ERROR_DEF(OpusParseError, OpusConversionError)
        OPUS_ERROR_SIMPLE(OpusConversionError)

        OpusConversionError(std::string member, std::string name): OpusConversionError("The value " + member + " is not an allowed value for " + name)
        {

        }
        OpusConversionError(std::string name, std::vector<std::string> results): OpusConversionError("Could not convert: " + name + " = " + join(results))
        {

        }

        static OpusConversionError TooManyInputsFlag(std::string name)
        {
            return OpusConversionError(name + ": too many inputs for a flag");
        }
        static OpusConversionError TrueFalse(std::string name)
        {
            return OpusConversionError(name + ": Should be true/false or a number");
        }
    };

    class OpusValidationError : public OpusParseError
    {
        OPUS_ERROR_DEF(OpusParseError, OpusValidationError)
        OPUS_ERROR_SIMPLE(OpusValidationError)

        explicit OpusValidationError(std::string name, std::string msg) : OpusValidationError(name + ": " + msg)
        {

        }
    };

    class OpusRequiredError : public OpusParseError
    {
        OPUS_ERROR_DEF(OpusParseError, OpusRequiredError)
        explicit OpusRequiredError(std::string name) : OpusRequiredError(name + " is required", OpusExitCodes::RequiredError)
        {

        }

        static OpusRequiredError Subcommand(std::size_t min_subcom)
        {
            if(min_subcom == 1)
            {
                return OpusRequiredError("A subcommand");
            }
            return {"Requires at least " + std::to_string(min_subcom) + " subcommands", OpusExitCodes::RequiredError};
        }
        static OpusRequiredErrorOption(std::size_t min_option, std::size_t max_option, std::size_t used, const std::string &option_list)
        {
            if((min_option == 1) && (max_option == 1) && (used == 0))
            {
                return OpusRequiredError("Exactly 1 option from [" + option_list + "]");
            }
            if((min_option == 1) && (max_option == 1) && (used > 1))
            {
                return {"Exactly 1 option from [" + option_list + "] is required but " + std::to_string(used) + " were given",OpusExitCodes::RequiredError};
            }
            if((min_option == 1) && (used == 0))
            {
                return OpusRequiredError("At least 1 option from [" + option_list + "]");
            }
            if(used < min_option)
            {
                return {"Requires at least " + std::to_string(min_option) + " options used but only " + std::to_string(used) + " were given from [" + option_list + "]", OpusExitCodes::RequiredError};
            }
            if(max_option == 1)
            {
                return {"Requires at most 1 options be given from [" + option_list + "]", OpusExitCodes::RequiredError}
            }

            return {"Requires at most " + std::to_string(max_option) + " options be used but " + std::to_string(used) +" were given from [" + option_list + "]",OpusExitCodes::RequiredError};
        }
    };

    class OpusArgumentMismatch : public OpusParseError
    {
        OPUS_ERROR_DEF(OpusParseError, OpusArgumentMismatch)
        OPUS_ERROR_SIMPLE(OpusArgumentMismatch)

        OpusArgumentMismatch(std::string name, int expected, std::size_t received): OpusArgumentMismatch(expected > 0 ? ("Expected exactly " + std::to_string(expected) + " arguments to " + name +", got " + std::to_string(received)): ("Expected at least " + std::to_string(-expected) + " arguments to " + name +", got " + std::to_string(received)),OpusExitCodes::ArgumentMismatch)
        {

        }

        static OpusArgumentMismatch AtLeast(std::string name, int num, std::size_t received)
        {
            return OpusArgumentMismatch(name + ": At least " + std::to_string(num) + " required but received " +std::to_string(received));
        }
        static OpusArgumentMismatch AtMost(std::string name, int num, std::size_t received)
        {
            return OpusArgumentMismatch(name + ": At most " + std::to_string(num) + " required but received " +std::to_string(received));
        }
        static OpusArgumentMismatch TypedAtLeast(std::string name, int num, std::string type)
        {
            return OpusArgumentMismatch(name + ": " + std::to_string(num) + " required " + type + " missing");
        }
        static OpusArgumentMismatch FlagOverride(std::string name) {
            return OpusArgumentMismatch(name + " was given a disallowed flag override");
        }
        static OpusArgumentMismatch PartialType(std::string name, int num, std::string type)
        {
            return OpusArgumentMismatch(name + ": " + type + " only partially specified: " + std::to_string(num) +" required for each element");
        }
    };

    class OpusRequiresError : public OpusParseError
    {
        OPUS_ERROR_DEF(ParseError, OpusRequiresError)
        OpusRequiresError(std::string curname, std::string subname): OpusRequiresError(curname + " requires " + subname, OpusExitCodes::RequiresError)
        {

        }
    };

    class OpusExcludesError : public OpusParseError
    {
        OPUS_ERROR_DEF(OpusParseError, OpusExcludesError)
        OpusExcludesError(std::string curname, std::string subname): OpusExcludesError(curname + " excludes " + subname, OpusExitCodes::ExcludesError)
        {

        }
    };

    class OpusExtrasError : public OpusParseError
    {
        OPUS_ERROR_DEF(OpusParseError, OpusExtrasError)

        explicit OpusExtrasError(std::vector<std::string> args): OpusExtrasError((args.size() > 1 ? "The following arguments were not expected: ": "The following argument was not expected: ") + join(args, " "),OpusExitCodes::ExtrasError) {}

        OpusExtrasError(const std::string &name, std::vector<std::string> args): OpusExtrasError((name.empty() ? std::string{} : name + ": ") +(args.size() > 1 ? "The following arguments were not expected: ": "The following argument was not expected: ") +join(args, " "),OpusExitCodes::ExtrasError)
        {

        }
    };

    class OpusConfigError : public OpusParseError
    {
        OPUS_ERROR_DEF(OpusParseError, OpusConfigError)
        OPUS_ERROR_SIMPLE(OpusConfigError)

        static OpusConfigError OpusExtras(std::string item)
        {
            return OpusConfigError("INI was not able to parse " + item);
        }

        static OpusConfigError NotConfigurable(std::string item)
        {
            return OpusConfigError(item + ": This option is not allowed in a configuration file");
        }
    };

    class OpusInvalidError : public OpusParseError
    {
        OPUS_ERROR_DEF(OpusParseError, OpusInvalidError)

        explicit OpusInvalidError(std::string name): OpusInvalidError(name + ": Too many positional arguments with unlimited expected args", OpusExitCodes::InvalidError)
        {
        }
    };

    class OpusHorribleError : public OpusParseError
    {
        OPUS_ERROR_DEF(OpusParseError, OpusHorribleError)
        OPUS_ERROR_SIMPLE(OpusHorribleError)
    };

    class OpusOptionNotFound : public OpusError
    {
        OPUS_ERROR_DEF(OpusError, OpusOptionNotFound)

        explicit OpusOptionNotFound(std::string name) : OpusOptionNotFound(name + " not found", OpusExitCodes::OptionNotFound)
        {

        }
    };

#undef OPUS_ERROR_DEF
#undef OPUS_ERROR_SIMPLE


}
















































