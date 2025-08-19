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
/// @file      tests/VRTE_UT/updatepersistency_UT/updatepersistency_UT.cpp
/// @brief     Unit test of CUpdatePersistency class
/// @copyright Robert Bosch GmbH 2018-2022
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
#include "mocks/bosch/vrte/stm/mock_logging.h"
#include "mocks/bosch/vrte/stm/persistency/mock_ipersistencyhandler.h"

#include <gtest/gtest.h>

using ::testing::_;
using ::testing::DoAll;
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

class CUpdatePersistency_UT : public ::testing::Test
{
protected:
    void SetUp() override {}

    persistency::testing::CMockIPersistencyHandler m_handler;
    CUpdatePersistency                             m_persistency{m_handler};
};

/// <dt>Description</dt><dd>Read persisted update session value which was set to "active".</dd>
/// <dt>Expected result</dt><dd>isUpdateSessionActive returns true.</dd>
TEST_F(CUpdatePersistency_UT, isUpdateSessionActive_persistedTrue_success)
{
    EXPECT_CALL(m_handler, readFromFile(PER_KEY_UPDATE_SESSION, _))
        .Times(1)
        .WillOnce(DoAll(SetArgReferee<1>(PER_VALUE_UPDATE_SESSION_ACTIVE), Return(true)));

    EXPECT_TRUE(m_persistency.isUpdateSessionActive());
}

/// <dt>Description</dt><dd>Read persisted update session value which was set to "inactive".</dd>
/// <dt>Expected result</dt><dd>isUpdateSessionActive returns false.</dd>
TEST_F(CUpdatePersistency_UT, isUpdateSessionActive_persistedTrue_fails)
{
    EXPECT_CALL(m_handler, readFromFile(PER_KEY_UPDATE_SESSION, _))
        .Times(1)
        .WillOnce(DoAll(SetArgReferee<1>(PER_VALUE_UPDATE_SESSION_INACTIVE), Return(true)));

    EXPECT_FALSE(m_persistency.isUpdateSessionActive());
}

/// <dt>Description</dt><dd>Read persisted update session but readFromFile() fails.</dd>
/// <dt>Expected result</dt><dd>isUpdateSessionActive returns false and an error trace is generated.</dd>
TEST_F(CUpdatePersistency_UT, isUpdateSessionActive_persistedFalse_fails)
{
    EXPECT_CALL(m_handler, readFromFile(PER_KEY_UPDATE_SESSION, _)).Times(1).WillOnce(Return(false));

    bosch::vrte::stm::testing::CCaptureTraces traces;
    EXPECT_FALSE(m_persistency.isUpdateSessionActive());
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "Error reading"));
}

/// <dt>Description</dt><dd>Call clear()</dd>
/// <dt>Expected result</dt><dd>Update session is passed according to given parameter and verify update list is set to
/// "null".</dd>
TEST_F(CUpdatePersistency_UT, clear_writeToFileSucceeds_valuesPassed)
{
    EXPECT_CALL(m_handler, writeToFile(PER_KEY_UPDATE_SESSION, PER_VALUE_UPDATE_SESSION_ACTIVE))
        .Times(1)
        .WillOnce(Return(true));
    EXPECT_CALL(m_handler, writeToFile(PER_KEY_VERIFY_UPDATE, "null")).Times(1).WillOnce(Return(true));
    EXPECT_CALL(m_handler, flush()).Times(1);

    m_persistency.clear(true);

    EXPECT_CALL(m_handler, writeToFile(PER_KEY_UPDATE_SESSION, PER_VALUE_UPDATE_SESSION_INACTIVE))
        .Times(1)
        .WillOnce(Return(true));
    EXPECT_CALL(m_handler, writeToFile(PER_KEY_VERIFY_UPDATE, "null")).Times(1).WillOnce(Return(true));
    EXPECT_CALL(m_handler, flush()).Times(1);

    m_persistency.clear(false);
}

/// <dt>Description</dt><dd>Call clear() but writeToFile fails.</dd>
/// <dt>Expected result</dt><dd>Error traces are generated.</dd>
TEST_F(CUpdatePersistency_UT, clear_writeToFileFailsOnce_errorTrace)
{
    {
        EXPECT_CALL(m_handler, writeToFile(PER_KEY_UPDATE_SESSION, PER_VALUE_UPDATE_SESSION_ACTIVE))
            .Times(1)
            .WillOnce(Return(false));
        EXPECT_CALL(m_handler, writeToFile(PER_KEY_VERIFY_UPDATE, "null")).Times(1).WillOnce(Return(false));
        EXPECT_CALL(m_handler, flush()).Times(1);

        bosch::vrte::stm::testing::CCaptureTraces traces;
        m_persistency.clear(true);
        EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "Error writing"));
    }

    {
        EXPECT_CALL(m_handler, writeToFile(PER_KEY_UPDATE_SESSION, PER_VALUE_UPDATE_SESSION_ACTIVE))
            .Times(1)
            .WillOnce(Return(true));
        EXPECT_CALL(m_handler, writeToFile(PER_KEY_VERIFY_UPDATE, "null")).Times(1).WillOnce(Return(false));
        EXPECT_CALL(m_handler, flush()).Times(1);

        bosch::vrte::stm::testing::CCaptureTraces traces;
        m_persistency.clear(true);
        EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "Error writing"));
    }
}

