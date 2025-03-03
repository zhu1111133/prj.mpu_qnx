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

#ifndef COM_BINDING_CALLERCLASSSERIALIZED_HPP
#define COM_BINDING_CALLERCLASSSERIALIZED_HPP

#include "SerializedSample.hpp"
#include "serializer/ArgumentDeserializerCarrier.hpp"

#include <functional>

namespace com
{
namespace binding
{
//-------------------------------------------------------------
// Fast-Fix-Solution, will be replaced
template<typename MethodOutput_T, typename... Args>
class CallerClassSerialized
{
public:
    // clang-format off
    // RULECHECKER_comment(3, 5, check_max_parameters, "Function callerfunction() of the callstackbuilder class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    /* RULECHECKER_comment(2, 5, check_cheap_to_copy_in_parameter, "SerializedSample reference points to variable sized data", true) */
    // clang-format on
    static ara::core::Future<MethodOutput_T> callerfunction(
        std::function<ara::core::Future<MethodOutput_T>(const Args...)>& m_func,
        uint64_t offset,
        const binding::SerializedSample& serializedSample,
        serializer::ArgumentDeserializerCarrier<sizeof...(Args), Args...>* deserializercarrierp)
    {
        // gets overwritten in the next call, not so nice, will be removed in the next release
        ara::core::Future<MethodOutput_T> result;

        callstackbuilder<sizeof...(Args), true, Args...>{m_func, offset, result, serializedSample, *deserializercarrierp};
        return result;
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
        /* RULECHECKER_comment(2, 5, check_cheap_to_copy_in_parameter, "SerializedSample reference points to variable sized data", true) */
        // clang-format on
        callstackbuilder(std::function<ara::core::Future<MethodOutput_T>()>& m_func,
                         uint64_t,
                         ara::core::Future<MethodOutput_T>& resref,
                         const binding::SerializedSample&,
                         serializer::ArgumentDeserializerCarrier<0, Tss...>&)
        {
            resref = m_func();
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
            const binding::SerializedSample& f_p,
            serializer::ArgumentDeserializerCarrier<N, T1, Ts...>& adc)
            : r_callstackbuilder(csb)
        {
            if ((f_p.size() >= offset) && (std::numeric_limits<uint32_t>::max() >= (f_p.size() - offset)))
            {
                uint32_t readbytes;
                bool ok = (adc.desp)->deserialize((f_p.data(offset)),
                                                  // clang-format off
                                                  // coverity[autosar_cpp14_a4_7_1_violation] no data loss since the check that the difference results in a positive value is done before as a precondition for the current branch.
                                                  static_cast<uint32_t>(f_p.size() - offset),
                                                  // clang-format on
                                                  &parametervalue,
                                                  readbytes);
                if ((ok) && (std::numeric_limits<uint64_t>::max() - offset >= readbytes))
                {
                    callstackbuilder<N - 1U, false, Ts...>{*this, offset + readbytes, f_p, *(adc.next.get())};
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
        /* RULECHECKER_comment(2, 5, check_cheap_to_copy_in_parameter, "SerializedSample reference points to variable sized data", true) */
        // clang-format on
        callstackbuilder(std::function<ara::core::Future<MethodOutput_T>(const T1, const Ts...)>& m_func,
                         uint64_t offset,
                         ara::core::Future<MethodOutput_T>& resref,
                         const binding::SerializedSample& f_p,
                         serializer::ArgumentDeserializerCarrier<sizeof...(Args), T1, Ts...>& adc)
            : func(m_func), result(resref)
        {
            if ((f_p.size() >= offset) && (std::numeric_limits<uint32_t>::max() >= (f_p.size() - offset)))
            {
                uint32_t readbytes;
                // TODO: Remove type casts once size_t is in the serializer interface
                bool ok = (adc.desp)->deserialize((f_p.data(offset)),
                                                  // clang-format off
                                                  // coverity[autosar_cpp14_a4_7_1_violation] no data loss since the check that the difference results in a positive value is done before as a precondition for the current branch.
                                                  static_cast<uint32_t>(f_p.size() - offset),
                                                  // clang-format on
                                                  &parametervalue,
                                                  readbytes);
                if ((ok) && (std::numeric_limits<uint64_t>::max() - offset >= readbytes))
                {
                    callstackbuilder<sizeof...(Args) - 1U, false, Ts...>{*this,
                                                                         offset + readbytes,
                                                                         f_p,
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
        std::function<ara::core::Future<MethodOutput_T>(T1, Ts...)>& func;
        T1 parametervalue{};
        ara::core::Future<MethodOutput_T>& result;
        void funcin(Ts&... param)
        {
            result = func(parametervalue, param...);
        }
    };
};

} // namespace binding
} // namespace com

#endif // COM_BINDING_CALLERCLASSSERIALIZED_HPP
