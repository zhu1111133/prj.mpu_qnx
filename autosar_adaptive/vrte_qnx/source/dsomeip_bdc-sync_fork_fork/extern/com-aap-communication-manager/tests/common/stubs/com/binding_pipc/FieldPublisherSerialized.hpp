#ifndef COM_BINDING_PIPC_FIELDPUBLISHERSERIALIZED_HPP
#define COM_BINDING_PIPC_FIELDPUBLISHERSERIALIZED_HPP

#include "config/Service.hpp"
#include "e2e/IE2EChecker.hpp"
#include "e2e/IE2EProtector.hpp"
#include "mocks/ara/com/Mock_ISkeletonField.hpp"
#include "pipc/session/ProviderId.hpp"
#include "serializer/ArgumentDeserializerCarrier.hpp"
#include "serializer/ISerializer.hpp"

namespace com
{
namespace binding
{
template<size_t NMethods>
class MethodQueue;
}

namespace binding_pipc
{
/** \brief Stub class for EventPublisherSerialized */
template<size_t TMaxSampleSize, typename SampleType_T>
class FieldPublisherSerialized : public testing::NiceMock<ara::com::testing::Mock_ISkeletonField<SampleType_T>>
{
public:
    /** \brief Declarations for readability and forwarding to derived classes. */
    template<typename T>
    using UniquePtr   = ara::com::UniquePtr<T>;
    using ISerializer = serializer::ISerializer<SampleType_T>;
    using GetterAdc   = com::serializer::ArgumentDeserializerCarrier<0>;
    using SetterAdc   = com::serializer::ArgumentDeserializerCarrier<1, SampleType_T>;

    /** \brief Default constructor. */
    FieldPublisherSerialized() = default;

    /** \brief Constructor for IPC & Some/Ip deployments with getter and setter. */
    template<typename TMethodQueue, typename TContext, typename TFieldCfg>
    FieldPublisherSerialized(const TContext&,
                             const TFieldCfg&,
                             UniquePtr<ISerializer>&&,
                             UniquePtr<e2e::IE2EProtector>&&,
                             UniquePtr<ISerializer>&&,
                             UniquePtr<ISerializer>&&,
                             UniquePtr<SetterAdc>&&,
                             UniquePtr<e2e::IE2EChecker>&&,
                             UniquePtr<e2e::IE2EProtector>&&,
                             UniquePtr<e2e::IE2EChecker>&&,
                             UniquePtr<e2e::IE2EProtector>&&,
                             TMethodQueue&)
    {
    }

    /** \brief Constructor for IPC & Some/Ip deployments with just a notifier. */
    template<typename TContext, typename TFieldCfg>
    FieldPublisherSerialized(const TContext&,
                             const TFieldCfg&,
                             UniquePtr<ISerializer>&&,
                             UniquePtr<e2e::IE2EProtector>&&)
    {
    }
};

} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_FIELDPUBLISHERSERIALIZED_HPP
