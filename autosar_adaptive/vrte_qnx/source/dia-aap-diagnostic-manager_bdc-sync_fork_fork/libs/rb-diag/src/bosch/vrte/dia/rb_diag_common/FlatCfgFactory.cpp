//! @copyright 2022-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "FlatCfgFactory.h"
#include <bosch/vrte/dia/rb_diag_common/Logger.h>
#include <bosch/vrte/dia/code_annotation.h> // for CTC annotation
#include <ara/core/abort.h>
#include <ara/core/string.h>
#include <ara/core/result.h>
#include <memory>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_common {

std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> FlatCfgFactory::getFlatCfg()
{
   // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "analyzed with PWI #35645", true);
   static auto s_ConfigPtr { FlatCfgFactory::createFlatCfg() };

   if( s_ConfigPtr == nullptr )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "FlatCfgFactory::getFlatCfg: failed to retrieve flatcfg, Aborting.";
      WRITE_COVERAGE_DATA()
      ara::core::Abort( "Failed to initialize the flatbuffer configuration." );
   }

   return s_ConfigPtr;
}

std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> FlatCfgFactory::createFlatCfg()
{
   // Create FlatCfg object for FC DSL "LIBARADIAG".
   ::flatcfg::FlatCfg flatCfg { flatbuffers::vrte::LIBARADIAG {} };

   // Get the list of available SW clusters.
   ara::core::Result<ara::core::Vector<ara::core::String>> listSwClusters { flatCfg.getSwClusterList() };

   // Check, that the operation was successful.
   if( !listSwClusters )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "FlatCfgFactory::createFlatCfg: Getting the list of SW clusters failed with error: " << listSwClusters.Error().Message();

      return nullptr;
   }

   // Check, that there is at least one SW cluster available.
   if( listSwClusters.Value().empty() )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "FlatCfgFactory::createFlatCfg: No SW cluster found - aborting!";

      return nullptr;
   }

   // The application has to select the desired SW cluster. Here this is done simply by selecting the first one.
   ara::core::String swClusterToLoad { listSwClusters.Value().front() };

   // Load the configuration for the selected SW cluster.
   ara::core::Result<std::shared_ptr<void>> configResult { flatCfg.load( swClusterToLoad ) };

   if( !configResult )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "FlatCfgFactory::createFlatCfg: Loading the configuration failed with error: " << configResult.Error().Message();

      return nullptr;
   }
   else if( !configResult.Value() )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "FlatCfgFactory::createFlatCfg: Loading the configuration returned nullptr ";

      return nullptr;
   }
   else
   {
      // to resolve SCA issue
   }

   const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg* diaFB { LIBARADIAGFlatBuffer::GetLIBARADIAGEcuCfg( configResult.Value().get() ) };

   return std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg>( configResult.Value(), diaFB );
}

} // namespace rb_diag_common

} // namespace dia

} // namespace vrte

} // namespace bosch
