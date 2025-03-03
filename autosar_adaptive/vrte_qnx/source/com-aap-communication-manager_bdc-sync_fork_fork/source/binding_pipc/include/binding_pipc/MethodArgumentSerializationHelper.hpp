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

namespace com
{
namespace binding_pipc
{
template<std::size_t NArgs, std::size_t N, typename... Args>
class MethodArgumentSerializationHelper;

template<std::size_t NArgs, std::size_t N, typename T1, typename... Args>
class MethodArgumentSerializationHelper<NArgs, N, T1, Args...>
{
public:
    // clang-format off
    // RULECHECKER_comment(3, 4, check_max_parameters, "Function calculateSize() exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    /* RULECHECKER_comment(2, 4, check_cheap_to_copy_in_parameter, "Sizes of template parameters are variable", true) */
    // clang-format on
    static inline uint32_t calculateSize(uint32_t sizes[],
                                         serializer::ArgumentSerializerCarrier<N, T1, Args...>& asc,
                                         const T1& arg1,
                                         const Args&... args)
    {
        uint32_t localSize{(asc.serp)->computeSerializedSize(&arg1)};
        sizes[NArgs - N] = localSize;

        MethodArgumentSerializationHelper<NArgs, N - 1U, Args...> fc;
        uint32_t calculateSize{fc.calculateSize(sizes, *(asc.next.get()), args...)};
        if (localSize > (std::numeric_limits<uint32_t>::max() - calculateSize))
        {
            return 0U;
        }
        localSize += calculateSize;
        return localSize;
    }
    // functions for the actual serialization:
    // clang-format off
    // RULECHECKER_comment(3, 6, check_max_parameters, "Function serializeArguments() exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    /* RULECHECKER_comment(2, 6, check_cheap_to_copy_in_parameter, "Sizes of template parameters are variable", true) */
    // clang-format on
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
        MethodArgumentSerializationHelper<NArgs, N - 1U, Args...> fc;
        return fc.serializeArguments(targetbuffer, offset + sizes[NArgs - N], sizes, *(asc.next.get()), args...);
    }
};

template<std::size_t NArgs, typename... Args>
class MethodArgumentSerializationHelper<NArgs, 0, Args...>
{ // only needed for partial specialization
public:
    static uint32_t inline calculateSize(uint32_t*,
                                         serializer::ArgumentSerializerCarrier<sizeof...(Args), Args...>&,
                                         Args&...)
    {
        return 0U;
    }
    // clang-format off
    // RULECHECKER_comment(2, 5, check_max_parameters, "Function serializeArguments() exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    // clang-format on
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
