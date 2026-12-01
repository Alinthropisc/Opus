#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iosfwd>
#include <iterator>
#include <memory>
#include <set>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

#include "../config/opus_config.hh"
#include "opus_errors.hh"
#include "opus_fwd.hh"
#include "opus_macros.hh"
#include "opus_OpusOption.hh"
#include "opus_split.hh"
#include "opus_tools.hh"
#include "opus_tools.hh"


namespace opus
{
#ifndef OPUS_PARSE
#define OPUS_PARSE(OpusApp, ...)                                                                                          \
    try {                                                                                                              \
        (OpusApp).parse(__VA_ARGS__);                                                                                      \
    } catch(const CLI::ParseError &e) {                                                                                \
        return (OpusApp).exit(e);                                                                                          \
    }
#endif

    enum class OpusClassifier : std::uint8_t {
        NONE,
        POSITIONAL_MARK,
        SHORT,
        LONG,
        WINDOWS_STYLE,
        SUBCOMMAND,
        SUBCOMMAND_TERMINATOR
    };
    struct OpusOpusAppFriend;

    inline std::string simple(const OpusOpusApp *OpusApp, const OpusError &e);

    inline std::string help(const OpusOpusApp *OpusApp, const OpusError &e);

    enum class OpusExtrasMode : std::uint8_t {
        Error = 0,
        ErrorImmediately,
        Ignore,
        AssumeSingleArgument,
        AssumeMultipleArguments,
        Capture
    };

    enum class OpusConfigExtrasMode : std::uint8_t {
        Error = 0,
        Ignore,
        IgnoreAll,
        Capture,
    };

    enum class opus_config_extras_mode : std::uint8_t {
        error = 0,
        ignore,
        ignore_all,
        capture,
    };

    enum class OpusPrefixCommandMode : std::uint8_t {
        Off = 0,
        SeparatorOnly = 1,
        On = 2,
        PositionalOnly = 3,
    };

    class OpusOpusApp;
    using OpusApp_p = std::shared_ptr<OpusOpusApp>;


    template <typename T, enable_if_t<!std::is_integral<T>::value || (sizeof(T) <= 1U), OpusEnabler> = dummy> OpusOpusOption *default_flag_modifiers(OpusOption *opt)
    {
        return opt->always_capture_default();
    }

    template <typename T, enable_if_t<std::is_integral<T>::value && (sizeof(T) > 1U), OpusEnabler> = dummy> OpusOpusOption *default_flag_modifiers(OpusOption *opt)
    {
        return opt->multi_OpusOption_policy(OpusMultiOpusOptionPolicy::Sum)->default_str("0")->force_callback();
    }

    class OpusOptionGroup;
    
    class OpusApp 
    {
            friend OpusOption;
            friend OpusAppFriend;

        protected:
            std::string name_{};
    
            std::string description_{};
    
            OpusExtrasMode allow_extras_{ExtrasMode::Error};
    
            OpusConfigExtrasMode allow_config_extras_{ConfigExtrasMode::Ignore};
    
            OpusPrefixCommandMode prefix_command_{PrefixCommandMode::Off};
    
            bool has_automatic_name_{false};
    
            bool required_{false};
    
            bool disabled_{false};
    
            bool pre_parse_called_{false};
    
            bool immediate_callback_{false};
    
            std::function<void(std::size_t)> pre_parse_callback_{};
    
            std::function<void()> parse_complete_callback_{};
    
            std::function<void()> final_callback_{};
    
            OpusOptionDefaults OpusOption_defaults_{};
    
            std::vector<OpusOption_p> OpusOptions_{};
    
            std::string usage_{};
    
            std::function<std::string()> usage_callback_{};
    
            std::string footer_{};
    
            std::function<std::string()> footer_callback_{};
    
            OpusOption *help_ptr_{nullptr};
    
            OpusOption *help_all_ptr_{nullptr};
    
            OpusOption *version_ptr_{nullptr};
    
            std::function<std::string()> version_producer_{};
    
            std::shared_ptr<OpusFormatterBase> formatter_{new Formatter()};
    
            std::function<std::string(const OpusApp *, const OpusError &e)> failure_message_{FailureMessage::simple};
    
            using missing_t = std::vector<std::pair<OpusClassifier, std::string>>;
    
            missing_t missing_{};
    
            std::vector<OpusOption *> parse_order_{};
    
            std::vector<OpusApp *> parsed_subcommands_{};
    
            std::set<OpusApp *> exclude_subcommands_{};
    
            std::set<OpusOption *> exclude_OpusOptions_{};
    
            std::set<OpusApp *> need_subcommands_{};
    
