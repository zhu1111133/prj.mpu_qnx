//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2021-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef ARA_COM_PROXY_FIELD_HPP
#define ARA_COM_PROXY_FIELD_HPP

#include "ara/com/IProxyField.hpp"

namespace com
{
namespace service_deployment
{
/** \brief Forward declaration of the ProxyFactory class */
template<ara::com::NetworkBindingEnum Binding>
class ProxyFactory;

/** \brief Forward declaration of the Proxy class. */
class Proxy;

} // namespace service_deployment
} // namespace com

namespace ara
{
namespace com
{
/**
 * \brief Main class as a 'frontend' for IProxyField.
 *
 * The bridge pattern is used to enable access to field methods without a pointer
 * dereference, as required per AR API specification. The class template can be instantiated
 * with Boolean selectors (e.g. HasGetter) to configure which public methods are available.
 *
 * \remark
 * @ID{[SWS_CM_EXT_00132]}
 * @ID{[SWS_CM_EXT_00133]}
 */
template<typename FieldType_T, bool HasGetter = true, bool HasSetter = true, bool HasNotifier = true>
class ProxyField
{
    // Make the ProxyFactory & Proxy a friend class
    template<NetworkBindingEnum Binding>
 
    // clang-format off
    //
    // extended rational for the check_friend_declaration rulechecker comments:
    // - there is the Bridge pattern implemented in order to decouple the functionalities from the base ones
    // - proxy factory implements the factory pattern which allows the creation of multiple proxies (of their
    //   different types), and the current class is a specialization of the general Proxy concept, thus it
    //   needs to be able to create different Proxy instances of different types to work with.
    // - proxy, as an object's type, is used as different instances in the proxy factory class, and in order
    //   for the current class to properly operate with the proxies, also the protected methods of the proxy
    //   need to be available in this case.
    // clang-format on

    // clang-format off
    // RULECHECKER_comment(2, 1, check_friend_declaration, "friend declaration is needed  in order to access the protected methods of ProxyFactory.", true)
    // clang-format on
    friend class ::com::service_deployment::ProxyFactory;
    // clang-format off
    // RULECHECKER_comment(2, 1, check_friend_declaration, "friend declaration is needed in order to access the protected methods of Proxy.", true)
    // clang-format on
    friend class ::com::service_deployment::Proxy;

private:
    /**
     * \brief Definitions of conditional enablers for the specific method availabilities
     *
     * These helper functions provide a private API to define and check which subfunctions
     * are available under which conditions.
     *
     * \remark These functions need to come first in the class definition, because they need to be available
     * as default template arguments.
     */
    // clang-format off
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is only used as part of an internal API to conditionally compile methods.
    static inline constexpr bool HasGetSubscriptionState()
    // clang-format on
    {
        return HasNotifier;
    }
    // clang-format off
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is only used as part of an internal API to conditionally compile methods.
    static inline constexpr bool HasSubscribe()
    // clang-format on
    {
        return HasNotifier;
    }
    // clang-format off
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is only used as part of an internal API to conditionally compile methods.
    static inline constexpr bool HasUnsubscribe()
    // clang-format on
    {
        return HasNotifier;
    }
    // clang-format off
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is only used as part of an internal API to conditionally compile methods.
    static inline constexpr bool HasSetSubscriptionStateChangeHandler()
    // clang-format on
    {
        return HasNotifier;
    }
    // clang-format off
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is only used as part of an internal API to conditionally compile methods.
    static inline constexpr bool HasUnsetSubscriptionStateChangeHandler()
    // clang-format on
    {
        return HasNotifier;
    }
    // clang-format off
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is only used as part of an internal API to conditionally compile methods.
    static inline constexpr bool HasSetReceiveHandler()
    // clang-format on
    {
        return HasNotifier;
    }
    // clang-format off
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is only used as part of an internal API to conditionally compile methods.
    static inline constexpr bool HasUnsetReceiveHandler()
    // clang-format on
    {
        return HasNotifier;
    }
    // clang-format off
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is only used as part of an internal API to conditionally compile methods.
    static inline constexpr bool HasGetFreeSampleCount()
    // clang-format on
    {
        return HasNotifier;
    }
    // clang-format off
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is only used as part of an internal API to conditionally compile methods.
    static inline constexpr bool HasGetE2EStateMachineState()
    // clang-format on
    {
        return HasNotifier;
    }
    // clang-format off
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is only used as part of an internal API to conditionally compile methods.
    static inline constexpr bool HasGetNewSamples()
    // clang-format on
    {
        return HasNotifier;
    }
    // clang-format off
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is only used as part of an internal API to conditionally compile methods.
    static inline constexpr bool HasGet()
    // clang-format on
    {
        return HasGetter;
    }
    // clang-format off
    // coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is only used as part of an internal API to conditionally compile methods.
    static inline constexpr bool HasSet()
    // clang-format on
    {
        return HasSetter;
    }

public:
    using FieldType            = FieldType_T;
    using IProxyFieldUniquePtr = UniquePtr<IProxyField<FieldType>>;
    using SamplePointer        = SamplePtr<const FieldType>;

