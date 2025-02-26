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

#define private public
#include "pipc/network/TISocket.hpp"
#undef private

#include "mocks/pipc/network/Mock_TISocket.hpp"

#include <gtest/gtest.h>

using namespace ::testing;
using namespace pipc;
using namespace network;

namespace test
{
namespace network_ut
{
// clang-format off
/// @defgroup TISocket_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: TISocket_UT
///     :id: TS_UT_TISocket
///     :status: accepted
///     :tests: SC_PIPC_NETWORK
///     :tags: test_equi_class, test_interface
///
///     **Test Design**
///
///         The main goal of the test is to check the correct behavior of the TISocket class object.
///         It tests some operations under basic scenarios, namely:
///
///         - the sending (and emplacing) of data on the socket
///         - the receiving of data on socket,
///         - peeking, popping data on the socket,
///         - waiting on the socket, self-notifying the socket
///         - checking if its queue is half full (by using the designated internal flag that represents this).
///
///
///     *Extended test techniques rationale*:
///
///         - pipc::ReturnCode pipc::network::TISocket<TSocket>::trySend(const T \&val)
///             - equi class testing: applicable. Identified equi classes:
///                 - val{nullptr}
///                 - val{invalid}
///                 - val{...}
///                     - sending if no internal error occur
///                     - sending ends abnormally due to internal error(s) that occurred
///
///
///             In this test, only the third case is being tested, with the last subclass.
///             - interface testing: applicable. the return code of the operation is being checked (being kGeneralError in this case).
///
///
///         - pipc::ReturnCode pipc::network::TISocket<TSocket>::trySendEmplace(Args \&&...args)
///             - equi class testing: applicable. Identified equi classes:
///                 - args{nullptr}
///                 - args{invalid}
///                 - args{...}
///                     - sending if no internal error occur
///                     - sending ends abnormally due to internal error(s) that occurred
///
///
///             In this test, only the third case is being tested, with the last subclass.
///             - interface testing: applicable. the return code of the operation is being checked (being kGeneralError in this case).
///
///         - pipc::ReturnCode pipc::network::TISocket<TSocket>::tryReceive(T \&val)
///             - equi class testing: applicable. Identified equi classes:
///                 - val{nullptr}
///                 - val{invalid}
///                 - val{...}
///                     - receiving if no internal error occur
///                     - receiving ends abnormally due to internal error(s) that occurred
///
///
///             In this test, only the third case is being tested, with the last subclass.
///             - interface testing: applicable. the return code of the operation is being checked (being kGeneralError in this case).
///
///         - pipc::ReturnCode pipc::network::TISocket<TSocket>::tryPeek(T \*\&val)
///             - equi class testing: applicable. Identified equi classes:
///                 - val{nullptr}
///                 - val{invalid}
///                 - val{...}
///                     - peeking if no internal error occur
///                     - peeking ends abnormally due to internal error(s) that occurred (eg. invalid value)
///
///
///             In this test, only the third case is being tested, with the last subclass.
///             - interface testing: applicable. the return code of the operation is being checked (being kGeneralError in this case).
///
///         - pipc::ReturnCode pipc::network::TISocket<TSocket>::tryPop()
///             - equi class testing: applicable. Identified equi classes:
///                 - popping if no internal error occur
///                 - popping ends abnormally due to internal error(s) that occurred (eg. empty queue)
///
///             In this test, only the second case is being tested.
///             - interface testing: applicable. the return code of the operation is being checked (being kGeneralError in this case).
///
///         - bool pipc::network::TISocket<TSocket>::isHalfFull()
///             - equi class testing: applicable. Following equi classes identified:
///                 - isHalfFull returns true
///                 - isHalfFull returns false
///
///             For the current test, both equi classes are being asserted.
///             - interface testing: applicable. the return value of the operation is being checked.
///
///         There are some functions that are not directly tested, but their usage is rather demonstrated on the unit
///         under test object, that are:
///
///         - void pipc::network::TISocket<TSocket>::notifySelf()
///         - void pipc::network::TISocket<TSocket>::wait()
///
///         They are used to showcase the notify self wait mechanism and to ensure that it works accordingly.
///
///     .. doxygengroup:: TISocket_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
// clang-format on
class TISocket_UT : public ::testing::Test
{
public:
    TISocket_UT()
    {
    }

    /** @brief The mocked socket. */
    mock::Mock_TISocket socket;