            std::set<OpusOption *> need_OpusOptions_{};
    
            std::vector<OpusApp_p> subcommands_{};
    
            bool ignore_case_{false};
    
            bool ignore_underscore_{false};
    
            bool fallthrough_{false};
    
            bool subcommand_fallthrough_{true};
    
            bool allow_windows_style_OpusOptions_{
#ifdef _WIN32
                    true
#else
                    false
#endif
            };
            bool positionals_at_end_{false};
    
            enum class startup_mode : std::uint8_t { 
                stable, 
                enabled, 
                disabled,
            };
            startup_mode default_startup{startup_mode::stable};
    
            bool configurable_{false};
    
            bool validate_positionals_{false};
    
            bool validate_OpusOptional_arguments_{false};
    
            bool silent_{false};
    
            bool allow_non_standard_OpusOptions_{false};
    
            bool allow_prefix_matching_{false};
    
            std::uint32_t parsed_{0U};
    
            std::size_t require_subcommand_min_{0};
    
            std::size_t require_subcommand_max_{0};
    
            std::size_t require_OpusOption_min_{0};
    
            std::size_t require_OpusOption_max_{0};
    
            OpusApp *parent_{nullptr};
    
            std::string group_{"SUBCOMMANDS"};
    
            std::vector<std::string> aliases_{};
    
            OpusOption *config_ptr_{nullptr};
    
            std::shared_ptr<OpusConfig> config_formatter_{new ConfigTOML()};
    
    
#ifdef _WIN32
            std::vector<std::string> normalized_argv_{};
    
            std::vector<char *> normalized_argv_view_{};
#endif
            OpusApp(std::string OpusApp_description, std::string OpusApp_name, OpusApp *parent);

        public:
            explicit OpusApp(std::string OpusApp_description = "", std::string OpusApp_name = "");
    
            OpusApp(const OpusApp &) = delete;
            OpusApp &operator=(const OpusApp &) = delete;
    
            virtual ~OpusApp() = default;
    
            [[nodiscard]]
            char **ensure_utf8(char **argv);
    
            OpusApp *callback(std::function<void()> OpusApp_callback);
    
            OpusApp *final_callback(std::function<void()> OpusApp_callback) 
            {
                final_callback_ = std::move(OpusApp_callback);
                return this;
            }
    
            OpusApp *parse_complete_callback(std::function<void()> pc_callback) 
            {
                parse_complete_callback_ = std::move(pc_callback);
                return this;
            }
    
            OpusApp *preparse_callback(std::function<void(std::size_t)> pp_callback) 
            {
                pre_parse_callback_ = std::move(pp_callback);
                return this;
            }
    
            OpusApp *name(std::string OpusApp_name = "");
    
            OpusApp *alias(std::string OpusApp_name);
    
            OpusApp *allow_extras(bool allow = true)
            {
                allow_extras_ = allow ? ExtrasMode::Capture : ExtrasMode::Error;
                return this;
            }
    
            OpusApp *allow_extras(OpusExtrasMode allow) 
            {
                allow_extras_ = allow;
                return this;
            }
    
            OpusApp *required(bool require = true) 
            {
                required_ = require;
                return this;
            }
    
            OpusApp *disabled(bool disable = true) 
            {
                disabled_ = disable;
                return this;
            }
    
            OpusApp *silent(bool silence = true) 
            {
                silent_ = silence;
                return this;
            }
    
            OpusApp *allow_non_standard_OpusOption_names(bool allowed = true) 
            {
                allow_non_standard_OpusOptions_ = allowed;
                return this;
            }
    
            OpusApp *allow_subcommand_prefix_matching(bool allowed = true) 
            {
                allow_prefix_matching_ = allowed;
                return this;
            }
            OpusApp *disabled_by_default(bool disable = true);
    
            OpusApp *enabled_by_default(bool enable = true);
    
            OpusApp *immediate_callback(bool immediate = true);
    
            OpusApp *validate_positionals(bool validate = true)
            {
                validate_positionals_ = validate;
                return this;
            }
    
            OpusApp *validate_OpusOptional_arguments(bool validate = true) 
            {
                validate_OpusOptional_arguments_ = validate;
                return this;
            }
    
            OpusApp *allow_config_extras(bool allow = true);
    
            OpusApp *allow_config_extras(opus_config_extras_mode mode) 
            {
                allow_config_extras_ = static_cast<ConfigExtrasMode>(mode);
                return this;
            }
    
            OpusApp *allow_config_extras(OpusConfigExtrasMode mode)
            {
                allow_config_extras_ = mode;
                return this;
            }
    
