//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_SESSION_PROVIDERID_HPP
#define PIPC_SESSION_PROVIDERID_HPP

#include "pipc/utils/FixedString.hpp"

#include <array>

namespace pipc
{
namespace session
{
/**
 * @brief Provider Identifier.
 *
 * The ProviderId class represents a unique identifier for a service component,
 * which can be referred to for Service Discovery.
 * It is defined in a general purpose format, consistent of a 16 Byte identifier
 * and a 1 Byte context, which acts as a namespace.
 */
class ProviderId
{
public:
    /**
     * @brief Default constructor.
     */
    // clang-format off
    /* RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "Must be default constructable (trivial) to be used with TrivialVariant.", true_no_defect) */
    // clang-format on
    ProviderId() = default;

    /**
     * @brief Constructor with a defined context.
     */
    constexpr ProviderId(uint8_t context) noexcept : data_{0U}, context_(context)
    {
    }

    /**
     * @brief Constructor with all items defined.
     */
    constexpr ProviderId(uint64_t data0, uint64_t data1, uint8_t ns) noexcept : data_{data0, data1}, context_{ns}
    {
    }

    /** @brief Equal operator. */
    inline bool operator==(const ProviderId& other) const noexcept
    {
        bool same = (data_ == other.data_) && (context_ == other.context_);
        return same;
    }

    /** @brief Not Equal operator */
    inline bool operator!=(const ProviderId& other) const noexcept
    {
        return !(*this == other);
    }

    /**
     * @brief Return the context of the Provider Id.
     *
     * @return uint8_t The context.
     */
    uint8_t getContext() const noexcept
    {
        return context_;
    }

    /**
     * @brief Convert the ProviderId to a hexadecimal string.
     *
     * @remark
     * The resulting string will be in the format '<data_[0]>_<data_[1]>_<context_>\0',
     * for example '0123456701234567_0123456701234567_01\0'.
     */
    utils::FixedString<36U> toString() const noexcept
    {
        // detect overflow at compile time if types are changed
        static_assert(sizeof(data_[0U]) * 2U + sizeof(data_[1U]) * 2U + sizeof(context_) * 2U + 2U == 36U,
                      "Size of returned FixedString does not match");

        utils::FixedString<36U> providerId{};
        providerId.setHexAt<0>(data_[0U]);
        providerId.setHexAt<17>(data_[1U], '_');
        providerId.setHexAt<34>(context_, '_');
        return providerId;
    }

    /**
     * @brief Convert the ProviderId to a hexadecimal string with two suffixes.
     *
     * @remark
     * The resulting string will be in the format '<data_[0]>_<data_[1]>_<context_>_<suffix0>_<suffix1>\0',
     * for example '0123456701234567_0123456701234567_01_0123_0123\0'.
     */
    utils::FixedString<46U> toString(uint16_t suffix0, uint16_t suffix1) const noexcept
    {
        // detect overflow at compile time if types are changed
        static_assert(sizeof(data_[0U]) * 2U + sizeof(data_[1U]) * 2U + sizeof(context_) * 2U + sizeof(suffix0) * 2U
                              + sizeof(suffix1) * 2U + 4U
                          == 46U,
                      "Size of returned FixedString does not match");

        utils::FixedString<46U> providerId{};
        providerId.setHexAt<0>(data_[0U]);
        providerId.setHexAt<17>(data_[1U], '_');
        providerId.setHexAt<34>(context_, '_');
        providerId.setHexAt<37>(suffix0, '_');
        providerId.setHexAt<42>(suffix1, '_');
        return providerId;
    }

private:
    /** @brief The data of the provider id. */
    std::array<uint64_t, 2U> data_;
    /** @brief The context of the provider id. */
    uint8_t context_;
};

} // namespace session
} // namespace pipc

#endif // PIPC_SESSION_PROVIDERID_HPP
