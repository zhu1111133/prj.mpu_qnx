//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2020-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef ISKELETON_METHOD_HPP_INCLUDED
#define ISKELETON_METHOD_HPP_INCLUDED

#include "ara/com/types.h"
#include "ara/core/future.h"

namespace ara
{
namespace com
{
/**
 * \brief Template interface for fireforget method binding on skeleton side:
 *          The main purpose is the provision of a clean interface for the binding between
 *          non-generated and generated code. Furthermore, it enables the usage of different
 *          implementations on the transport path. It is supposed to be a pure interface to allow
 *          variations in the particular implementation.
 */
template<typename... TArgs>
class ISkeletonMethodFireForget
{
protected:
    /** @brief Default constructor. */
    ISkeletonMethodFireForget() = default;

public:
    /** @brief Copy constructor not allowed. */
    ISkeletonMethodFireForget(const ISkeletonMethodFireForget&) = delete;

    /** @brief Move constructor not allowed. */
    ISkeletonMethodFireForget(ISkeletonMethodFireForget&&) = delete;

    /** @brief Virtual destructor. */
    virtual ~ISkeletonMethodFireForget() = default;

    /** @brief Copy assignment operator not allowed. */
    ISkeletonMethodFireForget& operator=(const ISkeletonMethodFireForget&) = delete;

    /** @brief Move assignment operator not allowed. */
    ISkeletonMethodFireForget& operator=(ISkeletonMethodFireForget&&) = delete;

    /**
     * @brief Initialization function.
     *
     * Internal callback to prepare the object for usage.
     */
    virtual void init() = 0;

    /**
     * @brief Deinitialization function.
     *
     * Internal callback to prepare the object for destruction.
     */
    virtual void deinit() = 0;

    /**
     * @brief Callback for the method to offer the service.
     *
     * This callback gets called by the skeleton to prepare the method for
     * offering the associated service and verify a sane state of the method.
     */
    virtual ara::core::Result<void> Offer() = 0;

    /**
     * \brief Callback for the method to stop offering the service.
     *
     * This callback gets called by the skeleton to stop the method offering.
     */
    virtual void StopOffer() = 0;

    /**
     * \brief   Interface to register a user configured function, which will be provided as adaptive
     *          AUTOSAR method to the application. The registration is necessary to connect the non-
     *          generated code with the generated (configuration-dependent) code parts.
     */
    virtual void RegisterProcessingFunction(std::function<void(const TArgs...)>&& method) = 0;
};

/**
 * \brief Template interface for method binding on skeleton side:
 *          The main purpose is the provision of a clean interface for the binding between
 *          non-generated and generated code. Furthermore, it enables the usage of different
 *          implementations on the transport path. It is supposed to be a pure interface to allow
 *          variations in the particular implementation.
 */
template<typename MethodOutput_T, typename... TArgs>
class ISkeletonMethod
{
protected:
    /** @brief Method signature. */
    using Method = std::function<ara::core::Future<MethodOutput_T>(const TArgs...)>;

public:
    /** @brief Virtual destructor. */
    virtual ~ISkeletonMethod() = 0;

    /**
     * @brief Initialization function.
     *
     * Internal callback to prepare the object for usage.
     */
    virtual void init() = 0;

    /**
     * @brief Deinitialization function.
     *
     * Internal callback to prepare the object for destruction.
     */
    virtual void deinit() = 0;

    /**
     * @brief Callback for the method to offer the service.
     *
     * This callback gets called by the skeleton to prepare the method for
     * offering the associated service and verify a sane state of the method.
     */
    virtual ara::core::Result<void> Offer() = 0;

    /**
     * \brief Callback for the method to stop offering the service.
     *
     * This callback gets called by the skeleton to stop the method offering.
     */
    virtual void StopOffer() = 0;

    /**
     * @brief Register a function, which processes the method calls.
     */
    virtual void RegisterProcessingFunction(Method&& method) = 0;
};

/** @brief Default destructor. */
template<typename MethodOutput_T, typename... TArgs>
inline ISkeletonMethod<MethodOutput_T, TArgs...>::~ISkeletonMethod() = default;

} // namespace com
} // namespace ara

#endif
