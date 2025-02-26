//! @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "DTCInformationImpl.h"
#include <ara/diag/diag_error_domain.h>
#include <bosch/vrte/dia/rb_diag_common/Logger.h>
#include <bosch/vrte/dia/rb_diag_common/ara_com/CAraComProxyFactory.h>
#include <bosch/vrte/dia/code_annotation.h> // for CTC annotation

namespace ara {

namespace diag {

namespace internal {

using DTCStatusChangedType = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::dtcinformation::DTCStatusChangedType;
using Common               = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::dtcinformation::Common;

DTCInformationImpl::DTCInformationImpl( const ara::core::InstanceSpecifier& f_specifier )
   : m_dtcInformationCfg_sp{ getDTCInformationPtrFromFlatbuffer( f_specifier ) },
     m_proxy{ getDTCInformationProxyHandle( f_specifier ) }
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__ << ": specifier = " << f_specifier.ToString();
}

DTCInformationImpl::~DTCInformationImpl() = default;

std::shared_ptr<const LIBARADIAGFlatBuffer::DtcInformation> DTCInformationImpl::getDTCInformationPtrFromFlatbuffer( const ara::core::InstanceSpecifier& f_instanceSpecifier )
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;

   std::shared_ptr<LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg const> flatBuffer_sp { bosch::vrte::dia::rb_diag_common::FlatCfgFactory::getFlatCfg() };

   if( ( nullptr == flatBuffer_sp ) || ( nullptr == flatBuffer_sp->dtcInformations() ) )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogFatal() << __func__ << ": configuration error!";

      WRITE_COVERAGE_DATA()
      ara::core::Abort( "Configuration error!" );
   }

   for( const auto& dtcInformation : *flatBuffer_sp->dtcInformations() )
   {
      if( ( nullptr != dtcInformation->dtcInformationInstanceSpecifier() ) &&
          ( ara::core::StringView( dtcInformation->dtcInformationInstanceSpecifier()->str() ) == f_instanceSpecifier.ToString() ) )
      {
         // use aliasing ctor so that ref count is shared
         return std::shared_ptr<const LIBARADIAGFlatBuffer::DtcInformation>( flatBuffer_sp, dtcInformation );
      }
   }

   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogFatal() << __func__ << ": Could not find the required configuration for " << f_instanceSpecifier.ToString();
   WRITE_COVERAGE_DATA()
   ara::core::Abort( "Could not find the required configuration" );
}

DTCInformationProxy::HandleType DTCInformationImpl::getDTCInformationProxyHandle( const ara::core::InstanceSpecifier& f_instanceSpecifier )
{
   auto araComSpecifier { ara::core::InstanceSpecifier( ara::core::String( f_instanceSpecifier.ToString() ) + "__rCRbDiagDTCInformation" ) };

   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__ << ": aracom_specifier= " << araComSpecifier.ToString().data();

   return bosch::vrte::dia::rb_diag_common::ara_com::CAraComProxyFactory::getSingleProxyHandle( araComSpecifier );
}

/// @brief Function may be called twice, resulting in duplicate Subscribe(). Second call ignored per ARA COM SWS_CM_00141.
void DTCInformationImpl::subscribeAtProxyForDtcStatusChanges()
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;

   if( m_notifier )
   {
      auto result { m_proxy.m_dtcStatusChanged.SetReceiveHandler( [this]()
                  {
                     DtcStatusChangedNotifierCallback();
                  } ) };

      if( !result.HasValue() )
      {
         bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "DTCInformationImpl::subscribeAtProxyForDtcStatusChanges: SetReceiveHandler failed!";

         return;
      }

      constexpr size_t DTC_INFORMATION_MAX_SAMPLE_COUNT { 3UL };

      result = m_proxy.m_dtcStatusChanged.Subscribe( DTC_INFORMATION_MAX_SAMPLE_COUNT );

      if( !result.HasValue() )
      {
         bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "DTCInformationImpl::subscribeAtProxyForDtcStatusChanges: Subscribe failed!";

         return;
      }
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << "Subscribed to service";
   }
}

