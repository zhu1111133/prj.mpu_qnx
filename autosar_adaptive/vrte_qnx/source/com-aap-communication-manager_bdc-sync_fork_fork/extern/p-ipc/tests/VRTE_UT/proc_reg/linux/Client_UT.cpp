//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Mockins
#include "mockins/pipc/linux/UdsConnection.hpp"

// Unit under Test
#define private public
#define protected public
#include "Client.cpp"
#undef private
#undef protected

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using namespace ::testing;
using namespace pipc;
using namespace proc_reg;

namespace test
{
namespace proc_reg_ut
{
/// @defgroup Linux_Client_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Linux_Client_UT
///     :id: TS_UT_Linux_Client
///     :status: accepted
///     :tests: SC_PIPC_PROC_REG
///     :tags: test_interface, test_equi_class
///
///     *Extended test techniques rationale*
///
///         pipc::ReturnCode pipc::proc_reg::Client::sendRequest(const pipc::proc_reg::ClientMsg &reqMsg, pipc::proc_reg::ServerMsg &repMsg)
///             - equi class testing: applicable. Identified equi classes:
///                 - test sendRequest in case of connect error, the return code of sendRequest is not kOk.
///                 - test sendRequest in case of send error, the return code of sendRequest is not kOk.
///                 - test sendRequest in case of recv error, the return code of sendRequest is not kOk.
///                 - test sendRequest in case of success, the return code of sendRequest is kOk.
///             
///             - interface testing: applicable, *sendRequest* is a public method of the class Client and it is tested here.
///
///     .. doxygengroup:: Linux_Client_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class Linux_Client_UT : public ::testing::Test
{
public:
    /** @brief Some messages required for calling sendRequest. */
    ClientMsg clientMsg;
    ServerMsg serverMsg;
    /** @brief Unit under test. */
    Client client;
};

/// @addtogroup Linux_Client_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test sendRequest in case of connect error.**
///
/// **Test Steps**
///     #. Call sendRequest when socket connection fails.
///
/// **Expected Result**
///     #. sendRequest does not return kOk.
///
/// @endverbatim
TEST_F(Linux_Client_UT, sendRequest_Err_connect)
{
    EXPECT_CALL(client.udsConnection_, getFileDescriptor).WillOnce(Return(-1));
    EXPECT_CALL(client.udsConnection_, connect(An<const char*>())).WillOnce(Return(ReturnCode::kGeneralError));
    EXPECT_NE(client.sendRequest(clientMsg, serverMsg), ReturnCode::kOk);
}

/// @addtogroup Linux_Client_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test sendRequest in case of send error.**
///
/// **Test Steps**
///     #. Call sendRequest when send fails with error.
///
/// **Expected Result**
///     #. sendRequest does not return kOk.
///
/// @endverbatim
TEST_F(Linux_Client_UT, sendRequest_Err_send)
{
    EXPECT_CALL(client.udsConnection_, getFileDescriptor).WillOnce(Return(1));
    EXPECT_CALL(client.udsConnection_, send).WillOnce(Return(ReturnCode::kGeneralError));
    EXPECT_NE(client.sendRequest(clientMsg, serverMsg), ReturnCode::kOk);
}

/// @addtogroup Linux_Client_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test sendRequest in case of recv error.**
///
/// **Test Steps**
///     #. Call sendRequest when recv fails with error.
///
/// **Expected Result**
///     #. sendRequest does not return kOk.
///
/// @endverbatim
TEST_F(Linux_Client_UT, sendRequest_Err_recv)
{
    EXPECT_CALL(client.udsConnection_, getFileDescriptor).WillOnce(Return(1));
    EXPECT_CALL(client.udsConnection_, send).WillOnce(Return(ReturnCode::kOk));
    EXPECT_CALL(client.udsConnection_, recv).WillOnce(Return(false));
    EXPECT_NE(client.sendRequest(clientMsg, serverMsg), ReturnCode::kOk);
}

/// @addtogroup Linux_Client_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test sendRequest in case of success.**
///
/// **Test Steps**
///     #. Call sendRequest when it succeeds.
///
/// **Expected Result**
///     #. sendRequest returns kOk.
///
/// @endverbatim
TEST_F(Linux_Client_UT, sendRequest_Ok)
{
    EXPECT_CALL(client.udsConnection_, getFileDescriptor).WillOnce(Return(-1));
    EXPECT_CALL(client.udsConnection_, connect(An<const char*>())).WillOnce(Return(ReturnCode::kOk));
    EXPECT_CALL(client.udsConnection_, send).WillOnce(Return(ReturnCode::kOk));
    EXPECT_CALL(client.udsConnection_, recv).WillOnce(Return(true));
    EXPECT_EQ(client.sendRequest(clientMsg, serverMsg), ReturnCode::kOk);
}

} // namespace proc_reg_ut
} // namespace test
