//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef COM_BINDING_PIPC_METHODCLIENTSERIALIZED_HPP
#define COM_BINDING_PIPC_METHODCLIENTSERIALIZED_HPP

#include "config/Service.hpp"
#include "e2e/IE2EChecker.hpp"
#include "e2e/IE2EProtector.hpp"
#include "mocks/ara/com/Mock_IProxyMethod.hpp"
#include "serializer/ArgumentSerializerCarrier.hpp"
#include "serializer/IDeserializer.hpp"

namespace com
{
namespace binding_pipc
{
template<typename MethodOutput_T, typename... TArgs>
class MethodClientSerialized : public ara::com::testing::Mock_IProxyMethod<MethodOutput_T, TArgs...>
{
public:
    template<typename T>
    using UniquePtr = ara::com::UniquePtr<T>;

    template<typename ContextT, typename ConfigType>
    MethodClientSerialized(const ContextT&,
                           const ConfigType&,
                           UniquePtr<serializer::ArgumentSerializerCarrier<sizeof...(TArgs), TArgs...>>&&,
                           UniquePtr<e2e::IE2EProtector>&&,
                           UniquePtr<serializer::IDeserializer<MethodOutput_T>>&& = nullptr,
                           UniquePtr<e2e::IE2EChecker>&&                          = nullptr)
    {
    }

    template<typename ContextT, typename ConfigType>
    MethodClientSerialized(const ContextT&,
                           const ConfigType&,
                           UniquePtr<e2e::IE2EProtector>&&,
                           UniquePtr<serializer::IDeserializer<MethodOutput_T>>&& = nullptr,
                           UniquePtr<e2e::IE2EChecker>&&                          = nullptr)
    {
    }
};

} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_METHODCLIENTSERIALIZED_HPP
