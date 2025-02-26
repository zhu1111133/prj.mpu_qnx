/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include "init_value_parser.h"

#include "utils/logging.h"

#include <ara/per/per_error_domain.h>

#include <ara/core/string.h>

#include <cstdint>

using ara::core::Result;
using ara::core::String;
using ara::core::StringView;
using ara::core::Vector;
using ara::per::PerErrc;

namespace config
{
namespace _detail
{

/// @brief Implementation for InitValueParser::parseInitValueText.
template <class DataT>
// coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
[[nodiscard]] static StringView
/* RULECHECKER_comment(2, 1, check_max_parameters, "Required by current design.", false) */
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] wi 56899 - static template function and not be reused within a namespace.
parseInitValueTextImpl(const DataT& data, StringView kvsName, StringView key, StringView initKind) noexcept
{
    // parse initValue
    StringView initValue {};
    if (data.initValue_text() != nullptr)
    {
        initValue = StringView { data.initValue_text()->c_str(), data.initValue_text()->size() };
    }
    else
    {
        // empty string is a valid value but may not be written by flatbuffers to binary file
        // interpret field not set as an empty string rather than raising an error
        initValue = "";
    }

    // log and return
    ARA_PER_LOG_INFO() << "[kvsMapping: " << kvsName << ", dataElement: " << key << ", initKind: " << initKind
                       << ", initValue: " << initValue << "] loaded initValue";
    return initValue;
}

/// @brief Implementation for InitValueParser::parseInitValueNumerical.
template <class DataT>
// coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
[[nodiscard]] static Result<StringView>
/* RULECHECKER_comment(2, 1, check_max_parameters, "Required by current design.", false) */
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] wi 56899 - static template function and not be reused within a namespace.
parseInitValueNumericalImpl(const DataT& data, StringView kvsName, StringView key, StringView initKind) noexcept
{
    using RetT = Result<StringView>;

    // try to parse initValue
    if (data.initValue_numerical() != nullptr)
    {
        StringView initValue { data.initValue_numerical()->c_str(), data.initValue_numerical()->size() };
        ARA_PER_LOG_INFO() << "[kvsMapping: " << kvsName << ", dataElement: " << key << ", initKind: " << initKind
                           << ", initValue: " << initValue << "] loaded initValue";
        return RetT::FromValue(initValue);
    }
    else
    {
        ARA_PER_LOG_ERROR() << "[kvsMapping: " << kvsName << ", dataElement: " << key << ", initKind: " << initKind
                            << "] no initValue of specified kind found";
        return RetT::FromError(PerErrc::kExtConfigFieldNotSet);
    }
}

