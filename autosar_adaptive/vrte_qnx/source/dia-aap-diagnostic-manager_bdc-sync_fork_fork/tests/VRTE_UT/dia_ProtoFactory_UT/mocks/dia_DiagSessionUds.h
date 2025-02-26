/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_VRTE_UT
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef __INCLUDED_DIA_DIAGSESSION_UDS__
#define __INCLUDED_DIA_DIAGSESSION_UDS__

#include "dia_Engine.h"
#include "udd_IDriver.h"

namespace dia {

namespace engine {

class DiagSessionUds
{
public:
   DiagSessionUds()
   {
   }

   virtual ~DiagSessionUds()
   {
   }

   static DiagSessionUds* getInstance()
   {
      if( mpInstance == nullptr )
      {
         mpInstance = new DiagSessionUds();
      }

      return mpInstance;
   }

   MOCK_METHOD0( getCommunicationChannel, udd::udd_IDriver * ( ) );
   MOCK_METHOD3( onDiagnosticResponseACK, tDiaResult( const std::shared_ptr<ukernel::Message>, tDiaResult, uint16_t ) );

   MOCK_METHOD1( setEngine, tDiaResult( Engine* ) );

   static DiagSessionUds* mpInstance;
};

extern DiagSessionUds* getInstanceOfDiagSessionUDS();

}

}

#endif
