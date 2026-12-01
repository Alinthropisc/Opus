#pragma once

#include <string>
#include <vector>
#include <cstdint>
#include <iosfwd>
#include <string>
#include <vector>

#include "../core/opus_app.hh"
#include "../core/opus_errors.hh"
#include "../core/opus_fwd.hh"
#include "../core/opus_tools.hh"

namespace opus
{
    class OpusApp;

    // enumeration of output modes for writing config files
    enum class OpusConfigOutputMode : std::uint8_t {
        Active = 0,
        AllDefaults,
        ActiveSubcommandDefaults,
    };

    // Holds values to load into Options
    struct OpusConfigItem {
        // This is the list of parents
        std::vector<std::string> parents{};
        // This is the name
        std::string name{};
        // Listing of inputs
        std::vector<std::string> inputs{};
        // @brief indicator if a multiline vector separator was inserted
        bool multiline{false};
        // The list of parents and name joined by "."
        [[nodiscard]]
        std::string fullname() const;
    };

    // This class provides a converter for configuration files.
    class OpusConfig
    {
        protected:
            std::vector<OpusConfigItem> items{};

        public:
            // Convert an app into a configuration
            virtual std::string to_config(const OpusApp *, bool, bool, std::string) const = 0;
            // Convert an app into a configuration
            virtual std::string to_config(const OpusApp *app, OpusConfigOutputMode mode, bool write_description, std::string prefix) const;
            // Convert a configuration into an app
            virtual std::vector<OpusConfigItem> from_config(std::istream &) const = 0;
            // Get a flag value
            [[nodiscard]]
            virtual std::string to_flag(const OpusConfigItem &item) const;
            // Parse a config file, throw an error (ParseError:ConfigParseError or FileError) on failure
            [[nodiscard]]
            std::vector<OpusConfigItem> from_file(const std::string &name) const;
            // Virtual destructor
            virtual ~OpusConfig() = default;
    };

    // This converter works with INI/TOML files; to write INI files use ConfigINI
    class OpusConfigBase : public OpusConfig
    {
        protected:
            /// the character used for comments
            char commentChar = '#';
            // the character used to start an array '\0' is a default to not use
            char arrayStart = '[';
            // the character used to end an array '\0' is a default to not use
            char arrayEnd = ']';
            // the character used to separate elements in an array
            char arraySeparator = ',';
            // the character used separate the name from the value
            char valueDelimiter = '=';
            // the character to use around strings
            char stringQuote = '"';
            // the character to use around single characters and literal strings
            char literalQuote = '\'';
            // the maximum number of layers to allow
            std::uint8_t maximumLayers{255};
            // the separator used to separator parent layers
            char parentSeparatorChar{'.'};
            // comment default values
            bool commentDefaultsBool = false;
            // specify the config reader should collapse repeated field names to a single vector
            bool allowMultipleDuplicateFields{false};
            // Specify the configuration index to use for arrayed sections
            int16_t configIndex{-1};
            // Specify the configuration section that should be used
            std::string configSection{};

        public:
            std::string to_config(const OpusApp * /*app*/, OpusConfigOutputMode mode, bool write_description, std::string prefix) const override;
            std::string to_config(const OpusApp * /*app*/, bool default_also, bool write_description, std::string prefix) const override;
            std::vector<OpusConfigItem> from_config(std::istream &input) const override;
            // Specify the configuration for comment characters
            OpusConfigBase *comment(char cchar)
            {
                commentChar = cchar;
                return this;
            }
            // Specify the start and end characters for an array
            OpusConfigBase *arrayBounds(char aStart, char aEnd)
            {
                arrayStart = aStart;
                arrayEnd = aEnd;
                return this;
            }
            // Specify the delimiter character for an array
            OpusConfigBase *arrayDelimiter(char aSep)
            {
                arraySeparator = aSep;
                return this;
            }
            // Specify the delimiter between a name and value
            OpusConfigBase *valueSeparator(char vSep)
            {
                valueDelimiter = vSep;
                return this;
            }
            // Specify the quote characters used around strings and literal strings
            OpusConfigBase *quoteCharacter(char qString, char literalChar)
            {
                stringQuote = qString;
                literalQuote = literalChar;
                return this;
            }
            // Specify the maximum number of parents
            OpusConfigBase *maxLayers(uint8_t layers)
            {
                maximumLayers = layers;
                return this;
            }
            // Specify the separator to use for parent layers
            OpusConfigBase *parentSeparator(char sep)
            {
                parentSeparatorChar = sep;
                return this;
            }
            // comment default value options
            OpusConfigBase *commentDefaults(bool comDef = true)
            {
                commentDefaultsBool = comDef;
                return this;
            }
            // get a reference to the configuration section
            std::string &sectionRef()
            {
                return configSection;
            }
            // get the section
            [[nodiscard]]
            const std::string &section() const
            {
                return configSection;
            }
            // specify a particular section of the configuration file to use
            OpusConfigBase *section(const std::string &sectionName)
            {
                configSection = sectionName;
                return this;
            }
            // get a reference to the configuration index
            int16_t &indexRef()
            {
                return configIndex;
            }
            // get the section index
            [[nodiscard]]
            int16_t index() const
            {
                return configIndex;
            }
            // specify a particular index in the section to use (-1) for all sections to use
            OpusConfigBase *index(int16_t sectionIndex)
            {
                configIndex = sectionIndex;
                return this;
            }
            // specify that multiple duplicate arguments should be merged even if not sequential
            OpusConfigBase *allowDuplicateFields(bool value = true)
            {
                allowMultipleDuplicateFields = value;
                return this;
            }
    };

    // the default Config is the TOML file format
    using OpusConfigTOML = OpusConfigBase;

    // ConfigINI generates a "standard" INI compliant output
    class OpusConfigINI : public OpusConfigTOML
    {

        public:
            OpusConfigINI();
    };

    std::string convert_arg_for_ini(const std::string &arg, char string_quote = '"', char literal_quote = '\'', bool disable_multi_line = false);
    std::string ini_join(const std::vector<std::string> &args,char sepChar = ',',char arrayStart = '[',char arrayEnd = ']',char stringQuote = '"',char literalQuote = '\'');
    void clean_name_string(std::string &name, const std::string &key_chars);
    std::vector<std::string> generate_parents(const std::string &section, std::string &name, char parent_separator);
    void check_parent_segments(std::vector<OpusConfigItem> &output, const std::string &currentSection, char parentSeparator);
}


















