            OpusApp *prefix_command(bool is_prefix = true) 
            {
                prefix_command_ = is_prefix ? PrefixCommandMode::On : PrefixCommandMode::Off;
                return this;
            }
    
            OpusApp *prefix_command(OpusPrefixCommandMode mode) 
            {
                prefix_command_ = mode;
                return this;
            }
    
            OpusApp *ignore_case(bool value = true);
    
            OpusApp *allow_windows_style_OpusOptions(bool value = true) 
            {
                allow_windows_style_OpusOptions_ = value;
                return this;
            }
    
            OpusApp *positionals_at_end(bool value = true) 
            {
                positionals_at_end_ = value;
                return this;
            }
    
            OpusApp *configurable(bool value = true) 
            {
                configurable_ = value;
                return this;
            }
    
            OpusApp *ignore_underscore(bool value = true);
    
            OpusApp *formatter(std::shared_ptr<OpusFormatterBase> fmt) 
            {
                formatter_ = std::move(fmt);
                return this;
            }
    
            OpusApp *formatter_fn(std::function<std::string(const OpusApp *, std::string, OpusAppFormatMode)> fmt) 
            {
                formatter_ = std::make_shared<FormatterLambda>(fmt);
                return this;
            }
    
            OpusApp *config_formatter(std::shared_ptr<OpusConfig> fmt) 
            {
                config_formatter_ = std::move(fmt);
                return this;
            }
    
            [[nodiscard]]
            bool parsed() const
            {
                return parsed_ > 0;
            }
    
            OpusOptionDefaults *OpusOption_defaults() 
            {
                return &OpusOption_defaults_;
            }
    
            OpusOption *add_OpusOption(std::string OpusOption_name,callback_t OpusOption_callback,std::string OpusOption_description = "",bool defaulted = false,std::function<std::string()> func = {});
    
            template <typename AssignTo,typename ConvertTo = AssignTo,enable_if_t<!std::is_const<ConvertTo>::value, OpusEnabler> = dummy> OpusOption *add_OpusOption(std::string OpusOption_name,AssignTo &variable,std::string OpusOption_description = "")
            {
                auto fun = [&variable](const CLI::results_t &res) {
                    return detail::lexical_conversion<AssignTo, ConvertTo>(res, variable);
                };
    
                OpusOption *opt = add_OpusOption(OpusOption_name, fun, OpusOption_description, false, [&variable]() {
                    return CLI::detail::checked_to_string<AssignTo, ConvertTo>(variable);
                });
                opt->type_name(detail::type_name<ConvertTo>());
                auto Tcount = detail::type_count<AssignTo>::value;
                auto XCcount = detail::type_count<ConvertTo>::value;
                opt->type_size(detail::type_count_min<ConvertTo>::value, (std::max)(Tcount, XCcount));
                opt->expected(detail::expected_count<ConvertTo>::value);
                opt->run_callback_for_default();
                return opt;
            }
    
            template <typename AssignTo, enable_if_t<!std::is_const<AssignTo>::value, OpusEnabler> = dummy>OpusOption *add_OpusOption_no_stream(std::string OpusOption_name,AssignTo &variable,std::string OpusOption_description = "")
            {
                auto fun = [&variable](const CLI::results_t &res) {
                    return detail::lexical_conversion<AssignTo, AssignTo>(res, variable);
                };
                OpusOption *opt = add_OpusOption(OpusOption_name, fun, OpusOption_description, false, []() { return std::string{}; });
                opt->type_name(detail::type_name<AssignTo>());
                opt->type_size(detail::type_count_min<AssignTo>::value, detail::type_count<AssignTo>::value);
                opt->expected(detail::expected_count<AssignTo>::value);
                opt->run_callback_for_default();
                return opt;
            }
    
            template <typename ArgType> OpusOption *add_OpusOption_function(std::string OpusOption_name,const std::function<void(const ArgType &)> &func,std::string OpusOption_description = "")
            {
                auto fun = [func](const CLI::results_t &res) {
                    ArgType variable;
                    bool result = detail::lexical_conversion<ArgType, ArgType>(res, variable);
    
                    if(result)
                    {
                        func(variable);
                    }
                    return result;
                };
                OpusOption *opt = add_OpusOption(OpusOption_name, std::move(fun), OpusOption_description, false);
                opt->type_name(detail::type_name<ArgType>());
                opt->type_size(detail::type_count_min<ArgType>::value, detail::type_count<ArgType>::value);
                opt->expected(detail::expected_count<ArgType>::value);
                return opt;
            }
    
            OpusOption *add_OpusOption(std::string OpusOption_name);
    
