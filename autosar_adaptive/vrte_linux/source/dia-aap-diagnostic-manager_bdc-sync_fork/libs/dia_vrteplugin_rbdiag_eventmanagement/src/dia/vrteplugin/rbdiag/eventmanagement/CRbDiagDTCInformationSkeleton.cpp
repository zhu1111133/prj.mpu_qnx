//! @copyright 2021-2023 Robert Bosch GmbH. All rights reserved.

#include <ara/core/promise.h>
#include <ara/core/string.h>
#include <dia_LockScope.h>
#include <dia_InterfaceManager.h>
#include <bosch/vrte/dia/rb_diag_common/StringHasher.h>
#include <dia/vrteplugin/rbdiag/eventmanagement/CRbDiagDTCInformationSkeleton.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace eventmanagement {

using bosch::vrte::dia::rb_diag_eventmanagement::ara_com::dtcinformation::Common;
using bosch::vrte::dia::rb_diag_common::StringHasher;

CRbDiagDTCInformationSkeleton::CRbDiagDTCInformationSkeleton( std::string f_instanceId, uint16_t f_memID, std::vector<uint32_t> f_DTCs )
   : ukernel::Object(),
     ukernel::Listener(),
     CRbDiagDTCInformationSkeletonBase( ara::com::InstanceIdentifier( StringHasher::hash( ara::core::String( f_instanceId ) ) ) ),
     IDemListenerImpl(),
     m_instanceId{ f_instanceId },
     m_memID{ f_memID },
     m_syncObj( std::string( f_instanceId + "_LK" ).c_str() )
{
   DIA_TR_SCOPE();

   // set initial dtc status
   for( const auto& dtc : f_DTCs )
   {
      // set 0x50U as DTC status initialvalue
      (void) m_DTCs.insert( std::pair<uint32_t, uint8_t>( dtc, 0x50U ) );
   }
}

CRbDiagDTCInformationSkeleton::~CRbDiagDTCInformationSkeleton()
{
   DIA_TR_SCOPE();

   m_DTCs.clear();
}

void CRbDiagDTCInformationSkeleton::updateDTCStatus()
{
   for( auto& item : m_DTCs )
   {
      auto future       = getCurrentStatus( item.first );
      auto statusResult = future.GetResult();

      if( ( !statusResult ) ||
          ( Common::kNoSuchDTC == statusResult.Value().f_applicationErrorSet ) )
      {
         DIA_TR_WRN( "Can not get DTC status memID=0x%x, DTC=0x%0.8x.", m_memID, item.first );
         continue;
      }

      // Update DTC status
      item.second = statusResult.Value().f_udsDTCStatusByte;
   }

   return;
}

std::string CRbDiagDTCInformationSkeleton::getInstanceId() const
{
   return m_instanceId;
}

ara::core::Future<OutputClear> CRbDiagDTCInformationSkeleton::Clear( const DTCGroupType f_DTCGroup )
{
   DIA_TR_SCOPE();

   return clear( f_DTCGroup );
}

ara::core::Future<OutputClear> CRbDiagDTCInformationSkeleton::clear( const uint32_t f_DTCGroup )
{
   DIA_TR_SCOPE();

   ukernel::LockScope oLock( m_syncObj );

   m_promiseClear_up = std::make_unique<ara::core::Promise<OutputClear>>();

   IDem*      IDem_p { nullptr };
   tDiaResult queryResult { ukernel::queryInterface<IDem>( &IDem_p ) };

   if( ( DIA_SUCCESS != queryResult ) || ( nullptr == IDem_p ) )
   {
      OutputClear output {};

      output.f_applicationErrorSet = Common::kFailed;
      m_promiseClear_up->set_value( output );
      DIA_TR_ERR( "Failed to query IDem interface from dia::ukernel::InterfaceManager or returned nullptr!" );

      return m_promiseClear_up->get_future();
   }

   tDiaResult retCode { ukernel::setInterfaceListener<IDemListener>( this ) };

   if( DIA_SUCCESS != retCode )
   {
      OutputClear output {};

      output.f_applicationErrorSet = Common::kFailed;
      m_promiseClear_up->set_value( output );
      DIA_TR_ERR( "Unable to set Listener." );

      return m_promiseClear_up->get_future();
   }

   std::vector<uint16_t> memIDVec { m_memID };
   tDiaResult            result { IDem_p->clearDTC( memIDVec, f_DTCGroup ) };

   if( DIA_SUCCESS != result )
   {
      OutputClear output {};

      output.f_applicationErrorSet = Common::kFailed;
      m_promiseClear_up->set_value( output );
      DIA_TR_ERR( "UnSuccessful for DTCGroup : 0x%0.8x.", f_DTCGroup );
      (void) ukernel::unsetInterfaceListener<IDemListener>( this );
   }

   return m_promiseClear_up->get_future();
}

void CRbDiagDTCInformationSkeleton::vOnClearError( tDiaResult f_errCode )
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "errCode: %x", f_errCode );

   if( nullptr != m_promiseClear_up )
   {
      OutputClear output {};

      if( DIA_E_OUT_OF_RANGE == f_errCode )
      {
         output.f_applicationErrorSet = Common::kWrongDtc;
      }
      else
      {
         output.f_applicationErrorSet = Common::kMemoryError;
      }
      m_promiseClear_up->set_value( output );
   }

   (void) ukernel::unsetInterfaceListener<IDemListener>( this );
}

