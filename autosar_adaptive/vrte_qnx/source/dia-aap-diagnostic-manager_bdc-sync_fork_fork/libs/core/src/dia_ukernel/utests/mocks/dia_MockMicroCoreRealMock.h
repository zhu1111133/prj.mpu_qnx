/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    mocks
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UKERNEL_MOCK_MICROCORE_REAL_MOCK_H
#define DIA_UKERNEL_MOCK_MICROCORE_REAL_MOCK_H

#include "gmock/gmock.h"
#include <dia_MicroCore.h>
#include "dia_MockFactory_2.h"

namespace dia {

namespace ukernel {

class MockMicroCore
   : public MicroCore
{
public:
   MockMicroCore()
      : MicroCore( m_mockFactory )
   {
   }

   MOCK_METHOD( tDiaResult, postEvent, ( std::shared_ptr<Event>& ), ( override ) );
   MOCK_METHOD( void, vThreadEntrypointObject, ( ), ( override ) );
   MOCK_METHOD( void, join, ( ), ( override ) );
   MOCK_METHOD( tDiaResult, handleEvent, ( std::shared_ptr<Event> ), ( override ) );
   MOCK_METHOD( tDiaResult, setup, ( ), ( override ) );
   MOCK_METHOD( tDiaResult, tearDown, ( ), ( override ) );
   MOCK_METHOD( void, acceptEvent, ( dia_uCoreFSM::FsmEvent, void* ), ( override ) );

   // \todo really necessary ????
   MOCK_METHOD( MicroCore*, getInstanceOfMicroCore, ( ), ( ) );
   MOCK_METHOD( MicroCore*, createInstanceOfMicroCore, ( Factory & ), ( ) );
   MOCK_METHOD( void, releaseInstanceOfMicroCore, ( ), ( ) );

   MOCK_METHOD( Factory*, getFactory, ( ), ( override ) );
   MockFactory_2 m_mockFactory;

   static MockMicroCore* s_mockMicroCore_p;
};

MicroCore* UTgetInstanceOfMicroCoreRealMock();
MicroCore* UTcreateInstanceOfMicroCoreRealMock( Factory& f_Factory );
void UTreleaseInstanceOfMicroCoreRealMock();

} // ukernel

} // dia

#endif // DIA_UKERNEL_MOCK_MICROCORE_REAL_MOCK_H