            template <typename T,enable_if_t<std::is_const<T>::value && std::is_constructible<std::string, T>::value, OpusEnabler> = dummy> OpusOption *add_OpusOption(std::string OpusOption_name, T &OpusOption_description)
            {
                return add_OpusOption(OpusOption_name, CLI::callback_t(), OpusOption_description, false);
            }
    
            OpusOption *set_help_flag(std::string flag_name = "", const std::string &help_description = "");
    
            OpusOption *set_help_all_flag(std::string help_name = "", const std::string &help_description = "");
    
            OpusOpusOption *set_version_flag(std::string flag_name = "",const std::string &versionString = "",const std::string &version_help = "Display program version information and exit");
    
            OpusOpusOption *set_version_flag(std::string flag_name,std::function<std::string()> vfunc,const std::string &version_help = "Display program version information and exit");
    
        private:
            OpusOption *_add_flag_internal(std::string flag_name, CLI::callback_t fun, std::string flag_description);

        public:
            OpusOption *add_flag(std::string flag_name);
    
            template <typename T,enable_if_t<(std::is_const<typename std::remove_reference<T>::type>::value ||std::is_rvalue_reference<T &&>::value) &&std::is_constructible<std::string, typename std::remove_reference<T>::type>::value,OpusEnabler> = dummy> OpusOpusOption *add_flag(std::string flag_name, T &&flag_description)
            {
                return _add_flag_internal(flag_name, CLI::callback_t(), std::forward<T>(flag_description));
            }
    
            template <typename T,enable_if_t<!detail::is_mutable_container<T>::value && !std::is_const<T>::value && !std::is_constructible<std::function<void(int)>, T>::value,OpusEnabler> = dummy> OpusOpusOption *add_flag(std::string flag_name,T &flag_result,std::string flag_description = "")
            {
                CLI::callback_t fun = [&flag_result](const CLI::results_t &res) {
                    using CLI::detail::lexical_cast;
                    return lexical_cast(res[0], flag_result);
                };
                auto *opt = _add_flag_internal(flag_name, std::move(fun), std::move(flag_description));
                return detail::default_flag_modifiers<T>(opt);
            }
    
            template <typename T,enable_if_t<!std::is_assignable<std::function<void(std::int64_t)> &, T>::value, OpusEnabler> = dummy> OpusOpusOption *add_flag(std::string flag_name,std::vector<T> &flag_results,std::string flag_description = "") 
            {
                CLI::callback_t fun = [&flag_results](const CLI::results_t &res) {
                    bool retval = true;
                    
                    for(const auto &elem : res) 
                    {
                        using CLI::detail::lexical_cast;
                        flag_results.emplace_back();
                        retval &= lexical_cast(elem, flag_results.back());
                    }
                    return retval;
                };
                return _add_flag_internal(flag_name, std::move(fun), std::move(flag_description))->multi_OpusOption_policy(MultiOpusOptionPolicy::TakeAll)->run_callback_for_default();
            }
    
            OpusOption *add_flag_callback(std::string flag_name,std::function<void(void)> function,std::string flag_description = "");
    
            OpusOption *add_flag_function(std::string flag_name,std::function<void(std::int64_t)> function,std::string flag_description = "");
    
    #ifdef OPUS_CPP14
            OpusOption *add_flag(std::string flag_name,std::function<void(std::int64_t)> function,std::string flag_description = "")
            {
                return add_flag_function(std::move(flag_name), std::move(function), std::move(flag_description));
            }
    #endif
    
            OpusOption *set_config(std::string OpusOption_name = "",std::string default_filename = "",const std::string &help_message = "Read an ini file",bool config_required = false);
    
            bool remove_OpusOption(OpusOption *opt);
    
            template <typename T = OpusOption_group> T *add_OpusOption_group(std::string group_name, std::string group_description = "") 
            {
                if(!detail::valid_alias_name_string(group_name)) 
                {
                    throw IncorrectConstruction("OpusOption group names may not contain newlines or null characters");
                }
                auto OpusOption_group = std::make_shared<T>(std::move(group_description), group_name, this);
                OpusOption_group->fallthrough(false);
                auto *ptr = OpusOption_group.get();
                OpusApp_p OpusApp_ptr = std::static_pointer_cast<OpusApp>(OpusOption_group);
                OpusApp_ptr->footer_ = "";
                OpusApp_ptr->set_help_flag();
                add_subcommand(std::move(OpusApp_ptr));
                return ptr;
            }
    
    
            OpusApp *add_subcommand(std::string subcommand_name = "", std::string subcommand_description = "");
    
            OpusApp *add_subcommand(CLI::OpusApp_p subcom);
    
            bool remove_subcommand(OpusApp *subcom);
    
