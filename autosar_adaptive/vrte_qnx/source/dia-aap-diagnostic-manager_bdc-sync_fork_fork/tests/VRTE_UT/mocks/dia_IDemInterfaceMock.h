/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    mock
 *
 * \copyright  (c) 2020-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef TEST_VRTE_UT_MOCKS_DIA_IDEMINTERFACEMOCK_H_
#define TEST_VRTE_UT_MOCKS_DIA_IDEMINTERFACEMOCK_H_

// C++ standard library headers
#include <vector>

// 3rd library headers
#include "gmock/gmock.h"

// project headers
#include <ara/com/types.h>

#include <dia_IDem.h>
#include <dia_Event.h>
#include <dia_IDemEventMemoryListener.h>
#include <dia_IDemEventStatusListener.h>


extern bool glb_SetInterfaceResultFail;

namespace dia {

class DemInterfaceMock
   : public IDem
{
   static DemInterfaceMock* instance;
public:
   virtual ~DemInterfaceMock()
   {
   }

   static DemInterfaceMock* getInstanceDemInterface()
   {
      if( nullptr == instance )
      {
         DemInterfaceMock::instance = new DemInterfaceMock();
      }

      return DemInterfaceMock::instance;
   }

   static void deleteInstanceDemInterface()
   {
      if( nullptr != instance )
      {
         delete instance;
         instance = nullptr;
      }
   }

   MOCK_METHOD1( reportTestResult, tDiaResult( std::shared_ptr<dem::TestReport> ) );
   MOCK_METHOD2( postGetStatusByItc, tDiaResult( uint16_t const f_MemID, uint32_t const f_ITC ) );
   //MOCK_METHOD2(postGetStatusByDtc, tDiaResult ( uint8_t const f_MemID, uint32_t const f_DTC ));

   //! override
   tDiaResult postEvent( std::shared_ptr<ukernel::Event> /*f_spMsg*/ ) override
   {
      return DIA_SUCCESS;
   }

   tDiaResult postEvent( std::vector<std::shared_ptr<ukernel::Event>> /*f_eventRepo*/ ) override
   {
      return DIA_SUCCESS;
   }
};

class MockDemInterfaceListener
{
public:
   tDiaResult getStatusSetInterface()
   {
      if( glb_SetInterfaceResultFail )
      {
         return DIA_FAILED;
      }
      else
      {
         return DIA_SUCCESS;
      }
   }
};

}

#endif /* TEST_VRTE_UT_MOCKS_DIA_IDEMINTERFACEMOCK_H_ */
