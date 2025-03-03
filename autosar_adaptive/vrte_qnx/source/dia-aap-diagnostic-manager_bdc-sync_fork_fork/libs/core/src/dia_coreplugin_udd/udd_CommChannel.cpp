/*!
 * \file
 *
 * \brief      Unified Diagnostics Driver / Universal Diagnostic Driver (complex device driver) wrapper
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_udd
 *
 * \copyright  (c) 2011-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include <udd_CommChannel.h>

namespace dia {

namespace udd {

// uint32_t
// CommChannel::mSerial = 0;

////-----------------------------------------------------------------------------
//
// CommChannel::CommChannel ( eCommChannelType cid, eCommProtocol pid )
//    : mType(cid),
//      m_protocol(pid)
//{
//    m_channelUid = ++mSerial;
//}

//-----------------------------------------------------------------------------

CommChannel::CommChannel( std::string const& f_Name, UID f_channelUid )
   : ukernel::Object(),
     ObjectWithUID( f_Name ),
     udd::udd_IDriverImpl(),
     m_channelUid( f_channelUid )
{
}

//-----------------------------------------------------------------------------

CommChannel::CommChannel( std::string const& f_Name, std::list<UID>& f_UidList /*eCommChannelType cid, eCommProtocol pid*/ )
   : ukernel::Object(),
     ObjectWithUID( f_Name ),
     udd::udd_IDriverImpl(),
     m_channelUid( UDD_CHANNEL_UID_UNKNOWN ),
     m_uidRep( f_UidList )
{
}

//-----------------------------------------------------------------------------

CommChannel::~CommChannel()
{
   // mName = 0;
}

//-----------------------------------------------------------------------------

tDiaResult CommChannel::addController( UID const f_channelUid, std::shared_ptr<ICommChannelListener> f_spController )
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_FAILED };

   auto const iter = m_controllerRep.find( f_channelUid );

   // do we have a controller with this UID already in our repo
   if( iter == m_controllerRep.end() )
   {
      m_controllerRep[f_channelUid] = f_spController;
      retCode                       = DIA_SUCCESS;
   }
   else
   {
      DIA_TR_ERR( "Channel UID=0x%x already has a Controller", iter->first );
   }

   return retCode;
}

//-----------------------------------------------------------------------------

std::shared_ptr<ICommChannelListener> const CommChannel::getController( UID const f_channelUid )
{
   std::shared_ptr<ICommChannelListener>                          spListener { nullptr };
   std::map<UID, std::shared_ptr<ICommChannelListener>>::iterator iter { m_controllerRep.find( f_channelUid ) };

   if( iter != m_controllerRep.end() )
   {
      spListener = iter->second;
   }

   return spListener;
}

} // namespace udd

} // namespace dia
