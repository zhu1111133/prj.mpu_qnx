//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/sehecurstreqimpl_UT/sehecurstreqimpl_UT.cpp
/// @brief     Unit test of CSehEcuRstReqImpl
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the CSehEcuRstReqImpl class.</ts_dd>
#include "bosch/vrte/stm/ecucfg/mock_ciconfigmanager.hpp"
#include "bosch/vrte/stm/eh/mock_ieventhandler.hpp"
#include "bosch/vrte/stm/event.hpp"
#include "bosch/vrte/stm/mock_eventloop.hpp"
#include "bosch/vrte/stm/mock_logging.hpp"
#include "bosch/vrte/stm/mock_event.hpp"
#include "bosch/vrte/stm/mock_stringutils.hpp"

#define private public
#define protected public
#include "eh/seh_ecuresetrequest/sehecurstreqimpl.hpp"
#undef private
#undef protected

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

/// @defgroup CSehEcuRstReqImpl_Test CSehEcuRstReqImpl unit Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CSehEcuRstReqImpl_UT
///     :id: TS_UNIT_CSehEcuRstReqImpl_UT
///     :tags: test_interface
///
///     Tests implementation of SehEcuRstReqImpl with different reset request types under different scenarios.
///
///     .. doxygengroup:: CSehEcuRstReqImpl_Test_Cases
///         :project: stm-aap-state-manager-project-shared-platform
/// @endverbatim
class CSehEcuRstReqImpl_UT : public StateManagementTest
{
protected:
    /// @brief Create an interface object.
    std::shared_ptr<CSehEcuRstReqImpl> create()
    {
        EXPECT_CALL(*g_mockCEventLoop, start()).Times(1);
        EXPECT_CALL(*g_mockCLogger, trace(_, _, _)).Times(::testing::AnyNumber());
        EXPECT_CALL(*g_mockCLogger, Init(_, _)).Times(::testing::AnyNumber());
        // The constructor will always register at EH and call Offer
        EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _))
            .Times(1)
            .WillOnce(Return(EStdReturnType::OK));
        EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _))
            .Times(1)
            .WillOnce(Return(EStdReturnType::OK));

        return std::make_shared<CSehEcuRstReqImpl>(m_eh, m_ecucfg);
    }

    eh::CIEventHandlerMockDelegate      m_eh;
    ecucfg::CIConfigManagerMockDelegate m_ecucfg;
};

/// @addtogroup CSehEcuRstReqImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: createEcuResetSehInstance**
///
/// Description:
///       Create EcuReset request instance for SEH
/// Expected Result:
///       EcuResetRequest instance is created and offered for SEH
///
/// @endverbatim
TEST_F(CSehEcuRstReqImpl_UT, createEcuResetSehInstance)
{
    auto testObj = create();
}

/// @addtogroup CSehEcuRstReqImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: sehRegistrationFailed**
///
/// Description:
///       Failed to register at SEH
/// Expected Result:
///       SEh Registration failed
///
/// @endverbatim
TEST_F(CSehEcuRstReqImpl_UT, sehRegistrationFailed)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::NOT_OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _))
        .Times(1)
        .WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*g_mockCEventLoop, start()).Times(1);
    EXPECT_CALL(*g_mockCLogger, trace(_, _, _)).Times(::testing::AnyNumber());
    EXPECT_CALL(*g_mockCLogger, Init(_, _)).Times(::testing::AnyNumber());

    auto testObj = std::make_shared<CSehEcuRstReqImpl>(m_eh, m_ecucfg);
}

