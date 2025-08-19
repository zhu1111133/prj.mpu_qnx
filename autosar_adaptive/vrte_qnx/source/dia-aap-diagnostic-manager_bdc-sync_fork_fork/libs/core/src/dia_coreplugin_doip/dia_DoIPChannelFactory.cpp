/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip
 *
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#include <dia_DoIPChannelFactory.h>

namespace dia {

namespace doip {

void DoIPChannelFactory::registerCreator( IDoIPChannelCreator* f_creator_p )
{
   if( nullptr != f_creator_p )
   {
      m_creators_p->push_back( f_creator_p );
   }
   else
   {
      DIA_TR_ERR( "f_creator_p is nullptr" );
   }
}

DoIP_Channel* DoIPChannelFactory::createChannel( DoIPChannelCreationParams const& f_chnCreationParams )
{
   DoIP_Channel* chan_p { nullptr };

   // try to find a creator for the requested DoIP-channel
   for( auto iter = m_creators_p->begin(); iter != m_creators_p->end(); ++iter )
   {
      IDoIPChannelCreator* creator_p { *iter };

      if( ( nullptr != creator_p ) && creator_p->fits( f_chnCreationParams.type, f_chnCreationParams.testerSA, f_chnCreationParams.targetSA ) )
      {
         chan_p = creator_p->createChannel( f_chnCreationParams );
         break;
      }
   }
   DIA_TR_INF( "created:%p", chan_p );

   return chan_p;
}

} // namespace doip

} // namespace dia
