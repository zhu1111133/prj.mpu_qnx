//=================================================================================
// C O P Y R I G H T
//---------------------------------------------------------------------------------
/// \copyright (c) 2017-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=================================================================================

#ifndef ARA_PHM_RECOVERY_ACTION_H_
#define ARA_PHM_RECOVERY_ACTION_H_

#include <ara/core/instance_specifier.h>
#include <ara/core/pmr/safe_memory_resource.h>
#include <ara/exec/execution_error_event.h>

#include <cstdint>
#include <iostream>
#include <memory>

#include "ara/core/future.h"
#include "ara/core/promise.h"
#include "ara/phm/supervised_entity.h"

namespace ara
{
namespace phm
{

/// @brief Forward declaration of implementation class of RecoveryAction
class RecoveryActionImpl;

/// @brief Enumeration of type of supervision. Scoped Enumeration of uint32_t
/// @par **Uptrace** [SWS_PHM_01138]
enum class TypeOfSupervision : std::uint32_t
{
    /// @brief Supervision is of type AliveSupervision
    AliveSupervision = 0,
    /// @brief Supervision is of type DeadlineSupervision
    DeadlineSupervision = 1,
    /// @brief Supervision is of type LogicalSupervision
    LogicalSupervision = 2
};

/// @brief Polymorphic memory resource promise type
/// @tparam T Type which is stored in promise
template <typename T>
using PmrPromise = ara::core::Promise<T, ara::core::ErrorCode>;

/// @brief Polymorphic memory resource future type
/// @tparam T Type which is stored in future
template <typename T>
using PmrFuture = ara::core::Future<T, ara::core::ErrorCode>;

/// @brief RecoveryAction abstract class
/// @note For each RecoveryAction instance a receiver thread will be created on default (by COM).
/// It is recommended to use RecoveryHandlerAsync method to unblock the thread as quickly as possible.
/// @par **Uptrace** [SWS_PHM_01140]
class RecoveryAction
{
public:
    /// @brief Default memory resource size in bytes for internal memory resource
    /// @details Default memory resource size in bytes when calling \ref RecoveryAction constructor without providing an
    /// allocator or a memory resource size. This is enough for ca. 30 instances of \ref PmrPromise resp. \ref PmrFuture
    /// at the same time
    static constexpr std::size_t kDefaultMemoryResourceSize{32768UL};

    /// @brief Creation of an RecoveryAction
    /// @details Uses internal memory pool of size \ref kDefaultMemoryResourceSize for construction of \ref PmrPromise
    /// resp. \ref PmrFuture object
    /// @par **Uptrace** [SWS_PHM_01141]
    /// @param [in] instance  Instance specifier to the PPortPrototype of a Phm RecoveryActionInterface
    /// @throws std::bad_alloc in case of insufficient memory for allocations which don't use the internal memory pool
    /// @throws ara::com::ComErrorDomain::Exception in case of communication setup error
    /// @warning For a given instance specifier to Phm RecoveryActionInterface, only one instance of
    /// the RecoveryAction class shall be available at a given point of time, otherwise,
    /// it might lead to undefined behavior!
    explicit RecoveryAction(const ara::core::InstanceSpecifier& instance) noexcept(false);

    /// @brief Creation of an RecoveryAction
    /// @details Uses internal memory pool of size \ref memory_resource_size for construction of \ref PmrPromise resp.
    /// \ref PmrFuture object
    /// @par **Uptrace** [SWS_SAF_PHM_RECOVERY_ACTION_MEMORY_RESOURCE_CONSTRUCTOR_00042]
    /// @param [in] instance  Instance specifier to the PPortPrototype of a Phm RecoveryActionInterface
    /// @param [in] memory_resource_size  Size of the memory resource buffer in bytes which is used for allocation of
    /// \ref PmrPromise resp. \ref PmrFuture object
    /// @throws std::bad_alloc in case of insufficient memory for allocations which don't use the internal memory pool
    /// @throws ara::com::ComErrorDomain::Exception in case of communication setup error
    /// @warning For a given instance specifier to Phm RecoveryActionInterface, only one instance of
    /// the RecoveryAction class shall be available at a given point of time, otherwise,
    /// it might lead to undefined behavior!
    RecoveryAction(const ara::core::InstanceSpecifier& instance, std::size_t memory_resource_size) noexcept(false);

