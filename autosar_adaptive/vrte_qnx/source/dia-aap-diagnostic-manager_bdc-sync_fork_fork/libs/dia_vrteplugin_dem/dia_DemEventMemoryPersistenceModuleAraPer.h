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

#include <dia_IPersistenceModule.h>

namespace dia {

namespace dem {

class DemEventMemoryPersistenceModuleAraPer
   : public persistence::IPersistenceModule
{
public:
   DemEventMemoryPersistenceModuleAraPer() = default;

   ~DemEventMemoryPersistenceModuleAraPer() override
   {
   }

   // override dia::persistence::IPersistenceModule
   tDiaResult persist( std::vector<uint8_t> const& f_db, std::string const& f_fileName ) override final;

   // override dia::persistence::IPersistenceModule
   tDiaResult restore( std::vector<uint8_t>& f_db, const std::string& f_fileName ) override final;

private:
   static std::mutex        s_mutex;
   static const std::string SHORTNAME;
};

} // namespace dem

} // namespace dia

#endif // include protection
