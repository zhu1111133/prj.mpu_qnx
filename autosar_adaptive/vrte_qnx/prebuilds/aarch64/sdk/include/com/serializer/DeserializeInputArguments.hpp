// =================================================================================================
// C O P Y R I G H T
// -------------------------------------------------------------------------------------------------
// @copyright (c) 2024 by ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of its
// contents to others without express authorization is prohibited. Offenders will be held liable for
// the payment of damages. All rights reserved in the event of the grant of a patent, utility model
// or design.
// =================================================================================================

#ifndef COM_SERIALIZER_DESERIALIZEINPUTARGUMENTS_HPP
#define COM_SERIALIZER_DESERIALIZEINPUTARGUMENTS_HPP

#include "ArgumentDeserializerCarrier.hpp"
#include "SerializerUtils.hpp"
#include "binding/SerializedSample.hpp"

#include <ara/core/array.h>

namespace com
{
namespace serializer
{
namespace
{
template<size_t idx, size_t total, typename ArgumentDeserializerCarrierT, typename ArgumentsTupleT>
class InputArgumentIterator;

template<size_t total, typename ArgumentDeserializerCarrierT, typename ArgumentsTupleT>
class InputArgumentIterator<total, total, ArgumentDeserializerCarrierT, ArgumentsTupleT>
{
public:
    // RULECHECKER_comment(1, 8, check_max_parameters, "This function follows the AUTOSAR standard, allowing more than the upper bound limit of 5. The check_max_parameters warning can be suppressed for it.", true)
    static bool deserialize(const uint8_t* receivedbuffer,
                            uint32_t length,
                            uint32_t& readbytes,
                            uint8_t wireType,
                            ArgumentDeserializerCarrierT adcp,
                            const uint16_t,
                            ArgumentsTupleT&,
                            ara::core::Array<bool, total>&)
    {
        auto lengthFieldSize = computeSizeOfLengthFieldBasedOnWireType(wireType);
        return skipUnknownMember(receivedbuffer, length, wireType, lengthFieldSize, adcp->settings, readbytes);
    }
};

template<size_t idx, size_t total, typename ArgumentDeserializerCarrierT, typename ArgumentsTupleT>
class InputArgumentIterator
{
public:
    // RULECHECKER_comment(1, 8, check_max_parameters, "This function follows the AUTOSAR standard, allowing more than the upper bound limit of 5. The check_max_parameters warning can be suppressed for it.", true)
    static bool deserialize(const uint8_t* receivedbuffer,
                            uint32_t length,
                            uint32_t& readbytes,
                            uint8_t wireType,
                            ArgumentDeserializerCarrierT adcp,
                            const uint16_t tlvDataId,
                            ArgumentsTupleT& args,
                            ara::core::Array<bool, total>& receivedArgs)
    {
        if (adcp == nullptr)
        {
            return false;
        }

        uint8_t lengthFieldSize = computeSizeOfLengthFieldBasedOnWireType(wireType);

        if (adcp->tlvDataId == tlvDataId)
        {
            if (receivedArgs[idx])
            {
                // Failure: Duplicated Data ID
                return false;
            }
            receivedArgs[idx] = true;
            return adcp->desp->deserializeTlv(receivedbuffer, length, &std::get<idx>(args), readbytes, lengthFieldSize);
        }
        else
        {
            return InputArgumentIterator<idx + 1U, total, decltype(adcp->next.get()), ArgumentsTupleT>::deserialize(
                receivedbuffer, length, readbytes, wireType, adcp->next.get(), tlvDataId, args, receivedArgs);
        }
    }
};

} // namespace

/**
 * @brief Deserialize input arguments for TLV enabled methods.
 *
 * @tparam N Number of parameters in total
 * @tparam Args Types of the parameters
 *
 * This class only holds a single static method. This has the advantage that it can be partially specialized, which is
 * not possible for free functions. However, that functionality is not needed here, so it could probably be refactored
 * to be a free function.
 */
template<size_t N, typename... Args>
class ArgumentDeserializerTlv
{
public:
    /**
     * @brief Deserialize input arguments for TLV enabled methods.
     *
     * @param args A tuple where the input parameters are to be deserialized into
     * @param serializedSample Buffer to read the serialized data from
     * @param offset At which position in the `serializedSample` to read the data
     * @param adcp Pointer to the linked list of @ref ArgumentDeserializerCarrier instances which hold the deserializers
     * and TLV Data IDs.
     *
     * For the template parameters, see @ref ArgumentDeserializerTlv.
     */
    // RULECHECKER_comment(1, 4, check_max_parameters, "This function follows the AUTOSAR standard, allowing more than the upper bound limit of 5. The check_max_parameters warning can be suppressed for it.", true)
    static bool deserialize(std::tuple<Args...>& args,
                            uint64_t offset,
                            const binding::SerializedSample& serializedSample,
                            serializer::ArgumentDeserializerCarrier<sizeof...(Args), Args...>* adcp)
    {
        ara::core::Array<bool, N> receivedArgs{};
        const auto dataPtr    = serializedSample.data();
        const size_t dataSize = serializedSample.size();

        size_t bufIndex = offset;
        while (bufIndex < dataSize)
        {
            uint8_t wireType;
            uint16_t tlvDataId;

            {
                uint32_t readBytes{0U};
                // coverity[autosar_cpp14_a4_7_1_violation] Because the implementation is designed not to overflow
                uint32_t remainingBytes = static_cast<uint32_t>(dataSize - bufIndex);
                // coverity[autosar_cpp14_m5_0_15_violation] There is no workaround using iterators for the C-style arrays.
                const uint8_t* buf = dataPtr + bufIndex;

                if (!readTag(buf, wireType, tlvDataId, remainingBytes, readBytes))
                {
                    return false;
                }
                bufIndex += readBytes;
            }

            uint8_t lengthFieldSize = computeSizeOfLengthFieldBasedOnWireType(wireType);
            if (lengthFieldSize == INVALID_LENGTH_FIELD_SIZE)
            {
                return false;
            }

            {
                uint32_t readBytes{0U};
                // coverity[autosar_cpp14_a4_7_1_violation] Because the implementation is designed not to overflow
                uint32_t remainingBytes = static_cast<uint32_t>(dataSize - bufIndex);
                // coverity[autosar_cpp14_m5_0_15_violation] There is no workaround using iterators for the C-style arrays.
                const uint8_t* buf = dataPtr + bufIndex;

                if (!InputArgumentIterator<0, N, decltype(adcp), std::tuple<Args...>>::deserialize(
                        buf, remainingBytes, readBytes, wireType, adcp, tlvDataId, args, receivedArgs))
                {
                    return false;
                }
                bufIndex += readBytes;
            }
        }

        if (std::any_of(receivedArgs.cbegin(), receivedArgs.cend(), [](const bool val) -> bool { return val == false; }))
        {
            // Mandatory parameter is missing
            return false;
        }

        return true;
    }
};

} // namespace serializer
} // namespace com

#endif
