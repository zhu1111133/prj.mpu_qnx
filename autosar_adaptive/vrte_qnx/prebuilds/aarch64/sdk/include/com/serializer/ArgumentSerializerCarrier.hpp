//==================================================================================================
// C O P Y R I G H T
// -------------------------------------------------------------------------------------------------
// @copyright (c) 2021-2024 by Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of its
// contents to others without express authorization is prohibited. Offenders will be held liable for
// the payment of damages. All rights reserved in the event of the grant of a patent, utility model
// or design.
//==================================================================================================
//
/// @file      ArgumentSerializerCarrier.hpp
/// @brief     Implementation for ArgumentSerializerCarrier
/// @copyright Robert Bosch GmbH 2021
/// @author    crg2fe
//=============================================================================
#ifndef COM_SERIALIZER_ARGUMENT_SERIALIZER_CARRIER
#define COM_SERIALIZER_ARGUMENT_SERIALIZER_CARRIER

#include "ISerializer.hpp"
#include "SerializerUtils.hpp"
#include "ara/com/types.h"

namespace com
{
namespace serializer
{
// Argument handling, can be directly used for fire and forget methods

template<size_t N, typename... Types>
class ArgumentSerializerCarrier;

template<>
class ArgumentSerializerCarrier<0>
{
public:
};

template<size_t N, typename T1, typename... Types>
class ArgumentSerializerCarrier<N, T1, Types...>
{
public:
    template<typename T>
    using UniquePtr = ara::com::UniquePtr<T>;

    /* RULECHECKER_comment(3, 4, check_max_parameters, "This function is defined following the AUTOSAR standard, which
    allows for some functions to have more than three parameters. Therefore, the check_max_parameters warning may be
    suppressed for this specific function.", true) */
    ArgumentSerializerCarrier(UniquePtr<ISerializer<T1>> sip,
                              UniquePtr<ArgumentSerializerCarrier<N - 1U, Types...>> asc,
                              const ::com::serializer::SerializerSettings settings = {},
                              const uint16_t tlvDataId                             = DEFAULT_TLV_DATA_ID)
        : serp(std::move(sip)), next(std::move(asc)), settings(settings), tlvDataId(tlvDataId)
    {
    }

    UniquePtr<ISerializer<T1>> serp;
    UniquePtr<ArgumentSerializerCarrier<N - 1U, Types...>> next;
    ::com::serializer::SerializerSettings settings;
    uint16_t tlvDataId;
};
} // namespace serializer
} // namespace com

#endif
