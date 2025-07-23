//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_BINDING_PIPC_FIELDPUBLISHERSERIALIZED_HPP
#define COM_BINDING_PIPC_FIELDPUBLISHERSERIALIZED_HPP

#include "FieldNotifierSerialized.hpp"
#include "MethodServerSerialized.hpp"
#include "binding/FieldPublisher.hpp"

namespace com
{
namespace binding_pipc
{
/**
 * @brief FieldPublisher class for a serialized pipc binding.
 *
 * This is a concrete binding implementation, which provides
 * constructors to connect a FieldPublisher to serialized pipc binding
 * classes.
 */
template<size_t TMaxSampleSize, typename TField>
class FieldPublisherSerialized : public binding::FieldPublisher<TField>
{
public:
    /** \brief Declarations for readability and forwarding to derived classes. */
    template<typename T>
    using UniquePtr   = ara::com::UniquePtr<T>;
    using ISerializer = serializer::ISerializer<TField>;
    using Notifier    = FieldNotifierSerialized<TMaxSampleSize, TField>;
    template<typename TMethodQueue>
    using Getter    = MethodServerSerialized<TMethodQueue, TField>;
    using GetterAdc = com::serializer::ArgumentDeserializerCarrier<0>;
    template<typename TMethodQueue>
    using Setter         = MethodServerSerialized<TMethodQueue, TField, TField>;
    using SetterAdc      = com::serializer::ArgumentDeserializerCarrier<1, TField>;
    using PipcProviderId = pipc::session::ProviderId;
    using BaseClass      = binding::FieldPublisher<TField>;

    /** \brief Default constructor. */
    FieldPublisherSerialized() = default;

    /** \brief Constructor for fields with getter or setter for IPC & Some/Ip deployments. */
    // clang-format off
    // RULECHECKER_comment(3, 12, check_max_parameters, "Constructor of class FieldPublisherSerialized exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    // clang-format on 
    template<typename TMethodQueue, typename TContext, typename TFieldCfg>
    FieldPublisherSerialized(const TContext& context,
                             const TFieldCfg& fieldCfg,
                             UniquePtr<ISerializer>&& eventSerializer,
                             UniquePtr<e2e::IE2EProtector>&& e2eProtector,
                             UniquePtr<ISerializer>&& getterOutputSerializer,
                             UniquePtr<ISerializer>&& setterOutputSerializer,
                             UniquePtr<SetterAdc>&& setterAdc,
                             UniquePtr<e2e::IE2EChecker>&& getterChecker,
                             UniquePtr<e2e::IE2EProtector>&& getterProtector,
                             UniquePtr<e2e::IE2EChecker>&& setterChecker,
                             UniquePtr<e2e::IE2EProtector>&& setterProtector,
                             TMethodQueue& methodQueue)
        : BaseClass()
    {
        if (fieldCfg.hasGetter())
        {
            this->getter_ = std::make_unique<Getter<TMethodQueue>>(context,
                                                                   *fieldCfg.getter(),
                                                                   methodQueue,
                                                                   std::move(getterChecker),
                                                                   std::move(getterOutputSerializer),
                                                                   std::move(getterProtector));

            this->setDefaultGetter();
        }
        if (fieldCfg.hasSetter())
        {
            this->setter_ = std::make_unique<Setter<TMethodQueue>>(context,
                                                                   *fieldCfg.setter(),
                                                                   methodQueue,
                                                                   std::move(setterAdc),
                                                                   std::move(setterChecker),
                                                                   std::move(setterOutputSerializer),
                                                                   std::move(setterProtector));
        }
        if (fieldCfg.hasNotifier())
        {
            this->notifier_ = std::make_unique<Notifier>(context,
                                                         *fieldCfg.notifier(),
                                                         std::move(eventSerializer),
                                                         std::move(e2eProtector));
        }
    }

    /** \brief Constructor for fields with JUST a notifier for IPC & Some/Ip deployments. */
    // clang-format off
    // RULECHECKER_comment(3, 4, check_max_parameters, "Constructor of class FieldPublisherSerialized exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    // clang-format on 
    template<typename TContext, typename TFieldCfg>
    FieldPublisherSerialized(const TContext& context,
                             const TFieldCfg& fieldCfg,
                             UniquePtr<ISerializer>&& eventSerializer,
                             UniquePtr<e2e::IE2EProtector>&& e2eProtector)
        : BaseClass()
    {
        if (fieldCfg.hasNotifier())
        {
            this->notifier_ = std::make_unique<Notifier>(context,
                                                         *fieldCfg.notifier(),
                                                         std::move(eventSerializer),
                                                         std::move(e2eProtector));
        }
    }
};

} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_FIELDPUBLISHERSERIALIZED_HPP
