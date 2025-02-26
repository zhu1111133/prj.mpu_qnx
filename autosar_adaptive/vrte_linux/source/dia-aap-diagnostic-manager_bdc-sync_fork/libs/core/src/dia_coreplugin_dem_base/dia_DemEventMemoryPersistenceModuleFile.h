/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_DEM_EVENT_MEMORY_PERSISTENCE_MODULE_FILE_H_INCLUDED
#define DIA_DEM_EVENT_MEMORY_PERSISTENCE_MODULE_FILE_H_INCLUDED

#include "dia_IDemEventMemoryPersistenceModule.h"

#include <iostream>

namespace dia {

namespace dem {

class DemEventMemoryPersistenceModuleFile
   : public IDemEventMemoryPersistenceModule
{
public:
   ~DemEventMemoryPersistenceModuleFile() override
   {
   }

   tDiaResult persistEventMemory( std::vector<uint8_t> const& f_Db, std::string const& f_FileName ) override; // override final;
   tDiaResult restoreEventMemory( std::vector<uint8_t>& f_Db, std::string const& f_FileName ) override;       // override final;
};

} // namespace dem

} // namespace dia

#endif // DIA_DEM_EVENT_MEMORY_PERSISTENCE_MODULE_FILE_H_INCLUDED