/// <dt>Description</dt><dd>Call addVerifyUpdateFGs but readFromFile() fails.</dd>
/// <dt>Expected result</dt><dd>Error traces are generated.</dd>
TEST_F(CUpdatePersistency_UT, addVerifyUpdateFGs_readFromFileFails_errorTrace)
{
    EXPECT_CALL(m_handler, readFromFile(PER_KEY_VERIFY_UPDATE, _)).Times(1).WillOnce(Return(false));
    EXPECT_CALL(m_handler, writeToFile(_, _)).Times(0);

    bosch::vrte::stm::testing::CCaptureTraces traces;
    m_persistency.addVerifyUpdateFGs({"foobar"});
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "Error reading"));
}

/// <dt>Description</dt><dd>Call addVerifyUpdateFGs and existing value for list is "null" or empty.</dd>
/// <dt>Expected result</dt><dd>"null" not part of verify fg list.</dd>
TEST_F(CUpdatePersistency_UT, addVerifyUpdateFGs_valNull_foobarWritten)
{
    EXPECT_CALL(m_handler, readFromFile(PER_KEY_VERIFY_UPDATE, _))
        .Times(1)
        .WillOnce(DoAll(SetArgReferee<1>("null"), Return(true)));
    EXPECT_CALL(m_handler, writeToFile(PER_KEY_VERIFY_UPDATE, "foobar")).Times(1).WillOnce(Return(true));
    EXPECT_CALL(m_handler, flush()).Times(1);

    m_persistency.addVerifyUpdateFGs({"foobar"});

    EXPECT_CALL(m_handler, readFromFile(PER_KEY_VERIFY_UPDATE, _))
        .Times(1)
        .WillOnce(DoAll(SetArgReferee<1>(std::string()), Return(true)));
    EXPECT_CALL(m_handler, writeToFile(PER_KEY_VERIFY_UPDATE, "foobar")).Times(1).WillOnce(Return(true));
    EXPECT_CALL(m_handler, flush()).Times(1);

    m_persistency.addVerifyUpdateFGs({"foobar"});

    EXPECT_CALL(m_handler, readFromFile(PER_KEY_VERIFY_UPDATE, _))
        .Times(1)
        .WillOnce(DoAll(SetArgReferee<1>(""), Return(true)));
    EXPECT_CALL(m_handler, writeToFile(PER_KEY_VERIFY_UPDATE, "foobar")).Times(1).WillOnce(Return(true));
    EXPECT_CALL(m_handler, flush()).Times(1);

    m_persistency.addVerifyUpdateFGs({"foobar"});
}

/// <dt>Description</dt><dd>Call addVerifyUpdateFGs with an existing list of function groups.</dd>
/// <dt>Expected result</dt><dd>verify update list correct is appended to existing fgs.</dd>
TEST_F(CUpdatePersistency_UT, addVerifyUpdateFGs_existingFgList_joinedList)
{
    EXPECT_CALL(m_handler, readFromFile(PER_KEY_VERIFY_UPDATE, _))
        .Times(1)
        .WillOnce(DoAll(SetArgReferee<1>("foo"), Return(true)));
    EXPECT_CALL(m_handler,
                writeToFile(PER_KEY_VERIFY_UPDATE, JoinStrings({"foo", "foobar"}, FUNCTION_GROUP_LIST_DELIMITER)))
        .Times(1)
        .WillOnce(Return(true));
    EXPECT_CALL(m_handler, flush()).Times(1);

    m_persistency.addVerifyUpdateFGs({"foobar"});

    EXPECT_CALL(m_handler, readFromFile(PER_KEY_VERIFY_UPDATE, _))
        .Times(1)
        .WillOnce(DoAll(SetArgReferee<1>(JoinStrings({"foo", "bar"}, FUNCTION_GROUP_LIST_DELIMITER)), Return(true)));
    EXPECT_CALL(m_handler, writeToFile(PER_KEY_VERIFY_UPDATE,
                                       JoinStrings({"foo", "bar", "foobar"}, FUNCTION_GROUP_LIST_DELIMITER)))
        .Times(1)
        .WillOnce(Return(true));
    EXPECT_CALL(m_handler, flush()).Times(1);

    m_persistency.addVerifyUpdateFGs({"foobar"});

    EXPECT_CALL(m_handler, readFromFile(PER_KEY_VERIFY_UPDATE, _))
        .Times(1)
        .WillOnce(DoAll(SetArgReferee<1>(JoinStrings({"foo", "bar"}, FUNCTION_GROUP_LIST_DELIMITER)), Return(true)));
    EXPECT_CALL(m_handler, writeToFile(PER_KEY_VERIFY_UPDATE, JoinStrings({"foo", "bar", "foobar1", "foobar2"},
                                                                          FUNCTION_GROUP_LIST_DELIMITER)))
        .Times(1)
        .WillOnce(Return(true));
    EXPECT_CALL(m_handler, flush()).Times(1);

    m_persistency.addVerifyUpdateFGs({"foobar1,"
                                      "foobar2"});
}

