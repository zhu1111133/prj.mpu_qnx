//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef DIA_DEM_EVENT_MEMORY_PERSISTENCE_MODULE_ARA_PER_H_
#define DIA_DEM_EVENT_MEMORY_PERSISTENCE_MODULE_ARA_PER_H_

#include <dia_core.h>

#include "dia_IDemEventMemoryPersistenceModule.h"

namespace dia {

namespace dem {

class DemEventMemoryPersistenceModuleAraPer
   : public IDemEventMemoryPersistenceModule
{
public:
   DemEventMemoryPersistenceModuleAraPer() = default;

   ~DemEventMemoryPersistenceModuleAraPer() override
   {
   };

   // override dia::dem::IDemEventMemoryPersistenceModule
   tDiaResult persistEventMemory( std::vector<uint8_t> const& f_Db, std::string const& f_Config ) override final;

   // override dia::dem::IDemEventMemoryPersistenceModule
   tDiaResult restoreEventMemory( std::vector<uint8_t>& f_Db, const std::string& f_Config ) override final;

private:

   static const std::string SHORTNAME;
};

} // namespace dem

} // namespace dia

#endif // include protection
