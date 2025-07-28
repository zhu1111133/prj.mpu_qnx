//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#include "ara/diag/meta_info.h"
#include <bosch/vrte/dia/code_annotation.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/impl_type_metainfotype.h>
#include <bosch/vrte/dia/rb_diag_common/Logger.h>
#include <ara/core/string.h>

namespace ara {

namespace diag {

MetaInfo::MetaInfo( const bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType& metaInfo )
   : m_metaInfo( metaInfo )
{
}

ara::core::Optional<ara::core::StringView> MetaInfo::GetTesterAddress() const noexcept
{
   // RULECHECKER_comment(1, 1, check_reinterpret_cast_extended, "reinterpret_cast is used to deserialize the char* from a byte (uint8_t) sequence, which is an allowed use case as per MISRA C++ 202x.", true);
   ara::core::StringView testerAddress { reinterpret_cast<const char*>( m_metaInfo.m_SA.data() ), m_metaInfo.m_SA.size() * sizeof( m_metaInfo.m_SA.front() ) };

   if( testerAddress == ara::core::StringView( "0000" ) )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogWarn() << __func__ << " Either internal error occurred or Source Address is not supported";

      return {};
   }

   return testerAddress;
}

ara::core::Optional<ara::core::StringView> MetaInfo::GetTargetAddress() const noexcept
{
   // RULECHECKER_comment(1, 1, check_reinterpret_cast_extended, "reinterpret_cast is used to deserialize the char* from a byte (uint8_t) sequence, which is an allowed use case as per MISRA C++ 202x.", true);
   ara::core::StringView targetAddress { reinterpret_cast<const char*>( m_metaInfo.m_TA.data() ), m_metaInfo.m_TA.size() * sizeof( m_metaInfo.m_TA.front() ) };

   if( targetAddress == ara::core::StringView( "0000" ) )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogWarn() << __func__ << " Either internal error occurred or Target Address is not supported";

      return {};
   }

   return targetAddress;
}

ara::core::Optional<ara::core::StringView> MetaInfo::GetTaType() const noexcept
{
   if( m_metaInfo.m_TAType == bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::TaType::kPhysical )
   {
      return "PHYS";
   }
   else if( m_metaInfo.m_TAType == bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::TaType::kFunctional )
   {
      return "FUNC";
   }
   else
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogWarn() << __func__ << " Either internal error occurred or TA Type is kInvalid";

      return {};
   }
}

ara::core::Optional<ara::core::StringView> MetaInfo::GetRequestHandle() const noexcept
{
   // RULECHECKER_comment(1, 1, check_reinterpret_cast_extended, "reinterpret_cast is used to deserialize the char* from a byte (uint8_t) sequence, which is an allowed use case as per MISRA C++ 202x.", true);
   ara::core::StringView requestHandle { reinterpret_cast<const char*>( m_metaInfo.m_RequestHandle.data() ) };

   if( requestHandle == ara::core::StringView( "" ) )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogWarn() << __func__ << " Either internal error occurred or Request Handle is not supported / invalid";

      return {};
   }

   return requestHandle;
}

ara::core::Optional<ara::core::StringView> MetaInfo::GetLocalIPAddress() const noexcept
{
   // RULECHECKER_comment(1, 1, check_reinterpret_cast_extended, "reinterpret_cast is used to deserialize the char* from a byte (uint8_t) sequence, which is an allowed use case as per MISRA C++ 202x.", true);
   ara::core::StringView localIP { reinterpret_cast<const char*>( m_metaInfo.m_LocalIP.data() ) };

   if( localIP == ara::core::StringView( "" ) )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogWarn() << __func__ << " Either internal error occurred or Local IP is not supported/ invalid";

      return {};
   }

   return localIP;
}

ara::core::Optional<ara::core::StringView> MetaInfo::GetLocalPortNumber() const noexcept
{
   // RULECHECKER_comment(1, 1, check_reinterpret_cast_extended, "reinterpret_cast is used to deserialize the char* from a byte (uint8_t) sequence, which is an allowed use case as per MISRA C++ 202x.", true);
   ara::core::StringView localPortNumber { reinterpret_cast<const char*>( m_metaInfo.m_LocalPort.data() ) };

   if( localPortNumber == ara::core::StringView( "" ) )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogWarn() << __func__ << " Either internal error occurred or Local Port Number is invalid";

      return {};
   }

   return localPortNumber;
}

ara::core::Optional<ara::core::StringView> MetaInfo::GetRemoteIPAddress() const noexcept
{
   // RULECHECKER_comment(1, 1, check_reinterpret_cast_extended, "reinterpret_cast is used to deserialize the char* from a byte (uint8_t) sequence, which is an allowed use case as per MISRA C++ 202x.", true);
   ara::core::StringView remoteIP { reinterpret_cast<const char*>( m_metaInfo.m_RemoteIP.data() ) };

   if( remoteIP == ara::core::StringView( "" ) )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogWarn() << __func__ << " Either internal error occurred or Remote IP is not supported/ invalid";

      return {};
   }

   return remoteIP;
}

ara::core::Optional<ara::core::StringView> MetaInfo::GetRemotePortNumber() const noexcept
{
   // RULECHECKER_comment(1, 1, check_reinterpret_cast_extended, "reinterpret_cast is used to deserialize the char* from a byte (uint8_t) sequence, which is an allowed use case as per MISRA C++ 202x.", true);
   ara::core::StringView remotePortNumber { reinterpret_cast<const char*>( m_metaInfo.m_RemotePort.data() ) };

   if( remotePortNumber == ara::core::StringView( "" ) )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogWarn() << __func__ << " Either internal error occurred or Remote Port Number is invalid";

      return {};
   }

   return remotePortNumber;
}

ara::core::Optional<ara::core::StringView> MetaInfo::GetValue( ara::core::StringView key ) const noexcept
{
   if( key == ara::core::StringView( "kSA" ) )
   {
      return GetTesterAddress();
   }

   if( key == ara::core::StringView( "kTA" ) )
   {
      return GetTargetAddress();
   }

   if( key == ara::core::StringView( "kTAType" ) )
   {
      return GetTaType();
   }

   if( key == ara::core::StringView( "kRequestHandle" ) )
   {
      return GetRequestHandle();
   }

   if( key == ara::core::StringView( "kLocalIP" ) )
   {
      return GetLocalIPAddress();
   }

   if( key == ara::core::StringView( "kLocalPort" ) )
   {
      return GetLocalPortNumber();
   }

   if( key == ara::core::StringView( "kRemoteIP" ) )
   {
      return GetRemoteIPAddress();
   }

   if( key == ara::core::StringView( "kRemotePort" ) )
   {
      return GetRemotePortNumber();
   }

   if( key == ara::core::StringView( "kDtc" ) )
   {
      // RULECHECKER_comment(1, 1, check_reinterpret_cast_extended, "reinterpret_cast is used to deserialize the char* from a byte (uint8_t) sequence, which is an allowed use case as per MISRA C++ 202x.", true);
      ara::core::StringView dtc { reinterpret_cast<const char*>( m_metaInfo.m_Dtc.data() ), m_metaInfo.m_Dtc.size() * sizeof( m_metaInfo.m_Dtc.front() ) };

      return dtc;
   }

   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogWarn() << __func__ << " key (" << key << ") not supported";

   return {};
}

ara::diag::MetaInfo::Context MetaInfo::GetContext() const noexcept
{
   return static_cast<ara::diag::MetaInfo::Context>( m_metaInfo.m_Context );
}

} // namespace diag

} // namespace ara