    /** @brief Unit under Test. */
    TISocket<mock::Mock_TISocket>& tiSocket = socket;
};

/// @addtogroup TISocket_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Sending message on the socket failing.**
///
/// **Test Steps**
///     #. State that sending a sample on socket fails in the current case.
///     #. Expect that the sending of the sample ends with General Error code.
///
/// **Expected Result:**
///     #. If the sending of sample ends abnormally, the General Error code is yielded.
///
/// @endverbatim
TEST_F(TISocket_UT, trySend)
{
    EXPECT_CALL(socket, trySend_).WillOnce(Return(ReturnCode::kGeneralError));
    ASSERT_EQ(tiSocket.trySend(42), ReturnCode::kGeneralError);
}

/// @addtogroup TISocket_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Sending and emplacing message on the socket failing.**
///
/// **Test Steps**
///     #. State that sending and emplacing a sample on socket fails in the current case.
///     #. Expect that the sending and emplacing of the sample ends with General Error code.
///
/// **Expected Result:**
///     #. If the sending and emplacing of sample ends abnormally, the General Error code is yielded.
///
/// @endverbatim
TEST_F(TISocket_UT, trySendEmplace)
{
    EXPECT_CALL(socket, trySend_).WillOnce(Return(ReturnCode::kGeneralError));
    ASSERT_EQ(tiSocket.trySendEmplace<size_t>(42U), ReturnCode::kGeneralError);
}

/// @addtogroup TISocket_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Receiving message on the socket failing.**
///
/// **Test Steps**
///     #. State that receiving a sample on socket fails in the current case.
///     #. Expect that the receiving of the sample ends with General Error code.
///
/// **Expected Result:**
///     #. If the receiving of sample ends abnormally, the General Error code is yielded.
///
/// @endverbatim
TEST_F(TISocket_UT, tryReceive)
{
    EXPECT_CALL(socket, tryReceive_).WillOnce(Return(ReturnCode::kGeneralError));
    size_t tmp = 42;
    ASSERT_EQ(tiSocket.tryReceive(tmp), ReturnCode::kGeneralError);
}

/// @addtogroup TISocket_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Peeking on the socket failing.**
///
/// **Test Steps**
///     #. State that peeking a sample on socket fails in the current case.
///     #. Expect that the peeking of the sample ends with General Error code.
///
/// **Expected Result:**
///     #. If the peeking of sample ends abnormally, the General Error code is yielded.
///
/// @endverbatim
TEST_F(TISocket_UT, tryPeek)
{
    EXPECT_CALL(socket, tryPeek_).WillOnce(Return(ReturnCode::kGeneralError));
    size_t* tmp;
    ASSERT_EQ(tiSocket.tryPeek<size_t>(tmp), ReturnCode::kGeneralError);
}

/// @addtogroup TISocket_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Popping on the socket failing.**
///
/// **Test Steps**
///     #. State that popping a sample on socket fails in the current case.
///     #. Expect that the popping of the sample ends with General Error code.
///
/// **Expected Result:**
///     #. If the popping of sample ends abnormally, the General Error code is yielded.
///
/// @endverbatim
TEST_F(TISocket_UT, tryPop)
{
    EXPECT_CALL(socket, tryPop_).WillOnce(Return(ReturnCode::kGeneralError));
    ASSERT_EQ(tiSocket.tryPop(), ReturnCode::kGeneralError);
}

/// @addtogroup TISocket_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Waiting on the socket.**
///
/// **Test Steps**
///     #. Invoke the wait method on socket.
///
/// **Expected Result:**
///     #. Waiting on socket works as intended.
///
/// @endverbatim
TEST_F(TISocket_UT, wait)
{
    EXPECT_CALL(socket, wait);
    tiSocket.wait();
}

/// @addtogroup TISocket_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Notify self call on the socket.**
///
/// **Test Steps**
///     #. Invoke the notify self call method on socket.
///
/// **Expected Result:**
///     #. Notify self call on socket works as intended.
///
/// @endverbatim
TEST_F(TISocket_UT, notifySelf)
{
    EXPECT_CALL(socket, notifySelf);
    tiSocket.notifySelf();
}

/// @addtogroup TISocket_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Notify self call on the socket.**
///
/// **Test Steps**
///     #. State that socket will be half full in the first case and it won't be half full in the second case.
///     #. Check the result of the half full method in both cases.
///
/// **Expected Result:**
///     #. In the first case, because the flag is mocked to be true, the half full method will return true.
///     #. In the second case, because the flag is mocked to be false, the half full method will return false.
///
/// @endverbatim
TEST_F(TISocket_UT, isHalfFull)
{
    EXPECT_CALL(socket, isHalfFull).WillOnce(Return(true)).WillOnce(Return(false));
    EXPECT_TRUE(tiSocket.isHalfFull());
    EXPECT_FALSE(tiSocket.isHalfFull());
}

} // namespace network_ut
} // namespace test
