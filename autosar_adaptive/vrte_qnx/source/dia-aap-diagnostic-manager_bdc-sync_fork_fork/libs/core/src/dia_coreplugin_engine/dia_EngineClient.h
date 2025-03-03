/*!
 * \file
 *
 * \brief   This file contains the definition of the EngineClient class
 *          that is responsible for the controlling the number of existing engines
 *          in the diagnosis application
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2012-2019 Robert Bosch GmbH. All rights reserved.
 */

#ifndef __INCLUDED_DIA_ENGINE_CLIENT__
#define __INCLUDED_DIA_ENGINE_CLIENT__

#include <dia_core.h>
#include "dia_EngineDefs.h"
#include "dia_Engine.h"
#include <vector>

namespace dia {

namespace engine {

class EngineClientConfiguration;
class EngineBody;

class EngineClient
   : public Engine
{
   friend class EngineBody;

public:
   //! deprecated class constructor
   EngineClient() = delete;

   //! deprecated copy constructor
   EngineClient( const EngineClient& /*obj*/ ) = delete;

   //! deprecated assignment operator
   EngineClient& operator =( const EngineClient& /*obj*/ ) = delete;

   //! class constructor
   EngineClient( const std::string& name, EngineClientConfiguration& config );

   //! class constructor
   EngineClient( const char* name, EngineClientConfiguration& config );

   //! class destructor
   ~EngineClient() override;

   //! we use a two level construction process
   tDiaResult setup() override;

   //! return true because this is the base class for engines processing diagnostic services
   bool isClient() const override
   {
      return true;
   }

   //! return a reference to the service provider configuration
   virtual const EngineClientConfiguration& getClientConfiguration() const;

   //! start the engine including all of its threads
   virtual tDiaResult startControl( std::vector<tArgsType>& args );

   //! start the engine, but threads will only be started if automaticStartMode is set to true
   virtual tDiaResult startControl( std::vector<tArgsType>& args, bool automaticStartMode );

   //! stop the engine including all of its threads
   virtual tDiaResult stopControl();

   //! virtual method to be overloaded by subclasses for starting the threads remotely
   virtual tDiaResult execute();

protected:
   bool mAutomaticStartMode;
};

} // namespace engine

} // namespace dia
#endif /* __INCLUDED_DIA_ENGINE_CLIENT__ */
