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

#ifndef __INCLUDED_DIA_ENGINE_BODY__
#define __INCLUDED_DIA_ENGINE_BODY__

#include <dia_core.h>
#include <dia_ITimerListener.h>

namespace dia {

namespace engine {

class Engine;

class EngineBody
   : public ukernel::ITimerListener
{
   friend class Engine;

   DECL_DEPRECATED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( EngineBody );

public:
   //! setup the state machine
   virtual tDiaResult setup();

   //! overloaded method from class ITimerListener
   void vOnTimerElapsed( ukernel::TimerID f_Id ) override;

protected:
   //! constructor
   EngineBody();

   //! deprecated constructor kept for backward campatibility
   EngineBody( /*const*/ Engine& engine );

   //! destructor
   ~EngineBody() override;

   virtual void setEngine( Engine* pEngine )
   {
      DIA_TR_SCOPE();
      DIA_DBG_TR_INF( "EngineBody::setEngine pEngine=0x%08X", pEngine );
      mpEngine = pEngine;
   }

protected:
   //! reference to the associated engine
   Engine* mpEngine;
   //! timer object used for timeout handling
   ukernel::Timer oTimer;
   //! active service handler used for processing the message
};

} // namespace engine

} // namespace dia
#endif /* __INCLUDED_DIA_ENGINE_BODY__ */
