/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include "data_element.h"

#include "flatc/str_flatcfg_generated.h"
#include "utils/logging.h"

#include <ara/per/per_error_domain.h>

#include <ara/core/vector.h>

#include <forward_list>
#include <utility>

using ara::core::Optional;
using ara::core::Result;
using ara::core::Span;
using ara::core::String;
using ara::core::StringView;
using ara::core::Variant;
using ara::core::Vector;
using ara::per::PerErrc;
using utils::Log;

using DataRequiredComSpecT = STRFlatBuffer::PersistencyDataRequiredComSpec;
using DataInterfaceT = STRFlatBuffer::PersistencyDataElement;
using DataDeploymentT = STRFlatBuffer::PersistencyKeyValuePair;

using InitValueT = Variant<StringView, Vector<StringView>>;
using InitValueViewT = Variant<StringView, Span<const StringView>>;

// anonymous namespace, gives internal linkage to all symbols
namespace
{
/// @brief Used to report from which part of the configuration a value was parsed.
enum class ParsedFrom
{
    INTERFACE = 0,
    DEPLOYMENT = 1,
    REQUIRED_COM_SPEC = INTERFACE
};

/// @brief Helper to parse and combine interface and deployment update strategy.
/// @pre   At least one of iDataNullable and dDataNullable is non-null.
Result<Optional<std::pair<config::ElementUpdateStrategy, ParsedFrom>>>
parseUpdateStrategy(const DataInterfaceT* iDataNullable,
                    const DataDeploymentT* dDataNullable,
                    StringView kvsName,
                    StringView key) noexcept
{
    using RetT = Result<Optional<std::pair<config::ElementUpdateStrategy, ParsedFrom>>>;

    // deployment takes priority over interface
    STRFlatBuffer::PersistencyElementLevelUpdateStrategyEnum tempUpdateStrategy =
        (dDataNullable != nullptr) ? dDataNullable->updateStrategy() : iDataNullable->updateStrategy();
    ParsedFrom parsedFrom = (dDataNullable != nullptr) ? ParsedFrom::DEPLOYMENT : ParsedFrom::INTERFACE;

    // parse value
    config::ElementUpdateStrategy elementUpdateStrategy;
    switch (tempUpdateStrategy)
    {
        case STRFlatBuffer::PersistencyElementLevelUpdateStrategyEnum_Delete:
            elementUpdateStrategy = config::ElementUpdateStrategy::DELETE;
            Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName << ", dataElement: " << key
                          << ", updateStrategy: DELETE] loaded updateStrategy";
            break;
        case STRFlatBuffer::PersistencyElementLevelUpdateStrategyEnum_KeepExisting:
            elementUpdateStrategy = config::ElementUpdateStrategy::KEEP_EXISTING;
            Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName << ", dataElement: " << key
                          << ", updateStrategy: KEEP_EXISTING] loaded updateStrategy";
            break;
        case STRFlatBuffer::PersistencyElementLevelUpdateStrategyEnum_Overwrite:
            elementUpdateStrategy = config::ElementUpdateStrategy::OVERWRITE;
            Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName << ", dataElement: " << key
                          << ", updateStrategy: OVERWRITE] loaded updateStrategy";
            break;
        default:
            Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName << ", dataElement: " << key
                           << "] failed to parse updateStrategy value (enum): " << static_cast<int>(tempUpdateStrategy);
            return RetT::FromError(PerErrc::kExtInternal);
    }

    // success
    return RetT::FromValue(RetT::value_type::value_type { elementUpdateStrategy, parsedFrom });
}

/// @brief Helper to parse and combine interface and deployment type name.
Result<StringView>
parseTypeName(const DataInterfaceT* iDataNullable,
              const DataDeploymentT* dDataNullable,
              StringView kvsName,
              StringView key) noexcept
{
    using RetT = Result<StringView>;

    bool iTypeNameExists = (iDataNullable != nullptr) && (iDataNullable->typeName() != nullptr) &&
                           (iDataNullable->typeName()->size() != 0U);
    bool dTypeNameExists = (dDataNullable != nullptr) && (dDataNullable->initValue_typeName() != nullptr) &&
                           (dDataNullable->initValue_typeName()->size() != 0U);
    if (iTypeNameExists && dTypeNameExists)
    {
        // check both interface and deployment specify the same type name
        StringView iTypeName { iDataNullable->typeName()->c_str(), iDataNullable->typeName()->size() };
        StringView dTypeName { dDataNullable->initValue_typeName()->c_str(), dDataNullable->initValue_typeName()->size() };
        if (iTypeName != dTypeName)
        {
            Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName << ", dataElement: " << key
                           << "] typeName mismatch between interface and deployment: '" << iTypeName << "' != '"
                           << dTypeName << '\'';
            return RetT::FromError(PerErrc::kExtInternal);
        }
        else
        {
            Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName << ", dataElement: " << key
                          << ", typeName: " << iTypeName << "] loaded typeName";
            return iTypeName;
        }
    }
    else if (iTypeNameExists)
    {
        StringView iTypeName { iDataNullable->typeName()->c_str(), iDataNullable->typeName()->size() };
        Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName << ", dataElement: " << key
                      << ", typeName: " << iTypeName << "] loaded typeName";
        return iTypeName;
    }
    else if (dTypeNameExists)
    {
        StringView dTypeName { dDataNullable->initValue_typeName()->c_str(), dDataNullable->initValue_typeName()->size() };
        Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName << ", dataElement: " << key
                      << ", typeName: " << dTypeName << "] loaded typeName";
        return dTypeName;
    }
    else
    {
        Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName << ", dataElement: " << key
                       << "] no typeName found";
        return RetT::FromError(PerErrc::kExtInternal);
    }
}

/// @brief Helper to parse required com spec init value.
Result<Optional<InitValueT>>
parseRequiredComSpecInitValue(const DataRequiredComSpecT& rcsData, StringView kvsName, StringView key) noexcept
{
    using RetT = Result<Optional<InitValueT>>;

    // skip if no initValue_kind present
    if ((rcsData.initValue_kind() == nullptr) || (rcsData.initValue_kind()->size() == 0U))
    {
        return RetT::FromValue(ara::core::nullopt);
    }
    StringView initKind { rcsData.initValue_kind()->c_str(), rcsData.initValue_kind()->size() };

    // try and parse initValue
    if (initKind == "TextValueSpecification")
    {
        StringView initValue = "";
        // empty string may not be written by FlatBuffers to binary file, but is a permitted initial text value
        if (rcsData.initValue_text() != nullptr)
        {
            initValue = StringView { rcsData.initValue_text()->c_str(), rcsData.initValue_text()->size() };
        }
        Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName << ", dataElement: " << key
                      << ", initKind: " << initKind << ", initValue: " << initValue << "] loaded initValue";
        return RetT::FromValue(initValue);
    }
    else if (initKind == "NumericalValueSpecification")
    {
        if (rcsData.initValue_numerical() != nullptr)
        {
            StringView initValue { rcsData.initValue_numerical()->c_str(), rcsData.initValue_numerical()->size() };
            Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName << ", dataElement: " << key
                          << ", initKind: " << initKind << ", initValue: " << initValue << "] loaded initValue";
            return RetT::FromValue(initValue);
        }
        else
        {
            Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName << ", dataElement: " << key
                           << ", initKind: " << initKind << "] no initValue of specified kind found";
            return RetT::FromError(PerErrc::kExtInternal);
        }
    }
    else if (initKind == "ArrayValueSpecification")
    {
        Vector<StringView> elements;
        StringView initInnerKind = "";

        // empty vector may not be written by FlatBuffers to binary file, but is a permitted initial array value
        if (rcsData.initValue_array() != nullptr)
        {
            std::int64_t index = 0;
            for (auto&& val : *rcsData.initValue_array())
            {
                // check value_kind exists
                if (val->value_kind() == nullptr)
                {
                    Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName << ", dataElement: " << key
                                   << ", initKind: " << initKind << ", index: " << index
                                   << "] initValue array element initElemKind not found";
                    return RetT::FromError(PerErrc::kExtInternal);
                }
                // compare it to existing one (unless we're at index 0)
                else if ((index != 0) && (initInnerKind != val->value_kind()->c_str()))
                {
                    Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName << ", dataElement: " << key
                                   << ", initKind: " << initKind << ", index: " << index
                                   << "] initValue array not homogenous";
                    return RetT::FromError(PerErrc::kExtInternal);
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
                    // empty string may not be written by FlatBuffers to binary file, but is a permitted initial text value
                    else
                    {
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
                        Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName
                                       << ", dataElement: " << key << ", initKind: " << initKind << "index: " << index
                                       << ", initInnerKind" << initInnerKind
                                       << "] no initValue of innerKind specification found";
                        return RetT::FromError(PerErrc::kExtInternal);
                    }
                }
                else
                {
                    Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName << ", dataElement: " << key
                                   << ", initKind: " << initKind << ", index: " << index << ", initInnerKind"
                                   << initInnerKind << "] unsupported initInnerKind";
                    return RetT::FromError(PerErrc::kExtInternal);
                }

                // don't forget to increment index
                ++index;
            }
        }

        String arrayValue;
        if (elements.empty())
        {
            arrayValue = "{ }";
        }
        else
        {
            arrayValue = "{ ";
            for (unsigned idx = 0U; idx != elements.size() - 1U; ++idx)
            {
                arrayValue += elements[idx];
                arrayValue += ", ";
            }
            arrayValue += elements.back();
            arrayValue += " }";
        }
        Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName << ", dataElement: " << key
                      << ", initKind: " << initKind << ", initInnerKind: " << initInnerKind
                      << ", initValue: " << arrayValue << "] loaded initValue with " << elements.size()
                      << " sub-elements";

        // return array elements
        return RetT::FromValue(std::move(elements));
    }
    else
    {
        Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName << ", dataElement: " << key
                       << ", initKind: " << initKind << "] unsupported initKind";
        return RetT::FromError(PerErrc::kExtInternal);
    }
}

/// @brief Helper to parse deployment init value.
Result<Optional<InitValueT>>
parseDeploymentInitValue(const DataDeploymentT& dData, StringView kvsName, StringView key) noexcept
{
    using RetT = Result<Optional<InitValueT>>;

    // skip if no initValue_kind present
    if ((dData.initValue_kind() == nullptr) || (dData.initValue_kind()->size() == 0U))
    {
        return RetT::FromValue(ara::core::nullopt);
    }
    StringView initKind { dData.initValue_kind()->c_str(), dData.initValue_kind()->size() };

    // try and parse initValue
    if (initKind == "TextValueSpecification")
    {
        StringView initValue = "";
        // empty string may not be written by FlatBuffers to binary file, but is a permitted initial text value
        if (dData.initValue_text() != nullptr)
        {
            initValue = StringView { dData.initValue_text()->c_str(), dData.initValue_text()->size() };
        }
        Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName << ", dataElement: " << key
                      << ", initKind: " << initKind << ", initValue: " << initValue << "] loaded initValue";
        return RetT::FromValue(initValue);
    }
    else if (initKind == "NumericalValueSpecification")
    {
        if (dData.initValue_numerical() != nullptr)
        {
            StringView initValue { dData.initValue_numerical()->c_str(), dData.initValue_numerical()->size() };
            Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName << ", dataElement: " << key
                          << ", initKind: " << initKind << ", initValue: " << initValue << "] loaded initValue";
            return RetT::FromValue(initValue);
        }
        else
        {
            Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName << ", dataElement: " << key
                           << ", initKind: " << initKind << "] no initValue of specified kind found";
            return RetT::FromError(PerErrc::kExtInternal);
        }
    }
    else if (initKind == "ArrayValueSpecification")
    {
        Vector<StringView> elements;
        StringView initInnerKind = "";

        // empty vector may not be written by FlatBuffers to binary file, but is a permitted initial array value
        if (dData.initValue_array() != nullptr)
        {
            std::int64_t index = 0;
            for (auto&& val : *dData.initValue_array())
            {
                // check value_kind exists
                if (val->value_kind() == nullptr)
                {
                    Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName << ", dataElement: " << key
                                   << ", initKind: " << initKind << ", index: " << index
                                   << "] initValue array element initElemKind not found";
                    return RetT::FromError(PerErrc::kExtInternal);
                }
                // compare it to existing one (unless we're at index 0)
                else if ((index != 0) && (initInnerKind != val->value_kind()->c_str()))
                {
                    Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName << ", dataElement: " << key
                                   << ", initKind: " << initKind << ", index: " << index
                                   << "] initValue array not homogenous";
                    return RetT::FromError(PerErrc::kExtInternal);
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
                    // empty string may not be written by FlatBuffers to binary file, but is a permitted initial text value
                    else
                    {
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
                        Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName
                                       << ", dataElement: " << key << ", initKind: " << initKind << "index: " << index
                                       << ", initInnerKind" << initInnerKind
                                       << "] no initValue of innerKind specification found";
                        return RetT::FromError(PerErrc::kExtInternal);
                    }
                }
                else
                {
                    Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName << ", dataElement: " << key
                                   << ", initKind: " << initKind << ", index: " << index << ", initInnerKind"
                                   << initInnerKind << "] unsupported initInnerKind";
                    return RetT::FromError(PerErrc::kExtInternal);
                }

                // don't forget to increment index
                ++index;
            }
        }

        String arrayValue;
        if (elements.empty())
        {
            arrayValue = "{ }";
        }
        else
        {
            arrayValue = "{ ";
            for (unsigned idx = 0U; idx != elements.size() - 1U; ++idx)
            {
                arrayValue += elements[idx];
                arrayValue += ", ";
            }
            arrayValue += elements.back();
            arrayValue += " }";
        }
        Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName << ", dataElement: " << key
                      << ", initKind: " << initKind << ", initInnerKind: " << initInnerKind
                      << ", initValue: " << arrayValue << "] loaded initValue with " << elements.size()
                      << " sub-elements";

        // return array elements
        return RetT::FromValue(std::move(elements));
    }
    else
    {
        Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName << ", dataElement: " << key
                       << ", initKind: " << initKind << "] unsupported initKind";
        return RetT::FromError(PerErrc::kExtInternal);
    }
}

/// @brief Helper to parse either deployment or required com spec init value if available.
Result<Optional<std::pair<InitValueT, ParsedFrom>>>
parseInitValue(const DataRequiredComSpecT* rcsDataNullable,
               const DataDeploymentT* dDataNullable,
               StringView kvsName,
               StringView key) noexcept
{
    using RetT = Result<Optional<std::pair<InitValueT, ParsedFrom>>>;

    Optional<InitValueT> initValueOpt;
    ParsedFrom parsedFrom {};

    // get init value from deployment
    if (dDataNullable != nullptr)
    {
        auto initValueOptRes = parseDeploymentInitValue(*dDataNullable, kvsName, key);
        parsedFrom = ParsedFrom::DEPLOYMENT;
        if (initValueOptRes.HasValue() && !initValueOptRes->has_value())
        {
            // fall back to required com spec
            initValueOptRes = parseRequiredComSpecInitValue(*rcsDataNullable, kvsName, key);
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
        auto initValueOptRes = parseRequiredComSpecInitValue(*rcsDataNullable, kvsName, key);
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

/// @brief Holds initValue state for all DataElements that have an initial value.
/// @note  Must have iterator stability (because later we will take a view of it), so using std::forward_list.
std::forward_list<InitValueT> s_initValues;

}  // namespace

// definitions for declarations from header file
namespace config
{
DataElement::DataElement(const DataRequiredComSpecT* rcsDataNullable,
                         const DataInterfaceT* iDataNullable,
                         const DataDeploymentT* dDataNullable,
                         StringView kvsName,
                         Result<void>* resOut) noexcept
{
    // get key first so that we can use it in log messages
    if (iDataNullable != nullptr)
    {
        m_key = StringView { iDataNullable->shortName()->c_str(), iDataNullable->shortName()->size() };
    }
    else
    {
        m_key = StringView { dDataNullable->shortName()->c_str(), dDataNullable->shortName()->size() };
    }

    // get update strategy
    ParsedFrom updateStrategyParsedFrom {};
    auto updateStrategyRes = parseUpdateStrategy(iDataNullable, dDataNullable, kvsName, m_key);
    if (!updateStrategyRes.HasValue())
    {
        *resOut = Result<void>::FromError(updateStrategyRes.Error());
        return;
    }
    else if (updateStrategyRes.Value().has_value())
    {
        m_updateStrategy = updateStrategyRes.Value()->first;
        updateStrategyParsedFrom = updateStrategyRes.Value()->second;
    }
    else  // required by MISRA 6-4-2
    { }

    // get type name
    auto typeNameRes = parseTypeName(iDataNullable, dDataNullable, kvsName, m_key);
    if (!typeNameRes.HasValue())
    {
        *resOut = Result<void>::FromError(typeNameRes.Error());
        return;
    }
    m_valueType = typeNameRes.Value();

    // get init value
    ParsedFrom initValueParsedFrom {};
    auto initValueRes = parseInitValue(rcsDataNullable, dDataNullable, kvsName, m_key);
    if (!initValueRes.HasValue())
    {
        *resOut = Result<void>::FromError(initValueRes.Error());
        return;
    }
    else if (initValueRes.Value().has_value())
    {
        Optional<std::pair<InitValueT, ParsedFrom>> initValueOpt { std::move(initValueRes).Value() };
        initValueParsedFrom = initValueOpt->second;
        s_initValues.emplace_front(std::move(initValueOpt)->first);

        const auto& initVal = s_initValues.front();
        if (ara::core::holds_alternative<StringView>(initVal))
        {
            m_initValue = *ara::core::get_if<StringView>(&initVal);
        }
        else if (ara::core::holds_alternative<Vector<StringView>>(initVal))
        {
            m_initValue = *ara::core::get_if<Vector<StringView>>(&initVal);
        }
        // this is possible because Vector's constructor can throw, and maybe it got copied accidentally
        else if (initVal.valueless_by_exception())
        {
            Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName << ", dataElement: " << m_key
                           << "] initValue variant valueless by exception (Vector's copy failed due to OOM)";
            *resOut = Result<void>::FromError(PerErrc::kExtInternal);
            return;
        }
        else  // required by MISRA 6-4-2
        { }
    }
    else
    {
        Log.LogInfo() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName << ", dataElement: " << m_key
                      << "] no initValue found";
    }

    // check that initValue is not present if updateStrategy == DELETE
    if (m_initValue.has_value() && (m_updateStrategy == ElementUpdateStrategy::DELETE))
    {
        // error if both were parsed in the same section
        if (updateStrategyParsedFrom == initValueParsedFrom)
        {
            Log.LogError() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName << ", dataElement: " << m_key
                           << "] found initValue but updateStrategy == DELETE";
            *resOut = Result<void>::FromError(PerErrc::kExtInternal);
            return;
        }
        // can't keep initValue
        else
        {
            Log.LogWarn() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName << ", dataElement: " << m_key
                          << "] removing initValue because updateStrategy == DELETE";
            m_initValue.reset();
        }
    }
    // likely not what the user wants
    else if (!m_initValue.has_value() && m_updateStrategy.has_value() &&
             (m_updateStrategy != ElementUpdateStrategy::DELETE))
    {
        Log.LogWarn() << ARA_PER_PRETTY_FUNCTION << " [kvsMapping: " << kvsName << ", dataElement: " << m_key
                      << "] no initValue found but updateStrategy != DELETE";
    }
    else  // required by MISRA 6-4-2
    { }
}

Optional<ElementUpdateStrategy>
DataElement::updateStrategy() const noexcept
{
    return m_updateStrategy;
}

StringView
DataElement::key() const noexcept
{
    return m_key;
}

StringView
DataElement::valueType() const noexcept
{
    return m_valueType;
}

Optional<InitValueViewT>
DataElement::initValue() const noexcept
{
    return m_initValue;
}

bool
operator<(const DataElement& lhs, const DataElement& rhs) noexcept
{
    return lhs.key() < rhs.key();
}

bool
operator<(const DataElement& lhs, StringView rhs) noexcept
{
    return lhs.key() < rhs;
}

bool
operator<(StringView lhs, const DataElement& rhs) noexcept
{
    return lhs < rhs.key();
}

}  // namespace config
