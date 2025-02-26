//! @copyright 2023 ETAS GmbH. All rights reserved.

#include <ara/diag/meta_info.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/impl_type_metainfotype.h>
#include <bosch/vrte/dia/rb_diag_common/Logger.h>
#include <ara/core/string.h>

namespace ara {

namespace diag {

// TODO SCA: check_cheap_to_copy_in_parameter analyzed with WI #797
MetaInfo::MetaInfo( const bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType& metaInfo )
   : m_metaInfo( metaInfo )
{
}

ara::core::Optional<ara::core::StringView> MetaInfo::GetValue( ara::core::StringView key ) const noexcept
{
   if( 0 != key.compare( ara::core::StringView( "kSA" ) ) )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogWarn() << __func__ << " key (" << key << ") not supported";

      return {};
   }
   ara::core::StringView testerAddress( ara::core::String( m_metaInfo.m_SA.begin(), m_metaInfo.m_SA.end() ) );

   if( 0 == testerAddress.compare( ara::core::StringView( "0000" ) ) )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogWarn() << __func__ << " Either internal error occured or Source Address is not supported for some services";

      return {};
   }

   return ara::core::Optional<ara::core::StringView> { testerAddress };
}

} // namespace diag

} // namespace ara
