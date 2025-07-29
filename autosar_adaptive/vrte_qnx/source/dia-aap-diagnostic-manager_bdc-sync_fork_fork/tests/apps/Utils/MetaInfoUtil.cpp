//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#include "ara/diag/diag_uds_nrc_error_domain.h"
#include "MetaInfoUtil.h"
#include <ara/core/promise.h>

#include <iostream>
#include <sstream>

namespace ara {

namespace diag {

namespace swc1 {

namespace {

const int metaInfoStringSize = 136; // max. needed length

}

ara::core::String MetaInfoUtil::m_metaInfoString {};
void MetaInfoUtil::setMetaInfoOfLastUdsRequest( const ara::diag::MetaInfo& f_meta_info )
{
   const char separator = '$';

   // store the received MetaInfo along with additional spaces for padding
   std::stringstream ss;

   ss << std::to_string( static_cast<uint8_t>( f_meta_info.GetContext() ) ) << separator;
   // concat. the val. with separators between and one at end
   ss << f_meta_info.GetValue( "kSA" ).value_or( "" ) << separator
      << f_meta_info.GetValue( "kTA" ).value_or( "" ) << separator
      << f_meta_info.GetValue( "kTAType" ).value_or( "" ) << separator
      << f_meta_info.GetValue( "kRequestHandle" ).value_or( "" ) << separator
      << f_meta_info.GetValue( "kLocalIP" ).value_or( "" ) << separator
      << f_meta_info.GetValue( "kLocalPort" ).value_or( "" ) << separator
      << f_meta_info.GetValue( "kRemoteIP" ).value_or( "" ) << separator
      << f_meta_info.GetValue( "kRemotePort" ).value_or( "" ) << separator
      << f_meta_info.GetValue( "kDtc" ).value_or( "" ) << separator;
   m_metaInfoString = ss.str();
   m_metaInfoString.resize( metaInfoStringSize, ' ' );

   return;
}

void MetaInfoUtil::eraseMetaInfoOfLastUdsRequest()
{
   m_metaInfoString.clear();
   m_metaInfoString.resize( metaInfoStringSize, ' ' );

   return;
}

const ara::core::String& MetaInfoUtil::getMetaInfoOfLastUdsRequest()
{
   return m_metaInfoString;
}

} // namespace swc1

} // namespace diag

} // namespace ara
