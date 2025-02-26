/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#ifndef CONFIG_DATA_ELEMENT_H
#define CONFIG_DATA_ELEMENT_H

#include "enums.h"

#include "_detail/config_factory_fwd.h"
#include "utils/mocked.h"

#include <ara/core/optional.h>
#include <ara/core/result.h>
#include <ara/core/span.h>
#include <ara/core/string_view.h>
#include <ara/core/variant.h>

// forward declaration of types required for DataElement declaration
namespace STRFlatBuffer
{
class PersistencyDataRequiredComSpec;
class PersistencyDataElement;
class PersistencyKeyValuePair;
}  // namespace STRFlatBuffer

namespace config
{
class DataElement
{
    // friend helper class so that it can access our private constructor
    // RULECHECKER_comment(1, 1, check_friend_declaration, "Design decision requires usage of friend class to keep constructor private", true);
    friend class _detail::ConfigFactory;

    // private helper typedefs
    using DataRequiredComSpecT = STRFlatBuffer::PersistencyDataRequiredComSpec;
    using DataInterfaceT = STRFlatBuffer::PersistencyDataElement;
    using DataDeploymentT = STRFlatBuffer::PersistencyKeyValuePair;

public:
    // public helper typedefs
    using InitValueViewT = ara::core::Variant<ara::core::StringView, ara::core::Span<const ara::core::StringView>>;

#if defined(ARA_PER_UT) || defined(ARA_PER_CT)
    /// @brief Constructor to be used when class is mocked.
    explicit DataElement(const utils::MockedT&) noexcept
    { }

    /// @brief Forwarding constructor to be used when unit testing class.
    DataElement(const utils::MockedT&,
                const DataRequiredComSpecT* rcsDataNullable,
                const DataInterfaceT* iDataNullable,
                const DataDeploymentT* dDataNullable,
                ara::core::StringView kvsName,
                ara::core::Result<void>& resOut) noexcept
        : DataElement(rcsDataNullable, iDataNullable, dDataNullable, kvsName, resOut)
    { }
#endif

    /// @brief Copy constructor is cheap (class is standard layout type).
    /// @note  No corresponding move constructor declared since it would be identical to copy.
    /// @attention Currently QNX is old and doesn't support noexcept here. Add noexcept when supported.
    DataElement(const DataElement&) = default;

    /// @brief Copy assignment operator is cheap (class is standard layout type).
    /// @note  No corresponding move assignment operator declared since it would be identical to copy.
    /// @attention Currently QNX is old and doesn't support noexcept here. Add noexcept when supported.
    DataElement&
    operator=(const DataElement&) = default;

    /// @brief Update strategy to apply at element level.
    ara::core::Optional<ElementUpdateStrategy>
    updateStrategy() const noexcept;

    /// @brief Key name from key-value pair.
    ara::core::StringView
    key() const noexcept;

    /// @brief Type of value from key-value pair.
    ara::core::StringView
    valueType() const noexcept;

    /// @brief   Initial value of key from key-value pair.
    /// @post    Will be nullopt if updateStrategy() == DELETE, otherwise is guaranteed to have a value.
    /// @details If the initValue_type is Text or Numerical the value will be in the StringView. If the initValue_type
    ///          is Array, the values will be in the Span<StringView>.
    /// @warning No validation is done on the value (e.g. it might not be convertible to an integer type).
    ara::core::Optional<InitValueViewT>
    initValue() const noexcept;

private:
    /// @brief Constructor can only be accessed by storage class.
    /// @pre At least one of iDataNullable and dDataNullable is non-null.
    /// @pre All non-null parameters have the same non-null non-empty key name.
    DataElement(const DataRequiredComSpecT* rcsDataNullable,
                const DataInterfaceT* iDataNullable,
                const DataDeploymentT* dDataNullable,
                ara::core::StringView kvsName,
                ara::core::Result<void>& resOut) noexcept;

    // data members
    ara::core::StringView m_key {};
    ara::core::StringView m_valueType {};
    ara::core::Optional<ElementUpdateStrategy> m_updateStrategy {};
    ara::core::Optional<InitValueViewT> m_initValue {};
};

/// @brief Comparison operator so that element can be used as a key in ordered associative containers.
bool
operator<(const DataElement& lhs, const DataElement& rhs) noexcept;

/// @brief Comparison operator so that element can be used as a key in ordered associative containers.
bool
operator<(const DataElement& lhs, ara::core::StringView rhs) noexcept;

/// @brief Comparison operator so that element can be used as a key in ordered associative containers.
bool
operator<(ara::core::StringView lhs, const DataElement& rhs) noexcept;

}  // namespace config

#endif  // CONFIG_DATA_ELEMENT_H
