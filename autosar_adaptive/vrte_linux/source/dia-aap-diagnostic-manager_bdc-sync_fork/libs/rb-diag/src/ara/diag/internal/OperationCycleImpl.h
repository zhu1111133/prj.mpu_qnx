/*!
 * \file
 *
 * \brief      OperationCycle Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    rb-diag
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */

#ifndef ARA_DIAG_INTERNAL_OPERATION_CYCLE_IMPL_H_INCLUDED
#define ARA_DIAG_INTERNAL_OPERATION_CYCLE_IMPL_H_INCLUDED

#include <ara/core/instance_specifier.h>
#include <ara/core/result.h>
#include <bosch/vrte/dia/rb_diag_common/FlatCfgFactory.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/operationcycle/crbdiagoperationcycle_proxy.h>

#include <chrono>
#include <cstdint>
#include <memory>

namespace ara {

namespace diag {

namespace internal {

using InstanceSpecifier          = ara::core::InstanceSpecifier;
using OperationCycleProxy        = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::operationcycle::proxy::CRbDiagOperationCycleProxy;
using OperationCycleStateKeyType = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::operationcycle::OperationCycleStateKeyType;

/**
 * @brief Represents the state information of operation cycles.
 * @details Enum to define the state of the operation cycle.
 */
enum class OperationCycleType: uint8_t
{
   kOperationCycleStart = 0x00,        ///< Start/restart the operation cycle.
   kOperationCycleEnd   = 0x01,        ///< End the operation cycle
};

/**
 *  @brief OperationCycle implementation class
 *  @details Implements functionality for handling OperationCycle by using OperationCycle service interface
 */
class OperationCycleImpl final
{
public:

   /**
    *  @brief Constructor of OperationCycle implementation class
    *
    *  @param[in] f_specifier InstanceSpecifier to an PortPrototype of an DiagnosticOperationCycleInterface
    *  @param[in] f_flatBufferPtr pointer for Ecu configration
    *  @details Detects the OperationCycle service corresponding to the InstanceSpecifier in the ECU configuration and establish a connection with the service.
    */
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   explicit OperationCycleImpl( const InstanceSpecifier& f_specifier, std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> f_flatBufferPtr );

   /**
    *  @brief Destructor of OperationCycle implementation class
    */
   ~OperationCycleImpl();

   /**
    *  @brief Implementation of OperationCycle::SetNotifier
    *  @return ara::core::Result<void>
    *  @retval DiagErrc::kInvalidArgument The given notifier function is invalid
    *  @retval DiagErrc::kGenericError Notifier not registered due to other reason than above
    *  @details Register a notifier function called from OperationCycleStatusNotifierCallback which registered as
    *           receive handler of Status field
    */
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   ara::core::Result<void> SetNotifier( std::function<void()> notifier );

   /**
    *  @brief Implementation of OperationCycle::SetOperationCycle
    *  @param[in] operation_cycle current OperationCycle
    *  @return ara::core::Result<void>
    *  @retval DiagErrc::kBusy Getting State field timeouted
    *  @retval DiagErrc::kInvalidArgument The given Operationcycle has invalid value
    *  @retval DiagErrc::kGenericError OperationCycle not retrieved due to other reason than above
    */
   ara::core::Result<void> SetOperationCycle( OperationCycleType operation_cycle ) const;

private:
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   static std::shared_ptr<const LIBARADIAGFlatBuffer::DiagnosticOperationCycle> getOperationCyclePtrFromFlatbuffer( std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> f_flatBufferPtr, const ara::core::InstanceSpecifier& f_instanceSpecifier );

   /**
    *  @brief Handler of Future Ready
    *  @param[in] f_opCycleHandleFuture Future for OperationCycleProxy::HandleType
    *  @details This method is handler that registered to the Future of the return value of CAraComProxyFactory::getProxyHandleAsync().
    *           Called when the Future that HandleType for OperationCyle service instance is ready.
    */
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   void onOperationCycleHandleFutureReady( ara::core::Future<OperationCycleProxy::HandleType> f_opCycleHandleFuture );

   /**
    * @brief Initializes the operation cycle proxy
    */
   void initOperationCycleProxy();

   void subscribeAtProxyForOperationCycleChanges() const;

   /**
    * @brief Callback function for ara::com Event
    */
   void OperationCycleStatusNotifierCallback() const;

   OperationCycleImpl() = delete;

   OperationCycleImpl( const OperationCycleImpl& ) = delete;             // non construction-copyable

   OperationCycleImpl& operator=( const OperationCycleImpl& ) = delete;  // non copyable

   OperationCycleImpl( OperationCycleImpl&& ) = delete;

   OperationCycleImpl& operator=( const OperationCycleImpl&& ) = delete;

   std::function<void()>                                                 m_notifier { nullptr };
   std::unique_ptr<OperationCycleProxy>                                  m_proxy { nullptr };
   std::shared_ptr<const LIBARADIAGFlatBuffer::DiagnosticOperationCycle> m_operationCyclePtr;
};

} // namespace internal

} // namespace diag

} // namespace ara
#endif // ARA_DIAG_INTERNAL_OPERATION_CYCLE_IMPL_H_INCLUDED
