//! @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_DTCINFORMATIONIMPL_H_INCLUDED
#define LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_DTCINFORMATIONIMPL_H_INCLUDED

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
    * @details Find DTCInformation service with service identifier retrieved from Ecu configration with process identifier and InstanceSpecifier
    */
   DTCInformationImpl( const ara::core::InstanceSpecifier& f_specifier );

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
    * @param[in] f_dtc DTC indentifier for which the status should be retrieved
    * @return ara::core::Result<UdsDtcStatusByteType> The current UDS DTC status byte of the given DTC identifier
    * @retval DiagErrc::kNoSuchDtc Given DTC identifier not available
    * @retval DiagErrc::kBusy GetCurrentStatus method timeouted
    * @retval DiagErrc::kGenericError Status not retrieved due to other reason than above
    * @details Invokes GetCurrentStatus method to retrieve the current UDS DTC status byte of the given DTC identifier from DM
    */
   ara::core::Result<UdsDtcStatusByteType> implGetCurrentStatus( std::uint32_t f_dtc );

   /**
    * @brief Implementation of DTCInformation::SetDTCStatusChangedNotifier
    * @param[in] f_notifier The function to be called if a DTC status has changed
    * @return ara::core::Result<void>
    * @retval DiagErrc::kGenericError Notifier not registered due to other reason than above
    * @details Register a notifier function called from DtcStatusChangedNotifierCallback which registered as
    *          event receive handler of DTCStatusChanged event
    */
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   ara::core::Result<void> implSetDTCStatusChangedNotifier( notifierFuncType f_notifier );

private:

   /**
    * @brief Get DTCInformationPtr from Flatbuffer
    * @param[out] f_instanceSpecifier InstanceSpecifier of DTCInformation
    * @return std::shared_ptr<const LIBARADIAGFlatBuffer::DTCInformation>
    * @retval shared_ptr to FlatBuffer configuration of DTCInformation
    * @details Get DTCInformationPtr from Flatbuffer configuration and generate InstanceSpecifier
    */
   static std::shared_ptr<const LIBARADIAGFlatBuffer::DtcInformation> getDTCInformationPtrFromFlatbuffer( const ara::core::InstanceSpecifier& f_instanceSpecifier );

   /**
    * @brief Initializes the DTCInformation proxy handle
    * @details Get the DTC Information proxy handle for given instance specifier
    */
   static DTCInformationProxy::HandleType getDTCInformationProxyHandle( const ara::core::InstanceSpecifier& f_aradiag_specifier );

   void subscribeAtProxyForDtcStatusChanges();

   DTCInformationImpl() = delete;

   DTCInformationImpl( const DTCInformationImpl& ) = delete;            // non construction-copyable

   DTCInformationImpl( DTCInformationImpl&& ) = delete;                 // non copyable

   DTCInformationImpl& operator=( const DTCInformationImpl& ) = delete; // non copyable
   DTCInformationImpl& operator=( DTCInformationImpl&& )      = delete; // non copyable

   /**
    * @brief Callback function for ara::com Event
    */
   void DtcStatusChangedNotifierCallback( void );

   std::atomic<bool>                                           m_isClearInProgress { false };
   std::shared_ptr<const LIBARADIAGFlatBuffer::DtcInformation> m_dtcInformationCfg_sp { nullptr };
   DTCInformationProxy                                         m_proxy;
   notifierFuncType                                            m_notifier { nullptr };
};

} // namespace internal

} // namespace diag

} // namespace ara

#endif // LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_DTCINFORMATIONIMPL_H_INCLUDED
