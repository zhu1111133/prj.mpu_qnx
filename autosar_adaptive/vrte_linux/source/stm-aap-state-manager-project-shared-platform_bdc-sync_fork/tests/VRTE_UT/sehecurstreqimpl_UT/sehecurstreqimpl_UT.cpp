//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/sehecurstreqimpl_UT/sehecurstreqimpl_UT.cpp
/// @brief     Unit test of CSehEcuRstReqImpl
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the CSehEcuRstReqImpl class.</ts_dd>
#include "bosch/vrte/stm/event.hpp"
#include "eh/seh_ecuresetrequest/sehecurstreqimpl.hpp"
#include "mocks/bosch/vrte/stm/ecucfg/mock_configmanager.h"
#include "mocks/bosch/vrte/stm/eh/mock_eventhandler.h"
#include <ara/core/string.h>

#include <gtest/gtest.h>

using ::testing::_;
using ::testing::DoAll;
using ::testing::Return;

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{
namespace test
{

class CSehEcuRstReqImpl_UT : public ::testing::Test
{
protected:
    /// @brief Create an interface object.
    std::shared_ptr<CSehEcuRstReqImpl> create()
    {
        // The constructor will always register at EH and call Offer
        EXPECT_CALL(m_eh, intRegisterAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
        EXPECT_CALL(m_eh, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));

        return std::make_shared<CSehEcuRstReqImpl>(m_eh, m_ecucfg);
    }

    eh::testing::CMockEventHandler      m_eh;
    ecucfg::testing::CMockConfigManager m_ecucfg;
};

/// <dt>Description</dt><dd>Create EcuReset request instance for SEH</dd>
/// <dt>Expected result</dt><dd> EcuResetRequest instance is created and offered for SEH</dd>
TEST_F(CSehEcuRstReqImpl_UT, createEcuResetSehInstance)
{
    auto testObj = create();
}

/// <dt>Description</dt><dd>Failed to register at SEH</dd>
/// <dt>Expected result</dt><dd> SEh Registration failed </dd>
TEST_F(CSehEcuRstReqImpl_UT, sehRegistrationFailed)
{
    testing::CMockEventHandler eh;
    EXPECT_CALL(eh, intRegisterAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::NOT_OK));
    EXPECT_CALL(eh, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));

    auto testObj = std::make_shared<CSehEcuRstReqImpl>(eh, m_ecucfg);
}

/// <dt>Description</dt><dd>Request ResetRequestType::kSoftReset accepted</dd>
/// <dt>Expected result</dt><dd> Request is accepted by stm and notified to the client </dd>
TEST_F(CSehEcuRstReqImpl_UT, softResetRequestAccepted)
{
    std::vector<ecucfg::FunctionGroupInfo> fgInfo{
        {"DefaultFG", "Off", {"Off", "On"}, {}, true},
        {"MachineFG", "Startup", {"Off, Restart, RestartOS, Shutdown, ShutdownOS, Startup"}, {}, true},
        {"UpdateFG", "Off", {"Off", "On"}, {}, true}};

    auto testObj = create();
    EXPECT_CALL(m_ecucfg, getFGDataInfoList()).Times(1).WillOnce(Return(fgInfo));

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_OSM_REQUEST_STATE_DIAGNOSTICRESET, ""));
    testObj->handleEvent(EV_EH_ECURR_REQUEST, "0");

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_ECURR_ACCEPTED, ""));
    testObj->handleEvent(EV_OSM_REQUEST_RESET_OK, "");
}

/// <dt>Description</dt><dd>Request ResetRequestType::kSoftReset not accepted</dd>
/// <dt>Expected result</dt><dd> Request is not accepted by stm and notified to the client </dd>
TEST_F(CSehEcuRstReqImpl_UT, softResetRequestNotAccepted)
{
    std::vector<ecucfg::FunctionGroupInfo> fgInfo{{"DefaultFG", "Off", {"Off", "On"}, {}, true}};

    auto testObj = create();
    EXPECT_CALL(m_ecucfg, getFGDataInfoList()).Times(1).WillOnce(Return(fgInfo));

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_OSM_REQUEST_STATE_DIAGNOSTICRESET, ""));
    testObj->handleEvent(EV_EH_ECURR_REQUEST, "0");

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_ECURR_REJECTED, ""));
    testObj->handleEvent(EV_OSM_REQUEST_RESET_NOK, "");
}

