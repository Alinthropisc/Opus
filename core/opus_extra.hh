#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <initializer_list>
#include <iterator>
#include <locale>
#include <map>
#include <memory>
#include <sstream>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

#include "opus_errors.hh"
#include "opus_macros.hh"
#include "opus_tools.hh"
#include "opus_validators.hh"

namespace opus
{
    class IPV4Validator : public OpusValidator
    {
        public:
            IPV4Validator();
    };

    template <typename DesiredType> class OpusTypeValidator : public OpusValidator
    {
        public:
            explicit OpusTypeValidator(const std::string &validator_name): OpusValidator(validator_name, [](std::string &input_string)
            {
                using CLI::detail::lexical_cast;
                auto val = DesiredType();
                if(!lexical_cast(input_string, val))
                {
                    return std::string("Failed parsing ") + input_string + " as a " + detail::type_name<DesiredType>();
                }
                return std::string{};
            }) {}
            OpusTypeValidator() : OpusTypeValidator(detail::type_name<DesiredType>())
            {

            }
    };

    inline const OpusTypeValidator<double> OpusNumber("NUMBER");

    class OpusBound : public OpusValidator
    {
        public:
            template <typename T> Bound(T min_val, T max_val)
            {
                if(is_nan(min_val) || detail::is_nan(max_val))
                {
                    throw ValidationError("Bound endpoints must not be NaN");
                }
                std::stringstream out;
                out << detail::type_name<T>() << " bounded to [" << min_val << " - " << max_val << "]";
                description(out.str());

                func_ = [min_val, max_val](std::string &input) {
                    using lexical_cast;
                    T val;
                    bool converted = lexical_cast(input, val);
                    if(!converted)
                    {
                        return std::string("Value ") + input + " could not be converted";
                    }
                    if(is_nan(val))
                    {
                        std::stringstream err;
                        err << "Value " << input << " cannot be bounded to [";
                        err << min_val << " - " << max_val << "]";
                        return err.str();
                    }
                    if(val < min_val)
                    {
                        input = to_string(min_val);
                    }
                    else if(val > max_val)
                    {
                        input = to_string(max_val);
                    }
                    return std::string{};
                };
            }

            template <typename T> explicit Bound(T max_val) : Bound(static_cast<T>(0), max_val)
            {

            }
    };


    inline const OpusIPV4Validator ValidIPV4;

        template <typename T,enable_if_t<is_copyable_ptr<typename std::remove_reference<T>::type>::value, OpusEnabler> = dummy> auto smart_deref(T value) -> decltype(*value)
        {
            return *value;
        }

        template <typename T,enable_if_t<!is_copyable_ptr<typename std::remove_reference<T>::type>::value, OpusEnabler> = dummy> typename std::remove_reference<T>::type &smart_deref(T &value)
        {
            return value;
        }

        template <typename T> std::string generate_set(const T &set)
        {
            using element_t = typename element_type<T>::type;
            using iteration_type_t = typename pair_adaptor<element_t>::value_type;
            std::string out(1, '{');
            out.append(detail::join(smart_deref(set),[](const iteration_type_t &v) {
                return pair_adaptor<element_t>::first(v);
                },","));
            out.push_back('}');
            return out;
        }

        template <typename T> std::string generate_map(const T &map, bool key_only = false)
        {
            using element_t = typename detail::element_type<T>::type;
            using iteration_type_t = typename detail::pair_adaptor<element_t>::value_type;
            std::string out(1, '{');
            out.append(detail::join(smart_deref(map),[key_only](const iteration_type_t &v) {
                        std::string res{to_string(pair_adaptor<element_t>::first(v))};

                        if(!key_only) {
                            res.append("->");
                            res += to_string(pair_adaptor<element_t>::second(v));
                        }
                        return res;
                    },
                    ","));
            out.push_back('}');
            return out;
        }

        template <typename C, typename V> struct has_find {
            template <typename CC, typename VV>
            static auto test(int) -> decltype(std::declval<CC>().find(std::declval<VV>()), std::true_type());
            template <typename, typename> static auto test(...) -> decltype(std::false_type());
            static const auto value = decltype(test<C, V>(0))::value;
            using type = std::integral_constant<bool, value>;
        };

        template <typename T, typename V, enable_if_t<!has_find<T, V>::value, OpusEnabler> = dummy>auto search(const T &set, const V &val) -> std::pair<bool, decltype(std::begin(detail::smart_deref(set)))>
        {
            using element_t = typename detail::element_type<T>::type;
            auto &setref = detail::smart_deref(set);

            auto it = std::find_if(std::begin(setref), std::end(setref), [&val](decltype(*std::begin(setref)) v) {
                return (pair_adaptor<element_t>::first(v) == val);
            });
            return {(it != std::end(setref)), it};
        }

