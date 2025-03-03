//! @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include <dia/vrteplugin/rbdiag/eventmanagement/CRbDiagMonitorWrapper.h>
#include <dia_InterfaceManager.h>
#include <dia_IDem.h>
#include <dia_core.h>

using ERbDiagMonitorAction = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::ERbDiagMonitorAction;

// anonymous namespace for local helper stuff
namespace {

inline dia::dem::TestReportStatus monitorActionKey2TestReportStatus( ERbDiagMonitorAction m )
{
   switch( m )
   {
      case ERbDiagMonitorAction::kPassed:
      {
         return dia::dem::TestReportStatus::PASSED;
      }

      case ERbDiagMonitorAction::kFailed:
      {
         return dia::dem::TestReportStatus::FAILED;
      }

//        case ERbDiagMonitorAction::kPrepassed:
//        {
//            return dia::dem::TestReportStatus::PREPASSED;
//        }
//        case ERbDiagMonitorAction::kPrefailed:
//        {
//            return dia::dem::TestReportStatus::PREFAILED;
//        }
      case ERbDiagMonitorAction::kResetTestFailed:
      {
         return dia::dem::TestReportStatus::RESETTESTFAIL;
      }

      default:
      {
         return dia::dem::TestReportStatus::NONE;
      }
   }
}

} // anonymous namespace

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace eventmanagement {

constexpr size_t MONITORACTION_SUBSCRIBE_BUFFER_SIZE { 3 };

CRbDiagMonitorWrapper::CRbDiagMonitorWrapper( const CRbDiagMonitorProxy::HandleType& handle, dia::dem::ITC itc )
   : m_monitorProxy( handle ),
     m_itc( itc )
{
   m_monitorProxy.m_monitorAction.SetReceiveHandler( std::bind( &CRbDiagMonitorWrapper::onMonitorAction, this ) );
   m_monitorProxy.m_monitorAction.Subscribe( MONITORACTION_SUBSCRIBE_BUFFER_SIZE );
}

CRbDiagMonitorWrapper::~CRbDiagMonitorWrapper()
{
   m_monitorProxy.m_monitorAction.Unsubscribe();
}

void CRbDiagMonitorWrapper::initMonitor( const bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::EInitMonitorReason f_reason )
{
   DIA_TR_SCOPE();
   m_monitorProxy.initMonitor( f_reason );
}

void CRbDiagMonitorWrapper::handleControlDtcStatusChanged( bool const f_dtcControlEnabled )
{
   DIA_TR_SCOPE();
   m_monitorProxy.handleControlDtcStatusChanged( f_dtcControlEnabled );
}

void CRbDiagMonitorWrapper::onMonitorAction()
{
   DIA_TR_SCOPE();
   IDem* pDem = nullptr;

   if( ukernel::queryInterface<IDem>( &pDem ) != DIA_SUCCESS )
   {
      DIA_TR_ERR( "Failed to query IDem interface from dia::ukernel::InterfaceManager!" );

      return;
   }

   m_monitorProxy.m_monitorAction.GetNewSamples( [this, pDem]( ara::com::SamplePtr<ERbDiagMonitorAction const> sample_ptr )
               {
                  auto testReportStatus = monitorActionKey2TestReportStatus( *sample_ptr );
                  auto testReport       = std::make_shared<dem::TestReport>( this->m_itc, testReportStatus );
                  pDem->reportTestResult( testReport );
               } );
}

int8_t CRbDiagMonitorWrapper::getFaultDetectionCounter()
{
   DIA_TR_SCOPE();

   constexpr std::chrono::milliseconds GET_FDC_FUTURE_TIMEOUT { std::chrono::milliseconds( 500 ) };

   auto future { m_monitorProxy.getMonitorFaultDetectionCounter() };

   auto status { future.wait_for( GET_FDC_FUTURE_TIMEOUT ) };

   if( status != ara::core::future_status::kReady )
   {
      DIA_TR_ERR( "future.wait_for %lld [ms] timeout", GET_FDC_FUTURE_TIMEOUT.count() );

      return 0;
   }

   auto result { future.GetResult() };

   if( !result.HasValue() )
   {
      DIA_TR_ERR( "Failed to retrieve FDC" );

      return 0;
   }

   return result.Value().f_fdc;
}

} // namespace eventmanagement

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