/// <dt>Description</dt><dd>Request ResetRequestType::kHardReset</dd>
/// <dt>Expected result</dt><dd> Request is accepted by stm and notified to the client </dd>
TEST_F(CSehEcuRstReqImpl_UT, hardResetAccepted)
{
    auto testObj = create();

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_OSM_REQUEST_STATE_DIAGNOSTICRESET, ""));
    testObj->handleEvent(EV_EH_ECURR_REQUEST, "1");

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_ECURR_ACCEPTED, ""));
    testObj->handleEvent(EV_OSM_REQUEST_RESET_OK, "");
}

/// <dt>Description</dt><dd>Request ResetRequestType::kKeyOffOnReset</dd>
/// <dt>Expected result</dt><dd> Request is accepted by stm and notified to the client </dd>
TEST_F(CSehEcuRstReqImpl_UT, keyOffOnResetAccepted)
{
    auto testObj = create();

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_OSM_REQUEST_STATE_DIAGNOSTICRESET, ""));
    testObj->handleEvent(EV_EH_ECURR_REQUEST, "2");

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_ECURR_ACCEPTED, ""));
    testObj->handleEvent(EV_OSM_REQUEST_RESET_OK, "");
}

/// <dt>Description</dt><dd>Request ResetRequestType::kCustomReset</dd>
/// <dt>Expected result</dt><dd> Custom Reset Request is not supported </dd>
TEST_F(CSehEcuRstReqImpl_UT, customResetAccepted)
{
    auto testObj = create();

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_ECURR_REJECTED, "CustomResetTypeNotSupported"));
    testObj->handleEvent(EV_EH_ECURR_REQUEST, "3");
}

/// <dt>Description</dt><dd>Request ResetRequestType unknown</dd>
/// <dt>Expected result</dt><dd> Unknown Reset Type Not Supported </dd>
TEST_F(CSehEcuRstReqImpl_UT, unknownResetReqtype)
{
    auto testObj = create();

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_ECURR_REJECTED, "ResetTypeNotSupported"));
    testObj->handleEvent(EV_EH_ECURR_REQUEST, "4");
}

/// <dt>Description</dt><dd>Execute Reset Successfully</dd>
/// <dt>Expected result</dt><dd> EV_EH_ECURR_EXEC_RESET is sent to SEH and set FG state successfully </dd>
TEST_F(CSehEcuRstReqImpl_UT, executeSehResetRequestSuccess)
{
    std::vector<ecucfg::FunctionGroupInfo> fgInfo{{"DefaultFG", "Off", {"Off", "On"}, {}, true}};

    auto testObj = create();

    EXPECT_CALL(m_ecucfg, getFGDataInfoList()).Times(1).WillOnce(Return(fgInfo));
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_OSM_REQUEST_STATE_DIAGNOSTICRESET, ""));
    testObj->handleEvent(EV_EH_ECURR_REQUEST, "0");

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_ECURR_ACCEPTED, ""));
    testObj->handleEvent(EV_OSM_REQUEST_RESET_OK, "");

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_SET_FG_STATE, "DefaultFG;Off"));
    testObj->handleEvent(EV_EH_ECURR_EXEC_RESET, "");

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_ECURR_EXEC_RESET_DONE, ""));
    testObj->handleEvent(EV_FGM_SET_FG_STATE_SUCCESS, "DefaultFG;Off");
}

/// <dt>Description</dt><dd>Execute Reset Request with Invalid FG state </dd>
/// <dt>Expected result</dt><dd> EV_EH_ECURR_EXEC_RESET is sent to SEH and FG state set failed </dd>
TEST_F(CSehEcuRstReqImpl_UT, executeSehResetRequestInvalid)
{
    std::vector<ecucfg::FunctionGroupInfo> fgInfo{{"DefaultFG", "Off", {"Off", "On"}, {}, true}};

    auto testObj = create();

    EXPECT_CALL(m_ecucfg, getFGDataInfoList()).Times(1).WillOnce(Return(fgInfo));
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_OSM_REQUEST_STATE_DIAGNOSTICRESET, ""));
    testObj->handleEvent(EV_EH_ECURR_REQUEST, "0");

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_ECURR_ACCEPTED, ""));
    testObj->handleEvent(EV_OSM_REQUEST_RESET_OK, "");

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_SET_FG_STATE, "DefaultFG;Off"));
    testObj->handleEvent(EV_EH_ECURR_EXEC_RESET, "");

    // No event response
    testObj->handleEvent(EV_FGM_SET_FG_STATE_INVALID, "");

    // No event response
    testObj->handleEvent(EV_FGM_SET_FG_STATE_SUCCESS, "DefaultFG;UnknownFg;Off");
}

