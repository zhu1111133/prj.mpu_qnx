/*!
 * \file
 *
 * \brief      Persistence plugin
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_plugin_persistence
 *
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_PluginPersistence.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace persistence {

// ------------------------------------------------------------------------------------------------

PluginPersistence::PluginPersistence( std::string const f_name )
   : ukernel::Object(),
     ukernel::Plugin( f_name )
{
}

// ------------------------------------------------------------------------------------------------

PluginPersistence::~PluginPersistence()
{
}

// ------------------------------------------------------------------------------------------------

tDiaResult PluginPersistence::setup()
{
   DIA_TR_SCOPE();
   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult PluginPersistence::shutdown()
{
   DIA_TR_SCOPE();
   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult PluginPersistence::install()
{
   DIA_TR_SCOPE();
   m_persistenceMgr_p = getInstanceOfPersistenceManager();

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

tDiaResult PluginPersistence::deinstall()
{
   DIA_TR_SCOPE();
   m_persistenceMgr_p = nullptr;
   releaseInstanceOfPersistenceManager();

   return DIA_SUCCESS;
}

// ------------------------------------------------------------------------------------------------

} // namespace persistence

} // namespace dia