    /** \brief Default constructor */
    ProxyField() = default;

    /** \brief Constructor for taking over concrete implementation of IProxyField */
    ProxyField(IProxyFieldUniquePtr&& f_pImpl) : pImpl(std::move(f_pImpl))
    {
    }

    /**
     * \brief Redirection to the field implementation's Subscribe() method, which starts the subscription to the event.
     *
     * \param maxSampleCount The maximum no. of samples that can be allocated
     *   at a point in time
     *
     * \remark This method only exists, if the field is configured with a notifier.
     *
     * \remark
     * @ID{[SWS_CM_EXT_00120]}
     */
    template<bool Conditional = HasSubscribe(), typename std::enable_if<Conditional == true>::type* = nullptr>
    ara::core::Result<void> Subscribe(size_t maxSampleCount)
    {
        return pImpl->Subscribe(maxSampleCount);
    }

    /**
     * \brief Redirection to the field implementation's Unsubscribe() method, which unsubscribes from the event.
     *
     * \remark This method only exists, if the field is configured with a notifier.
     *
     * \remark
     * @ID{[SWS_CM_EXT_00120]}
     */
    template<bool Conditional = HasUnsubscribe(), typename std::enable_if<Conditional == true>::type* = nullptr>
    void Unsubscribe()
    {
        pImpl->Unsubscribe();
    }

    /**
     * \brief Redirection to the field implementation's GetSubscriptionState() method, which queries the current
     * subscription state.
     *
     * \return Current state of the subscription.
     *
     * \remark This method only exists, if the field is configured with a notifier.
     *
     * \remark
     * @ID{[SWS_CM_EXT_00120]}
     */
    template<bool Conditional = HasGetSubscriptionState(), typename std::enable_if<Conditional == true>::type* = nullptr>
    ara::com::SubscriptionState GetSubscriptionState() const
    {
        return pImpl->GetSubscriptionState();
    }

    /**
     * \brief Redirection to the field implementation's SetReceiveHandler() method, which registers a receive handler
     * for the event.
     *
     * \remark This method only exists, if the field is configured with a notifier.
     *
     * \remark
     * @ID{[SWS_CM_EXT_00120]}
     */
    template<bool Conditional = HasSetReceiveHandler(), typename std::enable_if<Conditional == true>::type* = nullptr>
    ara::core::Result<void> SetReceiveHandler(ara::com::EventReceiveHandler handler)
    {
        return pImpl->SetReceiveHandler(handler);
    }

    /**
     * \brief Redirection to the field implementation's UnsetReceiveHandler() method, which removes the handler set by
     * SetReceiveHandler().
     *
     * \remark This method only exists, if the field is configured with a notifier.
     *
     * \remark
     * @ID{[SWS_CM_EXT_00120]}
     */
    template<bool Conditional = HasUnsetReceiveHandler(), typename std::enable_if<Conditional == true>::type* = nullptr>
    ara::core::Result<void> UnsetReceiveHandler()
    {
        return pImpl->UnsetReceiveHandler();
    }

