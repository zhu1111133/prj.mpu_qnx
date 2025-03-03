/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup
 *
 * \copyright  (c) 2018-2020 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PROTOFACTORY_H_INCLUDED
#define DIA_PROTOFACTORY_H_INCLUDED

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

   ProtoFactory( std::string const& f_DMConfigPath );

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

   //! json config for doip
   std::string m_DMConfigPath;
};

} // namespace dia

#endif // DIA_PROTOFACTORY_H_INCLUDED
