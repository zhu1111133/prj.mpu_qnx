/*!
 * \file
 *
 * \brief      Event Memory Persistence Module Interface
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_IDEM_EVENT_MEMORY_PERSISTENCE_MODULE_H_
#define DIA_IDEM_EVENT_MEMORY_PERSISTENCE_MODULE_H_

#include <dia_core.h>

#include <vector>
#include <stdint.h>
#include "dia_DemEventMemoryConfiguration.h"

namespace dia {

namespace dem {

class IDemEventMemoryPersistenceModule
{
public:
   IDemEventMemoryPersistenceModule() = default;

   virtual ~IDemEventMemoryPersistenceModule()
   {
   }

   //! Persistence Event Memory
   virtual tDiaResult persistEventMemory( std::vector<uint8_t> const& f_Db, const std::string& f_Config ) = 0;

   //! Restore Event Memory
   virtual tDiaResult restoreEventMemory( std::vector<uint8_t>& f_Db, const std::string& f_Config ) = 0;
};

} // namespace dem

} // namespace dia

#endif // include protection