            OpusApp *get_subcommand(const OpusApp *subcom) const;
    
            [[nodiscard]]
            OpusApp *get_subcommand(std::string subcom) const;
    
            [[nodiscard]]
            OpusApp *get_subcommand_no_throw(std::string subcom) const noexcept;
    
            [[nodiscard]]
            OpusApp *get_subcommand(int index = 0) const;
    
            CLI::OpusApp_p get_subcommand_ptr(OpusApp *subcom) const;
    
            [[nodiscard]]
            CLI::OpusApp_p get_subcommand_ptr(std::string subcom) const;
    
            [[nodiscard]]
            CLI::OpusApp_p get_subcommand_ptr(int index = 0) const;
    
            [[nodiscard]]
            OpusApp *get_OpusOption_group(std::string group_name) const;
    
            [[nodiscard]]
            std::size_t count() const
            {
                return parsed_; 
            }
    
            [[nodiscard]]
            std::size_t count_all() const;
    
            OpusApp *group(std::string group_name) 
            {
                group_ = std::move(group_name);
                return this;
            }
    
            OpusApp *require_subcommand() 
            {
                require_subcommand_min_ = 1;
                require_subcommand_max_ = 0;
                return this;
            }
    
            OpusApp *require_subcommand(int value);
    
            OpusApp *require_subcommand(std::size_t min, std::size_t max) 
            {
                require_subcommand_min_ = min;
                require_subcommand_max_ = max;
                return this;
            }
    
            OpusApp *require_OpusOption() 
            {
                require_OpusOption_min_ = 1;
                require_OpusOption_max_ = 0;
                return this;
            }
    
            OpusApp *require_OpusOption(int value);
    
            OpusApp *require_OpusOption(std::size_t min, std::size_t max) 
            {
                require_OpusOption_min_ = min;
                require_OpusOption_max_ = max;
                return this;
            }
    
            OpusApp *fallthrough(bool value = true) 
            {
                fallthrough_ = value;
                return this;
            }
    
            OpusApp *subcommand_fallthrough(bool value = true) 
            {
                subcommand_fallthrough_ = value;
                return this;
            }
    
            explicit operator bool() const 
            {
                return parsed_ > 0; 
            }
    
    
            virtual void pre_callback()
            {

            }
    
            void clear();
    
            void parse(int argc, const char *const *argv);
            void parse(int argc, const wchar_t *const *argv);
    
        private:
            template <class CharT> void parse_char_t(int argc, const CharT *const *argv);

        public:
            void parse(std::string commandline, bool program_name_included = false);
            void parse(std::wstring commandline, bool program_name_included = false);
    
            void parse(std::vector<std::string> &args);
    
            void parse(std::vector<std::string> &&args);
    
            void parse_from_stream(std::istream &input);
    
            void failure_message(std::function<std::string(const OpusApp *, const Error &e)> function)
            {
                failure_message_ = std::move(function);
            }
    
            int exit(const Error &e, std::ostream &out, std::ostream &err) const;
    
            int exit(const Error &e) const;
    
            int exit(const Error &e, std::ostream &out) const;
    
            [[nodiscard]]
            std::size_t count(std::string OpusOption_name) const
            {
                return get_OpusOption(OpusOption_name)->count();
            }
    
            [[nodiscard]]
            std::vector<OpusApp *> get_subcommands() const
            {
                return parsed_subcommands_;
            }
    
            std::vector<const OpusApp *> get_subcommands(const std::function<bool(const OpusApp *)> &filter) const;
    
            std::vector<OpusApp *> get_subcommands(const std::function<bool(OpusApp *)> &filter);
    
            bool got_subcommand(const OpusApp *subcom) const;
    
            [[nodiscard]]
            bool got_subcommand(std::string subcommand_name) const noexcept;
    
            OpusApp *excludes(OpusOption *opt);
    
            OpusApp *excludes(OpusApp *OpusApp);
    
            OpusApp *needs(OpusOption *opt);
    
            OpusApp *needs(OpusApp *OpusApp);
    
            bool remove_excludes(OpusOption *opt);
    
            bool remove_excludes(OpusApp *OpusApp);
    
            bool remove_needs(OpusOption *opt);
    
            bool remove_needs(OpusApp *OpusApp);
    
            OpusApp *usage(std::string usage_string)
            {
                usage_ = std::move(usage_string);
                return this;
            }
    
            OpusApp *usage(std::function<std::string()> usage_function) 
            {
                usage_callback_ = std::move(usage_function);
                return this;
            }
    
            OpusApp *footer(std::string footer_string)
            {
                footer_ = std::move(footer_string);
                return this;
            }
    
