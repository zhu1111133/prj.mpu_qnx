//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2022-2024, Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_BINDING_CALLERCLASSFIREFORGETSERIALIZED_HPP
#define COM_BINDING_CALLERCLASSFIREFORGETSERIALIZED_HPP

#include "SerializedSample.hpp"
#include "serializer/ArgumentDeserializerCarrier.hpp"

#include <functional>
#include <iostream>

namespace com
{
namespace binding
{
/**
 * @brief Helper class for deserialization & apply within a FF method.
 *
 * @todo
 * Replace with DeserialierRefPack & Apply pattern later.
 */
template<typename... Args>
class CallerClassFireForgetSerialized
{
public:
    // clang-format off
    // RULECHECKER_comment(3, 4, check_max_parameters, "Procedure callerfunction() of the callstackbuilder class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    /* RULECHECKER_comment(2, 4, check_cheap_to_copy_in_parameter, "SerializedSample reference points to variable sized data", true) */
    // clang-format on
    static void callerfunction(std::function<void(const Args...)>& m_func,
                               uint64_t offset,
                               const binding::SerializedSample& serializedSample,
                               serializer::ArgumentDeserializerCarrier<sizeof...(Args), Args...>* deserializercarrierp)
    {
        callstackbuilder<sizeof...(Args), true, Args...>{m_func, offset, serializedSample, *deserializercarrierp};
    }

private:
    template<size_t N, bool calllevel, typename... Tss>
    class callstackbuilder;

    template<typename... Tss>
    class callstackbuilder<0, false, Tss...>
    {
    public:
        // clang-format off
        // RULECHECKER_comment(3, 1, check_max_parameters, "Constructor of the callstackbuilder class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
        /* RULECHECKER_comment(2, 7, check_cheap_to_copy_in_parameter, "SerializedSample reference points to variable sized data", true) */
        // clang-format on
        callstackbuilder(callstackbuilder<1,
                                          (1U == sizeof...(Args)),
                                          typename std::tuple_element<sizeof...(Args) - 1U, std::tuple<Args...>>::type,
                                          Tss...>& csb,
                         uint64_t,
                         const binding::SerializedSample&,
                         serializer::ArgumentDeserializerCarrier<0, Tss...>&)
        {
            csb.funcin();
        }
    };

    template<typename... Tss>
    class callstackbuilder<0, true, Tss...>
    {
    public:
        // clang-format off
        // RULECHECKER_comment(3, 1, check_max_parameters, "Constructor of the callstackbuilder class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
        /* RULECHECKER_comment(2, 4, check_cheap_to_copy_in_parameter, "SerializedSample reference points to variable sized data", true) */
        // clang-format on
        callstackbuilder(std::function<void()>& m_func,
                         uint64_t,
                         const binding::SerializedSample&,
                         serializer::ArgumentDeserializerCarrier<0, Tss...>&)
        {
            m_func();
        }
    };

    template<size_t N, typename T1, typename... Ts>
    class callstackbuilder<N, false, T1, Ts...>
    {
    public:
        // clang-format off
        // RULECHECKER_comment(3, 1, check_max_parameters, "Constructor of the callstackbuilder class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
        /* RULECHECKER_comment(2, 9, check_cheap_to_copy_in_parameter, "SerializedSample reference points to variable sized data", true) */
        // clang-format on
        callstackbuilder(
            callstackbuilder<N + 1U,
                             ((N + 1U) == sizeof...(Args)),
                             typename std::tuple_element<sizeof...(Args) - N - 1U, std::tuple<Args...>>::type,
                             T1,
                             Ts...>& csb,
            uint64_t offset,
            const binding::SerializedSample& serializedSample,
            serializer::ArgumentDeserializerCarrier<N, T1, Ts...>& adc)
            : r_callstackbuilder(csb)
        {
            uint32_t readbytes;
            if ((serializedSample.size() >= offset)
                && (std::numeric_limits<uint32_t>::max() >= (serializedSample.size() - offset)))
            {
                // TODO: Remove type casts once the interface has size_t
                bool ok = (adc.desp)->deserialize((serializedSample.data() + offset),
                                                  // clang-format off
                                                  // coverity[autosar_cpp14_a4_7_1_violation] no data loss since the check that the difference results in a positive value is done before as a precondition for the current branch.
                                                  static_cast<uint32_t>(serializedSample.size() - offset),
                                                  // clang-format on
                                                  &parametervalue,
                                                  readbytes);
                if ((ok) && (std::numeric_limits<uint64_t>::max() - offset >= readbytes))
                {
                    callstackbuilder<N - 1U, false, Ts...>{*this,
                                                           offset + readbytes,
                                                           serializedSample,
                                                           *(adc.next.get())};
                }
                else
                {
                    std::cout << "Deserialization-Error: Method not called!";
                }
            }
            else
            {
                std::cout << "Data size before deserialization is invalid!";
            }
        }
        T1 parametervalue{};
        callstackbuilder<N + 1U,
                         ((N + 1U) == sizeof...(Args)),
                         typename std::tuple_element<sizeof...(Args) - N - 1U, std::tuple<Args...>>::type,
                         T1,
                         Ts...>& r_callstackbuilder;
        void funcin(Ts&... param)
        {
            r_callstackbuilder.funcin(parametervalue, param...);
        }
    };

    template<typename T1, typename... Ts>
    class callstackbuilder<sizeof...(Args), true, T1, Ts...>
    {
    public:
        // clang-format off
        // RULECHECKER_comment(3, 1, check_max_parameters, "Constructor of the callstackbuilder class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
        /* RULECHECKER_comment(2, 4, check_cheap_to_copy_in_parameter, "SerializedSample reference points to variable sized data", true) */
        // clang-format on
        callstackbuilder(std::function<void(const T1, const Ts...)>& m_func,
                         uint64_t offset,
                         const binding::SerializedSample& serializedSample,
                         serializer::ArgumentDeserializerCarrier<sizeof...(Args), T1, Ts...>& adc)
            : func(m_func)
        {
            if ((serializedSample.size() >= offset)
                && (std::numeric_limits<uint32_t>::max() >= (serializedSample.size() - offset)))
            {
                uint32_t readbytes;
                // TODO: Remove type casts once the interface has size_t
                bool ok = (adc.desp)->deserialize((serializedSample.data(offset)),
                                                  // clang-format off
                                                  // coverity[autosar_cpp14_a4_7_1_violation] no data loss since the check that the difference results in a positive value is done before as a precondition for the current branch.
                                                  static_cast<uint32_t>(serializedSample.size() - offset),
                                                  // clang-format on
                                                  &parametervalue,
                                                  readbytes);
                if ((ok) && (std::numeric_limits<uint64_t>::max() - offset >= readbytes))
                {
                    callstackbuilder<sizeof...(Args) - 1U, false, Ts...>{*this,
                                                                         offset + readbytes,
                                                                         serializedSample,
                                                                         *(adc.next.get())};
                }
                else
                {
                    std::cout << "Deserialization-Error: Method not called!";
                }
            }
            else
            {
                std::cout << "Data size before deserialization is invalid!";
            }
        }
        std::function<void(T1, Ts...)>& func;
        T1 parametervalue{};
        void funcin(Ts&... param)
        {
            func(parametervalue, param...);
        }
    };
};

} // namespace binding
} // namespace com

#endif // COM_BINDING_CALLERCLASSFIREFORGETSERIALIZED_HPP
