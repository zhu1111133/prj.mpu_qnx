/*!
 * \file
 *
 * \brief      mock listener of dia_IMockRoutineControlListener
 *
 * \details    The interface-class covers methods for sending requests and data to SAFeature.
 *             The reception and processing is replied with a tDiaResult value.
 *             For details about the available methods see the list below.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_routines_UT
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef __INCLUDED_DIA_MOCK_INTERFACE_ROUTINE_CONTROL_LISTENER__
#define __INCLUDED_DIA_MOCK_INTERFACE_ROUTINE_CONTROL_LISTENER__

#include "gmock/gmock.h"   // Brings in Google Mock.

#include <dia_IRoutineControlListener.h>

namespace dia {

namespace routines {

class IMockRoutineControlListener
   : public IRoutineControlListener
{
public:
   IMockRoutineControlListener( void )
   {
   }

   virtual ~IMockRoutineControlListener()
   {
   }

   //! there was an update of the given routine
   MOCK_METHOD1( vOnRoutineUpdate, void ( Routine &) );

   //! there was a service processing cancellation confirmed of the given routine
   MOCK_METHOD1( vOnRoutineCanceled, void ( Routine &) );
};

class IMockRoutineControlListenerImpl
   : public IRoutineControlListenerImpl
{
public:
   IMockRoutineControlListenerImpl( void )
   {
   }

   virtual ~IMockRoutineControlListenerImpl()
   {
   }

   //! there was an update of the given routine
   MOCK_METHOD1( vOnRoutineUpdate, void ( Routine &) );

   //! there was a service processing cancellation confirmed of the given routine
   MOCK_METHOD1( vOnRoutineCanceled, void ( Routine &) );
};

} // namespace routines

} // namespace dia
#endif /* __INCLUDED_DIA_MOCK_INTERFACE_ROUTINE_CONTROL_LISTENER__ */
