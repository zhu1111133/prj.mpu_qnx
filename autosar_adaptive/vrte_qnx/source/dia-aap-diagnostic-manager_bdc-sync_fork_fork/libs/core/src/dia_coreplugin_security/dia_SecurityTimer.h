/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_security
 *
 * \copyright  (c) 2012-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef __INCLUDED_DIA_SECURITY_TIMER__
#define __INCLUDED_DIA_SECURITY_TIMER__

#include <dia_core.h>
#include <dia_security.h>
#include <dia_Timer.h>
#include <list>

namespace dia {

namespace security {

class SecurityTimerClient;

////////////////////////////////////////////////////////////////////////////////
//
//
//
////////////////////////////////////////////////////////////////////////////////

class SecurityTimer
   : protected ukernel::Timer
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( SecurityTimer );

public:
   //! setup method for the application
   virtual tDiaResult setup( void );

   //! shutdown method for the application
   virtual tDiaResult tearDown( void );

   //! start the timer
   virtual void setTiming( uint32_t timeout, uint32_t cycleValue );

   virtual uint32_t getTimeout( void ) const;

   virtual uint32_t getCycleTime( void ) const;

   //! start the timer
   virtual tDiaResult start( void );

   //! check if the timer is running
   bool isRunning( void ) const;

   //! add a timer client
   virtual tDiaResult addTimerClient( std::shared_ptr<SecurityTimerClient> pClient );

   //! internal callback function called by the OSAL timer
   void vOnAlarm() override;

protected:
   //! default constructor
   SecurityTimer( void );

   //! class destructor
   ~SecurityTimer() override;

   //! stop the timer
   tDiaResult stop() override;

   //! remove a timer client
   virtual tDiaResult removeTimerClient( std::shared_ptr<SecurityTimerClient> pClient );

protected:
   //! flag to indicate if the timer was already set up
   bool mIsSetup;
   //! flag to indicate if the timer is active or not
   bool mIsActive;
   //! configured timeout value
   uint32_t mTimeout;
   //! configured cycle time
   uint32_t mCycleValue;
   //! list of timer clients
   std::list<std::shared_ptr<SecurityTimerClient>> mClientRep;
};

SecurityTimer* getInstanceOfSecurityTimer( void );
void releaseInstanceOfSecurityTimer( void );

using t_SecurityTimerFP = SecurityTimer * ( * ) ();
using t_voidFP          = void ( * ) ();
extern t_SecurityTimerFP g_getInstanceOfSecurityTimerFP;
extern t_voidFP          g_releaseInstanceOfSecurityTimerFP;
extern void setSecurityTimerFunctionPointers
(
   t_SecurityTimerFP getInstanceOfSecurityTimer,
   t_voidFP          releaseInstanceOfSecurityTimer
);

} // namespace security

} // namespace dia

#endif /* __INCLUDED_DIA_SECURITY_TIMER__ */
