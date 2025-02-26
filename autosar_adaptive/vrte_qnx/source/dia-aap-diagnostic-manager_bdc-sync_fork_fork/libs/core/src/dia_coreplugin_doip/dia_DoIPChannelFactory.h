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
 * \copyright  (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_DOIP_DIA_DOIP_CHANNEL_FACTORY_H_INCLUDED
#define DIA_PLUGIN_DOIP_DIA_DOIP_CHANNEL_FACTORY_H_INCLUDED

#include <dia_Logger.h>
#include <dia_IDoIPChannelCreator.h>

namespace dia {

namespace doip {

/*
 * Factory to create DoIP-channel on request form DoIP-stack.
 */
class DoIPChannelFactory
{
   /*
    * method called indirectly by DoIP-stack.
    * try to find a creator and create DoIP-channel
    */

public:

   DoIPChannelFactory()
   {
      DIA_TR_SCOPE();
      m_creators_p = new std::list<IDoIPChannelCreator*>();
   }

   virtual ~DoIPChannelFactory()
   {
      DIA_TR_SCOPE();

      if( nullptr != m_creators_p )
      {
         m_creators_p->clear();
         delete m_creators_p;
         m_creators_p = nullptr;
      }
   }

   DoIPChannelFactory( DoIPChannelFactory& ) = delete;

   DoIPChannelFactory( DoIPChannelFactory&& ) = delete;

   DoIPChannelFactory & operator=( DoIPChannelFactory& )  = delete;
   DoIPChannelFactory & operator=( DoIPChannelFactory&& ) = delete;

   void registerCreator( IDoIPChannelCreator* creator );

   DoIP_Channel* createChannel( DoIPChannelCreationParams const& f_chnCreationParams );

protected:
   std::list<IDoIPChannelCreator*>* m_creators_p { nullptr };
};

} // namespace doip

} // namespace dia

#endif // DIA_PLUGIN_DOIP_DIA_DOIP_CHANNEL_FACTORY_H_INCLUDED
