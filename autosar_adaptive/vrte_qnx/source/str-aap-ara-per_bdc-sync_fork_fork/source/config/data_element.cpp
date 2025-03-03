/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include "data_element.h"

#include "_detail/data_element_parser.h"
#include "flatc/str_flatcfg_generated.h"
#include "utils/common.h"
#include "utils/logging.h"

#include <ara/per/per_error_domain.h>

#include <ara/core/vector.h>

#include <forward_list>
#include <utility>

using ara::core::Optional;
using ara::core::Result;
using ara::core::Span;
using ara::core::StringView;
using ara::core::Variant;
using ara::core::Vector;
using ara::per::PerErrc;

using InitValueT = Variant<StringView, Vector<StringView>>;

// anonymous namespace, gives internal linkage to all symbols
namespace
{
/// @brief Holds initValue state for all DataElements that have an initial value.
/// @note  Must have iterator stability, so using std::forward_list.
// RULECHECKER_comment(2, 1, check_static_object_dynamic_initialization, "If modify it, the change in data structure will break the current design.", true);
// coverity[autosar_cpp14_m3_4_1_violation] for design intent, so that variable has internal linkage.
std::forward_list<InitValueT> s_initValues {};

}  // namespace

// definitions for declarations from header file
namespace config
{
/* RULECHECKER_comment(1, 5, check_max_parameters, "Required by current design.", false) */
DataElement::DataElement(const DataRequiredComSpecT* rcsDataNullable,
                         const DataInterfaceT* iDataNullable,
                         const DataDeploymentT* dDataNullable,
                         StringView kvsName,
                         Result<void>& resOut) noexcept
{
    using _detail::DataElementParser;
    using _detail::ParsedFrom;

    // get key first so that we can use it in log messages
    auto keyRes { DataElementParser::parseKey(iDataNullable, dDataNullable, kvsName) };
    if (!keyRes.HasValue())
    {
        resOut = Result<void>::FromError(keyRes.Error());
        return;
    }
    m_key = keyRes.Value();

    // get update strategy
    ParsedFrom updateStrategyParsedFrom {};
    auto updateStrategyPairOptRes { DataElementParser::parseUpdateStrategy(iDataNullable, dDataNullable, kvsName, m_key) };
    if (!updateStrategyPairOptRes.HasValue())
    {
        resOut = Result<void>::FromError(updateStrategyPairOptRes.Error());
        return;
    }
    else if (updateStrategyPairOptRes.Value().has_value())
    {
        m_updateStrategy = updateStrategyPairOptRes.Value()->first;
        updateStrategyParsedFrom = updateStrategyPairOptRes.Value()->second;
    }
    else  // required by MISRA 6-4-2
    { }

    // get type name
    auto typeNameRes { DataElementParser::parseTypeName(iDataNullable, dDataNullable, kvsName, m_key) };
    if (!typeNameRes.HasValue())
    {
        resOut = Result<void>::FromError(typeNameRes.Error());
        return;
    }
    m_valueType = typeNameRes.Value();

    // get init value
    ParsedFrom initValueParsedFrom {};
    auto initValuePairOptRes { DataElementParser::parseInitValue(rcsDataNullable, dDataNullable, kvsName, m_key) };
    if (!initValuePairOptRes.HasValue())
    {
        resOut = Result<void>::FromError(initValuePairOptRes.Error());
        return;
    }
    else if (initValuePairOptRes.Value().has_value())
    {
        // store value in static list
        std::pair<InitValueT, ParsedFrom> initValuePair { *std::move(initValuePairOptRes).Value() };
        initValueParsedFrom = initValuePair.second;
        s_initValues.emplace_front(std::move(initValuePair).first);

        // create view of value
        const InitValueT& initValue { s_initValues.front() };

        // this is potentially possible because Vector's constructor can throw
        // because maybe it got copied rather than moved (if we made a mistake)
        CTC_ANNOTATION("This conditional should always be false, but very difficult to guarantee, so we keep the "
                       "check");
        EXCLUDE_COVERAGE_START("Very difficult to trigger this condition (should be impossible)");
        if (initValue.valueless_by_exception())
        {
            ARA_PER_LOG_ERROR() << "[kvsMapping: " << kvsName << ", dataElement: " << m_key
                                << "] initValue variant valueless by exception (Vector's copy failed due to OOM)";
            s_initValues.pop_front();
            resOut = Result<void>::FromError(PerErrc::kExtInternal);
            return;
        }
        EXCLUDE_COVERAGE_END();

        if (ara::core::holds_alternative<StringView>(initValue))
        {
            m_initValue = *ara::core::get_if<StringView>(&initValue);
        }
        else  // if (ara::core::holds_alternative<Vector<StringView>>(initValue))
        {
            // coverity[cert_exp34_c_violation] Because nullptr is never returned by design.
            // coverity[dereference] Because nullptr is never returned by design.
            m_initValue = *ara::core::get_if<Vector<StringView>>(&initValue);
        }
    }
    else
    {
        ARA_PER_LOG_INFO() << "[kvsMapping: " << kvsName << ", dataElement: " << m_key << "] no initValue found";
    }

    // check that initValue is not present if updateStrategy == DELETE
    if (m_initValue.has_value() && (m_updateStrategy == ElementUpdateStrategy::DELETE))
    {
        // error if both were parsed in the same section
        if (updateStrategyParsedFrom == initValueParsedFrom)
        {
            ARA_PER_LOG_ERROR() << "[kvsMapping: " << kvsName << ", dataElement: " << m_key
                                << "] found initValue but updateStrategy == DELETE";
            s_initValues.pop_front();
            resOut = Result<void>::FromError(PerErrc::kExtConfigConstraintFailed);
            return;
        }
        // can't keep initValue
        else
        {
            ARA_PER_LOG_WARN() << "[kvsMapping: " << kvsName << ", dataElement: " << m_key
                               << "] removing initValue because updateStrategy == DELETE";
            s_initValues.pop_front();
            m_initValue.reset();
        }
    }
    // likely not what the user wants
    else if (!m_initValue.has_value() && m_updateStrategy.has_value() &&
             (m_updateStrategy != ElementUpdateStrategy::DELETE))
    {
        ARA_PER_LOG_WARN() << "[kvsMapping: " << kvsName << ", dataElement: " << m_key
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

Optional<DataElement::InitValueViewT>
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
