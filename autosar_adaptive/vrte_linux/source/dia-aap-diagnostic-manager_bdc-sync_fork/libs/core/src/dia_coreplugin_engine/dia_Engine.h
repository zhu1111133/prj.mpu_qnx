/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2012-2019 Robert Bosch GmbH. All rights reserved.
 */

#ifndef __INCLUDED_DIA_ENGINE__
#define __INCLUDED_DIA_ENGINE__

#include <dia_core.h>
#include "dia_EngineDefs.h"

namespace dia {

namespace engine {

class MessageBuffer;
class ServiceHandler;
class SessionController;
class Session;
class EngineConfiguration;
class EngineBody;

class Engine
//   : public dia_MessageHandler
{
   friend class EngineBody;

   DECL_DEPRECATED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( Engine );

public:
   //! deprecated class constructor
   Engine() = delete;

   //! class constructor
   Engine( const std::string& name, EngineBody& body, EngineConfiguration& config );

   //! class constructor
   Engine( const char* name, EngineBody& body, EngineConfiguration& config );

   //! deprecated class constructor kept for backward compatibility
   Engine( const char* name, EngineConfiguration& config );

   //! deprecated class constructor kept for backward compatibility
   Engine( const std::string& name, EngineConfiguration& config );

   //! class destructor
   virtual ~Engine();

   //! return the name of the engine
   virtual const char* getName() const
   {
      return mName;
   }

   //! return the unique identifier of the engine. the UID is the hash code of the name
   virtual UID getUID() const
   {
      return mUID;
   }

   //! we use a two level construction process
   virtual tDiaResult setup();

   //! we use a two level destruction process
   virtual tDiaResult shutdown() const;

   //! return true if the engine acts as a service provider that processes diagnostic services
   virtual bool isServer() const
   {
      return false;
   }

   //! return true if the engine acts as a controller to other engines
   virtual bool isClient() const
   {
      return false;
   }

   virtual void setBody( EngineBody& body )
   {
      mpBody = &body;
   }

   //const
   virtual const EngineConfiguration& getConfiguration() const;

   virtual bool isSetupDone( void ) const
   {
      return mIsSetupDone;
   }

protected:
   //! name of the engine
   const char* mName;
   //! unique identifier of the engine object (hash code of engine name)
   UID mUID;
   //! configuration object for this engine (project specific implementation)
   const EngineConfiguration& mConfig; //lint !e1725 Info: class member is a reference, but usage of default copy constructor and assignment operator is prevented
   //! engine body (encapsulates the state machine responsible for processing engine requests)
   EngineBody* mpBody;
   //! flag used to indicate if setup of the engine was done
   bool mIsSetupDone;
};

} // namespace engine

} // namespace dia
#endif /* __INCLUDED_DIA_ENGINE__ */