/// <dt>Description</dt><dd>Call addVerifyUpdateFGs but writeToFile fails.</dd>
/// <dt>Expected result</dt><dd>An error trace is being generated.</dd>
TEST_F(CUpdatePersistency_UT, addVerifyUpdateFGs_writeToFileFails_errorTrace)
{
    EXPECT_CALL(m_handler, readFromFile(PER_KEY_VERIFY_UPDATE, _))
        .Times(1)
        .WillOnce(DoAll(SetArgReferee<1>("foo"), Return(true)));
    EXPECT_CALL(m_handler,
                writeToFile(PER_KEY_VERIFY_UPDATE, JoinStrings({"foo", "foobar"}, FUNCTION_GROUP_LIST_DELIMITER)))
        .Times(1)
        .WillOnce(Return(false));
    EXPECT_CALL(m_handler, flush()).Times(1);

    bosch::vrte::stm::testing::CCaptureTraces traces;
    m_persistency.addVerifyUpdateFGs({"foobar"});
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "Error writing"));
}

/// <dt>Description</dt><dd>Call getVerifyUpdateFGs but readFromFile fails.</dd>
/// <dt>Expected result</dt><dd>An error trace is being generated.</dd>
TEST_F(CUpdatePersistency_UT, getVerifyUpdateFGs_readFromFileFails_errorTrace)
{
    EXPECT_CALL(m_handler, readFromFile(PER_KEY_VERIFY_UPDATE, _)).Times(1).WillOnce(Return(false));

    bosch::vrte::stm::testing::CCaptureTraces traces;
    EXPECT_TRUE(m_persistency.getVerifyUpdateFGs().empty());
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "Error reading"));
}

/// <dt>Description</dt><dd>Call getVerifyUpdateFGs with value beeing empty.</dd>
/// <dt>Expected result</dt><dd>Returns an empty list.</dd>
TEST_F(CUpdatePersistency_UT, getVerifyUpdateFGs_valEmpty_emptyList)
{
    EXPECT_CALL(m_handler, readFromFile(PER_KEY_VERIFY_UPDATE, _))
        .Times(1)
        .WillOnce(DoAll(SetArgReferee<1>("null"), Return(true)));

    EXPECT_TRUE(m_persistency.getVerifyUpdateFGs().empty());

    EXPECT_CALL(m_handler, readFromFile(PER_KEY_VERIFY_UPDATE, _))
        .Times(1)
        .WillOnce(DoAll(SetArgReferee<1>(""), Return(true)));

    EXPECT_TRUE(m_persistency.getVerifyUpdateFGs().empty());

    EXPECT_CALL(m_handler, readFromFile(PER_KEY_VERIFY_UPDATE, _))
        .Times(1)
        .WillOnce(DoAll(SetArgReferee<1>(std::string()), Return(true)));

    EXPECT_TRUE(m_persistency.getVerifyUpdateFGs().empty());
}

/// <dt>Description</dt><dd>Call getVerifyUpdateFGs with value containing a list of two function groups.</dd>
/// <dt>Expected result</dt><dd>Returns a list of two function groups.</dd>
TEST_F(CUpdatePersistency_UT, getVerifyUpdateFGs_validList_validList)
{
    EXPECT_CALL(m_handler, readFromFile(PER_KEY_VERIFY_UPDATE, _))
        .Times(1)
        .WillOnce(DoAll(SetArgReferee<1>(JoinStrings({"foo", "bar"}, FUNCTION_GROUP_LIST_DELIMITER)), Return(true)));

    auto vec = m_persistency.getVerifyUpdateFGs();
    EXPECT_EQ(vec.size(), 2);
    EXPECT_STREQ(vec[0].c_str(), "foo");
    EXPECT_STREQ(vec[1].c_str(), "bar");
}

}  // namespace test
}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