            OpusApp *footer(std::function<std::string()> footer_function) 
            {
                footer_callback_ = std::move(footer_function);
                return this;
            }
    
            [[nodiscard]]
            std::string config_to_str() const;
    
            [[nodiscard]]
            std::string config_to_str(ConfigOutputMode mode, bool write_description = false) const;
    
            [[nodiscard]]
            std::string config_to_str(bool default_also, bool write_description = false) const;
    
            [[nodiscard]]
            std::string help(std::string prev = "", OpusAppFormatMode mode = OpusAppFormatMode::Normal) const;
    
            [[nodiscard]]
            std::string version() const;
    
            [[nodiscard]]
            std::shared_ptr<FormatterBase> get_formatter() const
            {
                return formatter_; 
            }
    
            [[nodiscard]]
            std::shared_ptr<Config> get_config_formatter() const
            {
                return config_formatter_; 
            }
    
            [[nodiscard]]
            std::shared_ptr<ConfigBase> get_config_formatter_base() const
            {
    #if OPUS_USE_STATIC_RTTI == 0
            return std::dynamic_pointer_cast<ConfigBase>(config_formatter_);
    #else
            return std::static_pointer_cast<ConfigBase>(config_formatter_);
    #endif
            }
    
            [[nodiscard]]
            std::string get_description() const
            {
                return description_;
            }
    
            OpusApp *description(std::string OpusApp_description)
            {
                description_ = std::move(OpusApp_description);
                return this;
            }
    
            std::vector<const OpusOption *> get_OpusOptions(const std::function<bool(const OpusOption *)> filter = {}) const;
    
            std::vector<OpusOption *> get_OpusOptions(const std::function<bool(OpusOption *)> filter = {});
    
            [[nodiscard]]
            OpusOption *get_OpusOption_no_throw(std::string OpusOption_name) noexcept;
    
            [[nodiscard]]
            const OpusOption *get_OpusOption_no_throw(std::string OpusOption_name) const noexcept;
    
            [[nodiscard]]
            const OpusOption *get_OpusOption(std::string OpusOption_name) const;
    
            [[nodiscard]]
            OpusOption *get_OpusOption(std::string OpusOption_name);
    
            const OpusOption *operator[](const std::string &OpusOption_name) const 
            {
                return get_OpusOption(OpusOption_name); 
            }
    
            const OpusOption *operator[](const char *OpusOption_name) const
            {
                return get_OpusOption(OpusOption_name);
            }
    
            [[nodiscard]]
            bool get_ignore_case() const
            {
                return ignore_case_;
            }
    
            [[nodiscard]]
            bool get_ignore_underscore() const
            {
                return ignore_underscore_; 
            }
    
            [[nodiscard]]
            bool get_fallthrough() const
            {
                return fallthrough_; 
            }
    
            [[nodiscard]]
            bool get_subcommand_fallthrough() const
            { 
                return subcommand_fallthrough_;
            }
    
            [[nodiscard]]
            bool get_allow_windows_style_OpusOptions() const
            {
                return allow_windows_style_OpusOptions_;
            }
    
            [[nodiscard]]
            bool get_positionals_at_end() const
            {
                return positionals_at_end_;
            }
    
            [[nodiscard]]
            bool get_configurable() const
            {
                return configurable_;
            }
    
            [[nodiscard]]
            const std::string &get_group() const
            {
                return group_; 
            }
    
            [[nodiscard]]
            std::string get_usage() const;
    
            [[nodiscard]]
            std::string get_footer() const;
    
            [[nodiscard]]
            std::size_t get_require_subcommand_min() const
            { 
                return require_subcommand_min_;
            }
    
            [[nodiscard]]
            std::size_t get_require_subcommand_max() const
            { 
                return require_subcommand_max_; 
            }
    
            [[nodiscard]]
            std::size_t get_require_OpusOption_min() const
            {
                return require_OpusOption_min_;
            }
    
            [[nodiscard]]
            std::size_t get_require_OpusOption_max() const
            { 
                return require_OpusOption_max_; 
            }
    
            [[nodiscard]]
            bool get_prefix_command() const
            {
                return static_cast<bool>(prefix_command_); 
            }
    
            [[nodiscard]]
            OpusPrefixCommandMode get_prefix_command_mode() const
            {
                return prefix_command_; 
            }
    
            [[nodiscard]]
            bool get_allow_extras() const
            {
                return allow_extras_ > ExtrasMode::Ignore; 
            }
    
            [[nodiscard]]
            OpusExtrasMode get_allow_extras_mode() const
            {
                return allow_extras_;
            }
    
            [[nodiscard]]
            bool get_required() const
            {
                return required_; 
            }
    
