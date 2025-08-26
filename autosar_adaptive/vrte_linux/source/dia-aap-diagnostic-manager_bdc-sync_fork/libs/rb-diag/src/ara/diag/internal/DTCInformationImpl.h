/*!
 * \file
 *
 * \brief      DTCInformationImpl Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    rb-diag
 *
 * \copyright (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */

#ifndef LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_DTCINFORMATIONIMPL_H_
#define LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_DTCINFORMATIONIMPL_H_

#include <ara/diag/dtc_information.h>

#include <ara/core/result.h>
#include <ara/core/string_view.h>

#include <atomic>
#include <memory>
#include <cstdint>
#include <chrono>

#include <bosch/vrte/dia/rb_diag_common/FlatCfgFactory.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/dtcinformation/crbdiagdtcinformation_proxy.h>

namespace ara {

namespace diag {

namespace internal {

using DTCInformationProxy  = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::dtcinformation::proxy::CRbDiagDTCInformationProxy;
using UdsDtcStatusByteType = ara::diag::DTCInformation::UdsDtcStatusByteType;
using OutputClear          = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::dtcinformation::OutputClear;

/**
 * @brief DTCInformation implementation class
 * @details Implements functionality for handling DTCInformation by using DTCInformation service interface
 */
class DTCInformationImpl
{
   // RULECHECKER_comment(1, 2, check_clean_global_namespace, "false positive, see PWI #27172", false);
   using notifierFuncType = std::function<void ( std::uint32_t dtc, UdsDtcStatusByteType udsStatusByteOld,
                                                 UdsDtcStatusByteType udsStatusByteNew )>;

public:

   /**
    * @brief Constructor of class DTCInformationImpl
    * @param[in] specifier InstanceSpecifier to an PortPrototype of an DiagnosticDTCInformationInterface
    * @param[in] f_flatBufferPtr Pointer to FlatBuffer includes DTCInformation configuration
    * @details Find DTCInformation service with service identifier retrieved from Ecu configration with process identifier and InstanceSpecifier
    */
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   DTCInformationImpl( const ara::core::InstanceSpecifier& f_specifier, std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> f_flatBufferPtr );

   /**
    * @brief Destructor of class DTCInformationImpl
    * @details default destructor
    */
   virtual ~DTCInformationImpl();

   /**
    * @brief Implementation of DTCInformation::Clear
    * @param[in] f_dtcGroup DTC group to be cleared.
    * @return ara::core::Result<void> void or errors
    * @retval DiagErrc::kWrongDtc Wrong DTC group passed.
    * @retval DiagErrc::kBusy Busy processing.
    * @retval DiagErrc::kMemoryError Memory error reported.
    * @retval DiagErrc::kFailed Clear failed.
    * @retval DiagErrc::kGenericError Status not retrieved due to other reason than above
    * @details Invokes Clear method to clear a DTC or a group of DTCs
    */
   ara::core::Result<void> implClear( std::uint32_t f_dtcGroup );

   /**
    * @brief Implementation of DTCInformation::GetCurrentStatus
    * @param[in] dtc DTC indentifier for which the status should be retrieved
    * @return ara::core::Result<UdsDtcStatusByteType> The current UDS DTC status byte of the given DTC identifier
    * @retval DiagErrc::kNoSuchDtc Given DTC identifier not available
    * @retval DiagErrc::kBusy GetCurrentStatus method timeouted
    * @retval DiagErrc::kGenericError Status not retrieved due to other reason than above
    * @details Invokes GetCurrentStatus method to retrieve the current UDS DTC status byte of the given DTC identifier from DM
    */
   ara::core::Result<UdsDtcStatusByteType> implGetCurrentStatus( std::uint32_t dtc ) const;

   /**
    * @brief Implementation of DTCInformation::SetDTCStatusChangedNotifier
    * @param[in] notifier The function to be called if a DTC status has changed
    * @return ara::core::Result<void>
    * @retval DiagErrc::kGenericError Notifier not registered due to other reason than above
    * @details Register a notifier function called from DtcStatusChangedNotifierCallback which registered as
    *          event receive handler of DTCStatusChanged event
    */
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   ara::core::Result<void> implSetDTCStatusChangedNotifier( notifierFuncType notifier );

private:

   /**
    * @brief Get DTCInformationPtr from Flatbuffer
    * @param[in] f_flatBufferPtr Pointer to FlatBuffer includes DTCInformation configuration
    * @param[out] f_instanceSpecifier InstanceSpecifier of DTCInformation
    * @return std::shared_ptr<const LIBARADIAGFlatBuffer::DTCInformation>
    * @retval shared_ptr to FlatBuffer configuration of DTCInformation
    * @details Get DTCInformationPtr from Flatbuffer configuration and generate InstanceSpecifier
    */
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   static std::shared_ptr<const LIBARADIAGFlatBuffer::DtcInformation> getDTCInformationPtrFromFlatbuffer( std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> f_flatBufferPtr, const ara::core::InstanceSpecifier& f_instanceSpecifier );

   /**
    * @brief Initializes the DTCInformation proxy
    * @details Check memoryID in m_dtcInformationPtr and execute CAraComProxyFactory::getProxyHandleAsync() with dtcInformationInstanceIdentifier
    */
   void initDTCInformationProxy( void );

   /**
    *  @brief Handler of Future Ready
    *  @param[in] f_dtcInfoHandleFuture Future for DTCInformationProxy::HandleType
    *  @details This method is handler that registered to the Future of the return value of CAraComProxyFactory::getProxyHandleAsync().
    *           Called when the Future that HandleType for DTCInformation service instance is ready.
    */
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   void onDTCInformationHandleFutureReady( ara::core::Future<DTCInformationProxy::HandleType> f_dtcInfoHandleFuture );

   void subscribeAtProxyForDtcStatusChanges() const;

   DTCInformationImpl() = delete;

   DTCInformationImpl( const DTCInformationImpl& ) = delete;            // non construction-copyable

   DTCInformationImpl( DTCInformationImpl&& ) = delete;                 // non copyable

   DTCInformationImpl& operator=( const DTCInformationImpl& ) = delete; // non copyable
   DTCInformationImpl& operator=( DTCInformationImpl&& )      = delete; // non copyable

   /**
    * @brief Callback function for ara::com Event
    */
   void DtcStatusChangedNotifierCallback( void ) const;

   std::atomic<bool>                                           m_isClearInProgress { false };
   std::unique_ptr<DTCInformationProxy>                        m_proxy { nullptr };
   notifierFuncType                                            m_notifier { nullptr };
   std::shared_ptr<const LIBARADIAGFlatBuffer::DtcInformation> m_dtcInformationPtr { nullptr };
};

} // namespace internal

} // namespace diag

} // namespace ara

#endif
