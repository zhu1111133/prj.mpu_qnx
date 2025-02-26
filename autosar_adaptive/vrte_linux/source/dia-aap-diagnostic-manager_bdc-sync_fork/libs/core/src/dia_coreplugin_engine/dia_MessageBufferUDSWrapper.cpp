/*!
 * \file
 *
 * \brief      contains helper classes for debugging UDS message
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
#include <dia_core.h>
#include "dia_MessageBufferUDS.h"
#include "dia_MessageBufferUDSWrapper.h"
#include <sstream>
#include <iomanip>
#include <dia_ServiceDetail.h>

namespace dia {

namespace engine {

std::string MessageBufferUDSWrapper::getTranslation() const
{
   std::string returnString { "---" };

   if( m_pMsgBufferUDS )
   {
      uint8_t const serviceId { m_pMsgBufferUDS->u8GetServiceId() };

      if( m_pMsgBufferUDS->containsNRC() )
      {
         // write NRC data into returnString
         std::stringstream l_StringStream;
         l_StringStream << m_ServiceDetail.getSIDMnemonic( serviceId ) << " ";                                // SIDNR
         l_StringStream << m_ServiceDetail.getSIDMnemonic( m_pMsgBufferUDS->u8GetRequestServiceId() ) << " "; // SIDRQ
         l_StringStream << m_ServiceDetail.getNRCMnemonic( m_pMsgBufferUDS->getNRC() );                       // NRC_
         returnString = l_StringStream.str();
      }
      else
      {
         // write ServiceId and SubServiceId into returnString
         std::stringstream l_StringStream;
         auto const        l_ServiceDetailItem = m_ServiceDetail.getServiceDetailItem( serviceId );
         l_StringStream << l_ServiceDetailItem.Mnemonic;

         if( l_ServiceDetailItem.hasSubFunction )
         {
            l_StringStream << " 0x" << std::hex << std::setw( 2 ) << std::setfill( '0' ) << static_cast<int>( m_pMsgBufferUDS->u8GetSubServiceId() );
         }
         returnString = l_StringStream.str();
      }
   }

   return returnString;
}

bool MessageBufferUDSWrapper::getServiceHasSubfunction( uint8_t const f_SID ) const
{
   DIA_TR_SCOPE();
   auto const l_ServiceDetailItem = m_ServiceDetail.getServiceDetailItem( f_SID );
   const bool hasServiceSubfunc   = l_ServiceDetailItem.hasSubFunction;

   return hasServiceSubfunc;
}

ukernel::ServiceDetail MessageBufferUDSWrapper::m_ServiceDetail;

} // namespace engine

} // namespace dia
