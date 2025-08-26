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
#ifndef TESTS_VRTE_UT_MOCKS_UDD_IDRIVER_H_
#define TESTS_VRTE_UT_MOCKS_UDD_IDRIVER_H_

#include "gmock/gmock.h"
#include <udd_IDriver.h>

using namespace dia::udd;

class MockUddIDriver
   : public udd_IDriver
{
public:
   //mock methods
   MOCK_METHOD1( connect, tDiaResult( UID ) );
   MOCK_METHOD1( disconnect, tDiaResult( UID ) );
   MOCK_METHOD1( lock, tDiaResult( UID ) );
   MOCK_METHOD1( unlock, tDiaResult( UID ) );
   MOCK_METHOD2( setCommParams, tDiaResult( UID, const udd_CommParams& ) );
   MOCK_METHOD2( getCommParams, tDiaResult( UID, udd_CommParams& ) );
   MOCK_METHOD2( setCommParam, tDiaResult( UID, const udd_CommParam& ) );
   MOCK_METHOD3( getCommParam, tDiaResult( UID, uint32_t, udd_CommParam& ) );
   MOCK_METHOD3( send, tDiaResult( UID, const udd_CommData&, udd_CommData& ) );
   MOCK_METHOD2( sendAsync, tDiaResult( UID, const udd_CommData& ) );
   MOCK_METHOD3( sendAsync, tDiaResult( UID, const uint8_t [], uint16_t ) );
   MOCK_METHOD4( connect, tDiaResult( UID, CbFuncStartOfReception, CbFuncRx, CbFuncNotification ) );
   MOCK_METHOD2( registerCallbackNotification, tDiaResult( UID, CbFuncNotification ) );
   MOCK_METHOD2( registerCallbackRxIndication, tDiaResult( UID, CbFuncRx ) );
   MOCK_METHOD3( sendAsync, tDiaResult( UID, std::shared_ptr<ukernel::Message>, CbFuncAck ) );
};


#endif // TESTS_VRTE_UT_MOCKS_UDD_IDRIVER_H_
