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
 * \copyright  (c) 2014-2019 Robert Bosch GmbH. All rights reserved.
 */

#include "dia_Engine.h"
#include "dia_EngineClientConfiguration.h"

namespace dia {

namespace engine {

EngineClientConfiguration::EngineClientConfiguration( const std::string& name, dia_enProtocol protocol )
   : EngineConfiguration( name.c_str(), protocol )
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

EngineClientConfiguration::EngineClientConfiguration( const char* name, dia_enProtocol protocol )
   : EngineConfiguration( name, protocol )
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

EngineClientConfiguration::~EngineClientConfiguration( void )
{
}

//-----------------------------------------------------------------------------

tDiaResult EngineClientConfiguration::loadConfiguration( void )
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

dia_enProtocol EngineClientConfiguration::getProtocol( void ) const
{
   return m_protocol;
}

//-----------------------------------------------------------------------------

void EngineClientConfiguration::setEngine( Engine* pEngine )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "pEngine=0x%08X", pEngine );
   mpEngine = pEngine;
}

} // namespace engine

} // namespace dia
