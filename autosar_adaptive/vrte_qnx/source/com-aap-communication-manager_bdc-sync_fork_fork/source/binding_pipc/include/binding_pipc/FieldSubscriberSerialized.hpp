//============================================================================================
// C O P Y R I G H T
//--------------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//============================================================================================

#ifndef COM_BINDING_PIPC_FIELDSUBSCRIBERSERIALIZED_HPP
#define COM_BINDING_PIPC_FIELDSUBSCRIBERSERIALIZED_HPP

#include "EventSubscriberSerialized.hpp"
#include "MethodClientSerialized.hpp"
#include "binding/FieldSubscriber.hpp"
namespace com
{
namespace binding_pipc
{
/**
 * @brief
 *
 * @tparam TField
 */
template<size_t N, typename TField>
class FieldSubscriberSerialized : public binding::FieldSubscriber<TField>
{
    template<typename T>
    using UniquePtr       = ara::com::UniquePtr<T>;
    using IDeserializer   = serializer::IDeserializer<TField>;
    using EventSubscriber = EventSubscriberSerialized<N, TField>;
    using Getter          = MethodClientSerialized<TField>;
    using GetterAsc       = com::serializer::ArgumentSerializerCarrier<0>;
    using Setter          = MethodClientSerialized<TField, TField>;
    using SetterAsc       = com::serializer::ArgumentSerializerCarrier<1, TField>;
    using PipcProviderId  = pipc::session::ProviderId;
    using BaseClass       = binding::FieldSubscriber<TField>;

public:
    /**
     * @brief Construct a new Field Subscriber Serialized object
     *
     * @tparam TFieldCfg
     * @param baseId
     * @param fieldCfg
     * @param eventDeserializer
     * @param e2eChecker
     * @param getterOutputDeserializer
     * @param setterOutputDeserializer
     * @param setterAsc
     * @param getterProtector
     * @param getterChecker
     * @param setterProtector
     * @param setterChecker
     */

    // clang-format off
    // RULECHECKER_comment(3, 13, check_max_parameters, "Constructor of the FieldSubscriberSerialized class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
    // clang-format on 
    template<typename TContext, typename TFieldCfg>
    FieldSubscriberSerialized(const TContext& context,
                              const TFieldCfg& fieldCfg,
                              UniquePtr<IDeserializer>&& eventDeserializer,
                              UniquePtr<e2e::IE2EChecker>&& e2eChecker,
                              UniquePtr<IDeserializer>&& getterOutputDeserializer,
                              UniquePtr<IDeserializer>&& setterOutputDeserializer,
                              UniquePtr<SetterAsc>&& setterAsc,
                              UniquePtr<e2e::IE2EProtector>&& getterProtector,
                              UniquePtr<e2e::IE2EChecker>&& getterChecker,
                              UniquePtr<e2e::IE2EProtector>&& setterProtector,
                              UniquePtr<e2e::IE2EChecker>&& setterChecker)
        : BaseClass()
    {
        if (fieldCfg.hasGetter())
        {
            this->getter = std::make_unique<Getter>(context,
                                                    *fieldCfg.getter(),
                                                    std::move(getterProtector),
                                                    std::move(getterOutputDeserializer),
                                                    std::move(getterChecker));
        }
        if (fieldCfg.hasSetter())
        {
            this->setter = std::make_unique<Setter>(context,
                                                    *fieldCfg.setter(),
                                                    std::move(setterAsc),
                                                    std::move(setterProtector),
                                                    std::move(setterOutputDeserializer),
                                                    std::move(setterChecker));
        }
        if (fieldCfg.hasNotifier())
        {
            this->notifier = std::make_unique<EventSubscriber>(context,
                                                               *fieldCfg.notifier(),
                                                               std::move(eventDeserializer),
                                                               std::move(e2eChecker));
        }
    }
};

} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_FIELDSUBSCRIBERSERIALIZED_HPP