/// @addtogroup CSehEcuRstReqImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: softResetRequestAccepted**
///
/// Description:
///       Request ResetRequestType::kSoftReset accepted
/// Expected Result:
///       Request is accepted by stm and notified to the client
///
/// @endverbatim
TEST_F(CSehEcuRstReqImpl_UT, softResetRequestAccepted)
{
    Vector<ecucfg::FunctionGroupInfo> fgInfo{
        {"DefaultFG", "/DefaultFG", "Off", {"Off", "On"}, {}, true},
        {"MachineFG", "/MachineFG", "Startup", {"Off, Restart, RestartOS, Shutdown, ShutdownOS, Startup"}, {}, true},
        {"UpdateFG", "/UpdateFG", "Off", {"Off", "On"}, {}, true}};

    auto testObj = create();
    EXPECT_CALL(*ecucfg::mockCIConfigManagerPtr, getFGDataInfoList()).Times(1).WillOnce(Return(fgInfo));

    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_EH_OSM_REQUEST_STATE_DIAGNOSTICRESET, bosch::vrte::stm::String("")));
    testObj->handleEvent(EV_EH_ECURR_REQUEST, "0");

    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_ECURR_ACCEPTED, bosch::vrte::stm::String("")));
    testObj->handleEvent(EV_OSM_REQUEST_RESET_OK, "");
}

/// @addtogroup CSehEcuRstReqImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: softResetRequestNotAccepted**
///
/// Description:
///       Request ResetRequestType::kSoftReset not accepted
/// Expected Result:
///       Request is not accepted by stm and notified to the client
///
/// @endverbatim
TEST_F(CSehEcuRstReqImpl_UT, softResetRequestNotAccepted)
{
    Vector<ecucfg::FunctionGroupInfo> fgInfo{{"DefaultFG", "Off", {"Off", "On"}, {}, true}};

    auto testObj = create();
    EXPECT_CALL(*ecucfg::mockCIConfigManagerPtr, getFGDataInfoList()).Times(1).WillOnce(Return(fgInfo));

    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_EH_OSM_REQUEST_STATE_DIAGNOSTICRESET, bosch::vrte::stm::String("")));
    testObj->handleEvent(EV_EH_ECURR_REQUEST, "0");

    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_ECURR_REJECTED, bosch::vrte::stm::String("")));
    testObj->handleEvent(EV_OSM_REQUEST_RESET_NOK, "");
}

/// @addtogroup CSehEcuRstReqImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: hardResetAccepted**
///
/// Description:
///       Request ResetRequestType::kHardReset
/// Expected Result:
///       Request is accepted by stm and notified to the client
///
/// @endverbatim
TEST_F(CSehEcuRstReqImpl_UT, hardResetAccepted)
{
    auto testObj = create();

    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_EH_OSM_REQUEST_STATE_DIAGNOSTICRESET, bosch::vrte::stm::String("")));
    testObj->handleEvent(EV_EH_ECURR_REQUEST, "1");

    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_ECURR_ACCEPTED, bosch::vrte::stm::String("")));
    testObj->handleEvent(EV_OSM_REQUEST_RESET_OK, "");
}

/// @addtogroup CSehEcuRstReqImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: keyOffOnResetAccepted**
///
/// Description:
///       Request ResetRequestType::kKeyOffOnReset
/// Expected Result:
///       Request is accepted by stm and notified to the client
///
/// @endverbatim
TEST_F(CSehEcuRstReqImpl_UT, keyOffOnResetAccepted)
{
    auto testObj = create();

    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_EH_OSM_REQUEST_STATE_DIAGNOSTICRESET, bosch::vrte::stm::String("")));
    testObj->handleEvent(EV_EH_ECURR_REQUEST, "2");

    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_ECURR_ACCEPTED, bosch::vrte::stm::String("")));
    testObj->handleEvent(EV_OSM_REQUEST_RESET_OK, "");
}

/// @addtogroup CSehEcuRstReqImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: customResetAccepted**
///
/// Description:
///       Request ResetRequestType::kCustomReset
/// Expected Result:
///       Custom Reset Request is not supported
///
/// @endverbatim
TEST_F(CSehEcuRstReqImpl_UT, customResetAccepted)
{
    auto testObj = create();

    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_EH_ECURR_REJECTED, bosch::vrte::stm::String("CustomResetTypeNotSupported")));
    testObj->handleEvent(EV_EH_ECURR_REQUEST, "3");
}

