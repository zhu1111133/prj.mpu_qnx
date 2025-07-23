// Mockins
//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023-2024, ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "mockins/pipc/pimp/Socket.hpp"
// Units under Test
#define private public
#define protected public
#include "UserSocket.hpp"
#undef private
#undef protected
#include "pipc/Config.hpp"
#include "pipc/utils/FixedString.hpp"

#include "gtest/gtest.h"

#define PIPC_EXPECT_OK(expr) EXPECT_EQ((expr), pipc::ReturnCode::kOk)
#define PIPC_EXPECT_GENERAL_ERROR(expr) EXPECT_EQ((expr), pipc::ReturnCode::kGeneralError)

namespace test
{
/// @defgroup Mock_SocketWithNotifier_UT_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Mock_SocketWithNotifier_UT
///     :id: TS_Mock_SocketWithNotifier_UT
///     :status: accepted
///     :tests: SB_LIB_PIPC
///     :tags: test_interface
///
///     **Test Design**
///
///         This test is about checking the functionalities of the socket (with and without notifier) objects that are defined as mocks.
///         Main operations that are checked are about the getter function of retrieving the internal underlying file descriptor of the object,
///         the getter of the socket name, the getter of the socket connection mode, and of the overflow flag. Most of the getters that are being
///         tested are const but also standard (non-const) functions.
///
///     .. doxygengroup:: Mock_SocketWithNotifier_UT_Test_Cases
///        :project: PIPC
///
/// @endverbatim
class Mock_SocketWithNotifier_UT : public testing::Test
{
public:
    /** @brief Name of the socket. */
    utils::FixedString<16> name{"MySocket"};
    mode_t mode;
    UserSocket usersocket;
};

/// @addtogroup Mock_SocketWithNotifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The const getFd method of the object works as intended.**
///
/// **Test Steps**
///     #. Set, for the current case, the underlying file descriptor value of the object to 42.
///     #. Invoke the getFd method (custom defined, not marked with const) on the socket object. This will fetch the internal underlying file descriptor value of the object.
///     #. Test that the operation is successful.
///
/// **Expected Result:**
///     #. getFd method (custom defined, not marked with const) works as intended on the socket object. It fetches the internal underlying file descriptor value of the object, in this case, 42.
///
/// @endverbatim
TEST_F(Mock_SocketWithNotifier_UT, getFdConst)
{
    EXPECT_CALL(usersocket.trueNotifierSocket, getFd).WillOnce(testing::Return(42U));
    EXPECT_EQ(usersocket.user_getFdConst(), 42);
}

/// @addtogroup Mock_SocketWithNotifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The getFd method of the object works as intended.**
///
/// **Test Steps**
///     #. Set, for the current case, the underlying file descriptor value of the object to 42.
///     #. Invoke the getFd method (custom defined, not marked with const) on the socket object. This will fetch the internal underlying file descriptor value of the object.
///     #. Test that the operation is successful.
///
/// **Expected Result:**
///     #. getFd method (custom defined, not marked with const) works as intended on the socket object. It fetches the internal underlying file descriptor value of the object, in this case, 42.
///
/// @endverbatim
TEST_F(Mock_SocketWithNotifier_UT, getFdNonConst)
{
    EXPECT_CALL(usersocket.trueNotifierSocket, getFd).WillOnce(testing::Return(42U));
    EXPECT_EQ(usersocket.user_getFdNonConst(), 42);
}

/// @addtogroup Mock_SocketWithNotifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The const getName method of the object works as intended.**
///
/// **Test Steps**
///     #. Invoke the getName method (custom defined, marked with const) on the socket object. This will fetch the internal underlying name of the object.
///     #. Test that the operation is successful.
///
/// **Expected Result:**
///     #. getName method (custom defined, marked with const) works as intended on the socket object. It fetches the internal underlying name of the object, in this case, "MySocket".
///
/// @endverbatim
TEST_F(Mock_SocketWithNotifier_UT, getNameConst)
{
    EXPECT_CALL(usersocket.trueNotifierSocket, getName).WillOnce(testing::Return(utils::StringView(name.data())));
    EXPECT_EQ(usersocket.user_getNameConst(), pipc::utils::StringView{"MySocket"});
}

/// @addtogroup Mock_SocketWithNotifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The getName method of the object works as intended.**
///
/// **Test Steps**
///     #. Invoke the getName method (custom defined, not marked with const) on the socket object. This will fetch the internal underlying name of the object.
///     #. Test that the operation is successful.
///
/// **Expected Result:**
///     #. getName method (custom defined, not marked with const) works as intended on the socket object. It fetches the internal underlying name of the object, in this case, "MySocket".
///
/// @endverbatim
TEST_F(Mock_SocketWithNotifier_UT, getNameNonConst)
{
    EXPECT_CALL(usersocket.trueNotifierSocket, getName).WillOnce(testing::Return(utils::StringView(name.data())));
    EXPECT_EQ(usersocket.user_getNameNonConst(), pipc::utils::StringView{"MySocket"});
}

/// @addtogroup Mock_SocketWithNotifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The const getConnectionMode method of the object works as intended.**
///
/// **Test Steps**
///     #. Invoke the getConnectionMode method (custom defined, marked with const) on the socket object. This will fetch the internal underlying connection status of the object (in this case, force it to be ConnectionMode::kStraight, for exemplification).
///     #. Test that the operation is successful.
/// 
/// **Expected Result:**
///     #. getConnectionMode method (custom defined, marked with const) works as intended on the socket object. It fetches the internal underlying connection status of the object, in this case, ConnectionMode::kStraight.
///
/// @endverbatim
TEST_F(Mock_SocketWithNotifier_UT, getConnectionModeConst)
{
    EXPECT_CALL(usersocket.trueNotifierSocket, getConnectionMode()).WillOnce(testing::Return(ConnectionMode::kStraight));
    EXPECT_EQ(usersocket.user_getConnectionModeConst(), ConnectionMode::kStraight);
}

/// @addtogroup Mock_SocketWithNotifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The getConnectionMode method of the object works as intended.**
///
/// **Test Steps**
///     #. Invoke the getConnectionMode method (custom defined, not marked with const) on the socket object. This will fetch the internal underlying connection status of the object (in this case, force it to be ConnectionMode::kStraight, for exemplification).
///     #. Test that the operation is successful.
/// 
/// **Expected Result:**
///     #. getConnectionMode method (custom defined, not marked with const) works as intended on the socket object. It fetches the internal underlying connection status of the object, in this case, ConnectionMode::kStraight.
///
/// @endverbatim
TEST_F(Mock_SocketWithNotifier_UT, getConnectionModeNonConst)
{
    EXPECT_CALL(usersocket.trueNotifierSocket, getConnectionMode()).WillOnce(testing::Return(ConnectionMode::kStraight));
    EXPECT_EQ(usersocket.user_getConnectionModeNonConst(), ConnectionMode::kStraight);
}

/// @addtogroup Mock_SocketWithNotifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The getOverflowFlagDefault method of the object works as intended.**
///
/// **Test Steps**
///     #. Invoke the getOverflowFlagDefault method on the socket object. This will fetch the internal underlying value of the object's overflow flag (in this case, force it to be false, for exemplification).
///     #. Test that the operation is successful.
/// 
/// **Expected Result:**
///     #. getOverflowFlagDefault method works as intended on the socket object. It fetches the internal underlying value of the object's overflow flag of the object, in this case, false.
///
/// @endverbatim
TEST_F(Mock_SocketWithNotifier_UT, getOverFlowFlagDefault)
{
    EXPECT_CALL(usersocket.trueNotifierSocket, getOverflowFlag()).WillOnce(testing::Return(false));
    EXPECT_EQ(usersocket.user_getOverflowFlagDefault(), false);
}

/// @addtogroup Mock_SocketWithNotifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The getOverflowFlagNonDefault method of the object works as intended.**
///
/// **Test Steps**
///     #. Invoke the getOverflowFlagNonDefault method on the socket object. This will fetch the internal underlying value of the object's overflow flag (in this case, force it to be true, for exemplification).
///     #. Test that the operation is successful.
/// 
/// **Expected Result:**
///     #. getOverflowFlagNonDefault method works as intended on the socket object. It fetches the internal underlying value of the object's overflow flag of the object, in this case, true.
///
/// @endverbatim
TEST_F(Mock_SocketWithNotifier_UT, getOverFlowFlagNonDefault)
{
    EXPECT_CALL(usersocket.trueNotifierSocket, getOverflowFlag(true)).WillOnce(testing::Return(true));
    EXPECT_EQ(usersocket.user_getOverflowFlagNonDefault(true), true);
}

/// @addtogroup Mock_SocketWithNotifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The create method (with only the first parameter, name) of the object works as intended.**
///
/// **Test Steps**
///     #. Invoke the create method on the socket object with the desired name. This will create the object with the desired name (that is passed as an argument to the function).
///     #. Test that the operation is successful.
/// 
/// **Expected Result:**
///     #. create method works as intended on the socket object. It creates the object with the desired name (that is passed as an argument to the function).
///
/// @endverbatim
TEST_F(Mock_SocketWithNotifier_UT, create)
{
    EXPECT_CALL(usersocket.trueNotifierSocket, create(name.data())).WillOnce(testing::Return(pipc::ReturnCode::kOk));
    EXPECT_EQ(usersocket.user_createDefault(name.data()), pipc::ReturnCode::kOk);
}

/// @addtogroup Mock_SocketWithNotifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The create method (with both parameters, name and permissions) of the object works as intended.**
///
/// **Test Steps**
///     #. Invoke the create method on the socket object with the desired name and permissions. This will create the object with the desired name and permissions (that are passed as arguments to the function).
///     #. Test that the operation is successful.
/// 
/// **Expected Result:**
///     #. create method works as intended on the socket object. It creates the object with the desired name and permissions (that are passed as arguments to the function).
///
/// @endverbatim
TEST_F(Mock_SocketWithNotifier_UT, createWithParam)
{
    EXPECT_CALL(usersocket.trueNotifierSocket, create(name.data(), mode))
        .WillOnce(testing::Return(pipc::ReturnCode::kOk));
    EXPECT_EQ(usersocket.user_createNonDefault(name.data(), mode), pipc::ReturnCode::kOk);
}

/// @addtogroup Mock_SocketWithNotifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The connect (default, with one parameter) method of the object works as intended.**
///
/// **Test Steps**
///     #. Invoke the connect method on the socket object with the desired parameters. This will connect the object to the desired endpoint if no errors occur (eg. nothing is active on the desired endpoint), but for simplification, strictly for the case of this test, it is assumed that the function works as intended (no errors).
///     #. Test that the operation is successful.
/// 
/// **Expected Result:**
///     #. connect method (the default one, with one parameter) works as intended on the socket object. It connects the object to the desired endpoint if no errors occur.
///
/// @endverbatim
TEST_F(Mock_SocketWithNotifier_UT, connectDefault)
{
    EXPECT_CALL(usersocket.trueNotifierSocket, connect(testing::_)).WillOnce(testing::Return(pipc::ReturnCode::kOk));
    PIPC_EXPECT_OK(usersocket.user_connectDefault(name.data()));
}

/// @addtogroup Mock_SocketWithNotifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The connect (with multiple parameters) method of the object works as intended.**
///
/// **Test Steps**
///     #. Invoke the connect method on the socket object with the desired parameters. This will connect the object to the desired endpoint if no errors occur (eg. nothing is active on the desired endpoint), but for simplification, strictly for the case of this test, it is assumed that the function works as intended (no errors).
///     #. Test that the operation is successful.
/// 
/// **Expected Result:**
///     #. connect method works as intended on the socket object. It connects the object to the desired endpoint if no errors occur.
///
/// @endverbatim
TEST_F(Mock_SocketWithNotifier_UT, connectNonDefault)
{
    EXPECT_CALL(usersocket.trueNotifierSocket, connect(testing::_, testing::_))
        .WillOnce(testing::Return(pipc::ReturnCode::kOk));
    PIPC_EXPECT_OK(usersocket.user_connectNonDefault(name.data(), ConnectionMode::kStraight));
}

/// @addtogroup Mock_SocketWithNotifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The close method of the object works as intended.**
///
/// **Test Steps**
///     #. Invoke the close method on the socket object. This will close the object's underlying file descriptor.
///     #. Test that the operation is successful.
/// 
/// **Expected Result:**
///     #. close method works as intended on the socket object. It closes the object's underlying file descriptor.
///
/// @endverbatim
TEST_F(Mock_SocketWithNotifier_UT, close)
{
    EXPECT_CALL(usersocket.trueNotifierSocket, close());
    PIPC_EXPECT_OK(usersocket.user_close());
}

/// @addtogroup Mock_SocketWithNotifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The try send (both const and non const), try send emplace, try receive, try peek and try pop methods of the object works as intended.**
///
/// **Test Steps**
///     #. Invoke the const try send method on the socket object. This will send a sample on the socket.
///     #. Test that the operation is successful.
///     #. Invoke the try send method on the socket object. This will send a sample on the socket.
///     #. Test that the operation is successful.
///     #. Invoke the try send emplace method on the socket object. This will send a sample on the socket.
///     #. Test that the operation is successful.
///     #. Invoke the try receive method on the socket object. This will receive a sample on the socket. In this case, value received is 42.
///     #. Test that the operation is successful.
///     #. Assert that the received value is 42.
///     #. Invoke the try peek method on the socket object. This will receive a sample on the socket. In this case, value consulted (but not consumed) is 43.
///     #. Test that the operation is successful.
///     #. Assert that the peeked value is 43.
///     #. Invoke the try pop method on the socket object. This will consume the last sample from the socket buffer.
///     #. Test that the operation is successful.
///
/// **Expected Result:**
///     #. Try send (both const and non const methods), try send emplace, try receive, try peek and try pop methods work fine and behave accordingly.
///
/// @endverbatim
TEST_F(Mock_SocketWithNotifier_UT, SendandReceive)
{
    // trySend
    EXPECT_CALL(usersocket.trueNotifierSocket, trySend_).WillOnce(testing::Return(pipc::ReturnCode::kOk));
    PIPC_EXPECT_OK(usersocket.user_trySendConst());
    EXPECT_CALL(usersocket.trueNotifierSocket, trySend_).WillOnce(testing::Return(pipc::ReturnCode::kOk));
    PIPC_EXPECT_OK(usersocket.user_trySendNonConst());

    // trySendEmplace
    EXPECT_CALL(usersocket.trueNotifierSocket, trySendEmplace_).WillOnce(testing::Return(pipc::ReturnCode::kOk));
    PIPC_EXPECT_OK(usersocket.user_trySendEmplace());

    // tryReceive
    usersocket.tmp = 0;
    EXPECT_CALL(usersocket.trueNotifierSocket, tryReceive_).WillOnce([&](auto value) {
        *(reinterpret_cast<uint64_t*>(value)) = 42;
        return pipc::ReturnCode::kOk;
    });
    PIPC_EXPECT_OK(usersocket.user_tryReceive());
    EXPECT_EQ(usersocket.tmp, 42);

    // tryPeek
    usersocket.val = 0;
    EXPECT_CALL(usersocket.trueNotifierSocket, tryPeek_).WillOnce([&](auto value) {
        *(reinterpret_cast<uint64_t*>(value)) = 43;

        return pipc::ReturnCode::kOk;
    });
    PIPC_EXPECT_OK(usersocket.user_tryPeek());
    EXPECT_EQ(usersocket.val, 43);

    // tryPop
    EXPECT_CALL(usersocket.trueNotifierSocket, tryPop).WillOnce(testing::Return(pipc::ReturnCode::kOk));
    PIPC_EXPECT_OK(usersocket.user_tryPop());
}

/// @addtogroup Mock_SocketWithNotifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The close method of the object works as intended.**
///
/// **Test Steps**
///     #. Invoke the notifySelf method on the socket object. This will notify the notifier socket.
///     #. Test that the operation is successful.
///     #. Invoke the wait method on the socket object. This will wait on the notifier socket to be notified.
///     #. Test that the operation is successful.
///
/// **Expected Result:**
///     #. notifySelf and wait methods work as intended on the socket object. They are used for synchronization, namely for notification and for pending busy waiting of the notification to occur.
///
/// @endverbatim
TEST_F(Mock_SocketWithNotifier_UT, NotifySelfAndWait)
{
    EXPECT_CALL(usersocket.trueNotifierSocket, notifySelf);
    usersocket.user_notifySelf();

    EXPECT_CALL(usersocket.trueNotifierSocket, wait);
    usersocket.user_wait();
}

/// @addtogroup Mock_SocketWithNotifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The close method of the object works as intended.**
///
/// **Test Steps**
///     #. Invoke the const isHalfFull method on the socket object. This will return whether it is half full or not.
///     #. Test that the operation is successful.
///
/// **Expected Result:**
///     #. isHalfFull (const) method work as intended on the socket object.
///
/// @endverbatim
TEST_F(Mock_SocketWithNotifier_UT, isHalfFullConst)
{
    EXPECT_CALL(usersocket.trueNotifierSocket, isHalfFull).WillOnce(testing::Return(true));
    usersocket.user_isHalfFullConst();
}

/// @addtogroup Mock_SocketWithNotifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The close method of the object works as intended.**
///
/// **Test Steps**
///     #. Invoke the isHalfFull method on the socket object. This will return whether it is half full or not.
///     #. Test that the operation is successful.
///
/// **Expected Result:**
///     #. isHalfFull method work as intended on the socket object.
///
/// @endverbatim
TEST_F(Mock_SocketWithNotifier_UT, isHalfFullNonConst)
{
    EXPECT_CALL(usersocket.trueNotifierSocket, isHalfFull).WillOnce(testing::Return(true));
    usersocket.user_isHalfFullNonConst();
}

/// @defgroup Mock_SocketWithoutNotifier_UT_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Mock_SocketWithoutNotifier_UT
///     :id: TS_Mock_SocketWithoutNotifier_UT
///     :status: accepted
///     :tests: SB_LIB_PIPC
///     :tags: test_interface
///
///     .. doxygengroup:: Mock_SocketWithoutNotifier_UT_Test_Cases
///        :project: PIPC
///
/// @endverbatim
class SocketWithoutNotifier_UT : public testing::Test
{
public:
    /** @brief Name of the socket. */
    utils::FixedString<16> name{"MySocket"};
    mode_t mode;
    /** @brief Unit under test. */
    UserSocket usersocket;
};

/// @addtogroup Mock_SocketWithoutNotifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The const getFd method of the object works as intended.**
///
/// **Test Steps**
///     #. Set, for the current case, the underlying file descriptor value of the object to 42.
///     #. Invoke the getFd method (custom defined, not marked with const) on the socket object. This will fetch the internal underlying file descriptor value of the object.
///     #. Test that the operation is successful.
///
/// **Expected Result:**
///     #. getFd method (custom defined, not marked with const) works as intended on the socket object. It fetches the internal underlying file descriptor value of the object, in this case, 42.
///
/// @endverbatim
TEST_F(SocketWithoutNotifier_UT, getFdConst)
{
    EXPECT_CALL(usersocket.falseNotifierSocket, getFd).WillOnce(testing::Return(42U));
    EXPECT_EQ(usersocket.user_getFdConst_false(), 42);
}

/// @addtogroup Mock_SocketWithoutNotifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The getFd method of the object works as intended.**
///
/// **Test Steps**
///     #. Set, for the current case, the underlying file descriptor value of the object to 42.
///     #. Invoke the getFd method (custom defined, not marked with const) on the socket object. This will fetch the internal underlying file descriptor value of the object.
///     #. Test that the operation is successful.
///
/// **Expected Result:**
///     #. getFd method (custom defined, not marked with const) works as intended on the socket object. It fetches the internal underlying file descriptor value of the object, in this case, 42.
///
/// @endverbatim
TEST_F(SocketWithoutNotifier_UT, getFdNonConst)
{
    EXPECT_CALL(usersocket.falseNotifierSocket, getFd).WillOnce(testing::Return(42U));
    EXPECT_EQ(usersocket.user_getFdNonConst_false(), 42);
}

/// @addtogroup Mock_SocketWithoutNotifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The const getName method of the object works as intended.**
///
/// **Test Steps**
///     #. Invoke the getName method (custom defined, marked with const) on the socket object. This will fetch the internal underlying name of the object.
///     #. Test that the operation is successful.
///
/// **Expected Result:**
///     #. getName method (custom defined, marked with const) works as intended on the socket object. It fetches the internal underlying name of the object, in this case, "MySocket".
///
/// @endverbatim
TEST_F(SocketWithoutNotifier_UT, getNameConst)
{
    EXPECT_CALL(usersocket.falseNotifierSocket, getName).WillOnce(testing::Return(utils::StringView(name.data())));
    EXPECT_EQ(usersocket.user_getNameConst_false(), pipc::utils::StringView{"MySocket"});
}

/// @addtogroup Mock_SocketWithoutNotifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The getName method of the object works as intended.**
///
/// **Test Steps**
///     #. Invoke the getName method (custom defined, not marked with const) on the socket object. This will fetch the internal underlying name of the object.
///     #. Test that the operation is successful.
///
/// **Expected Result:**
///     #. getName method (custom defined, not marked with const) works as intended on the socket object. It fetches the internal underlying name of the object, in this case, "MySocket".
///
/// @endverbatim
TEST_F(SocketWithoutNotifier_UT, getNameNonConst)
{
    EXPECT_CALL(usersocket.falseNotifierSocket, getName).WillOnce(testing::Return(utils::StringView(name.data())));
    EXPECT_EQ(usersocket.user_getNameNonConst_false(), pipc::utils::StringView{"MySocket"});
}

/// @addtogroup Mock_SocketWithoutNotifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The const getConnectionMode method of the object works as intended.**
///
/// **Test Steps**
///     #. Invoke the getConnectionMode method (custom defined, marked with const) on the socket object. This will fetch the internal underlying connection status of the object (in this case, force it to be ConnectionMode::kStraight, for exemplification).
///     #. Test that the operation is successful.
/// 
/// **Expected Result:**
///     #. getConnectionMode method (custom defined, marked with const) works as intended on the socket object. It fetches the internal underlying connection status of the object, in this case, ConnectionMode::kStraight.
///
/// @endverbatim
TEST_F(SocketWithoutNotifier_UT, getConnectionModeConst)
{
    EXPECT_CALL(usersocket.falseNotifierSocket, getConnectionMode()).WillOnce(testing::Return(ConnectionMode::kStraight));
    EXPECT_EQ(usersocket.user_getConnectionModeConst_false(), ConnectionMode::kStraight);
}

/// @addtogroup Mock_SocketWithoutNotifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The getConnectionMode method of the object works as intended.**
///
/// **Test Steps**
///     #. Invoke the getConnectionMode method (custom defined, not marked with const) on the socket object. This will fetch the internal underlying connection status of the object (in this case, force it to be ConnectionMode::kStraight, for exemplification).
///     #. Test that the operation is successful.
/// 
/// **Expected Result:**
///     #. getConnectionMode method (custom defined, not marked with const) works as intended on the socket object. It fetches the internal underlying connection status of the object, in this case, ConnectionMode::kStraight.
///
/// @endverbatim
TEST_F(SocketWithoutNotifier_UT, getConnectionModeNonConst)
{
    EXPECT_CALL(usersocket.falseNotifierSocket, getConnectionMode()).WillOnce(testing::Return(ConnectionMode::kStraight));
    EXPECT_EQ(usersocket.user_getConnectionModeNonConst_false(), ConnectionMode::kStraight);
}

/// @addtogroup Mock_SocketWithoutNotifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The getOverflowFlagDefault method of the object works as intended.**
///
/// **Test Steps**
///     #. Invoke the getOverflowFlagDefault method on the socket object. This will fetch the internal underlying value of the object's overflow flag (in this case, force it to be false, for exemplification).
///     #. Test that the operation is successful.
/// 
/// **Expected Result:**
///     #. getOverflowFlagDefault method works as intended on the socket object. It fetches the internal underlying value of the object's overflow flag of the object, in this case, false.
///
/// @endverbatim
TEST_F(SocketWithoutNotifier_UT, getOverFlowFlagDefault)
{
    EXPECT_CALL(usersocket.falseNotifierSocket, getOverflowFlag()).WillOnce(testing::Return(false));
    EXPECT_EQ(usersocket.user_getOverflowFlagDefault_false(), false);
}

/// @addtogroup Mock_SocketWithoutNotifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The getOverflowFlagNonDefault method of the object works as intended.**
///
/// **Test Steps**
///     #. Invoke the getOverflowFlagNonDefault method on the socket object. This will fetch the internal underlying value of the object's overflow flag (in this case, force it to be true, for exemplification).
///     #. Test that the operation is successful.
/// 
/// **Expected Result:**
///     #. getOverflowFlagNonDefault method works as intended on the socket object. It fetches the internal underlying value of the object's overflow flag of the object, in this case, true.
///
/// @endverbatim
TEST_F(SocketWithoutNotifier_UT, getOverFlowFlagNonDefault)
{
    EXPECT_CALL(usersocket.falseNotifierSocket, getOverflowFlag(true)).WillOnce(testing::Return(true));
    EXPECT_EQ(usersocket.user_getOverflowFlagNonDefault_false(true), true);
}

/// @addtogroup Mock_SocketWithoutNotifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The create method (with only the first parameter, name) of the object works as intended.**
///
/// **Test Steps**
///     #. Invoke the create method on the socket object with the desired name. This will create the object with the desired name (that is passed as an argument to the function).
///     #. Test that the operation is successful.
/// 
/// **Expected Result:**
///     #. create method works as intended on the socket object. It creates the object with the desired name (that is passed as an argument to the function).
///
/// @endverbatim
TEST_F(SocketWithoutNotifier_UT, create)
{
    EXPECT_CALL(usersocket.falseNotifierSocket, create(name.data())).WillOnce(testing::Return(pipc::ReturnCode::kOk));
    EXPECT_EQ(usersocket.user_createDefault_false(name.data()), pipc::ReturnCode::kOk);
}

/// @addtogroup Mock_SocketWithoutNotifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The create method (with both parameters, name and permissions) of the object works as intended.**
///
/// **Test Steps**
///     #. Invoke the create method on the socket object with the desired name and permissions. This will create the object with the desired name and permissions (that are passed as arguments to the function).
///     #. Test that the operation is successful.
/// 
/// **Expected Result:**
///     #. create method works as intended on the socket object. It creates the object with the desired name and permissions (that are passed as arguments to the function).
///
/// @endverbatim
TEST_F(SocketWithoutNotifier_UT, createWithParam)
{
    EXPECT_CALL(usersocket.falseNotifierSocket, create(name.data(), mode))
        .WillOnce(testing::Return(pipc::ReturnCode::kOk));
    EXPECT_EQ(usersocket.user_createNonDefault_false(name.data(), mode), pipc::ReturnCode::kOk);
}

/// @addtogroup Mock_SocketWithoutNotifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The connect (default, with one parameter) method of the object works as intended.**
///
/// **Test Steps**
///     #. Invoke the connect method on the socket object with the desired parameters. This will connect the object to the desired endpoint if no errors occur (eg. nothing is active on the desired endpoint), but for simplification, strictly for the case of this test, it is assumed that the function works as intended (no errors).
///     #. Test that the operation is successful.
/// 
/// **Expected Result:**
///     #. connect method (the default one, with one parameter) works as intended on the socket object. It connects the object to the desired endpoint if no errors occur.
///
/// @endverbatim
TEST_F(SocketWithoutNotifier_UT, connectDefault)
{
    EXPECT_CALL(usersocket.falseNotifierSocket, connect(testing::_)).WillOnce(testing::Return(pipc::ReturnCode::kOk));
    PIPC_EXPECT_OK(usersocket.user_connectDefault_false(name.data()));
}

/// @addtogroup Mock_SocketWithoutNotifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The connect (with multiple parameters) method of the object works as intended.**
///
/// **Test Steps**
///     #. Invoke the connect method on the socket object with the desired parameters. This will connect the object to the desired endpoint if no errors occur (eg. nothing is active on the desired endpoint), but for simplification, strictly for the case of this test, it is assumed that the function works as intended (no errors).
///     #. Test that the operation is successful.
/// 
/// **Expected Result:**
///     #. connect method works as intended on the socket object. It connects the object to the desired endpoint if no errors occur.
///
/// @endverbatim
TEST_F(SocketWithoutNotifier_UT, connectNonDefault)
{
    EXPECT_CALL(usersocket.falseNotifierSocket, connect(testing::_, testing::_))
        .WillOnce(testing::Return(pipc::ReturnCode::kOk));
    PIPC_EXPECT_OK(usersocket.user_connectNonDefault_false(name.data(), ConnectionMode::kCrossover));
}

/// @addtogroup Mock_SocketWithoutNotifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The close method of the object works as intended.**
///
/// **Test Steps**
///     #. Invoke the close method on the socket object. This will close the object's underlying file descriptor.
///     #. Test that the operation is successful.
/// 
/// **Expected Result:**
///     #. close method works as intended on the socket object. It closes the object's underlying file descriptor.
///
/// @endverbatim
TEST_F(SocketWithoutNotifier_UT, close)
{
    EXPECT_CALL(usersocket.falseNotifierSocket, close());
    PIPC_EXPECT_OK(usersocket.user_close_false());
}

/// @addtogroup Mock_SocketWithoutNotifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The try send (both const and non const), try send emplace, try receive, try peek and try pop methods of the object works as intended.**
///
/// **Test Steps**
///     #. Invoke the const try send method on the socket object. This will send a sample on the socket.
///     #. Test that the operation is successful.
///     #. Invoke the try send method on the socket object. This will send a sample on the socket.
///     #. Test that the operation is successful.
///     #. Invoke the try send emplace method on the socket object. This will send a sample on the socket.
///     #. Test that the operation is successful.
///     #. Invoke the try receive method on the socket object. This will receive a sample on the socket. In this case, value received is 42.
///     #. Test that the operation is successful.
///     #. Assert that the received value is 42.
///     #. Invoke the try peek method on the socket object. This will receive a sample on the socket. In this case, value consulted (but not consumed) is 43.
///     #. Test that the operation is successful.
///     #. Assert that the peeked value is 43.
///     #. Invoke the try pop method on the socket object. This will consume the last sample from the socket buffer.
///     #. Test that the operation is successful.
///
/// **Expected Result:**
///     #. Try send (both const and non const methods), try send emplace, try receive, try peek and try pop methods work fine and behave accordingly.
///
/// @endverbatim
TEST_F(SocketWithoutNotifier_UT, SendandReceive)
{
    // trySend
    EXPECT_CALL(usersocket.falseNotifierSocket, trySend_).WillOnce(testing::Return(pipc::ReturnCode::kOk));
    PIPC_EXPECT_OK(usersocket.user_trySendConst_false());
    EXPECT_CALL(usersocket.falseNotifierSocket, trySend_).WillOnce(testing::Return(pipc::ReturnCode::kOk));
    PIPC_EXPECT_OK(usersocket.user_trySendNonConst_false());

    // trySendEmplace
    EXPECT_CALL(usersocket.falseNotifierSocket, trySendEmplace_).WillOnce(testing::Return(pipc::ReturnCode::kOk));
    PIPC_EXPECT_OK(usersocket.user_trySendEmplace_false());

    // tryReceive
    EXPECT_CALL(usersocket.falseNotifierSocket, tryReceive_).WillOnce(testing::Return(pipc::ReturnCode::kOk));
    PIPC_EXPECT_OK(usersocket.user_tryReceive_false());

    // tryPeek
    EXPECT_CALL(usersocket.falseNotifierSocket, tryPeek_).WillOnce(testing::Return(pipc::ReturnCode::kOk));
    PIPC_EXPECT_OK(usersocket.user_tryPeek_false());
    // tryPop
    EXPECT_CALL(usersocket.falseNotifierSocket, tryPop).WillOnce(testing::Return(pipc::ReturnCode::kOk));
    PIPC_EXPECT_OK(usersocket.user_tryPop_false());
}

/// @addtogroup Mock_SocketWithoutNotifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The close method of the object works as intended.**
///
/// **Test Steps**
///     #. Invoke the const isHalfFull method on the socket object. This will return whether it is half full or not.
///     #. Test that the operation is successful.
///
/// **Expected Result:**
///     #. isHalfFull (const) method work as intended on the socket object.
///
/// @endverbatim
TEST_F(SocketWithoutNotifier_UT, isHalfFUllConst)
{
    EXPECT_CALL(usersocket.falseNotifierSocket, isHalfFull).WillOnce(testing::Return(true));
    usersocket.user_isHalfFullConst_false();
}

/// @addtogroup Mock_SocketWithoutNotifier_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The close method of the object works as intended.**
///
/// **Test Steps**
///     #. Invoke the isHalfFull method on the socket object. This will return whether it is half full or not.
///     #. Test that the operation is successful.
///
/// **Expected Result:**
///     #. isHalfFull method work as intended on the socket object.
///
/// @endverbatim
TEST_F(SocketWithoutNotifier_UT, isHalfFUllNonConst)
{
    EXPECT_CALL(usersocket.falseNotifierSocket, isHalfFull).WillOnce(testing::Return(true));
    usersocket.user_isHalfFullNonConst_false();
}

} // namespace test
