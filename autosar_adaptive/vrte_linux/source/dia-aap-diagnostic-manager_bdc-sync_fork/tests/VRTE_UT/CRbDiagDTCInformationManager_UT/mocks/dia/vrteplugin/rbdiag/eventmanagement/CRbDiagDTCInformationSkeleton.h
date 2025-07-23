/*!
 * \file
 *
 * \brief CRbDiagOperationCycleSkeleton class header
 *
 * \copyright (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_VRTEPLUGIN_RBDIAG_EVENTMANAGEMENT_CRBDIAGDTCINFORMATIONSKELETON_H_
#define DIA_VRTEPLUGIN_RBDIAG_EVENTMANAGEMENT_CRBDIAGDTCINFORMATIONSKELETON_H_

#include <map>
#include <vector>
#include <dia_core.h>
#include <dia_Lock.h>
#include <dia_IDemListener.h>
#include <dia_DemEventRecord.h>
#include <ara/core/future.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/dtcinformation/crbdiagdtcinformation_skeleton.h>

#include <gmock/gmock.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace eventmanagement {

using CRbDiagDTCInformationSkeletonBase = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::dtcinformation::skeleton::CRbDiagDTCInformationSkeleton;
using OutputGetCurrentStatus            = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::dtcinformation::OutputGetCurrentStatus;
using DTCType                           = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::dtcinformation::DTCType;

//! CRbDiagDTCInformationSkeleton encapsulates one DTCInformation skeleton handle from the ara::com CRbDiagDTCInformation service.
class CRbDiagDTCInformationSkeleton
{
public:
   //! ctor
   CRbDiagDTCInformationSkeleton( std::string f_instanceId, uint16_t f_memID, std::vector<uint32_t> f_DTCs )
      : m_instanceId{ f_instanceId },
        m_memID{ f_memID },
        m_syncObj( std::string( f_instanceId + "_LK" ).c_str() )
   {
      (void) f_DTCs;
   }

   //! dtor
   virtual ~CRbDiagDTCInformationSkeleton()
   {
   }

   MOCK_METHOD0( updateDTCStatus, void() );
   MOCK_METHOD0( getInstanceId, std::string() );
   MOCK_METHOD0( OfferService, void() );
   MOCK_METHOD0( StopOfferService, void() );
   MOCK_METHOD1( GetCurrentStatus, ara::core::Future<OutputGetCurrentStatus>( const DTCType f_type ) );
   MOCK_METHOD1( onDTCStatusChanged, void ( std::vector<std::shared_ptr<dem::EventRecord>> const& f_changedRecords ) );

   void vOnGetStatusByDTCResult( uint16_t const /*f_memID*/, uint32_t const /*f_DTC*/, uint8_t const& /*f_Status*/ )
   {
   }

private:
   std::string                 m_instanceId;
   uint16_t                    m_memID;
   std::map<uint32_t, uint8_t> m_DTCs;

   uint32_t      m_queryDTC;
   ukernel::Lock m_syncObj;
};

} // namespace eventmanagement

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // include protection
