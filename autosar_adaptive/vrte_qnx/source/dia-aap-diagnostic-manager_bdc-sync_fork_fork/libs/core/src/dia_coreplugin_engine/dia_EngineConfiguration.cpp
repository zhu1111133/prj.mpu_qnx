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

#include "dia_EngineConfiguration.h"

namespace dia {

namespace engine {

EngineConfiguration::EngineConfiguration()
   : mName( "UNKNOWN_ENGINE_CONFIGURATION" ),
     mpEngine( nullptr ),
     m_protocol( DIA_EN_PROTOCOL_UNKNOWN )
{
}

//-----------------------------------------------------------------------------

EngineConfiguration::EngineConfiguration( const char* name, dia_enProtocol protocol )
   : mName( name ),
     mpEngine( nullptr ),
     m_protocol( protocol )
{
}

//-----------------------------------------------------------------------------

EngineConfiguration::~EngineConfiguration()
{
   //to make LINT happy
   mName = nullptr;

   //this object should be freed by other component
   //to make LINT happy
   mpEngine = nullptr;
}

} // namespace engine

} // namespace dia