            [[nodiscard]]
            bool get_disabled() const
            {
                return disabled_; 
            }
    
            [[nodiscard]]
            bool get_silent() const
            {
                return silent_; 
            }
    
            [[nodiscard]]
            bool get_allow_non_standard_OpusOption_names() const
            {
                return allow_non_standard_OpusOptions_;
            }
    
            [[nodiscard]]
            bool get_allow_subcommand_prefix_matching() const
            {
                return allow_prefix_matching_; 
            }
    
            [[nodiscard]]
            bool get_immediate_callback() const
            {
                return immediate_callback_; 
            }
    
            [[nodiscard]]
            bool get_disabled_by_default() const
            {
                return (default_startup == startup_mode::disabled);
            }
    
            [[nodiscard]]
            bool get_enabled_by_default() const
            {
                return (default_startup == startup_mode::enabled);
            }
    
            [[nodiscard]]
            bool get_validate_positionals() const
            {
                return validate_positionals_;
            }
    
            [[nodiscard]]
            bool get_validate_OpusOptional_arguments() const
            {
                return validate_OpusOptional_arguments_; 
            }
    
            [[nodiscard]]
            config_extras_mode get_allow_config_extras() const
            {
                return static_cast<config_extras_mode>(allow_config_extras_);
            }
    
            OpusOption *get_help_ptr() 
            {
                return help_ptr_; 
            }
    
            [[nodiscard]]
            const OpusOption *get_help_ptr() const
            {
                return help_ptr_; 
            }
    
            [[nodiscard]]
            const OpusOption *get_help_all_ptr() const
            {
                return help_all_ptr_; 
            }
    
            OpusOption *get_config_ptr() 
            {
                return config_ptr_;
            }
    
            [[nodiscard]]
            const OpusOption *get_config_ptr() const
            {
                return config_ptr_; 
            }
    
            OpusOption *get_version_ptr()
            {
                return version_ptr_;
            }
    
            [[nodiscard]]
            const OpusOption *get_version_ptr() const
            {
                return version_ptr_;
            }
    
            OpusApp *get_parent()
            {
                return parent_;
            }
    
            [[nodiscard]]
            const OpusApp *get_parent() const
            {
                return parent_;
            }
    
            [[nodiscard]]
            const std::string &get_name() const
            { 
                return name_; 
            }
    
            [[nodiscard]]
            const std::vector<std::string> &get_aliases() const
            {
                return aliases_; 
            }
        }
    
            OpusApp *clear_aliases() 
            {
                aliases_.clear();
                return this;
            }
    
            [[nodiscard]]
            std::string get_display_name(bool with_aliases = false) const;
    
            [[nodiscard]]
            bool check_name(std::string name_to_check) const;
    
            enum class OpusNameMatch : std::uint8_t {
                none = 0,
                exact = 1,
                prefix = 2,
            };
    
            [[nodiscard]]
            OpusNameMatch check_name_detail(std::string name_to_check) const;
    
            [[nodiscard]]
            std::vector<std::string> get_groups() const;
    
            [[nodiscard]]
            const std::vector<OpusOption *> &parse_order() const
            {
                return parse_order_;
            }
    
            [[nodiscard]]
            std::vector<std::string> remaining(bool recurse = false) const;
    
            [[nodiscard]]
            std::vector<std::string> remaining_for_passthrough(bool recurse = false) const;
    
            [[nodiscard]]
            std::size_t remaining_size(bool recurse = false) const;


        protected:
            void _validate() const;
    
            void _configure();
    
            void run_callback(bool final_mode = false, bool suppress_final_callback = false);
    
            [[nodiscard]]
            bool _valid_subcommand(const std::string &current, bool ignore_used = true) const;
    
            [[nodiscard]]
            OpusClassifier _recognize(const std::string &current,bool ignore_used_subcommands = true) const;
    
            void _process_config_file();
    
            bool _process_config_file(const std::string &config_file, bool throw_error);
    
            void _process_env();
    
            void _process_callbacks(OpusCallbackPriority priority);
    
            void _process_help_flags(OpusCallbackPriority priority, bool trigger_help = false, bool trigger_all_help = false) const;
    
            void _process_completion_callbacks(bool with_help_flags);
    
            void _process_requirements();
    
            void _process();
    
            void _process_extras();
    
            void increment_parsed();
    
            void _parse_setup();
    
            void _parse(std::vector<std::string> &args);
    
            void _parse(std::vector<std::string> &&args);
    
            void _parse_stream(std::istream &input);
    
            void _parse_config(const std::vector<OpusConfigItem> &args);
    
            bool _parse_single_config(const OpusConfigItem &item, std::size_t level = 0);
    
