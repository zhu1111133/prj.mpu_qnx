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
/// @file      ArgumentDeserializerCarrier.hpp
/// @brief     Implementation for ArgumentDeserializerCarrier
/// @copyright Robert Bosch GmbH 2021
/// @author    crg2fe
//=============================================================================
#ifndef COM_SERIALIZER_ARGUMENT_DESERIALIZER_CARRIER
#define COM_SERIALIZER_ARGUMENT_DESERIALIZER_CARRIER

#include "IDeserializer.hpp"
#include "SerializerUtils.hpp"
#include "com/Types.hpp"

namespace com
{
namespace serializer
{
// Argument handling, can be directly used for fire and forget methods

template<size_t N, typename... Types>
class ArgumentDeserializerCarrier;

template<>
class ArgumentDeserializerCarrier<0>
{
public:
    ArgumentDeserializerCarrier(const ::com::serializer::SerializerSettings settings = {},
                                const uint16_t tlvDataId                             = DEFAULT_TLV_DATA_ID)
        : settings(settings), tlvDataId(tlvDataId)
    {
    }

    ::com::serializer::SerializerSettings settings;
    uint16_t tlvDataId;
};

template<size_t N, typename T1, typename... Types>
class ArgumentDeserializerCarrier<N, T1, Types...>
{
public:
    template<typename T>
    using UniquePtr = ara::com::UniquePtr<T>;

    ArgumentDeserializerCarrier(UniquePtr<IDeserializer<T1>> dip,
                                UniquePtr<ArgumentDeserializerCarrier<N - 1U, Types...>> adc,
                                const uint16_t tlvDataId = DEFAULT_TLV_DATA_ID)
        : desp(std::move(dip)), next(std::move(adc)), tlvDataId(tlvDataId)
    {
    }

    UniquePtr<IDeserializer<T1>> desp;
    UniquePtr<ArgumentDeserializerCarrier<N - 1U, Types...>> next;
    uint16_t tlvDataId;
};

} // namespace serializer
} // namespace com

#endif
