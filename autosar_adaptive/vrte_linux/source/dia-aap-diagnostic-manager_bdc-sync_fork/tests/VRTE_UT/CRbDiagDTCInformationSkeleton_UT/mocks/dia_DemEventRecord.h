/*
 * dia_DemEventRecord.h
 *
 *  Created on: 25.02.2020
 *      Author: upi2si
 */

#ifndef TESTS_VRTE_UT_MOCKS_DEMEVENTRECORD_H_
#define TESTS_VRTE_UT_MOCKS_DEMEVENTRECORD_H_

#include "gmock/gmock.h"

namespace dia {

namespace dem {

class UDSStatus
{
public:
   uint8_t statusBits = 0U;
   UDSStatus()
   {
   };
   uint8_t getStatus() const
   {
      return statusBits;
   }
};

class EventRecord
{
   uint32_t mITC;
public:
   EventRecord()
   {
   };
   MOCK_CONST_METHOD0( getITC, uint32_t() );
   MOCK_CONST_METHOD0( getDTC, uint32_t() );
   MOCK_CONST_METHOD0( getStatus, UDSStatus() );
};

}

}

#endif /* TESTS_VRTE_UT_MOCKS_DEMEVENTRECORD_H_ */