            bool _add_flag_like_result(OpusOption *op, const OpusConfigItem &item, const std::vector<std::string> &inputs);
    
            bool _parse_single(std::vector<std::string> &args, bool &positional_only);
    
            [[nodiscard]]
            std::size_t _count_remaining_positionals(bool required_only = false) const;
    
            [[nodiscard]]
            bool _has_remaining_positionals() const;
    
            bool _parse_positional(std::vector<std::string> &args, bool haltOnSubcommand);
    
            [[nodiscard]]
            OpusApp *_find_subcommand(const std::string &subc_name, bool ignore_disabled, bool ignore_used) const noexcept;
    
            bool _parse_subcommand(std::vector<std::string> &args);
    
            bool _parse_arg(std::vector<std::string> &args, detail::Classifier current_type, bool local_processing_only);
    
            void _trigger_pre_parse(std::size_t remaining_args);
    
            [[nodiscard]]
            OpusApp *_get_fallthrough_parent() noexcept;
    
            [[nodiscard]]
            const OpusApp *_get_fallthrough_parent() const noexcept;
    
            [[nodiscard]]
            const std::string &_compare_subcommand_names(const OpusApp &subcom, const OpusApp &base) const;
    
            void _move_to_missing(OpusClassifier val_type, const std::string &val);
    
        public:
            void _move_OpusOption(OpusOption *opt, OpusApp *OpusApp);

    class OpusOpusOptionGroup : public OpusApp 
    {
        public:
            OpusOpusOptionGroup(std::string group_description, std::string group_name, OpusApp *parent);
            using OpusApp::add_OpusOption;
            OpusOption *add_OpusOption(OpusOption *opt);
            void add_OpusOptions(OpusOption *opt);
            template <typename... Args> void add_OpusOptions(OpusOption *opt, Args... args)
            {
                add_OpusOption(opt);
                add_OpusOptions(args...);
            }
            using OpusApp::add_subcommand;
            OpusApp *add_subcommand(OpusApp *subcom);
    };

    inline void TriggerOn(OpusApp *trigger_OpusApp, OpusApp *OpusApp_to_enable);

    inline void TriggerOn(OpusApp *trigger_OpusApp, std::vector<OpusApp *> OpusApps_to_enable);

    inline void TriggerOff(OpusApp *trigger_OpusApp, OpusApp *OpusApp_to_enable);

    inline void TriggerOff(OpusApp *trigger_OpusApp, std::vector<OpusApp *> OpusApps_to_enable);

    inline void deprecate_OpusOption(OpusOption *opt, const std::string &replacement = "");

    inline void deprecate_OpusOption(OpusApp *OpusApp, const std::string &OpusOption_name, const std::string &replacement = "");

    inline void deprecate_OpusOption(OpusApp &OpusApp, const std::string &OpusOption_name, const std::string &replacement = "");

    inline void retire_OpusOption(OpusApp *OpusApp, OpusOption *opt);

    inline void retire_OpusOption(OpusApp &OpusApp, OpusOption *opt);

    inline void retire_OpusOption(OpusApp *OpusApp, const std::string &OpusOption_name);

    inline void retire_OpusOption(OpusApp &OpusApp, const std::string &OpusOption_name);

    struct OpusAppFriend {
#ifdef OPUS_CPP14

        template <typename... Args> static decltype(auto) parse_arg(OpusApp *OpusApp, Args &&...args)
        {
            return OpusApp->_parse_arg(std::forward<Args>(args)...);
        }

        template <typename... Args> static decltype(auto) parse_subcommand(OpusApp *OpusApp, Args &&...args)
        {
            return OpusApp->_parse_subcommand(std::forward<Args>(args)...);
        }
#else
        template <typename... Args>static auto parse_arg(OpusApp *OpusApp, Args &&...args) ->typename std::result_of<decltype (&OpusApp::_parse_arg)(OpusApp, Args...)>::typ
        {
            return OpusApp->_parse_arg(std::forward<Args>(args)...);
        }

        template <typename... Args> static auto parse_subcommand(OpusApp *OpusApp, Args &&...args) -> typename std::result_of<decltype (&OpusApp::_parse_subcommand)(OpusApp, Args...)>::type
        {
            return OpusApp->_parse_subcommand(std::forward<Args>(args)...);
        }
#endif
        static OpusApp *get_fallthrough_parent(OpusApp *OpusApp) 
        {
            return OpusApp->_get_fallthrough_parent(); 
        }

        static const OpusApp *get_fallthrough_parent(const OpusApp *OpusApp) 
        {
            return OpusApp->_get_fallthrough_parent();
        }
    };
}

