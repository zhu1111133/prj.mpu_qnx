//! @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef SRC_DIA_PROTOFACTORY_H_INCLUDED
#define SRC_DIA_PROTOFACTORY_H_INCLUDED

// C++ standard library headers
#include <list>

// 3rd library headers

// project headers
#include <dia_core.h>
#include <dia_Factory.h>
#include <dia_EventHandler.h>
#include <dia_IDemListener.h>
#include <dia_Configuration.h>

namespace dia {

namespace engine {

class Engine;
class EngineConfiguration;

}

class Plugin;

class ProtoFactory
   : public ukernel::Factory,
     public ukernel::EventHandler,
     public IDemListenerImpl
{
public:
   ProtoFactory();

   ~ProtoFactory() override;

   tDiaResult makeAdapters() override;

   tDiaResult makeConfigurations() override;

   tDiaResult makePlugins() override;

   //! configure the ConfigManager
   tDiaResult makeEngines() override;

   //! configuration for the PropertyManager
   tDiaResult makeProperties() override;

   //! configuration for the PropertyManager
   tDiaResult makeServiceHandlers() override;

   //! configuration for DEM
   tDiaResult makeEvents() override;

   tDiaResult handleEvent( std::shared_ptr<ukernel::Event> f_spEvent ) override;

   void vOnEventReportProcessed( tDiaResult f_RetCode ) override;

   static std::shared_ptr<ukernel::Configuration> s_contributionLoad();

   static tDiaResult s_contributionRemove();

protected:
   void addFactoryMethods();

   //! list of engine objects
   std::list<engine::Engine*> mEngineRep;
   //! list of engine configuration objects
   std::list<engine::EngineConfiguration*> mEngineConfigRep;
};

} // namespace dia

#endif // SRC_DIA_PROTOFACTORY_H_INCLUDED
