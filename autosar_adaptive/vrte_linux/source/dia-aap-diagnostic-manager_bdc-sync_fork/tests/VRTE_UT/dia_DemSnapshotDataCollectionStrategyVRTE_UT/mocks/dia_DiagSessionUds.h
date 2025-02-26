/*!
 * \file
 *
 * \brief Mock of DiagSessionUds Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    tests/VRTE_UT
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef __INCLUDED_DIA_DIAGSESSION_UDS__
#define __INCLUDED_DIA_DIAGSESSION_UDS__

#include <dia_DiagSession.h>
#include <udd_IDriver.h>

namespace dia {

namespace engine {

class DiagSessionUds
{
public:
   DiagSessionUds()
   {
      DIA_TR_SCOPE();
   }

   virtual ~DiagSessionUds()
   {
   }

   static DiagSessionUds* getInstance()
   {
      DIA_TR_SCOPE();

      if( nullptr == mpInstance )
      {
         mpInstance = new DiagSessionUds();
      }

      return mpInstance;
   }

   static void deleteInstance()
   {
      DIA_TR_SCOPE();

      if( nullptr != mpInstance )
      {
         delete mpInstance;
      }

      return;
   }

   MOCK_METHOD1( vEmit, void (ukernel::Event*) );
   MOCK_METHOD0( getCommunicationChannel, udd::udd_IDriver * ( ) );
   MOCK_METHOD3( onDiagnosticResponseACK, tDiaResult( const std::shared_ptr<ukernel::Message>, tDiaResult, uint16_t ) );

   static DiagSessionUds* mpInstance;
};

extern DiagSessionUds* getInstanceOfDiagSessionUDS();
extern void releaseInstanceOfDiagSessionUDS();

} // namespace engine

} // namespace dia

#endif
