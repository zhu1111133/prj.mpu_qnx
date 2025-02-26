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
/// @file      tests/VRTE_UT/updatepersistency_UT/updatepersistency_UT.cpp
/// @brief     Unit test of CUpdatePersistency class
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the CUpdatePersistency class.</ts_dd>

#include "external_interfaces/update_request/updatepersistency.hpp"

#include "bosch/vrte/stm/event.hpp"
#include "bosch/vrte/stm/processconfig.hpp"  // check
#include "bosch/vrte/stm/stringutils.hpp"
#include "bosch/vrte/stm/types.hpp"

// Mocks
#include "ara/core/mock_abort.hpp"
#include "bosch/vrte/stm/ecucfg/mock_flatcfg.hpp"
#include "bosch/vrte/stm/ecucfg/mock_nmconfig.hpp"
#include "bosch/vrte/stm/mock_tracing.hpp"
#include "bosch/vrte/stm/mock_logging.hpp"
#include "bosch/vrte/stm/mock_stringutils.hpp"
#include "bosch/vrte/stm/persistency/mock_ipersistencyhandler.hpp"

#include <gtest/gtest.h>
using ::testing::_;
using ::testing::AnyNumber;
using ::testing::DoAll;
using ::testing::HasSubstr;
using ::testing::Return;
using ::testing::SetArgReferee;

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

/// @defgroup CUpdatePersistency_Test CUpdatePersistency unit Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CUpdatePersistency_UT
///     :id: TS_UNIT_CUpdatePersistency_UT
///     :tags: test_req_based, test_equi_class
///
///     Tests persistency initialization and functions during update session during OK and NOK cases
///
///     .. doxygengroup:: CUpdatePersistency_Test_Cases
///         :project: stm-aap-state-manager-project-shared-platform
/// @endverbatim
class CUpdatePersistency_UT : public StateManagementTest
{
protected:
    void SetUp() override
    {
        EXPECT_CALL(*g_mockCLogger, Init(_, _)).Times(AnyNumber());
        EXPECT_CALL(*g_mockCLogger, trace(_, _, _)).Times(AnyNumber());
    }

    persistency::CIPersistencyHandlerMockDelegate m_handler;
    CUpdatePersistency                            m_persistency{m_handler};
};

/// @addtogroup CUpdatePersistency_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: isUpdateSessionActive_persistedTrue_success**
/// 
/// Description: 
///       Read persisted update session value which was set to "active".
/// Expected Result:
///       isUpdateSessionActive returns true.
///
/// @endverbatim
TEST_F(CUpdatePersistency_UT, isUpdateSessionActive_persistedTrue_success)
{
    EXPECT_CALL(*persistency::g_mockCIPersistencyHandler, readFromFile(String(PER_KEY_UPDATE_SESSION), _))
        .Times(1)
        .WillOnce(DoAll(SetArgReferee<1>(String(PER_VALUE_UPDATE_SESSION_ACTIVE)), Return(true)));

    EXPECT_TRUE(m_persistency.isUpdateSessionActive());
}

/// @addtogroup CUpdatePersistency_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: isUpdateSessionActive_persistedTrue_fails**
/// 
/// Description: 
///       Read persisted update session value which was set to "inactive".
/// Expected Result:
///       isUpdateSessionActive returns false.
///
/// @endverbatim
TEST_F(CUpdatePersistency_UT, isUpdateSessionActive_persistedTrue_fails)
{
    EXPECT_CALL(*persistency::g_mockCIPersistencyHandler, readFromFile(String(PER_KEY_UPDATE_SESSION), _))
        .Times(1)
        .WillOnce(DoAll(SetArgReferee<1>(String(PER_VALUE_UPDATE_SESSION_INACTIVE)), Return(true)));

    EXPECT_FALSE(m_persistency.isUpdateSessionActive());
}

/// @addtogroup CUpdatePersistency_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: isUpdateSessionActive_persistedFalse_fails**
/// 
/// Description: 
///       Read persisted update session but readFromFile() fails.
/// Expected Result:
///       isUpdateSessionActive returns false and an error trace is generated.
///
/// @endverbatim
TEST_F(CUpdatePersistency_UT, isUpdateSessionActive_persistedFalse_fails)
{
    EXPECT_CALL(*persistency::g_mockCIPersistencyHandler, readFromFile(String(PER_KEY_UPDATE_SESSION), _)).Times(1).WillOnce(Return(false));
    bosch::vrte::stm::testing::CCaptureTraces traces;
    EXPECT_FALSE(m_persistency.isUpdateSessionActive());
}

/// @addtogroup CUpdatePersistency_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: clear_writeToFileSucceeds_valuesPassed**
/// 
/// Description: 
///       Call clear()
/// Expected Result:
///       Update session is passed according to given parameter and verify update list is set to
/// "null".
///
/// @endverbatim
TEST_F(CUpdatePersistency_UT, clear_writeToFileSucceeds_valuesPassed)
{
    EXPECT_CALL(*persistency::g_mockCIPersistencyHandler, writeToFile(String(PER_KEY_UPDATE_SESSION), String(PER_VALUE_UPDATE_SESSION_ACTIVE)))
        .WillOnce(Return(true));
    EXPECT_CALL(*persistency::g_mockCIPersistencyHandler, flush());

    m_persistency.clear(true);

    EXPECT_CALL(*persistency::g_mockCIPersistencyHandler, writeToFile(String(PER_KEY_UPDATE_SESSION), String(PER_VALUE_UPDATE_SESSION_INACTIVE)))
        .WillOnce(Return(true));
    EXPECT_CALL(*persistency::g_mockCIPersistencyHandler, flush());

    m_persistency.clear(false);
}

/// @addtogroup CUpdatePersistency_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: clear_writeToFileFailsOnce_errorTrace**
/// 
/// Description: 
///       Call clear() but writeToFile fails.
/// Expected Result:
///       Error traces are generated.
///
/// @endverbatim
TEST_F(CUpdatePersistency_UT, clear_writeToFileFailsOnce_errorTrace)
{
    {
        EXPECT_CALL(*persistency::g_mockCIPersistencyHandler, writeToFile(String(PER_KEY_UPDATE_SESSION), String(PER_VALUE_UPDATE_SESSION_ACTIVE)))
            .Times(1)
            .WillOnce(Return(false));

        EXPECT_CALL(*g_mockCLogger, trace(_, CLogger::LogLevel::Error, HasSubstr("Error writing"))).Times(1);
        m_persistency.clear(true);
    }
}

TEST_F(CUpdatePersistency_UT, isInitPerSuccess)
{
    EXPECT_CALL(*persistency::g_mockCIPersistencyHandler, isInitializedSuccess()).WillOnce(Return(false)).WillOnce(Return(true));
    EXPECT_FALSE(m_persistency.isInitPerSuccess());
    EXPECT_TRUE(m_persistency.isInitPerSuccess());
}

}  // namespace test
}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