void CRbDiagDTCInformationSkeleton::vOnClearResult()
{
   DIA_TR_SCOPE();

   if( nullptr != m_promiseClear_up )
   {
      OutputClear output {};

      output.f_applicationErrorSet = Common::kNoError;
      m_promiseClear_up->set_value( output );
   }

   (void) ukernel::unsetInterfaceListener<IDemListener>( this );
}

ara::core::Future<OutputGetCurrentStatus> CRbDiagDTCInformationSkeleton::GetCurrentStatus( const DTCType f_type )
{
   DIA_TR_SCOPE();

   return getCurrentStatus( f_type );
}

ara::core::Future<OutputGetCurrentStatus> CRbDiagDTCInformationSkeleton::getCurrentStatus( const uint32_t f_DTC )
{
   DIA_TR_SCOPE();
   ukernel::LockScope oLock( m_syncObj );

   auto                   promise = std::make_shared<ara::core::Promise<OutputGetCurrentStatus>>();
   auto                   future  = promise->get_future();
   OutputGetCurrentStatus output {};

   m_queryDTC   = f_DTC;
   m_promisePtr = promise;

   IDem* pDem { nullptr };
   auto  queryResult = ukernel::queryInterface<IDem>( &pDem );

   if( ( DIA_SUCCESS != queryResult ) || ( nullptr == pDem ) )
   {
      output.f_applicationErrorSet = Common::kGenericError;
      promise->set_value( output );
      DIA_TR_ERR( "Failed to query IDem interface or returned nullptr from dia::ukernel::InterfaceManager!" );

      m_queryDTC = 0U;

      return future;
   }

   auto retCode = ukernel::setInterfaceListener<IDemListener>( this );

   if( DIA_SUCCESS != retCode )
   {
      output.f_applicationErrorSet = Common::kGenericError;
      promise->set_value( output );
      DIA_TR_ERR( "Unable to set Listener." );

      m_queryDTC = 0U;

      return future;
   }

   auto getResult = pDem->getStatusByDTC( m_memID, f_DTC );

   if( DIA_SUCCESS != getResult )
   {
      output.f_applicationErrorSet = Common::kNoSuchDTC;
      promise->set_value( output );
      DIA_TR_ERR( "UnSuccessful for DTC : 0x%0.8x.", f_DTC );

      (void) ukernel::unsetInterfaceListener<IDemListener>( this );
      m_queryDTC = 0U;

      return future;
   }

   auto waitStatus = future.wait_for( std::chrono::milliseconds( 500 ) );

   if( ara::core::future_status::kReady != waitStatus )
   {
      output.f_applicationErrorSet = Common::kNoSuchDTC;
      promise->set_value( output );
      DIA_TR_ERR( "result is not available DTC : 0x%0.8x.", f_DTC );
   }

   (void) ukernel::unsetInterfaceListener<IDemListener>( this );
   m_queryDTC = 0U;

   return future;
}

void CRbDiagDTCInformationSkeleton::vOnGetStatusByDTCResult( uint16_t const f_memID, uint32_t const f_DTC, uint8_t const& f_Status )
{
   DIA_TR_SCOPE();

   if( ( m_memID == f_memID ) && ( m_queryDTC == f_DTC ) )
   {
      auto promise = m_promisePtr.lock();

      if( nullptr != promise )
      {
         OutputGetCurrentStatus output {};

         output.f_udsDTCStatusByte = f_Status;
         promise->set_value( output );
      }
   }

   return;
}

void CRbDiagDTCInformationSkeleton::onDTCStatusChanged( std::vector<std::shared_ptr<dem::EventRecord>> const& f_changedRecords )
{
   DIA_TR_SCOPE();

   // loop foreach f_changedRecores
   for( auto recIter = f_changedRecords.begin(); recIter != f_changedRecords.end(); ++recIter )
   {
      auto const    pEventRecord = *recIter;
      DTCType const recordDTC { pEventRecord->getDTC() };
      uint8_t const currentStatus { pEventRecord->getStatus().getStatus() };

      // Query previouse DTC
      auto iter = m_DTCs.find( recordDTC );

      if( iter == m_DTCs.end() )
      {
         DIA_TR_WRN( "No DTC information managed: memID=%d, DTC=0x%x, Status=0x%x", m_memID, recordDTC, currentStatus );
         continue;
      }

      auto topicAllocateResult = this->m_dtcStatusChanged.Allocate();

      if( false == topicAllocateResult.HasValue() )
      {
         DIA_TR_ERR( "Cannot allocate result for DTCStatusChanged! " );
         continue;
      }

      auto const previousStatus = iter->second;
      auto       topic          = std::move( topicAllocateResult ).Value();

      topic->m_dtc                 = recordDTC;
      topic->m_udsDTCStatusByteOld = previousStatus;
      topic->m_udsDTCStatusByteNew = currentStatus;

      // Update stored DTC status
      iter->second = currentStatus;

      // Send data
      DIA_TR_INF( "DTCStatusChanged Send : memID is %x : DTC is 0x%0.8x : Old Status is %x : New Status is %x", m_memID, recordDTC, previousStatus, currentStatus );

      (void) this->m_dtcStatusChanged.Send( std::move( topic ) );
   }
}

} // namespace eventmanagement

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