        template <typename T, typename V, enable_if_t<has_find<T, V>::value, OpusEnabler> = dummy>auto search(const T &set, const V &val) -> std::pair<bool, decltype(std::begin(detail::smart_deref(set)))>
        {
            auto &setref = detail::smart_deref(set);
            auto it = setref.find(val);
            return {(it != std::end(setref)), it};
        }

        template <typename T, typename V> auto search(const T &set, const V &val, const std::function<V(V)> &filter_function) -> std::pair<bool, decltype(std::begin(detail::smart_deref(set)))> {
            using element_t = typename element_type<T>::type;
            auto res = search(set, val);

            if((res.first) || (!(filter_function)))
            {
                return res;
            }
            auto &setref = detail::smart_deref(set);
            auto it = std::find_if(std::begin(setref), std::end(setref), [&](decltype(*std::begin(setref)) v) {
                V a{pair_adaptor<element_t>::first(v)};
                a = filter_function(a);
                return (a == val);
            });
            return {(it != std::end(setref)), it};
        }

    class OpusIsMember : public OpusValidator
    {
        public:
            using filter_fn_t = std::function<std::string(std::string)>;

            /// This allows in-place construction using an initializer list
            template <typename T, typename... Args>OpusIsMember(std::initializer_list<T> values, Args &&...args): OpusIsMember(std::vector<T>(values), std::forward<Args>(args)...)
            {

            }

            template <typename T> explicit OpusIsMember(T &&set) : IsMember(std::forward<T>(set), nullptr)
            {

            }

            template <typename T, typename F> explicit IsMember(T set, F filter_function)
            {

                using element_t = typename element_type<T>::type;
                using item_t = typename pair_adaptor<element_t>::first_type;
                using local_item_t = typename OpusIsMemberType<item_t>::type;

                std::function<local_item_t(local_item_t)> filter_fn = filter_function;

                auto shared_set = std::make_shared<T>(std::move(set));

                desc_function_ = [shared_set]() { return detail::generate_set(detail::smart_deref(*shared_set)); };

                func_ = [shared_set, filter_fn](std::string &input) {
                    using CLI::detail::lexical_cast;
                    local_item_t b;

                    if(!lexical_cast(input, b))
                    {
                        return input;
                    }
                    if(filter_fn)
                    {
                        b = filter_fn(b);
                    }
                    auto res = detail::search(*shared_set, b, filter_fn);

                    if(res.first)
                    {
                        if(filter_fn)
                        {
                            input = value_string(pair_adaptor<element_t>::first(*(res.second)));
                        }

                        return std::string{};
                    }

                    return input + " not in " + detail::generate_set(detail::smart_deref(*shared_set));
                };
            }

            template <typename T, typename... Args>OpusIsMember(T &&set, filter_fn_t filter_fn_1, filter_fn_t filter_fn_2, Args &&...other): OpusIsMember(std::forward<T>(set),[filter_fn_1, filter_fn_2](std::string a) { return filter_fn_2(filter_fn_1(a)); },other...)
                    {

                    }
    };

    template <typename T> using OpusTransformPairs = std::vector<std::pair<std::string, T>>;

    class OpusTransformer : public OpusValidator
    {
        public:
            using filter_fn_t = std::function<std::string(std::string)>;

            /// This allows in-place construction
            template <typename... OpusArgs> OpusTransformer(std::initializer_list<std::pair<std::string, std::string>> values, OpusArgs &&...args): OpusTransformer(TransformPairs<std::string>(values), std::forward<Args>(args)...)
            {

            }

            template <typename T> explicit Transformer(T &&mapping) : Transformer(std::forward<T>(mapping), nullptr)
            {

            }

            template <typename T, typename F> explicit Transformer(T mapping, F filter_function)
            {
                static_assert(detail::pair_adaptor<typename element_type<T>::type>::value,"mapping must produce value pairs");
                using element_t = typename detail::element_type<T>::type;
                using item_t = typename detail::pair_adaptor<element_t>::first_type;
                using local_item_t = typename IsMemberType<item_t>::type;
                std::function<local_item_t(local_item_t)> filter_fn = filter_function;
                auto shared_mapping = std::make_shared<T>(std::move(mapping));

                    return generate_map(smart_deref(*shared_mapping));
                };

                func_ = [shared_mapping, filter_fn](std::string &input) {
                    using CLI::detail::lexical_cast;
                    local_item_t b;
                    if(!lexical_cast(input, b))
                    {
                        return std::string();
                    }
                    if(filter_fn)
                    {
                        b = filter_fn(b);
                    }
                    auto res = search(*shared_mapping, b, filter_fn);

                    if(res.first)
                    {
                        input = value_string(pair_adaptor<element_t>::second(*res.second));
                    }
                    return std::string{};
                };
            }

