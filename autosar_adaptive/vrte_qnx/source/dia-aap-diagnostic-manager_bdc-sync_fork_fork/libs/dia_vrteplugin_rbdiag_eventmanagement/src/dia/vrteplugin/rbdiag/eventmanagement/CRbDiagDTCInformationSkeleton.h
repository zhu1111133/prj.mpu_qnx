//! @copyright 2021-2023 Robert Bosch GmbH. All rights reserved.

#ifndef DIA_VRTEPLUGIN_RBDIAG_EVENTMANAGEMENT_CRBDIAGDTCINFORMATIONSKELETON_H_
#define DIA_VRTEPLUGIN_RBDIAG_EVENTMANAGEMENT_CRBDIAGDTCINFORMATIONSKELETON_H_

#include <map>
#include <vector>
#include <dia_core.h>
#include <dia_Lock.h>
#include <ara/core/promise.h>
#include <ara/core/future.h>
#include <dia_IDemListener.h>
#include <dia_DemEventRecord.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/dtcinformation/impl_type_common.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/dtcinformation/crbdiagdtcinformation_skeleton.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace eventmanagement {

using CRbDiagDTCInformationSkeletonBase = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::dtcinformation::skeleton::CRbDiagDTCInformationSkeleton;
using OutputGetCurrentStatus            = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::dtcinformation::OutputGetCurrentStatus;
using OutputClear                       = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::dtcinformation::OutputClear;
using DTCType                           = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::dtcinformation::DTCType;
using DTCGroupType                      = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::dtcinformation::DTCGroupType;

//! CRbDiagDTCInformationSkeleton encapsulates one DTCInformation skeleton handle from the ara::com CRbDiagDTCInformation service.
// RULECHECKER_comment(1, 1, check_multiple_non_interface_bases, "false positive, analyzed with PWI #35001", false);
class CRbDiagDTCInformationSkeleton
   : public CRbDiagDTCInformationSkeletonBase,
     private IDemListenerImpl
{
public:
   //! \brief Constructor of CRbDiagDTCInformationSkeleton
   //!
   //! \details Construct a CRbDiagDTCInformationSkeleton class using Memory ID, Memory Name and DTCs
   //!
   //! \param[in] f_instanceId - ID(name) of instance
   //! \param[in] f_memID      - ID of memory
   //! \param[in] f_DTCs       - list of DTC
   CRbDiagDTCInformationSkeleton( std::string f_instanceId, uint16_t f_memID, std::vector<uint32_t> f_DTCs );

   //! \brief Destructor of CRbDiagDTCInformationSkeleton
   //!
   //! \details Destruct a CRbDiagDTCInformationSkeleton class.
   ~CRbDiagDTCInformationSkeleton() override;

   //! \brief GetCurrentStatus
   //!
   //! \details Entry function of CRbDiagDTCInformationSkeleton.
   //! Query DTC status about specified DTC.
   //!
   //! \param[in] f_type - DTC
   //!
   //! \return Result of GetCurrentStatus DTCStatus or error information
   // RULECHECKER_comment(1, 1, check_parameter_name_match, "PWI #37408 because of COM-API", true);
   ara::core::Future<OutputGetCurrentStatus> GetCurrentStatus( const DTCType f_type ) override;

   //! \brief Clear
   //!
   //! \details Entry function of CRbDiagDTCInformationSkeleton.
   //! This function is used for clearing a DTC or a group of DTCs.
   //!
   //! \param[in] f_DTCGroup - DTC group to be cleared.
   //!
   //! \return void or error information
   // RULECHECKER_comment(1, 1, check_parameter_name_match, "PWI #37408 because of COM-API", true);
   ara::core::Future<OutputClear> Clear( const DTCGroupType f_DTCGroup ) override;

   //! \brief onDTCStatusChanged
   //!
   //! \details interface function of CRbDiagDTCInformationSkeleton.
   //! Notifiy DTC and DTC status to proxy using m_dtcStatusChanged.Send().
   //!
   //! \param[in] f_changedRecords - List of updated DTC (included DTCstaus)
   void onDTCStatusChanged( std::vector<std::shared_ptr<dem::EventRecord>> const& f_changedRecords );

   //! \brief updateDTCStatus
   //!
   //! \details query DTC status using DEM core module and store it as current DTC status.
   void updateDTCStatus();

   //! \brief getInstanceId
   //!
   //! \details query instanceId
   //!
   //! \return InstanceId
   std::string getInstanceId() const;

   // delete copy/assignment constructors/operators
   CRbDiagDTCInformationSkeleton() = delete;

   CRbDiagDTCInformationSkeleton( const CRbDiagDTCInformationSkeleton& ) = delete;

   CRbDiagDTCInformationSkeleton( CRbDiagDTCInformationSkeleton&& ) = delete;

   CRbDiagDTCInformationSkeleton& operator=( const CRbDiagDTCInformationSkeleton& ) = delete;
   CRbDiagDTCInformationSkeleton& operator=( CRbDiagDTCInformationSkeleton&& )      = delete;

private:
   std::string                 m_instanceId;
   uint16_t                    m_memID;
   std::map<uint32_t, uint8_t> m_DTCs {};

   // for GetCurrentStaus function process
   uint32_t                                                  m_queryDTC { 0U };
   ukernel::Lock                                             m_syncObj;
   std::weak_ptr<ara::core::Promise<OutputGetCurrentStatus>> m_promisePtr {};
   std::unique_ptr<ara::core::Promise<OutputClear>>          m_promiseClear_up { nullptr };

   //! \brief getCurrentStatus
   //!
   //! \details Subroutine of GetCurrentStatus.
   //! This function is used from GetCurrentStatus and updateDTCStatus.
   //! Query DTC status using DEM core module.
   //!
   //! \param[in] f_DTC - DTC
   //!
   //! \return Result of GetCurrentStatus DTCStatus or error information
   ara::core::Future<OutputGetCurrentStatus> getCurrentStatus( const uint32_t f_DTC );

   //! \brief Clear
   //!
   //! \details Subroutine of Clear.
   //! This function is used for clearing a DTC or a group of DTCs.
   //!
   //! \param[in] f_DTCGroup - DTC group to be cleared.
   //!
   //! \return void or error information
   ara::core::Future<OutputClear> clear( const uint32_t f_DTCGroup );


   //! \brief vOnClearResult
   //!
   //! \details Subroutine of Clear.
   //! This function call from CRbDiagDTCInformationManager
   void vOnClearResult() override;

   //! \brief vOnClearError
   //!
   //! \details Subroutine of Clear.
   //! This function call from CRbDiagDTCInformationManager
   //!
   //! \param[in] f_errCode - DTC u32Error.
   // RULECHECKER_comment(1, 1, check_parameter_name_match, "see PWI #27098", false);
   void vOnClearError( tDiaResult f_errCode ) override;

   //! \brief getCurrentStatus
   //!
   //! \details Subroutine of GetCurrentStatus.
   //! This function call from CRbDiagDTCInformationManager
   //!
   //! \param[in] f_memID  - EventMemory ID
   //! \param[in] f_DTC    - DTC
   //! \param[in] f_Status - DTC Status
   // RULECHECKER_comment(1, 1, check_parameter_name_match, "see PWI #27098", false);
   void vOnGetStatusByDTCResult( uint16_t const f_memID, uint32_t const f_DTC, uint8_t const& f_Status ) override;
};

} // namespace eventmanagement

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif
