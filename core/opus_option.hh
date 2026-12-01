#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iterator>
#include <memory>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "opus_errors.hh"
#include "opus_macros.hh"
#include "opus_split.hh"
#include "opus_tools.hh"
#include "opus_validators.hh"

namespace opus
{
    using results_t = std::vector<std::string>;
    using callback_t = std::function<bool(const results_t &)>;

    class OpusOpusOption;
    class OpusApp;
    class OpusConfigBase;

    using OpusOption_p = std::unique_ptr<OpusOpusOption>;
    using Validator_p = std::shared_ptr<OpusValidator>;

    enum class OpusMultiOpusOptionPolicy : char {
        Throw,
        TakeLast,
        TakeFirst,
        Join,
        TakeAll,
        Sum,
        Reverse,
    };

    enum class OpusCallbackPriority : std::uint8_t {
        FirstPreHelp = 0,
        First = 1,
        PreRequirementsCheckPreHelp = 2,
        PreRequirementsCheck = 3,
        NormalPreHelp = 4,
        Normal = 5,
        LastPreHelp = 6,
        Last = 7
    };

    template <typename CRTP> class OpusOpusOptionBase
    {
            friend OpusApp;
            friend OpusConfigBase;

        protected:
            std::string group_ = std::string("OpusOptionS");

            bool required_{false};

            bool ignore_case_{false};

            bool ignore_underscore_{false};

            bool configurable_{true};

            bool disable_flag_override_{false};

            char delimiter_{'\0'};

            bool always_capture_default_{false};

            OpusMultiOpusOptionPolicy multi_OpusOption_policy_{OpusMultiOpusOptionPolicy::Throw};

            OpusCallbackPriority callback_priority_{OpusCallbackPriority::Normal};

            template <typename T> void copy_to(T *other) const;

        public:

            CRTP *group(const std::string &name)
            {
                if(!valid_alias_name_string(name))
                {
                    throw OpusIncorrectConstruction("Group names may not contain newlines or null characters");
                }
                group_ = name;
                return static_cast<CRTP *>(this);
            }

            CRTP *required(bool value = true)
            {
                required_ = value;
                return static_cast<CRTP *>(this);
            }

            CRTP *mandatory(bool value = true)
            {
                return required(value);
            }

            CRTP *always_capture_default(bool value = true)
            {
                always_capture_default_ = value;
                return static_cast<CRTP *>(this);
            }


            [[nodiscard]]
            const std::string &get_group() const
            {
                return group_;
            }

            [[nodiscard]]
            bool get_required() const
            {
                return required_;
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
            bool get_configurable() const
            {
                return configurable_;
            }

            [[nodiscard]]
            bool get_disable_flag_override() const
            {
                return disable_flag_override_;
            }

            [[nodiscard]]
            char get_delimiter() const
            {
                return delimiter_;
            }

            [[nodiscard]]
            bool get_always_capture_default() const
            {
                return always_capture_default_;
            }

            [[nodiscard]]
            OpusMultiOpusOptionPolicy get_multi_OpusOption_policy() const
            {
                return multi_OpusOption_policy_;
            }

            [[nodiscard]]
            OpusCallbackPriority get_callback_priority() const
            {
                return callback_priority_;
            }


            CRTP *take_last()
            {
                auto *self = static_cast<CRTP *>(this);
                self->multi_OpusOption_policy(OpusMultiOpusOptionPolicy::TakeLast);
                return self;
            }

            CRTP *take_first()
            {
                auto *self = static_cast<CRTP *>(this);
                self->multi_OpusOption_policy(OpusMultiOpusOptionPolicy::TakeFirst);
                return self;
            }

            CRTP *take_all()
            {
                auto self = static_cast<CRTP *>(this);
                self->multi_OpusOption_policy(OpusMultiOpusOptionPolicy::TakeAll);
                return self;
            }

            CRTP *join()
            {
                auto *self = static_cast<CRTP *>(this);
                self->multi_OpusOption_policy(OpusMultiOpusOptionPolicy::Join);
                return self;
            }

            CRTP *join(char delim)
            {
                auto self = static_cast<CRTP *>(this);
                self->delimiter_ = delim;
                self->multi_OpusOption_policy(OpusMultiOpusOptionPolicy::Join);
                return self;
            }

            CRTP *configurable(bool value = true)
            {
                configurable_ = value;
                return static_cast<CRTP *>(this);
            }

            CRTP *delimiter(char value = '\0')
            {
                delimiter_ = value;
                return static_cast<CRTP *>(this);
            }
    };


    class OpusOpusOptionDefaults : public OpusOpusOptionBase<OpusOpusOptionDefaults>
    {
        public:
            OpusOpusOptionDefaults() = default;


            OpusOpusOptionDefaults *callback_priority(OpusCallbackPriority value = OpusCallbackPriority::Normal)
            {
                callback_priority_ = value;
                return this;
            }

            OpusOpusOptionDefaults *multi_OpusOption_policy(OpusMultiOpusOptionPolicy value = OpusMultiOpusOptionPolicy::Throw)
            {
                multi_OpusOption_policy_ = value;
                return this;
            }

            OpusOpusOptionDefaults *ignore_case(bool value = true)
            {
                ignore_case_ = value;
                return this;
            }

            OpusOpusOptionDefaults *ignore_underscore(bool value = true)
            {
                ignore_underscore_ = value;
                return this;
            }

            OpusOpusOptionDefaults *disable_flag_override(bool value = true)
            {
                disable_flag_override_ = value;
                return this;
            }

            OpusOpusOptionDefaults *delimiter(char value = '\0')
            {
                delimiter_ = value;
                return this;
            }
    };

    class OpusOption : public OpusOptionBase<OpusOpusOption>
    {
            friend OpusApp;
            friend OpusConfigBase;

        protected:

            std::vector<std::string> snames_{};

            std::vector<std::string> lnames_{};

            std::vector<std::pair<std::string, std::string>> default_flag_values_{};

            std::vector<std::string> fnames_{};

            std::string pname_{};

            std::string envname_{};

            std::string description_{};

            std::string default_str_{};

            std::string OpusOption_text_{};

            std::function<std::string()> type_name_{[]() { return std::string(); }};

            std::function<std::string()> default_function_{};

            int type_size_max_{1};
            int type_size_min_{1};

            int expected_min_{1};
            int expected_max_{1};

            std::vector<Validator_p> validators_{};

            std::set<OpusOption *> needs_{};

            std::set<OpusOption *> excludes_{};

            OpusApp *parent_{nullptr};

            callback_t callback_{};

            results_t results_{};
            mutable results_t proc_results_{};

            enum class OpusOption_state : char {
                parsing = 0,
                validated = 2,
                reduced = 4,
                callback_run = 6,
            };

            OpusOption_state current_OpusOption_state_{OpusOption_state::parsing};
            bool allow_extra_args_{false};
            bool flag_like_{false};
            bool run_callback_for_default_{false};
            bool inject_separator_{false};
            bool trigger_on_result_{false};
            bool force_callback_{false};

            OpusOption(std::string OpusOption_name,std::string OpusOption_description,callback_t callback,OpusApp *parent,bool allow_non_standard = false);

        public:

            OpusOption(const OpusOption &) = delete;
            OpusOption &operator=(const OpusOption &) = delete;

            [[nodiscard]]
            std::size_t count() const
            {
                return results_.size();
            }

            [[nodiscard]]
            bool empty() const
            {
                return results_.empty();
            }

            explicit operator bool() const
            {
                return !empty() || force_callback_;
            }

            void clear();


            OpusOption *expected(int value);

            OpusOption *expected(int value_min, int value_max);

            OpusOption *allow_extra_args(bool value = true)
            {
                allow_extra_args_ = value;
                return this;
            }

            [[nodiscard]]
            bool get_allow_extra_args() const
            {
                return allow_extra_args_;
            }

            OpusOption *trigger_on_parse(bool value = true)
            {
                trigger_on_result_ = value;
                return this;
            }

            [[nodiscard]]
            bool get_trigger_on_parse() const
            {
                return trigger_on_result_;
            }

            OpusOption *force_callback(bool value = true)
            {
                force_callback_ = value;
                return this;
            }

            [[nodiscard]]
            bool get_force_callback() const
            {
                return force_callback_;
            }

            OpusOption *run_callback_for_default(bool value = true)
            {
                run_callback_for_default_ = value;
                return this;
            }

            [[nodiscard]]
            bool get_run_callback_for_default() const
            {
                return run_callback_for_default_;
            }

            OpusOption *callback_priority(OpusCallbackPriority value = OpusCallbackPriority::Normal)
            {
                callback_priority_ = value;
                return this;
            }

            OpusOption *check(OpusValidator_p validator);

            OpusOption *check(OpusValidator validator, const std::string &validator_name = "");

            OpusOption *check(std::function<std::string(const std::string &)> validator_func,std::string validator_description = "",std::string validator_name = "");

            OpusOption *transform(OpusValidator_p validator);

            OpusOption *transform(OpusValidator validator, const std::string &transform_name = "");

            OpusOption *transform(OpusValidator validator, const std::string &transform_description, const std::string &transform_name);

            OpusOption *transform(const std::function<std::string(std::string)> &transform_func,std::string transform_description = "",std::string transform_name = "");

            OpusOption *each(const std::function<void(std::string)> &func);

            OpusValidator *get_validator(const std::string &validator_name = "");

            OpusValidator *get_validator(int index);

            OpusOption *needs(OpusOption *opt);

            template <typename T = OpusApp> OpusOption *needs(std::string opt_name)
            {
                auto opt = static_cast<T *>(parent_)->get_OpusOption_no_throw(opt_name);

                if(opt == nullptr)
                {
                    throw OpusIncorrectConstruction::MissingOption(opt_name);
                }
                return needs(opt);
            }

            template <typename A, typename B, typename... ARG> OpusOption *needs(A opt, B opt1, ARG... args)
            {
                needs(opt);
                return needs(opt1, args...);
            }

            bool remove_needs(OpusOption *opt);

            OpusOption *excludes(OpusOption *opt);

            template <typename T = App> OpusOption *excludes(std::string opt_name)
            {
                auto opt = static_cast<T *>(parent_)->get_OpusOption_no_throw(opt_name);

                if(opt == nullptr)
                {
                    throw OpusIncorrectConstruction::Missingption(opt_name);
                }
                return excludes(opt);
            }

            template <typename A, typename B, typename... ARG> OpusOption *excludes(A opt, B opt1, ARG... args)
            {
                excludes(opt);
                return excludes(opt1, args...);
            }

            bool remove_excludes(OpusOption *opt);

            OpusOption *envname(std::string name)
            {
                envname_ = std::move(name);
                return this;
            }

            template <typename T = App> OpusOption *ignore_case(bool value = true);

            template <typename T = App> OpusOption *ignore_underscore(bool value = true);

            OpusOption *multi_OpusOption_policy(OpusMultiOpusOptionPolicy value = OpusMultiOpusOptionPolicy::Throw);

            OpusOption *disable_flag_override(bool value = true)
            {
                disable_flag_override_ = value;
                return this;
            }


            [[nodiscard]]
            int get_type_size() const
            {
                return type_size_min_;
            }

            [[nodiscard]]
            int get_type_size_min() const
            {
                return type_size_min_;
            }

            [[nodiscard]]
            int get_type_size_max() const
            {
                return type_size_max_;
            }

            [[nodiscard]]
            bool get_inject_separator() const
            {
                return inject_separator_;
            }

            [[nodiscard]]
            std::string get_envname() const
            {
                return envname_;
            }

            [[nodiscard]]
            std::set<OpusOption *> get_needs() const
            {
                return needs_;
            }

            [[nodiscard]]
            std::set<OpusOption *> get_excludes() const
            {
                return excludes_;
            }

            [[nodiscard]]
            std::string get_default_str() const
            {
                return default_str_;
            }

            [[nodiscard]]
            callback_t get_callback() const
            {
                return callback_;
            }

            [[nodiscard]]
            const std::vector<std::string> &get_lnames() const
            {
                return lnames_;
            }

            [[nodiscard]]
            const std::vector<std::string> &get_snames() const
            {
                return snames_;
            }

            [[nodiscard]]
            const std::vector<std::string> &get_fnames() const
            {
                return fnames_;
            }

            [[nodiscard]]
            const std::string &get_single_name() const;

            [[nodiscard]]
            int get_expected() const
            {
                return expected_min_;
            }

            [[nodiscard]]
            int get_expected_min() const
            {
                return expected_min_;
            }

            [[nodiscard]]
            int get_expected_max() const
            {
                return expected_max_;
            }

            [[nodiscard]]
            int get_items_expected_min() const
            {
                return type_size_min_ * expected_min_;
            }

            [[nodiscard]]
            int get_items_expected_max() const
            {
                int t = type_size_max_;
                return checked_multiply(t, expected_max_) ? t : expected_max_vector_size;
            }

            [[nodiscard]]
            int get_items_expected() const
            {
                return get_items_expected_min();
            }

            [[nodiscard]]
            bool get_positional() const
            {
                return !pname_.empty();
            }

            [[nodiscard]]
            bool nonpositional() const
            {
                return (!lnames_.empty() || !snames_.empty());
            }

            [[nodiscard]]
            bool has_description() const
            {
                return !description_.empty();
            }

            [[nodiscard]]
            const std::string &get_description() const
            {
                return description_;
            }

            OpusOption *description(std::string OpusOption_description)
            {
                description_ = std::move(OpusOption_description);
                return this;
            }

            OpusOption *OpusOption_text(std::string text)
            {
                OpusOption_text_ = std::move(text);
                return this;
            }

            [[nodiscard]]
            const std::string &get_OpusOption_text() const
            {
                return OpusOption_text_;
            }


            [[nodiscard]]
            std::string get_name(bool positional = false,bool all_OpusOptions = false,bool disable_default_flag_values = false) const;

            void run_callback();

            [[nodiscard]]
            const std::string &matching_name(const OpusOption &other) const;

            bool operator==(const OpusOption &other) const
            {
                return !matching_name(other).empty();
            }

            [[nodiscard]]
            bool check_name(const std::string &name) const;

            [[nodiscard]]
            bool check_sname(std::string name) const
            {
                return (find_member(std::move(name), snames_, ignore_case_) >= 0);
            }

            [[nodiscard]]
            bool check_lname(std::string name) const
            {
                return (find_member(std::move(name), lnames_, ignore_case_, ignore_underscore_) >= 0);
            }

            [[nodiscard]]
            bool check_fname(std::string name) const
            {
                if(fnames_.empty())
                {
                    return false;
                }
                return (find_member(std::move(name), fnames_, ignore_case_, ignore_underscore_) >= 0);
            }

            [[nodiscard]]
            std::string get_flag_value(const std::string &name, std::string input_value) const;

            OpusOption *add_result(std::string s);

            OpusOption *add_result(std::string s, int &results_added);

            OpusOption *add_result(std::vector<std::string> s);

            [[nodiscard]]
            const results_t &results() const
            {
                return results_;
            }

            [[nodiscard]]
            results_t reduced_results() const;

            template <typename T> void results(T &output) const
            {
                bool retval = false;

                if(current_OpusOption_state_ >= OpusOption_state::reduced || (results_.size() == 1 && validators_.empty()))
                {
                    const results_t &res = (proc_results_.empty()) ? results_ : proc_results_;

                    if(!res.empty())
                    {
                        retval = lexical_conversion<T, T>(res, output);
                    }
                    else
                    {
                        results_t res2;
                        res2.emplace_back();
                        proc_results_ = std::move(res2);
                        retval = lexical_conversion<T, T>(proc_results_, output);
                    }

                }
                else
                {
                    results_t res;

                    if(results_.empty())
                    {
                        if(!default_str_.empty())
                        {
                            _add_result(std::string(default_str_), res);
                            _validate_results(res);
                            results_t extra;
                            _reduce_results(extra, res);

                            if(!extra.empty())
                            {
                                res = std::move(extra);
                            }
                        }
                        else
                        {
                            res.emplace_back();
                        }
                    }
                    else
                    {
                        res = reduced_results();
                    }
                    proc_results_ = std::move(res);
                    retval = lexical_conversion<T, T>(proc_results_, output);
                }
                if(!retval)
                {
                    throw OpusConversionError(get_name(), results_);
                }
            }

            [[nodiscard]]
            template <typename T> T as() const
            {
                T output;
                results(output);
                return output;
            }

            [[nodiscard]]
            bool get_callback_run() const
            {
                return (current_OpusOption_state_ == OpusOption_state::callback_run);
            }


            OpusOption *type_name_fn(std::function<std::string()> typefun)
            {
                type_name_ = std::move(typefun);
                return this;
            }

            OpusOption *type_name(std::string typeval);

            OpusOption *type_size(int OpusOption_type_size);

            OpusOption *type_size(int OpusOption_type_size_min, int OpusOption_type_size_max);

            void inject_separator(bool value = true)
            {
                inject_separator_ = value;
            }

            OpusOption *default_function(const std::function<std::string()> &func)
            {
                default_function_ = func;
                return this;
            }

            OpusOption *capture_default_str();

            OpusOption *default_str(std::string val)
            {
                default_str_ = std::move(val);
                return this;
            }

            template <typename X> OpusOption *default_val(const X &val)
            {
                std::string val_str = detail::value_string(val);
                auto old_OpusOption_state = current_OpusOption_state_;
                results_t old_results{std::move(results_)};
                results_.clear();

                try {
                    add_result(val_str);

                    if(run_callback_for_default_ && !trigger_on_result_)
                    {
                        run_callback();
                        current_OpusOption_state_ = OpusOption_state::parsing;
                    }
                    else
                    {
                        _validate_results(results_);
                        current_OpusOption_state_ = old_OpusOption_state;
                    }
                } catch(const OpusConversionError &err) {
                    results_ = std::move(old_results);
                    current_OpusOption_state_ = old_OpusOption_state;
                    throw OpusConversionError(get_name(), std::string("given default value(\"") + val_str + "\") produces an error : " + err.what());
                } catch(const OpusError &) {
                    results_ = std::move(old_results);
                    current_OpusOption_state_ = old_OpusOption_state;
                    throw;
                }
                results_ = std::move(old_results);
                default_str_ = std::move(val_str);
                return this;
            }

            [[nodiscard]]
            std::string get_type_name() const;

            private:
                void _validate_results(results_t &res) const;

                void _reduce_results(results_t &out, const results_t &original) const;

                std::string _validate(std::string &result, int index) const;

                int _add_result(std::string &&result, std::vector<std::string> &res) const;
    };
}

















































