/*!
 * \file
 *
 * \brief      Session Interface to Get Default Session
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2024 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_ENGINE_GETTER_DEFAULT_SESSION_UDS_H_INCLUDED
#define DIA_PLUGIN_ENGINE_GETTER_DEFAULT_SESSION_UDS_H_INCLUDED

// project headers
#include <dia_core.h>

namespace dia {

namespace engine {

class GetterDefaultSession
{
public:
   GetterDefaultSession()
   {
   }

   //! Get the default session id (from property or if not available hard 
   //! coded defsUds::DIA_C_U8_UDS_SESSION_DEFAULT)
   //!
   //! \return default session id
   static uint8_t getDefaultSessionId();
};

} // namespace engine

} // namespace dia

#endif // DIA_PLUGIN_ENGINE_GETTER_DEFAULT_SESSION_UDS_H_INCLUDED