            /// You can pass in as many filter functions as you like, they nest
            template <typename T, typename... OpusArgs> OpusTransformer(T &&mapping, filter_fn_t filter_fn_1, filter_fn_t filter_fn_2, OpusArgs &&...other): OpusTransformer(std::forward<T>(mapping),[filter_fn_1, filter_fn_2](std::string a) { return filter_fn_2(filter_fn_1(a)); },other...)
                    {

                    }
    };

    class OpusCheckedTransformer : public OpusValidator {
        public:
            using filter_fn_t = std::function<std::string(std::string)>;

            /// This allows in-place construction
            template <typename... OpusArgs> OpusCheckedTransformer(std::initializer_list<std::pair<std::string, std::string>> values, OpusArgs &&...args): CheckedTransformer(TransformPairs<std::string>(values), std::forward<Args>(args)...) {}

            template <typename T> explicit CheckedTransformer(T mapping) : CheckedTransformer(std::move(mapping), nullptr)
            {

            }

            template <typename T, typename F> explicit CheckedTransformer(T mapping, F filter_function)
            {
                static_assert(pair_adaptor<typename element_type<T>::type>::value,"mapping must produce value pairs");
                using element_t = typename element_type<T>::type;
                using item_t = typename pair_adaptor<element_t>::first_type;
                using local_item_t = typename IsMemberType<item_t>::type;
                using iteration_type_t = typename pair_adaptor<element_t>::value_type;

                std::function<local_item_t(local_item_t)> filter_fn = filter_function;

                auto shared_mapping = std::make_shared<T>(std::move(mapping));

                auto tfunc = [shared_mapping]() {
                    std::string out("value in ");
                    out += generate_map(detail::smart_deref(*shared_mapping)) + " OR {";
                    out += join(smart_deref(*shared_mapping),[](const iteration_type_t &v) {
                                return value_string(pair_adaptor<element_t>::second(v));
                                },",");
                    out.push_back('}');
                    return out;
                };
                desc_function_ = tfunc;

                func_ = [shared_mapping, tfunc, filter_fn](std::string &input) {
                    using CLI::detail::lexical_cast;
                    local_item_t b;
                    bool converted = lexical_cast(input, b);

                    if(converted)
                    {
                        if(filter_fn)
                        {
                            b = filter_fn(b);
                        }
                        auto res = detail::search(*shared_mapping, b, filter_fn);
                        if(res.first)
                        {
                            input = detail::value_string(detail::pair_adaptor<element_t>::second(*res.second));
                            return std::string{};
                        }
                    }
                    for(const auto &v : detail::smart_deref(*shared_mapping))
                    {
                        auto output_string = detail::value_string(detail::pair_adaptor<element_t>::second(v));

                        if(output_string == input)
                        {
                            return std::string();
                        }
                    }
                    return "Check " + input + " " + tfunc() + " FAILED";
                };
            }

            template <typename T, typename... OpusArgs>OpusCheckedTransformer(T &&mapping, filter_fn_t filter_fn_1, filter_fn_t filter_fn_2, OpusArgs &&...other): OpusCheckedTransformer(std::forward<T>(mapping),[filter_fn_1, filter_fn_2](std::string a) {
                return filter_fn_2(filter_fn_1(a));
                },other...)
                {}
    };

    inline std::string ignore_case(std::string item)
    {
        return detail::to_lower(item);
    }

    inline std::string ignore_underscore(std::string item)
    {
        return detail::remove_underscore(item);
    }

    inline std::string ignore_space(std::string item)
    {
        item.erase(std::remove(std::begin(item), std::end(item), ' '), std::end(item));
        item.erase(std::remove(std::begin(item), std::end(item), '\t'), std::end(item));
        return item;
    }

    class OpusAsNumberWithUnit : public OpusValidator
    {
        public:

            enum OpusOptions : std::uint8_t {
                CASE_SENSITIVE = 0,
                CASE_INSENSITIVE = 1,
                UNIT_OPTIONAL = 0,
                UNIT_REQUIRED = 2,
                DEFAULT = CASE_INSENSITIVE | UNIT_OPTIONAL
            };

            template <typename OpusNumber> explicit AsNumberWithUnit(std::map<std::string, OpusNumber> mapping,OpusOptions opts = DEFAULT,const std::string &unit_name = "UNIT")
            {
                description(generate_description<OpusNumber>(unit_name, opts));
                validate_mapping(mapping, opts);

                func_ = [mapping, opts](std::string &input) -> std::string {
                    OpusNumber num{};
                    detail::rtrim(input);

                    if(input.empty())
                    {
                        return std::string("Input is empty");
                    }
                    auto unit_begin = input.end();
                    const std::locale loc{};

                    while(unit_begin > input.begin() && std::isalpha(*(unit_begin - 1), loc))
                    {
                        --unit_begin;
                    }
                    std::string unit{unit_begin, input.end()};
                    input.resize(static_cast<std::size_t>(std::distance(input.begin(), unit_begin)));
                    detail::trim(input);

                    if(opts & UNIT_REQUIRED && unit.empty())
                    {
                        return std::string("Missing mandatory unit");
                    }
                    if(opts & CASE_INSENSITIVE)
                    {
                        unit = to_lower(unit);
                    }

                    if(unit.empty())
                    {
                        using CLI::detail::lexical_cast;

                        if(!lexical_cast(input, num))
                        {
                            return std::string("Value ") + input + " could not be converted to " + detail::type_name<Number>();
                        }
                        return {};
                    }
                    auto it = mapping.find(unit);

                    if(it == mapping.end())
                    {
                        return unit + " unit not recognized. Allowed values: " + generate_map(mapping, true);
                    }

                    if(!input.empty())
                    {
                        using lexical_cast;
                        bool converted = lexical_cast(input, num);

                        if(!converted)
                        {
                            return std::string("Value ") + input + " could not be converted to " + type_name<Number>();
                        }
                        bool ok = checked_multiply(num, it->second);

                        if(!ok)
                        {
                            return to_string(num) + " multiplied by " + unit +" factor would cause number overflow. Use smaller value.";
                        }
                    }
                    else
                    {
                        num = static_cast<Number>(it->second);
                    }
                    input = detail::to_string(num);
                    return {};
                };
            }

            private:
                template <typename Number> static void validate_mapping(std::map<std::string, Number> &mapping, Options opts)
                {
                    for(auto &kv : mapping)
                    {
                        if(kv.first.empty())
                        {
                            throw OpusValidationError("Unit must not be empty.");
                        }
                        if(!detail::isalpha(kv.first))
                        {
                            throw OpusValidationError("Unit must contain only letters.");
                        }
                    }

                    // make all units lowercase if CASE_INSENSITIVE
                    if(opts & CASE_INSENSITIVE)
                    {
                        std::map<std::string, Number> lower_mapping;

                        for(auto &kv : mapping)
                        {
                            auto s = detail::to_lower(kv.first);

                            if(lower_mapping.count(s))
                            {
                                throw OpusValidationError(std::string("Several matching lowercase unit representations are found: ") +s);
                            }
                            lower_mapping[std::move(s)] = kv.second;
                        }
                        mapping = std::move(lower_mapping);
                    }
                }

                template <typename OpusNumber> static std::string generate_description(const std::string &name, Options opts)
                {
                    std::stringstream out;
                    out << detail::type_name<OpusNumber>() << ' ';

                    if(opts & UNIT_REQUIRED)
                    {
                        out << name;
                    }
                    else
                    {
                        out << '[' << name << ']';
                    }
                    return out.str();
                }
    };

    inline OpusAsNumberWithUnit::Options operator|(const OpusAsNumberWithUnit::Options &a, const OpusAsNumberWithUnit::Options &b)
    {
        return static_cast<OpusAsNumberWithUnit::Options>(static_cast<int>(a) | static_cast<int>(b));
    }

    class OpusAsSizeValue : public OpusAsNumberWithUnit
    {
        public:
            using result_t = std::uint64_t;

            explicit OpusAsSizeValue(bool kb_is_1000);

        private:
            static std::map<std::string, result_t> init_mapping(bool kb_is_1000);

            static const std::map<std::string, result_t> &get_mapping(bool kb_is_1000);
    };

#if defined(OPUS_ENABLE_EXTRA_VALIDATORS) && OPUS_ENABLE_EXTRA_VALIDATORS != 0
#if OPUS_HAS_FILESYSTEM
    enum class OpusPermission : std::uint8_t {
        none = 0,
        read = 1,
        write = 2,
        exec = 4,
    };
    class OpusPermissionValidator : public OpusValidator {
      public:
        explicit OpusPermissionValidator(Permission permission);
    };

    class OpusFileSizeValidator : public OpusValidator
    {
        public:
            explicit OpusFileSizeValidator(std::uint64_t min_size, std::uint64_t max_size = 0);
    };

    CLI11_MODULE_INLINE const OpusPermissionValidator ReadPermissions(detail::Permission::read);

    CLI11_MODULE_INLINE const OpusPermissionValidator WritePermissions(detail::Permission::write);

    CLI11_MODULE_INLINE const OpusPermissionValidator ExecPermissions(detail::Permission::exec);

    CLI11_MODULE_INLINE const OpusFileSizeValidator NonEmptyFile(1, 0);
#endif

#endif

}