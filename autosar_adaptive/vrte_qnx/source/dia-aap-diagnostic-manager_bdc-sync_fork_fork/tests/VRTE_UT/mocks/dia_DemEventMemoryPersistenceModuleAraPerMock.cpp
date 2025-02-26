/*
 * dia_DemEventMemoryPersistenceModuleAraPer.cpp
 *
 *  Created on: 01.08.2019
 *      Author: SOG1WA3
 */

#include "dia_DemEventMemoryPersistenceModuleAraPer.h"

namespace dia {

namespace dem {

const std::string DemEventMemoryPersistenceModuleAraPer::SHORTNAME = "PRPort_DemEventMemoryPersistency";

// override persistence::IPersistenceModule
tDiaResult DemEventMemoryPersistenceModuleAraPer::persist( std::vector<uint8_t> const&, const std::string& )
{
   return DIA_SUCCESS;
}

// override persistence::IPersistenceModule
tDiaResult DemEventMemoryPersistenceModuleAraPer::restore( std::vector<uint8_t>&, const std::string& )
{
   return DIA_SUCCESS;
}

} // namespace dem

} // namespace dia
