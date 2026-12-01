#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <string>
#include <vector>

#include "opus_tools.hh"

namespace opus
{
    class OpusOption;
    class OpusApp;

    enum class OpusAppFormatMode : std::uint8_t {
        Normal, 
        All,
        Sub,
    };

    class OpusFormatterBase
    {
        protected:
            std::size_t column_width_{30};
            float long_OpusOption_alignment_ratio_{1 / 3.f};
            std::size_t right_column_width_{65};
            std::size_t description_paragraph_width_{80};
            std::size_t footer_paragraph_width_{80};
            bool enable_description_formatting_{true};
            bool enable_footer_formatting_{true};
            bool enable_OpusOption_defaults_{true};
            bool enable_OpusOption_type_names_{true};
            bool enable_default_flag_values_{true};
            std::map<std::string, std::string> labels_{};

            static std::string default_label(const std::string &key)
            {
                return key;
            }


        public:
            OpusFormatterBase() = default;
            OpusFormatterBase(const OpusFormatterBase &) = default;
            OpusFormatterBase(OpusFormatterBase &&) = default;
            OpusFormatterBase &operator=(const OpusFormatterBase &) = default;
            OpusFormatterBase &operator=(OpusFormatterBase &&) = default;

            virtual ~OpusFormatterBase() noexcept
            {

            }

            virtual std::string make_help(const OpusApp *, std::string, OpusAppFormatMode) const = 0;

            void label(std::string key, std::string val)
            {
                labels_[key] = val;
            }

            void column_width(std::size_t val)
            {
                column_width_ = val;
            }

            void long_OpusOption_alignment_ratio(float ratio);

            void right_column_width(std::size_t val)
            {
                right_column_width_ = val;
            }

            void description_paragraph_width(std::size_t val)
            {
                description_paragraph_width_ = val;
            }

            void footer_paragraph_width(std::size_t val)
            {
                footer_paragraph_width_ = val;
            }
            void enable_description_formatting(bool value = true)
            {
                enable_description_formatting_ = value;
            }
            void enable_footer_formatting(bool value = true)
            {
                enable_footer_formatting_ = value;
            }

            void enable_OpusOption_defaults(bool value = true)
            {
                enable_OpusOption_defaults_ = value;
            }

            void enable_OpusOption_type_names(bool value = true)
            {
                enable_OpusOption_type_names_ = value;
            }

            void enable_default_flag_values(bool value = true)
            {
                enable_default_flag_values_ = value;
            }


            [[nodiscard]]
            std::string get_label(std::string key) const;

            [[nodiscard]]
            std::size_t get_column_width() const
            {
                return column_width_;
            }

            [[nodiscard]]
            std::size_t get_right_column_width() const
            {
                return right_column_width_;
            }

            [[nodiscard]]
            std::size_t get_description_paragraph_width() const
            {
                return description_paragraph_width_;
            }

            [[nodiscard]]
            std::size_t get_footer_paragraph_width() const
            {
                return footer_paragraph_width_;
            }

            [[nodiscard]]
            float get_long_OpusOption_alignment_ratio() const
            {
                return long_OpusOption_alignment_ratio_;
            }

            [[nodiscard]]
            bool is_description_paragraph_formatting_enabled() const
            {
                return enable_description_formatting_;
            }

            [[nodiscard]]
            bool is_footer_paragraph_formatting_enabled() const
            {
                return enable_footer_formatting_;
            }

            [[nodiscard]]
            bool is_OpusOption_defaults_enabled() const
            {
                return enable_OpusOption_defaults_;
            }

            [[nodiscard]]
            bool is_OpusOption_type_names_enabled() const
            {
                return enable_OpusOption_type_names_;
            }

            [[nodiscard]]
            bool is_default_flag_values_enabled() const
            {
                return enable_default_flag_values_;
            }

    };

    class OpusFormatterLambda final : public OpusFormatterBase
    {
            using funct_t = std::function<std::string(const OpusApp *, std::string, OpusAppFormatMode)>;

            funct_t lambda_;

        public:
            explicit OpusFormatterLambda(funct_t funct);

            ~OpusFormatterLambda() noexcept override
            {

            }

            std::string make_help(const OpusApp *OpusApp, std::string name, OpusAppFormatMode mode) const override;
    };

    class OpusFormatter : public OpusFormatterBase
    {
        public:
            OpusFormatter() = default;
            OpusFormatter(const OpusFormatter &) = default;
            OpusFormatter(OpusFormatter &&) = default;
            OpusFormatter &operator=(const OpusFormatter &) = default;
            OpusFormatter &operator=(OpusFormatter &&) = default;
    
    
            [[nodiscard]]
            virtual std::string make_group(std::string group, bool is_positional, std::vector<const OpusOption *> opts) const;
    
            virtual std::string make_positionals(const OpusApp *OpusApp) const;
    
            std::string make_groups(const OpusApp *OpusApp, OpusAppFormatMode mode) const;
    
            virtual std::string make_subcommands(const OpusApp *OpusApp, OpusAppFormatMode mode) const;
    
            virtual std::string make_subcommand(const OpusApp *sub) const;
    
            virtual std::string make_expanded(const OpusApp *sub, OpusAppFormatMode mode) const;
    
            virtual std::string make_footer(const OpusApp *OpusApp) const;
    
            virtual std::string make_description(const OpusApp *OpusApp) const;
    
            virtual std::string make_usage(const OpusApp *OpusApp, std::string name) const;
    
            std::string make_help(const OpusApp *OpusApp, std::string, OpusAppFormatMode mode) const override;
    
            virtual std::string make_OpusOption(const OpusOption *, bool) const;
    
            virtual std::string make_OpusOption_name(const OpusOption *, bool) const;
    
            virtual std::string make_OpusOption_opts(const OpusOption *) const;
    
            virtual std::string make_OpusOption_desc(const OpusOption *) const;
    
            virtual std::string make_OpusOption_usage(const OpusOption *opt) const;

    };
}

















