/// @addtogroup CSehEcuRstReqImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: unknownResetReqtype**
///
/// Description:
///       Request ResetRequestType unknown
/// Expected Result:
///       Unknown Reset Type Not Supported 
///
/// @endverbatim
TEST_F(CSehEcuRstReqImpl_UT, unknownResetReqtype)
{
    auto testObj = create();

    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_EH_ECURR_REJECTED, bosch::vrte::stm::String("ResetTypeNotSupported")));
    testObj->handleEvent(EV_EH_ECURR_REQUEST, "4");
}

/// @addtogroup CSehEcuRstReqImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: executeSehResetRequestSuccess**
///
/// Description:
///       Execute Reset Successfully
/// Expected Result:
///       EV_EH_ECURR_EXEC_RESET is sent to SEH and set FG state successfully 
///
/// @endverbatim
TEST_F(CSehEcuRstReqImpl_UT, executeSehResetRequestSuccess)
{
    Vector<ecucfg::FunctionGroupInfo> fgInfo{{"DefaultFG", "Off", {"Off", "On"}, {}, true}};

    auto testObj = create();

    EXPECT_CALL(*ecucfg::mockCIConfigManagerPtr, getFGDataInfoList()).Times(1).WillOnce(Return(fgInfo));
    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_EH_OSM_REQUEST_STATE_DIAGNOSTICRESET, bosch::vrte::stm::String("")));
    testObj->handleEvent(EV_EH_ECURR_REQUEST, "0");

    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_ECURR_ACCEPTED, bosch::vrte::stm::String("")));
    testObj->handleEvent(EV_OSM_REQUEST_RESET_OK, "");

    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_SET_FG_STATE, bosch::vrte::stm::String("DefaultFG;Off")));
    testObj->handleEvent(EV_EH_ECURR_EXEC_RESET, "");

    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_ECURR_EXEC_RESET_DONE, bosch::vrte::stm::String("")));
    testObj->handleEvent(EV_FGM_SET_FG_STATE_SUCCESS, "DefaultFG,WrongFg;Off");
}

/// @addtogroup CSehEcuRstReqImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: executeSehResetRequestInvalid**
///
/// Description:
///       Execute Reset Request with Invalid FG state
/// Expected Result:
///       EV_EH_ECURR_EXEC_RESET is sent to SEH and FG state set failed
///
/// @endverbatim
TEST_F(CSehEcuRstReqImpl_UT, executeSehResetRequestInvalid)
{
    Vector<ecucfg::FunctionGroupInfo> fgInfo{{"DefaultFG", "Off", {"Off", "On"}, {}, true}};

    auto testObj = create();

    EXPECT_CALL(*ecucfg::mockCIConfigManagerPtr, getFGDataInfoList()).Times(1).WillOnce(Return(fgInfo));
    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_EH_OSM_REQUEST_STATE_DIAGNOSTICRESET, bosch::vrte::stm::String("")));
    testObj->handleEvent(EV_EH_ECURR_REQUEST, "0");

    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_ECURR_ACCEPTED, bosch::vrte::stm::String("")));
    testObj->handleEvent(EV_OSM_REQUEST_RESET_OK, "");

    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_SET_FG_STATE, bosch::vrte::stm::String("DefaultFG;Off")));
    testObj->handleEvent(EV_EH_ECURR_EXEC_RESET, "");

    // No event response
    testObj->handleEvent(EV_FGM_SET_FG_STATE_INVALID, "");

    // No event response
    testObj->handleEvent(EV_FGM_SET_FG_STATE_SUCCESS, "DefaultFG;UnknownFg;Off");
}

