//===============================================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//===============================================================================================

#ifndef COM_BINDING_PIPC_METHOD_ARGUMENT_SERIALIZATION_HELPER_HPP
#define COM_BINDING_PIPC_METHOD_ARGUMENT_SERIALIZATION_HELPER_HPP

#include "serializer/ArgumentSerializerCarrier.hpp"
#include "serializer/ISerializer.hpp"
#include "serializer/SerializerUtils.hpp"

namespace com
{
namespace binding_pipc
{
template<bool supportsTlv, std::size_t NArgs, std::size_t N, typename... Args>
class MethodArgumentSerializationHelper;

template<std::size_t NArgs, std::size_t N, typename T1, typename... Args>
class MethodArgumentSerializationHelper<false, NArgs, N, T1, Args...>
{
public:
    // RULECHECKER_comment(2, 4, check_max_parameters, "Function calculateSize() exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    // RULECHECKER_comment(1, 4, check_cheap_to_copy_in_parameter, "Sizes of template parameters are variable", true)
    static inline uint32_t calculateSize(uint32_t sizes[],
                                         serializer::ArgumentSerializerCarrier<N, T1, Args...>& asc,
                                         const T1& arg1,
                                         const Args&... args)
    {
        uint32_t localSize{(asc.serp)->computeSerializedSize(&arg1)};
        sizes[NArgs - N] = localSize;

        MethodArgumentSerializationHelper<false, NArgs, N - 1U, Args...> fc;
        uint32_t calculateSize{fc.calculateSize(sizes, *(asc.next.get()), args...)};
        if (localSize > (std::numeric_limits<uint32_t>::max() - calculateSize))
        {
            return 0U;
        }
        localSize += calculateSize;
        return localSize;
    }
    // functions for the actual serialization:
    // RULECHECKER_comment(2, 6, check_max_parameters, "Function serializeArguments() exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    // RULECHECKER_comment(1, 6, check_cheap_to_copy_in_parameter, "Sizes of template parameters are variable", true)
    static bool serializeArguments(uint8_t targetbuffer[],
                                   uint32_t offset,
                                   uint32_t sizes[],
                                   serializer::ArgumentSerializerCarrier<N, T1, Args...>& asc,
                                   const T1& arg1,
                                   const Args&... args)
    {
        bool ok{(asc.serp)->serialize(&targetbuffer[offset], sizes[NArgs - N], &arg1)};
        if ((!ok) || (offset > (std::numeric_limits<uint32_t>::max() - sizes[NArgs - N])))
        {
            return false;
        }
        MethodArgumentSerializationHelper<false, NArgs, N - 1U, Args...> fc;
        return fc.serializeArguments(targetbuffer, offset + sizes[NArgs - N], sizes, *(asc.next.get()), args...);
    }
};

template<std::size_t NArgs, typename... Args>
class MethodArgumentSerializationHelper<false, NArgs, 0, Args...>
{ // only needed for partial specialization
public:
    static uint32_t inline calculateSize(uint32_t*,
                                         serializer::ArgumentSerializerCarrier<sizeof...(Args), Args...>&,
                                         Args&...)
    {
        return 0U;
    }
    // RULECHECKER_comment(1, 5, check_max_parameters, "Function serializeArguments() exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    static bool serializeArguments(uint8_t*,
                                   uint32_t,
                                   uint32_t*,
                                   serializer::ArgumentSerializerCarrier<sizeof...(Args), Args...>&,
                                   Args&...)
    {
        // do nothing, maybe add some asserts
        return true;
    }
};

template<std::size_t NArgs, std::size_t N, typename T1, typename... Args>
class MethodArgumentSerializationHelper<true, NArgs, N, T1, Args...>
{
public:
    // RULECHECKER_comment(2, 4, check_max_parameters, "Function calculateSize() exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    // RULECHECKER_comment(1, 4, check_cheap_to_copy_in_parameter, "Sizes of template parameters are variable", true)
    static inline uint32_t calculateSize(uint32_t sizes[],
                                         serializer::ArgumentSerializerCarrier<N, T1, Args...>& asc,
                                         const T1& arg1,
                                         const Args&... args)
    {
        constexpr uint8_t tlvTagLength{2U};
        uint8_t lengthFieldSize{0U};
        uint32_t localSize{(asc.serp)->computeSerializedSizeTlv(&arg1, lengthFieldSize)};
        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        localSize += tlvTagLength;
        sizes[NArgs - N] = localSize;

        MethodArgumentSerializationHelper<true, NArgs, N - 1U, Args...> fc;
        uint32_t calculateSize{fc.calculateSize(sizes, *(asc.next.get()), args...)};
        if (localSize > (std::numeric_limits<uint32_t>::max() - calculateSize))
        {
            return 0U;
        }
        localSize += calculateSize;
        return localSize;
    }
    // functions for the actual serialization:
    // RULECHECKER_comment(2, 6, check_max_parameters, "Function serializeArguments() exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    // RULECHECKER_comment(1, 6, check_cheap_to_copy_in_parameter, "Sizes of template parameters are variable", true)
    static bool serializeArguments(uint8_t targetbuffer[],
                                   uint32_t offset,
                                   uint32_t sizes[],
                                   serializer::ArgumentSerializerCarrier<N, T1, Args...>& asc,
                                   const T1& arg1,
                                   const Args&... args)
    {
        constexpr uint8_t tlvTagLength{2U};
        uint8_t lengthFieldSize{0U};
        uint32_t length{(asc.serp)->computeSerializedSizeTlv(&arg1, lengthFieldSize)};
        uint8_t wireType{::com::serializer::computeWireType<T1>(asc.settings, lengthFieldSize)};

        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] The pointer is arithmetic happens here only with indexing operator, which is compliant.
        if (!::com::serializer::writeTag(targetbuffer + offset, wireType, asc.tlvDataId))
        {
            return false;
        }

        // coverity[autosar_cpp14_a4_7_1_violation] Since the inputs are guaranteed not to exceed the maximum range of uint32_t, the calculation will not cause wrap-around.
        if ((length + tlvTagLength) > sizes[NArgs - N])
        {
            return false;
        }

        if (!(asc.serp)->serializeTlv(&targetbuffer[offset] + tlvTagLength, sizes[NArgs - N], &arg1))
        {
            return false;
        }

        MethodArgumentSerializationHelper<true, NArgs, N - 1U, Args...> fc;
        return fc.serializeArguments(targetbuffer, offset + sizes[NArgs - N], sizes, *(asc.next.get()), args...);
    }
};

template<std::size_t NArgs, typename... Args>
class MethodArgumentSerializationHelper<true, NArgs, 0, Args...>
{ // only needed for partial specialization
public:
    static uint32_t inline calculateSize(uint32_t*,
                                         serializer::ArgumentSerializerCarrier<sizeof...(Args), Args...>&,
                                         Args&...)
    {
        return 0U;
    }

    // RULECHECKER_comment(1, 5, check_max_parameters, "Function serializeArguments() exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    static bool serializeArguments(uint8_t*,
                                   uint32_t,
                                   uint32_t*,
                                   serializer::ArgumentSerializerCarrier<sizeof...(Args), Args...>&,
                                   Args&...)
    {
        // do nothing, maybe add some asserts
        return true;
    }
};
} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_METHOD_ARGUMENT_SERIALIZATION_HELPER_HPP
