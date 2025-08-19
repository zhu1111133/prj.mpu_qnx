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
 */
#ifndef TESTS_VRTE_UT_MOCKS_DEMEVENTRECORD_H_
#define TESTS_VRTE_UT_MOCKS_DEMEVENTRECORD_H_

#include "gmock/gmock.h"

namespace dia {

namespace dem {

constexpr uint8_t DTC_CONTROL_ON { 0x01U };  //!< Set Control On
constexpr uint8_t DTC_CONTROL_OFF { 0x02U }; //!< Set Control Off

class UDSStatus
{
public:
   uint8_t statusBits = 0U;
   UDSStatus()
   {
   }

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
   }

   MOCK_CONST_METHOD0( getITC, uint32_t() );
   MOCK_CONST_METHOD0( getDTC, uint32_t() );
   MOCK_CONST_METHOD0( getStatus, UDSStatus() );
};

} // namespace dem

} // namespace dia

#endif // TESTS_VRTE_UT_MOCKS_DEMEVENTRECORD_H_