/// @addtogroup CSehEcuRstReqImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: executeSehResetRequestWhenRequestResetFail**
///
/// Description:
///       Execute Reset when Reset Request fail
/// Expected Result:
///       Execute reset is not possible, ResetRequest call wasn't successfull
///
/// @endverbatim
TEST_F(CSehEcuRstReqImpl_UT, executeSehResetRequestWhenRequestResetFail)
{
    Vector<ecucfg::FunctionGroupInfo> fgInfo{{"DefaultFG", "Off", {"Off", "On"}, {}, true}};

    auto testObj = create();

    EXPECT_CALL(*ecucfg::mockCIConfigManagerPtr, getFGDataInfoList()).Times(1).WillOnce(Return(fgInfo));
    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_EH_OSM_REQUEST_STATE_DIAGNOSTICRESET, bosch::vrte::stm::String("")));
    testObj->handleEvent(EV_EH_ECURR_REQUEST, "0");

    // Trigger response in a separate thread
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_ECURR_REJECTED, bosch::vrte::stm::String("")));
    testObj->handleEvent(EV_OSM_REQUEST_RESET_NOK, "");

    // No event response
    testObj->handleEvent(EV_EH_ECURR_EXEC_RESET, "");

    // No event response
    testObj->handleEvent(EV_FGM_SET_FG_STATE_SUCCESS, "DefaultFG;Off");
}

/// @addtogroup CSehEcuRstReqImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: executeSetFgStateInvalid**
///
/// Description:
///       Request FG Set State Invalid
/// Expected Result:
///       Handle Set FG state Invalid when osm state is not DIAGNOSTICRESET
///
/// @endverbatim
TEST_F(CSehEcuRstReqImpl_UT, executeSetFgStateInvalid)
{
    auto testObj = create();

    // No event response
    testObj->handleEvent(EV_FGM_SET_FG_STATE_INVALID, "");
}

/// @addtogroup CSehEcuRstReqImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: unknownStateTest**
///
/// Description:
///       Request FG Set State unknown
/// Expected Result:
///       Handle default event switch case
///
/// @endverbatim
TEST_F(CSehEcuRstReqImpl_UT, unknownStateTest)
{
    auto testObj = create();

    // No event response
    testObj->handleEvent(EV_FGM_SET_FG_STATE_FAIL, "");
    testObj->m_exeResetState = true;
    testObj->handleEvent(EV_FGM_SET_FG_STATE_FAIL, "");
}

/// @addtogroup CSehEcuRstReqImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: checkExecuteResetSehFailedFgState**
///
/// Description:
///       Check Execute Reset with not supported set FG state
/// Expected Result:
///       EV_EH_ECURR_EXEC_RESET is sent to SEH with not supported FG state
///
/// @endverbatim
TEST_F(CSehEcuRstReqImpl_UT, checkExecuteResetSehFailedFgState)
{
    Vector<ecucfg::FunctionGroupInfo> fgInfo{{"DefaultFG", "Off", {"Off", "On"}, {}, true}};

    auto testObj = create();

    EXPECT_CALL(*ecucfg::mockCIConfigManagerPtr, getFGDataInfoList()).Times(1).WillOnce(Return(fgInfo));
    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_EH_OSM_REQUEST_STATE_DIAGNOSTICRESET, bosch::vrte::stm::String("")));
    testObj->handleEvent(EV_EH_ECURR_REQUEST, "0");

    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_ECURR_ACCEPTED, bosch::vrte::stm::String("")));
    testObj->handleEvent(EV_OSM_REQUEST_RESET_OK, "");

    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_SET_FG_STATE, bosch::vrte::stm::String("DefaultFG;Off")));
    testObj->handleEvent(EV_EH_ECURR_EXEC_RESET, "");
    testObj->handleEvent(EV_FGM_SET_FG_STATE_SUCCESS, "DefaultFG;On");
}

/// @addtogroup CSehEcuRstReqImpl_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: acceptEventFromEhWithResetOk**
///
/// Description:
///       Accept event from even handler with reset ok event
/// Expected Result:
///       Handle accepted event
///
/// @endverbatim
TEST_F(CSehEcuRstReqImpl_UT, acceptEventFromEhWithResetOk)
{
    auto testObj = create();

    EXPECT_CALL(*g_mockCEventLoop, push(EV_OSM_REQUEST_RESET_OK, _)).Times(1);
    testObj->acceptEventFromEh(EV_OSM_REQUEST_RESET_OK, "");
}

TEST_F(CSehEcuRstReqImpl_UT, checkFgsToResetFailed)
{
    auto testObj = create();
    EXPECT_FALSE(testObj->checkFgsToReset("DefaultFG"));
}

}  // namespace test
}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