    /// @brief Move constructor for RecoveryAction
    /// @par **Uptrace** [SWS_PHM_01149]
    /// @param [in,out] ra  The RecoveryAction object to be moved
    RecoveryAction(RecoveryAction&& ra) noexcept(true);

    /// @brief The copy constructor for RecoveryAction shall not be used
    /// @par **Uptrace** [SWS_PHM_01150]
    RecoveryAction(const RecoveryAction&) = delete;

    /// @brief Move assignment operator for RecoveryAction
    /// @par **Uptrace** [SWS_PHM_01151]
    /// @param [in,out] ra  The RecoveryAction object to be moved
    /// @return The moved RecoveryAction object
    /// @warning The move constructor shall not be called on two instances which were constructed using the same
    /// instance specifier. If called, it might lead to undefined behavior!
    RecoveryAction& operator=(RecoveryAction&& ra) noexcept(true);

    /// @brief The copy assignment operator for RecoveryAction shall not be used
    /// @par **Uptrace** [SWS_PHM_01152]
    RecoveryAction& operator=(const RecoveryAction&) = delete;

    /// @brief Destructor for RecoveryAction
    /// @par **Uptrace** [SWS_PHM_01145]
    virtual ~RecoveryAction() noexcept(true);

    /// @brief RecoveryHandler to be invoked by PHM.
    ///        The handler invocation needs to be enabled before by a call of RecoveryAction::Offer.
    /// @par **Uptrace** [SWS_PHM_01142]
    /// @param [in] executionError  Information on detected error, shall give further
    ///                             information for error recovery.
    /// @param [in] supervision     The type of local supervision which failed
    virtual void RecoveryHandler(const ara::exec::ExecutionErrorEvent& executionError,
                                 TypeOfSupervision supervision) = 0;

    /// @brief Allows execution of RecoveryHandler in an asynchronous manner (but not in default implementation, see
    /// note)
    /// @par **Uptrace** [SWS_SAF_PHM_RECOVERY_ACTION_00036]
    /// @note  Default implementation contains synchronous call to ::RecoveryHandler, to be overwritten by the user
    /// @param [in] executionError  Information on detected error, shall give further
    ///                             information for error recovery.
    /// @param [in] supervision     The type of local supervision which failed
    /// @return                     Future containing the result of the execution of the RecoveryHandler
    virtual PmrFuture<bool> RecoveryHandlerAsync(const ara::exec::ExecutionErrorEvent& executionError,
                                                 TypeOfSupervision supervision)
    {
        PmrPromise<bool> promise{std::allocator_arg, allocator};
        this->RecoveryHandler(executionError, supervision);
        promise.set_value(true);
        return promise.get_future();
    }

    /// @brief Enables potential invocations of RecoveryHandler.
    /// @par **Uptrace** [SWS_PHM_01143]
    /// @return  A Result, being either empty or containing any of the errors defined below.
    /// Errors:
    /// ara::phm::PhmErrc::kOfferFailed : Returned if service could not be offered due to failure of communication with
    ///                                   PHM daemon
    ara::core::Result<void> Offer(void) noexcept(true);

    /// @brief Disables invocations of RecoveryHandler.
    /// @par **Uptrace** [SWS_PHM_01144]
    void StopOffer(void) noexcept(true);

    /// @brief Not implemented - always returns error code kServiceNotAvailable
    /// @par **Uptrace** [SWS_PHM_01146]
    /// @return  Error code kServiceNotAvailable
    /// @warning This API is not implemented, due to conceptual flaws in the AUTOSAR design of this API.
    ara::core::Result<GlobalSupervisionStatus> GetGlobalSupervisionStatus() const noexcept(true);

protected:
    /// @brief pre-defined memory resource which is used for allocation if no allocator is provided during constructor
    /// call
    std::unique_ptr<ara::core::pmr::thread_safe_memory_resource> resourcePtr;
    /// @brief Allocator for future/promise returned by RecoveryHandlerAsync
    ara::core::pmr::polymorphic_allocator<bool> allocator;

private:
    /// @brief Init RecoveryActionImpl
    void initRecoveryAction() noexcept(false);

    /// @brief COM instance specifier string for RecoveryAction
    ara::core::String comInstanceSpecifierString;

    /// @brief A unique pointer to the implementation class
    std::unique_ptr<RecoveryActionImpl> recoveryActionImplPtr;

    /// @brief Boolean flag to indicate if the RecoveryHandler service was already offered
    bool isRecoveryHandlerServiceOffered;
};

}  // namespace phm
}  // namespace ara

#endif