ara::core::Result<void> DTCInformationImpl::implClear( std::uint32_t f_dtcGroup )
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;

   if( m_isClearInProgress.load() )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": another clear already in progress";

      return ara::core::Result<void>::FromError( DiagErrc::kBusy );
   }

   m_isClearInProgress.store( true );

   // Temporary timeout until AUTOSAR solution is provided.
   constexpr std::chrono::seconds DTC_INFORMATION_CLEAR_FUTURE_TIMEOUT { std::chrono::seconds( 60 ) };

   auto futureClear { m_proxy.Clear( f_dtcGroup ) };

   auto status { futureClear.wait_for( DTC_INFORMATION_CLEAR_FUTURE_TIMEOUT ) };

   m_isClearInProgress.store( false );

   if( status != ara::core::future_status::kReady )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": future.wait_for " << DTC_INFORMATION_CLEAR_FUTURE_TIMEOUT.count() << "[s] timeout";

      return ara::core::Result<void>::FromError( DiagErrc::kBusy );
   }

   auto result { futureClear.GetResult() };

   if( !result.HasValue() )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": result error";

      return ara::core::Result<void>::FromError( DiagErrc::kFailed );
   }

   auto clearOutput { ara::core::Result<void>::FromError( DiagErrc::kFailed ) };

   switch( result.Value().f_applicationErrorSet )
   {
      case Common::kNoError:
      {
         bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": Successfully clear DTCGroup";
         clearOutput = ara::core::Result<void>();
      } break;

      case Common::kBusy:
      {
         bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": result kBusy";
         clearOutput = ara::core::Result<void>::FromError( DiagErrc::kBusy );
      } break;

      case Common::kMemoryError:
      {
         bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": result kMemoryError";
         clearOutput = ara::core::Result<void>::FromError( DiagErrc::kMemoryError );
      } break;

      case Common::kWrongDtc:
      {
         bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": result kWrongDtc";
         clearOutput = ara::core::Result<void>::FromError( DiagErrc::kWrongDtc );
      } break;

      default:
      {
         bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << " Unsuccessfully clear DTCGroup";
      } break;
   }

   return clearOutput;
}

ara::core::Result<UdsDtcStatusByteType> DTCInformationImpl::implGetCurrentStatus( std::uint32_t f_dtc )
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;

   constexpr std::chrono::milliseconds DTC_INFORMATION_FUTURE_TIMEOUT { std::chrono::milliseconds( 500 ) };

   auto future { m_proxy.GetCurrentStatus( f_dtc ) };

   auto status { future.wait_for( DTC_INFORMATION_FUTURE_TIMEOUT ) };

   if( status != ara::core::future_status::kReady )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": future.wait_for" << DTC_INFORMATION_FUTURE_TIMEOUT.count() << "[ms] timeout";

      return ara::core::Result<UdsDtcStatusByteType>::FromError( DiagErrc::kBusy );
   }

   auto result { future.GetResult() };

   if( !result.HasValue() )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": result error";

      return ara::core::Result<UdsDtcStatusByteType>::FromError( DiagErrc::kGenericError );
   }

   if( result.Value().f_applicationErrorSet == Common::kNoError )
   {
      return ara::core::Result<UdsDtcStatusByteType>::FromValue( result.Value().f_udsDTCStatusByte );
   }

   if( result.Value().f_applicationErrorSet == Common::kNoSuchDTC )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": result NoSuchDTC";

      return ara::core::Result<UdsDtcStatusByteType>::FromError( DiagErrc::kNoSuchDTC );
   }

   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << " failed to GetCurrentStatus.";

   return ara::core::Result<UdsDtcStatusByteType>::FromError( DiagErrc::kGenericError );
}

// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
ara::core::Result<void> DTCInformationImpl::implSetDTCStatusChangedNotifier( DTCInformationImpl::notifierFuncType f_notifier )
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;

   this->m_notifier = f_notifier;

   if( !f_notifier )
   {
      m_proxy.m_dtcStatusChanged.Unsubscribe();

      return ara::core::Result<void>::FromValue();
   }

   subscribeAtProxyForDtcStatusChanges();

   return ara::core::Result<void>::FromValue();
}

void DTCInformationImpl::DtcStatusChangedNotifierCallback( void )
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;

   // RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   auto result { m_proxy.m_dtcStatusChanged.GetNewSamples( [this]( ara::com::SamplePtr<DTCStatusChangedType> samplePtr )
               {
                  if( !samplePtr )
                  {
                     bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": invalid SamplePtr";

                     return;
                  }
                  auto tempNotifier { m_notifier };

                  if( !tempNotifier )
                  {
                     bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": invalid notifier";

                     return;
                  }
                  auto dtcStatusChanged { *samplePtr };
                  tempNotifier( dtcStatusChanged.m_dtc, UdsDtcStatusByteType( dtcStatusChanged.m_udsDTCStatusByteOld ),
                                UdsDtcStatusByteType( dtcStatusChanged.m_udsDTCStatusByteNew ) );
               } ) };

   if( !result.HasValue() )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": GetNewSample fail";
   }
}

} // namespace internal

} // namespace diag

} // namespace ara