    /**
     * \brief Redirection to the field implementation's GetNewSamples() method, which gets new data from the
     * Communication Management buffers and provides it in callbacks to the given callable f.
     *
     * \param f
     * \parblock
     * Callback, which shall be called with new sample.
     *
     * This callable has to fulfill the signature
     * void(ara::com::SamplePtr<SampleType const>)
     * \endparblock
     *
     * \param maxNumberOfSamples
     * \parblock
     * Upper bound of samples to be fetched from middleware buffers.
     * Default value means "no restriction", i.e. all newly arrived samples
     * are fetched as long as there are free sample slots.
     * \endparblock
     *
     * \return Result, which contains the number of samples,
     * which have been fetched and presented to user via calls to f or an
     * ErrorCode in case of error (e.g. max samples exceeded)
     *
     * \remark This method only exists, if the field is configured with a notifier.
     *
     * \remark
     * @ID{[SWS_CM_EXT_00120]}
     */
    template<typename F,
             bool Conditional                                    = HasGetNewSamples(),
             typename std::enable_if<Conditional == true>::type* = nullptr>
    ara::core::Result<std::size_t> GetNewSamples(F&& f,
                                                 std::size_t maxNumberOfSamples = std::numeric_limits<std::size_t>::max())
    {
        return pImpl->GetNewSamples(std::forward<F&&>(f), maxNumberOfSamples);
    }

    /**
     * \brief Redirection to the field implementation's SetSubscriptionStateChangeHandler() method, which registers a
     * subscription state handler.
     *
     * \remark This method only exists, if the field is configured with a notifier.
     *
     * \remark
     * @ID{[SWS_CM_EXT_00120]}
     */
    template<bool Conditional                                    = HasSetSubscriptionStateChangeHandler(),
             typename std::enable_if<Conditional == true>::type* = nullptr>
    ara::core::Result<void> SetSubscriptionStateChangeHandler(ara::com::SubscriptionStateChangeHandler handler)
    {
        return pImpl->SetSubscriptionStateChangeHandler(handler);
    }

    /**
     * \brief Redirection to the field implementation's UnsetSubscriptionStateChangeHandler() method, which removes the
     * handler set by SetSubscriptionStateChangeHandler().
     *
     * \remark This method only exists, if the field is configured with a notifier.
     *
     * \remark
     * @ID{[SWS_CM_EXT_00120]}
     */
    template<bool Conditional                                    = HasUnsetSubscriptionStateChangeHandler(),
             typename std::enable_if<Conditional == true>::type* = nullptr>
    void UnsetSubscriptionStateChangeHandler()
    {
        pImpl->UnsetSubscriptionStateChangeHandler();
    }

    /**
     * \brief Redirection to the field implementation's GetFreeSampleCount() method, which gets the number of currently
     * free/available sample slots.
     *
     * \return number from 0 - N (N = count given in call to Subscribe())
     * or an ErrorCode in case of number of currently held samples
     * already exceeds the max number given in Subscribe().
     *
     * \remark This method only exists, if the field is configured with a notifier.
     *
     * \remark
     * @ID{[SWS_CM_EXT_00120]}
     */
    template<bool Conditional = HasGetFreeSampleCount(), typename std::enable_if<Conditional == true>::type* = nullptr>
    std::size_t GetFreeSampleCount() const noexcept
    {
        return pImpl->GetFreeSampleCount();
    }

    /**
     * \brief Redirection to the field implementation's GetE2EStateMachineState() method, which gets the current state
     * of the E2E State Machine
     *
     * \return State of the E2E State Machine
     *
     * \remark This method only exists, if the field is configured with a notifier.
     *
     * \remark
     * @ID{[SWS_CM_EXT_00120]}
     */
    template<bool Conditional                                    = HasGetE2EStateMachineState(),
             typename std::enable_if<Conditional == true>::type* = nullptr>
    ara::com::e2e::SMState GetE2EStateMachineState() const noexcept
    {
        return pImpl->GetE2EStateMachineState();
    }

    /**
     * \brief Redirection to the field implementation's Get() method, which gets the value of a field.
     *
     * \remark This method only exists, if the field is configured with a getter.
     *
     * \remark
     * @ID{[SWS_CM_EXT_00132]}
     */
    template<bool Conditional = HasGet(), typename std::enable_if<Conditional == true>::type* = nullptr>
    ara::core::Future<FieldType> Get()
    {
        return pImpl->Get();
    }

    /**
     * \brief Redirection to the field implementation's Set() method, which set the value of a field.
     *
     * \remark This method only exists, if the field is configured with a setter.
     *
     * \remark
     * @ID{[SWS_CM_EXT_00133]}
     */
    template<bool Conditional = HasSet(), typename std::enable_if<Conditional == true>::type* = nullptr>
    ara::core::Future<FieldType> Set(const FieldType& value)
    {
        return pImpl->Set(value);
    }

protected:
    IProxyFieldUniquePtr pImpl{};
};

} // namespace com
} // namespace ara

#endif // ARA_COM_PROXY_FIELD_HPP
