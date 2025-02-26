/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include "data_element_parser.h"
#include "init_value_parser.h"

#include "utils/logging.h"

#include <ara/per/per_error_domain.h>

using ara::core::Optional;
using ara::core::Result;

using ara::core::StringView;
using ara::core::Variant;
using ara::core::Vector;
using ara::per::PerErrc;

namespace config
{
namespace _detail
{

// re-define this type here just so we can keep everything private
using InitValueT = Variant<StringView, Vector<StringView>>;

/// @brief Implementation helper to parse init value.
template <class DataT>
// coverity[autosar_cpp14_a1_1_1_violation] C++17 implementation predecessor and important in finding bugs
[[nodiscard]] static Result<Optional<InitValueT>>
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] wi 56899 - static template function and not be reused within a namespace.
parseInitValueImpl(const DataT& data, StringView kvsName, StringView key) noexcept
{
    using RetT = Result<Optional<InitValueT>>;
    using config::_detail::InitValueParser;

    // skip if no initValue_kind is present
    if ((data.initValue_kind() == nullptr) || (data.initValue_kind()->size() == 0U))
    {
        return RetT::FromValue(ara::core::nullopt);
    }
    StringView initKind { data.initValue_kind()->c_str(), data.initValue_kind()->size() };

    // try and parse initValue
    if (initKind == "TextValueSpecification")
    {
        StringView initValue { InitValueParser::parseInitValueText(data, kvsName, key, initKind) };
        return RetT::FromValue(initValue);
    }
    else if (initKind == "NumericalValueSpecification")
    {
        Result<StringView> initValue { InitValueParser::parseInitValueNumerical(data, kvsName, key, initKind) };
        return (initValue.HasValue()) ? RetT::FromValue(initValue.Value()) : RetT::FromError(initValue.Error());
    }
    else if (initKind == "ArrayValueSpecification")
    {
        Result<Vector<StringView>> initValue { InitValueParser::parseInitValueArray(data, kvsName, key, initKind) };
        return (initValue.HasValue()) ? RetT::FromValue(std::move(initValue).Value())
                                      : RetT::FromError(initValue.Error());
    }
    else
    {
        ARA_PER_LOG_ERROR() << "[kvsMapping: " << kvsName << ", dataElement: " << key << ", initKind: " << initKind
                            << "] unsupported initKind";
        return RetT::FromError(PerErrc::kExtConfigParsingFailed);
    }
}

Result<StringView>
DataElementParser::parseKey(const DataInterfaceT* iDataNullable,
                            const DataDeploymentT* dDataNullable,
                            StringView kvsName) noexcept
{
    using RetT = Result<StringView>;

    // check key is available
    if ((iDataNullable == nullptr) && (dDataNullable == nullptr))
    {
        ARA_PER_LOG_ERROR() << "[kvsMapping: " << kvsName << "] both interface and deployment are null";
        return RetT::FromError(PerErrc::kExtConfigFieldNotSet);
    }

    // deployment takes priority over interface
    if (dDataNullable != nullptr)
    {
        if ((dDataNullable->shortName() == nullptr) || (dDataNullable->shortName()->size() == 0U))
        {
            ARA_PER_LOG_ERROR() << "[kvsMapping: " << kvsName << "] no key shortName found in deployment";
            return RetT::FromError(PerErrc::kExtConfigFieldNotSet);
        }
        return StringView { dDataNullable->shortName()->c_str(), dDataNullable->shortName()->size() };
    }
    else
    {
        if ((iDataNullable->shortName() == nullptr) || (iDataNullable->shortName()->size() == 0U))
        {
            ARA_PER_LOG_ERROR() << "[kvsMapping: " << kvsName << "] no key shortName found in interface";
            return RetT::FromError(PerErrc::kExtConfigFieldNotSet);
        }
        return StringView { iDataNullable->shortName()->c_str(), iDataNullable->shortName()->size() };
    }
}

/* RULECHECKER_comment(1, 5, check_max_parameters, "Required by current design.", false) */
Result<Optional<std::pair<ElementUpdateStrategy, ParsedFrom>>>
DataElementParser::parseUpdateStrategy(const DataInterfaceT* iDataNullable,
                                       const DataDeploymentT* dDataNullable,
                                       StringView kvsName,
                                       StringView key) noexcept
{
    using RetT = Result<Optional<std::pair<ElementUpdateStrategy, ParsedFrom>>>;

    // check updateStrategy is available
    if ((iDataNullable == nullptr) && (dDataNullable == nullptr))
    {
        ARA_PER_LOG_ERROR() << "[kvsMapping: " << kvsName << ", dataElement: " << key
                            << "] both interface and deployment are null";
        return RetT::FromError(PerErrc::kExtConfigFieldNotSet);
    }

    // deployment takes priority over interface
    STRFlatBuffer::PersistencyElementLevelUpdateStrategyEnum tempUpdateStrategy {
        (dDataNullable != nullptr) ? dDataNullable->updateStrategy() : iDataNullable->updateStrategy()
    };
    ParsedFrom parsedFrom { (dDataNullable != nullptr) ? ParsedFrom::DEPLOYMENT : ParsedFrom::INTERFACE };

    // parse value
    config::ElementUpdateStrategy elementUpdateStrategy;
    switch (tempUpdateStrategy)
    {
        case STRFlatBuffer::PersistencyElementLevelUpdateStrategyEnum::Delete:
            elementUpdateStrategy = ElementUpdateStrategy::DELETE;
            ARA_PER_LOG_INFO() << "[kvsMapping: " << kvsName << ", dataElement: " << key
                               << ", updateStrategy: DELETE] loaded updateStrategy";
            break;
        case STRFlatBuffer::PersistencyElementLevelUpdateStrategyEnum::KeepExisting:
            elementUpdateStrategy = ElementUpdateStrategy::KEEP_EXISTING;
            ARA_PER_LOG_INFO() << "[kvsMapping: " << kvsName << ", dataElement: " << key
                               << ", updateStrategy: KEEP_EXISTING] loaded updateStrategy";
            break;
        case STRFlatBuffer::PersistencyElementLevelUpdateStrategyEnum::Overwrite:
            elementUpdateStrategy = ElementUpdateStrategy::OVERWRITE;
            ARA_PER_LOG_INFO() << "[kvsMapping: " << kvsName << ", dataElement: " << key
                               << ", updateStrategy: OVERWRITE] loaded updateStrategy";
            break;
        default:
            ARA_PER_LOG_ERROR()
                << "[kvsMapping: " << kvsName << ", dataElement: " << key
                << "] failed to parse updateStrategy value (enum): " << static_cast<int>(tempUpdateStrategy);
            return RetT::FromError(PerErrc::kExtConfigParsingFailed);
    }

    // success
    return RetT::FromValue(RetT::value_type::value_type { elementUpdateStrategy, parsedFrom });
}

/* RULECHECKER_comment(1, 5, check_max_parameters, "Required by current design.", false) */
Result<StringView>
DataElementParser::parseTypeName(const DataInterfaceT* iDataNullable,
                                 const DataDeploymentT* dDataNullable,
                                 StringView kvsName,
                                 StringView key) noexcept
{
    using RetT = Result<StringView>;

    bool iTypeNameExists { (iDataNullable != nullptr) && (iDataNullable->typeName() != nullptr) &&
                           (iDataNullable->typeName()->size() != 0U) };
    bool dTypeNameExists { (dDataNullable != nullptr) && (dDataNullable->initValue_typeName() != nullptr) &&
                           (dDataNullable->initValue_typeName()->size() != 0U) };

    if (iTypeNameExists && dTypeNameExists)
    {
        // check both interface and deployment specify the same type name
        StringView iTypeName { iDataNullable->typeName()->c_str(), iDataNullable->typeName()->size() };
        StringView dTypeName { dDataNullable->initValue_typeName()->c_str(), dDataNullable->initValue_typeName()->size() };
        if (iTypeName != dTypeName)
        {
            ARA_PER_LOG_ERROR() << "[kvsMapping: " << kvsName << ", dataElement: " << key
                                << "] typeName mismatch between interface and deployment: '" << iTypeName << "' != '"
                                << dTypeName << '\'';
            return RetT::FromError(PerErrc::kExtConfigInconsistent);
        }
        else
        {
            ARA_PER_LOG_INFO() << "[kvsMapping: " << kvsName << ", dataElement: " << key << ", typeName: " << iTypeName
                               << "] loaded typeName";
            return iTypeName;
        }
    }
    else if (iTypeNameExists)
    {
        StringView iTypeName { iDataNullable->typeName()->c_str(), iDataNullable->typeName()->size() };
        ARA_PER_LOG_INFO() << "[kvsMapping: " << kvsName << ", dataElement: " << key << ", typeName: " << iTypeName
                           << "] loaded typeName";
        return iTypeName;
    }
    else if (dTypeNameExists)
    {
        StringView dTypeName { dDataNullable->initValue_typeName()->c_str(), dDataNullable->initValue_typeName()->size() };
        ARA_PER_LOG_INFO() << "[kvsMapping: " << kvsName << ", dataElement: " << key << ", typeName: " << dTypeName
                           << "] loaded typeName";
        return dTypeName;
    }
    else
    {
        ARA_PER_LOG_ERROR() << "[kvsMapping: " << kvsName << ", dataElement: " << key << "] no typeName found";
        return RetT::FromError(PerErrc::kExtConfigFieldNotSet);
    }
}

/* RULECHECKER_comment(1, 5, check_max_parameters, "Required by current design.", false) */
Result<Optional<std::pair<DataElementParser::InitValueT, ParsedFrom>>>
DataElementParser::parseInitValue(const DataRequiredComSpecT* rcsDataNullable,
                                  const DataDeploymentT* dDataNullable,
                                  StringView kvsName,
                                  StringView key) noexcept
{
    using RetT = Result<Optional<std::pair<InitValueT, ParsedFrom>>>;

    Optional<InitValueT> initValueOpt {};
    // coverity[autosar_cpp14_a0_1_1_violation] because it complicates the code and reduces readability.
    ParsedFrom parsedFrom {};

    // get init value from deployment
    if (dDataNullable != nullptr)
    {
        auto initValueOptRes { parseInitValueImpl(*dDataNullable, kvsName, key) };
        parsedFrom = ParsedFrom::DEPLOYMENT;
        if (initValueOptRes.HasValue() && !initValueOptRes->has_value() && rcsDataNullable != nullptr)
        {
            // fall back to required com spec
            initValueOptRes = parseInitValueImpl(*rcsDataNullable, kvsName, key);
            parsedFrom = ParsedFrom::REQUIRED_COM_SPEC;
        }
        if (!initValueOptRes.HasValue())
        {
            return RetT::FromError(initValueOptRes.Error());
        }
        initValueOpt = std::move(initValueOptRes).Value();
    }
    // get init value from required com spec
    else if (rcsDataNullable != nullptr)
    {
        auto initValueOptRes { parseInitValueImpl(*rcsDataNullable, kvsName, key) };
        parsedFrom = ParsedFrom::REQUIRED_COM_SPEC;
        if (!initValueOptRes.HasValue())
        {
            return RetT::FromError(initValueOptRes.Error());
        }
        initValueOpt = std::move(initValueOptRes).Value();
    }
    // no init value
    else
    {
        return { ara::core::nullopt };
    }

    // return what we parsed
    if (initValueOpt.has_value())
    {
        std::pair<InitValueT, ParsedFrom> pair { std::move(*initValueOpt), parsedFrom };
        return RetT::FromValue(RetT::value_type { std::move(pair) });
    }
    else
    {
        return { ara::core::nullopt };
    }
}

}  // namespace _detail
}  // namespace config
