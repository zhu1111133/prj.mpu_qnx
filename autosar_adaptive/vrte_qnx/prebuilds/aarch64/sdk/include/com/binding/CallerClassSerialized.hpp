//==========================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// Copyright © 2022-2024, Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==========================================================================================

#ifndef COM_BINDING_CALLERCLASSSERIALIZED_HPP
#define COM_BINDING_CALLERCLASSSERIALIZED_HPP

#include "SerializedSample.hpp"
#include "ara/core/error_code.h"
#include "serializer/ArgumentDeserializerCarrier.hpp"
#include "serializer/DeserializeInputArguments.hpp"
#include "utils/Apply.hpp"

#include <functional>

namespace com
{
namespace binding
{

template<class T>
void handleDeserializationError(ara::core::Future<T>& future,
                                ::ara::com::ComErrc errc = ::ara::com::ComErrc::kCommunicationStackError)
{
    std::cout << "Deserialization-Error: Method not called!" << std::endl;
    ::ara::core::Promise<T> prom;
    prom.SetError(errc);
    future = prom.get_future();
}

// Fast-Fix-Solution, will be replaced
template<typename MethodOutput_T, typename... Args>
class CallerClassSerialized
{
public:
    // RULECHECKER_comment(2, 5, check_max_parameters, "Function callerfunction() of the callstackbuilder class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    // RULECHECKER_comment(1, 5, check_cheap_to_copy_in_parameter, "SerializedSample reference points to variable sized data.", true)
    static ara::core::Future<MethodOutput_T> callerfunction(
        std::function<ara::core::Future<MethodOutput_T>(const Args...)>& m_func,
        uint64_t offset,
        const binding::SerializedSample& serializedSample,
        // coverity[autosar_cpp14_a8_4_10_violation] deserializercarrierp cannot be nullptr here, converting to reference implies refactoring the ServiceSkeleton_cpp FTL template file.
        serializer::ArgumentDeserializerCarrier<sizeof...(Args), Args...>* deserializercarrierp)
    {
        // gets overwritten in the next call, not so nice, will be removed in the next release
        ara::core::Future<MethodOutput_T> result;

        // coverity[autosar_cpp14_m0_1_2_violation] The code is reachable because the input data ensures the value of `tlvDataId` is valid through prior validation.
        if (deserializercarrierp->tlvDataId >= 0U
            && deserializercarrierp->tlvDataId != com::serializer::DEFAULT_TLV_DATA_ID)
        {
            std::tuple<Args...> args;
            if (::com::serializer::ArgumentDeserializerTlv<sizeof...(Args), Args...>::deserialize(
                    args,
                    // coverity[autosar_cpp14_a4_7_1_violation] The calculation will not cause wrap-around because the maximum value of the offset is 20 and SOMEIP_HEADER_SIZE is 8.
                    offset + SerializedSample::SOMEIP_HEADER_SIZE,
                    serializedSample,
                    deserializercarrierp))
            {
                result = ::com::utils::Apply(m_func, args);
            }
            else
            {
                handleDeserializationError(result);
            }
        }
        else
        {
            callstackbuilder<sizeof...(Args), true, Args...>{m_func,
                                                             offset,
                                                             result,
                                                             serializedSample,
                                                             *deserializercarrierp};
        }

        return result;
    }

private:
    template<size_t N, bool calllevel, typename... Tss>
    class callstackbuilder;

    template<typename... Tss>
    class callstackbuilder<0, false, Tss...>
    {
    public:
        // RULECHECKER_comment(2, 7, check_max_parameters, "Constructor of the callstackbuilder class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
        // RULECHECKER_comment(1, 7, check_cheap_to_copy_in_parameter, "SerializedSample reference points to variable sized data", true)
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
        // RULECHECKER_comment(2, 5, check_max_parameters, "Constructor of the callstackbuilder class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
        // RULECHECKER_comment(1, 5, check_cheap_to_copy_in_parameter, "SerializedSample reference points to variable sized data", true)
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
        // RULECHECKER_comment(2, 9, check_max_parameters, "Constructor of the callstackbuilder class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
        // RULECHECKER_comment(1, 9, check_cheap_to_copy_in_parameter, "SerializedSample reference points to variable sized data", true)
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
            if ((f_p.payloadSize() >= offset) && (std::numeric_limits<uint32_t>::max() >= (f_p.payloadSize() - offset)))
            {
                uint32_t readbytes;
                bool ok = (adc.desp)->deserialize(
                    (f_p.payload(offset)),
                    // coverity[autosar_cpp14_a4_7_1_violation] no data loss since the check that the difference results in a positive value is done before as a precondition for the current branch.
                    static_cast<uint32_t>(f_p.payloadSize() - offset),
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
        // RULECHECKER_comment(2, 5, check_max_parameters, "Constructor of the callstackbuilder class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
        // RULECHECKER_comment(1, 5, check_cheap_to_copy_in_parameter, "SerializedSample reference points to variable sized data", true)
        callstackbuilder(std::function<ara::core::Future<MethodOutput_T>(const T1, const Ts...)>& m_func,
                         uint64_t offset,
                         ara::core::Future<MethodOutput_T>& resref,
                         const binding::SerializedSample& f_p,
                         serializer::ArgumentDeserializerCarrier<sizeof...(Args), T1, Ts...>& adc)
            : func(m_func), result(resref)
        {
            if ((f_p.payloadSize() >= offset) && (std::numeric_limits<uint32_t>::max() >= (f_p.payloadSize() - offset)))
            {
                uint32_t readbytes;
                // TODO: Remove type casts once size_t is in the serializer interface
                bool ok = (adc.desp)->deserialize(
                    (f_p.payload(offset)),
                    // coverity[autosar_cpp14_a4_7_1_violation] no data loss since the check that the difference results in a positive value is done before as a precondition for the current branch.
                    static_cast<uint32_t>(f_p.payloadSize() - offset),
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