/// <dt>Description</dt><dd>Execute Reset when Reset Request fail</dd>
/// <dt>Expected result</dt><dd> Execute reset is not possible, ResetRequest call wasn't successfull </dd>
TEST_F(CSehEcuRstReqImpl_UT, executeSehResetRequestWhenRequestResetFail)
{
    std::vector<ecucfg::FunctionGroupInfo> fgInfo{{"DefaultFG", "Off", {"Off", "On"}, {}, true}};

    auto testObj = create();

    EXPECT_CALL(m_ecucfg, getFGDataInfoList()).Times(1).WillOnce(Return(fgInfo));
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_OSM_REQUEST_STATE_DIAGNOSTICRESET, ""));
    testObj->handleEvent(EV_EH_ECURR_REQUEST, "0");

    // Trigger response in a separate thread
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_ECURR_REJECTED, ""));
    testObj->handleEvent(EV_OSM_REQUEST_RESET_NOK, "");

    // No event response
    testObj->handleEvent(EV_EH_ECURR_EXEC_RESET, "");

    // No event response
    testObj->handleEvent(EV_FGM_SET_FG_STATE_SUCCESS, "DefaultFG;Off");
}

/// <dt>Description</dt><dd>Request FG Set State Invalid</dd>
/// <dt>Expected result</dt><dd> Handle Set FG state Invalid when osm state is not DIAGNOSTICRESET</dd>
TEST_F(CSehEcuRstReqImpl_UT, executeSetFgStateInvalid)
{
    auto testObj = create();

    // No event response
    testObj->handleEvent(EV_FGM_SET_FG_STATE_INVALID, "");
}

/// <dt>Description</dt><dd>Request FG Set State unknown</dd>
/// <dt>Expected result</dt><dd> Handle default event switch case </dd>
TEST_F(CSehEcuRstReqImpl_UT, unknownStateTest)
{
    auto testObj = create();

    // No event response
    testObj->handleEvent(EV_FGM_SET_FG_STATE_FAIL, "");
}

/// <dt>Description</dt><dd>Check Execute Reset with not supported set FG state</dd>
/// <dt>Expected result</dt><dd> EV_EH_ECURR_EXEC_RESET is sent to SEH with not supported FG state</dd>
TEST_F(CSehEcuRstReqImpl_UT, checkExecuteResetSehFailedFgState)
{
    std::vector<ecucfg::FunctionGroupInfo> fgInfo{{"DefaultFG", "Off", {"Off", "On"}, {}, true}};

    auto testObj = create();

    EXPECT_CALL(m_ecucfg, getFGDataInfoList()).Times(1).WillOnce(Return(fgInfo));
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_OSM_REQUEST_STATE_DIAGNOSTICRESET, ""));
    testObj->handleEvent(EV_EH_ECURR_REQUEST, "0");

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_ECURR_ACCEPTED, ""));
    testObj->handleEvent(EV_OSM_REQUEST_RESET_OK, "");

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_SET_FG_STATE, "DefaultFG;Off"));
    testObj->handleEvent(EV_EH_ECURR_EXEC_RESET, "");
    testObj->handleEvent(EV_FGM_SET_FG_STATE_SUCCESS, "DefaultFG;On");
}

/// <dt>Description</dt><dd>Accept event from even handler with reset ok event</dd>
/// <dt>Expected result</dt><dd> Handle accepted event</dd>
TEST_F(CSehEcuRstReqImpl_UT, acceptEventFromEhWithResetOk)
{
    auto testObj = create();

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_ECURR_ACCEPTED, ""));
    testObj->acceptEventFromEh(EV_OSM_REQUEST_RESET_OK, "");
}

}  // namespace test
}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
