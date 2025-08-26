//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef COM_BINDING_PIPC_FIELDSUBSCRIBERSERIALIZED_HPP
#define COM_BINDING_PIPC_FIELDSUBSCRIBERSERIALIZED_HPP

#include "MethodClientSerialized.hpp"
#include "mocks/ara/com/Mock_IProxyField.hpp"

namespace com
{
namespace binding_pipc
{
template<size_t N, typename TField>
class FieldSubscriberSerialized : public ara::com::testing::Mock_IProxyField<TField>
{
    template<typename T>
    using UniquePtr     = ara::com::UniquePtr<T>;
    using IDeserializer = serializer::IDeserializer<TField>;
    using Getter        = MethodClientSerialized<TField, void>;
    using GetterAsc     = com::serializer::ArgumentSerializerCarrier<0>;
    using Setter        = MethodClientSerialized<TField, TField>;
    using SetterAsc     = com::serializer::ArgumentSerializerCarrier<1, TField>;

public:
    template<typename TContext, typename TFieldCfg>
    FieldSubscriberSerialized(const TContext&,
                              const TFieldCfg&,
                              UniquePtr<IDeserializer>&&,
                              UniquePtr<e2e::IE2EChecker>&&,
                              UniquePtr<IDeserializer>&&,
                              UniquePtr<IDeserializer>&&,
                              UniquePtr<SetterAsc>&&,
                              UniquePtr<e2e::IE2EProtector>&&,
                              UniquePtr<e2e::IE2EChecker>&&,
                              UniquePtr<e2e::IE2EProtector>&&,
                              UniquePtr<e2e::IE2EChecker>&&)
    {
    }
};

} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_FIELDSUBSCRIBERSERIALIZED_HPP