/// @brief Implementation for InitValueParser::parseInitValueArray.
template <class DataT>
// coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
[[nodiscard]] static Result<Vector<StringView>>
// RULECHECKER_comment(3, 1, check_max_control_nesting_depth, "Nested conditionals formatted clearly, make understanding intention easier for reviewers.", true);
/* RULECHECKER_comment(2, 1, check_max_parameters, "Required by current design.", false) */
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] wi 56899 - static template function and not be reused within a namespace.
parseInitValueArrayImpl(const DataT& data, StringView kvsName, StringView key, StringView initKind) noexcept
{
    using RetT = Result<Vector<StringView>>;

    Vector<StringView> elements {};
    StringView initInnerKind { "" };

    // try to parse initValue
    if (data.initValue_array() != nullptr)
    {
        std::int64_t index { 0 };
        for (auto&& val : *data.initValue_array())
        {
            // check element is not null
            if (val == nullptr)
            {
                ARA_PER_LOG_ERROR() << "[kvsMapping: " << kvsName << ", dataElement: " << key
                                    << ", initKind: " << initKind << ", index: " << index
                                    << "] initValue array element is null";
                return RetT::FromError(PerErrc::kExtConfigFieldNotSet);
            }

            // check value_kind exists
            if (val->value_kind() == nullptr)
            {
                ARA_PER_LOG_ERROR() << "[kvsMapping: " << kvsName << ", dataElement: " << key
                                    << ", initKind: " << initKind << ", index: " << index
                                    << "] initValue array element initElemKind not found";
                return RetT::FromError(PerErrc::kExtConfigFieldNotSet);
            }
            // compare it to existing value_kind from previous array elements (unless we're at index 0)
            else if ((index != 0) && (initInnerKind != val->value_kind()->c_str()))
            {
                ARA_PER_LOG_ERROR() << "[kvsMapping: " << kvsName << ", dataElement: " << key
                                    << ", initKind: " << initKind << ", index: " << index
                                    << "] initValue array not homogenous";
                return RetT::FromError(PerErrc::kExtConfigParsingFailed);
            }
            // save value_kind
            else
            {
                initInnerKind = StringView { val->value_kind()->c_str(), val->value_kind()->size() };
            }

            // get value
            if (initInnerKind == "TextValueSpecification")
            {
                if (val->value_text() != nullptr)
                {
                    elements.emplace_back(val->value_text()->c_str(), val->value_text()->size());
                }
                else
                {
                    // empty string is a valid value but may not be written by flatbuffers to binary file
                    // interpret field not set as an empty string rather than raising an error
                    elements.emplace_back("");
                }
            }
            else if (initInnerKind == "NumericalValueSpecification")
            {
                if (val->value_numerical() != nullptr)
                {
                    elements.emplace_back(val->value_numerical()->c_str(), val->value_numerical()->size());
                }
                else
                {
                    ARA_PER_LOG_ERROR() << "[kvsMapping: " << kvsName << ", dataElement: " << key
                                        << ", initKind: " << initKind << "index: " << index << ", initInnerKind"
                                        << initInnerKind << "] no initValue of innerKind specification found";
                    return RetT::FromError(PerErrc::kExtConfigFieldNotSet);
                }
            }
            else
            {
                ARA_PER_LOG_ERROR() << "[kvsMapping: " << kvsName << ", dataElement: " << key
                                    << ", initKind: " << initKind << ", index: " << index << ", initInnerKind"
                                    << initInnerKind << "] unsupported initInnerKind";
                return RetT::FromError(PerErrc::kExtConfigParsingFailed);
            }

            // don't forget to increment index
            ++index;
        }
    }
    else
    {
        // empty vector is a valid value but may not be written by flatbuffers to binary file
        // interpret field not set as an empty vector rather than raising an error
    }

    // create string representation of array (for logging)
    String arrayValue {};
    if (elements.empty())
    {
        arrayValue = "{ }";
    }
    else
    {
        arrayValue = "{ ";
        for (unsigned idx { 0U }; idx != elements.size() - 1U; ++idx)
        {
            arrayValue += elements[idx];
            arrayValue += ", ";
        }
        arrayValue += elements.back();
        arrayValue += " }";
    }

    // log and return
    ARA_PER_LOG_INFO() << "[kvsMapping: " << kvsName << ", dataElement: " << key << ", initKind: " << initKind
                       << ", initInnerKind: " << initInnerKind << ", initValue: " << arrayValue
                       << "] loaded initValue with " << elements.size() << " sub-elements";
    return RetT::FromValue(std::move(elements));
}

/* RULECHECKER_comment(1, 5, check_max_parameters, "Required by current design.", false) */
StringView
InitValueParser::parseInitValueText(const DataRequiredComSpecT& rcsData,
                                    StringView kvsName,
                                    StringView key,
                                    StringView initKind) noexcept
{
    // call implementation
    return parseInitValueTextImpl(rcsData, kvsName, key, initKind);
}

/* RULECHECKER_comment(1, 5, check_max_parameters, "Required by current design.", false) */
StringView
InitValueParser::parseInitValueText(const DataDeploymentT& dData,
                                    StringView kvsName,
                                    StringView key,
                                    StringView initKind) noexcept
{
    // call implementation
    return parseInitValueTextImpl(dData, kvsName, key, initKind);
}

/* RULECHECKER_comment(1, 5, check_max_parameters, "Required by current design.", false) */
Result<StringView>
InitValueParser::parseInitValueNumerical(const DataRequiredComSpecT& rcsData,
                                         StringView kvsName,
                                         StringView key,
                                         StringView initKind) noexcept
{
    // call implementation
    return parseInitValueNumericalImpl(rcsData, kvsName, key, initKind);
}

/* RULECHECKER_comment(1, 5, check_max_parameters, "Required by current design.", false) */
Result<StringView>
InitValueParser::parseInitValueNumerical(const DataDeploymentT& dData,
                                         StringView kvsName,
                                         StringView key,
                                         StringView initKind) noexcept
{
    // call implementation
    return parseInitValueNumericalImpl(dData, kvsName, key, initKind);
}

/* RULECHECKER_comment(1, 5, check_max_parameters, "Required by current design.", false) */
Result<Vector<StringView>>
InitValueParser::parseInitValueArray(const DataRequiredComSpecT& rcsData,
                                     StringView kvsName,
                                     StringView key,
                                     StringView initKind) noexcept
{
    // call implementation
    return parseInitValueArrayImpl(rcsData, kvsName, key, initKind);
}

/* RULECHECKER_comment(1, 5, check_max_parameters, "Required by current design.", false) */
Result<Vector<StringView>>
InitValueParser::parseInitValueArray(const DataDeploymentT& dData,
                                     StringView kvsName,
                                     StringView key,
                                     StringView initKind) noexcept
{
    // call implementation
    return parseInitValueArrayImpl(dData, kvsName, key, initKind);
}

}  // namespace _detail
}  // namespace config
