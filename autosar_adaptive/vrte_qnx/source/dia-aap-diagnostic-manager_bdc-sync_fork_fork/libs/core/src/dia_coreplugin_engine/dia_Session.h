/*!
 * \file
 *
 * \brief   This file contains the definition of the Session class, that
 *          provides services related to a particular diagnostic session.
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2012-2019 Robert Bosch GmbH. All rights reserved.
 */

#ifndef __INCLUDED_DIA_SESSION__
#define __INCLUDED_DIA_SESSION__

#include <dia_core.h>

#include "dia_ServiceDispatcher.h"
#include "dia_EngineServerConfiguration.h"
#include "dia_defsUds.h"

namespace dia {

namespace engine {

class EngineServer;

/**
 * \class   Session
 *
 * \brief   This class implements the concept of a diagnostic session
 *
 *          This class provides a generic service handler that can be used to process
 *          identification requests that need to write one or more properties into
 *          the ConfigManager module.
 *
 * \ingroup diaCoreEngine
 */
class Session
{
   DECL_DEPRECATED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( Session );

public:
   //! class constructor
   Session( uint8_t sessionID, EngineServer& engine, const SessionTimingParameter& sessionTimingParameter );

   // deprecated
   Session( uint8_t sessionID, EngineServer& engine );

   //! class destructor
   virtual ~Session();

   uint8_t getID( void ) const
   {
      return mID;
   }

   bool isActive( void ) const
   {
      return mIsActive;
   }

   //! assign the dispatcher object to be used for this session
   tDiaResult setEngine( EngineServer& engine );

   //! retrieve the dispatcher object used by this session
   EngineServer* getEngine( void ) const
   {
      return mpEngine;
   }

   //! retrieve the dispatcher object used by this session
   ServiceDispatcher* getDispatcher( void );

   //! method that can be overloaded by subclasses to perform specific task when the session is entered
   virtual tDiaResult onEnterSession();

   //! method that can be overloaded by subclasses to perform specific task when the session is left
   virtual tDiaResult onLeaveSession();

   //! method that can be overloaded by subclasses to perform specific task when the session is deactivated/reset
   virtual tDiaResult onResetSession();

   //! returns additional (project specific) parameters for the response
   virtual tDiaResult getResponseParameters( std::vector<uint8_t>& responseData );

   SessionTimingParameter const& getSessionTimingParameter() const
   {
      return mSessionTimingParameter;
   }

   //! deprecated class constructor
   Session();

   // default values for p2/p2Ext-timing
   static constexpr uint16_t p2TimingDefaultValue    = 50U;   // [ms]
   static constexpr uint32_t p2ExtTimingDefaultValue = 5000U; // [ms]

protected:
   //! session identifier
   uint8_t mID;
   //! flag to indicate if this session is currently activated
   bool mIsActive;
   //! reference to the associated engine
   EngineServer* mpEngine;
   //! service dispatcher used by this session
   ServiceDispatcher* mpDispatcher;
   //! contains values for P2 and P2Ext timing
   SessionTimingParameter mSessionTimingParameter;
   // flag to suppress suppression timing answer
   bool suppressSessionTiming { false };
};

} // namespace engine

} // namespace dia
#endif /* __INCLUDED_DIA_SESSION__ */
