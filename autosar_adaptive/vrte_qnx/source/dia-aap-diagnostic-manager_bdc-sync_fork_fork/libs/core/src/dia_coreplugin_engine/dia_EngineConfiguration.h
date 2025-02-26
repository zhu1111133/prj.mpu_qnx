/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2012-2019 Robert Bosch GmbH. All rights reserved.
 */

#ifndef __INCLUDED_DIA_ENGINE_CONFIGURATION__
#define __INCLUDED_DIA_ENGINE_CONFIGURATION__

#include <dia_core.h>

namespace dia {

namespace engine {

class Engine;

class EngineConfiguration
{
public:
   //! class destructor
   virtual ~EngineConfiguration();

   virtual tDiaResult loadConfiguration() = 0;

   virtual const char* getName() const
   {
      return mName;
   }

   virtual dia_enProtocol getProtocol() const
   {
      return m_protocol;
   }

   //!
   void setEngine( Engine* pEngine )
   {
      DIA_DBG_TR_INF( "EngineConfiguration::setEngine pEngine=0x%08X", pEngine );
      mpEngine = pEngine;
   }

protected:
   //! deprecated class constructor (no implementation)
   EngineConfiguration();

   //! deprecated class constructor
   EngineConfiguration( const char* name, dia_enProtocol protocol = DIA_EN_PROTOCOL_UDS );

protected:
   //! name used to identify this configuration
   const char* mName;

   //! engine that has the ownership for this configuration
   Engine* mpEngine;
   //! underlying protocol for this configuration
   dia_enProtocol m_protocol;
};

} // namespace engine

} // namespace dia
#endif /* __INCLUDED_DIA_ENGINE_CONFIGURATION__ */
