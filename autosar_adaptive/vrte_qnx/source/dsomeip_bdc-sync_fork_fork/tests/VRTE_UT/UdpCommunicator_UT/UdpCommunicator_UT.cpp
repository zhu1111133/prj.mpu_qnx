#include "gtest/gtest.h"

#define private public
#include "udp_communicator.h"
#undef private

#include <thread>
#include <tuple>

#ifdef _QNX_
#    include <dlfcn.h>
#endif

bool get_ifaddr;
bool null_linkedlist;
bool set_linkup;
void set_socket_recvfrom_handler(std::function<void(void)> recvfrom_handler);
void set_socket_sendto_handler(std::function<void(void)> sendto_handler);

namespace ara
{
namespace com
{
namespace someip
{
namespace testing
{
enum class e_errno_flag : uint8_t
{
    E_OK_EIO        = 0x01, // Tx/Rx successful but EIO errno is returned
    E_SLOW_LINK_UP  = 0x02, // Tx/Rx successful, during slow link up
    E_MAX_RETRY_EIO = 0x03, // Tx failed EIO errno is returned, max retries for Tx reached
    E_STOPPED_EIO   = 0x04, // Tx/Rx failed EIO errno is returned, but exited the loop because of stop
    E_NOT_OK_EBADF  = 0x05, // Tx/Rx failed EBADF errno is returned
    E_NOT_OK_EAGAIN = 0x06  // Tx/Rx failed EAGAIN errno is returned
};

class UdpCommunicatorSendTest
    : public ::testing::TestWithParam<std::tuple<int, ara::core::Vector<uint8_t>, bool, int, int>>
{
protected:
    std::shared_ptr<udp_communicator> m_udp_communicator = std::make_shared<udp_communicator>();
    virtual void SetUp() override
    {
    }

    virtual void TearDown() override
    {
    }
};

class UdpCommunicatorReceiveTest
    : public ::testing::TestWithParam<std::tuple<int, uint8_t, ara::core::Vector<uint8_t>, int, int>>
{
protected:
    std::shared_ptr<udp_communicator> m_udp_communicator = std::make_shared<udp_communicator>();
    virtual void SetUp() override
    {
    }

    virtual void TearDown() override
    {
    }
};

class UdpCommunicatorReceiveTestResizeFail : public ::testing::Test
{
protected:
    std::shared_ptr<udp_communicator> m_udp_communicator = std::make_shared<udp_communicator>();
    virtual void SetUp() override
    {
    }

    virtual void TearDown() override
    {
    }
};

class UdpCommunicatorGetLinkTest
    : public ::testing::TestWithParam<std::tuple<ara::core::String, int, e_link_state_type, bool, int>>
{
protected:
    std::shared_ptr<udp_communicator> m_udp_communicator = std::make_shared<udp_communicator>();
    virtual void SetUp() override
    {
        set_linkup = false;
    }

    virtual void TearDown() override
    {
    }
};

class UdpCommunicatorAddInterfaceNameTest
    : public ::testing::TestWithParam<std::tuple<ara::core::String, int, bool, bool, bool, int>>
{
protected:
    std::shared_ptr<udp_communicator> m_udp_communicator = std::make_shared<udp_communicator>();
    virtual void SetUp() override
    {
        get_ifaddr = false;
        null_linkedlist = true;
    }

    virtual void TearDown() override
    {
    }
};

/**
 * \test Tests the behavior of send_message()
 * 
 * Expected:
 * - Return values are correct
 */
TEST_P(UdpCommunicatorSendTest, SendMessage)
{
    // initialize parameters for getting the passed parameters
    ara::core::Vector<uint8_t> tx_msg;
    int fd, expected_errno, param_count;
    bool expected_return{false}, actual_return{false};
    std::tie(fd, tx_msg, expected_return, expected_errno, param_count) = GetParam();

    // initialize test parameters for send_message
    const ara::core::String addr = "127.0.0.1";
    const int port               = 7000;
    errno                        = 0; // initialize errno, to detect if any error will occur in sendto() stub

    if (tx_msg[0] == (uint8_t)e_errno_flag::E_STOPPED_EIO)
    {
        set_socket_sendto_handler([this]() { m_udp_communicator->stop(); });
        actual_return = m_udp_communicator->send_message(std::move(tx_msg), addr, port, fd);
    }
    else
    {
        actual_return = m_udp_communicator->send_message(std::move(tx_msg), addr, port, fd);
    }

    EXPECT_EQ(expected_return, actual_return);
    EXPECT_EQ(expected_errno, errno);
}

/**
 * \test Tests the behavior of receive_message()
 * 
 * Expected:
 * - Return values are correct
 */
TEST_P(UdpCommunicatorReceiveTest, ReceiveMessage)
{
    // initialize parameters for getting the passed parameters
    uint8_t buffer;
    int fd, expected_errno, param_count;
    ara::core::Vector<uint8_t> expected_rx_msg;
    std::tie(fd, buffer, expected_rx_msg, expected_errno, param_count) = GetParam();
    // initialize actual_rx_msg to use the e_errno_flag
    ara::core::Vector<uint8_t> actual_rx_msg{buffer};

    // actual_rx_msg is resized to expected_rx_msg to match the length
    actual_rx_msg.resize(expected_rx_msg.size());

    // initialize test parameters for receive_message
    const ara::core::String addr = "127.0.0.1";
    const int port               = 7000;
    ip_endpoint_t endpoint       = std::make_pair(addr, port);
    errno                        = 0; // initialize errno, to detect if any error will occur in recvfrom() stub

    if (buffer == (uint8_t)e_errno_flag::E_STOPPED_EIO)
    {
        set_socket_recvfrom_handler([this]() { m_udp_communicator->stop(); });
        m_udp_communicator->receive_message(actual_rx_msg, fd, endpoint);
    }
    else
    {
        m_udp_communicator->receive_message(actual_rx_msg, fd, endpoint);
    }

    EXPECT_EQ(expected_rx_msg, actual_rx_msg);
    EXPECT_EQ(expected_errno, errno);
}


/**
 * \test Tests the behavior of receive_message() when resize() function fails
 * 
 * Expected:
 * - Throw std::bad_alloc exception if msg_len is greater than MAX_ALLOC_PTR
 */
#ifdef _QNX_
TEST_F(UdpCommunicatorReceiveTestResizeFail, ReceiveMessageBadAlloc)
{
    int fd = 100;
    ara::core::Vector<uint8_t> rx_msg;
    const ara::core::String addr = "127.0.0.1";
    const int port               = 7000;
    ip_endpoint_t endpoint       = std::make_pair(addr, port); 

    auto MAX_ALLOC_PTR = static_cast<size_t*>(dlsym(RTLD_NEXT, "MAX_ALLOC"));
    // Set an allocation limit
    if (MAX_ALLOC_PTR != nullptr)
    {
        *MAX_ALLOC_PTR = 1600;
    }
    EXPECT_THROW(m_udp_communicator->receive_message(rx_msg, fd, endpoint), std::bad_alloc);
    // If MAX_ALLOC_PTR is set to 0, the allocation limit is not verified
    if (MAX_ALLOC_PTR != nullptr)
    {
        *MAX_ALLOC_PTR = 0;
    }
    EXPECT_NO_THROW(m_udp_communicator->receive_message(rx_msg, fd, endpoint));
}
#endif // _QNX_

/**
 * \test Tests the behavior of get_link_state()
 * 
 * Expected:
 * - Return values are correct
 */
TEST_P(UdpCommunicatorGetLinkTest, GetLinkState)
{
    // initialize parameters for getting the passed parameters
    int fd, param_count;
    ara::core::String interface_name;
    e_link_state_type expected_return{e_link_state_type::E_LINK_UNKNOWN};
    e_link_state_type actual_return{e_link_state_type::E_LINK_UNKNOWN};
    std::tie(interface_name, fd, expected_return, set_linkup, param_count) = GetParam();

    // Perform Test
    actual_return = m_udp_communicator->get_link_state(interface_name, fd);

    EXPECT_EQ(expected_return, actual_return);
}

/**
 * \test Tests the behavior of add_interface_name()
 * 
 * Expected:
 * - Return values are correct
 */
TEST_P(UdpCommunicatorAddInterfaceNameTest, AddInterfaceName)
{
    // initialize parameters for getting the passed parameters
    int fd, param_count;
    ara::core::String addr;
    bool expected_return{false}, actual_return{false};
    std::tie(addr, fd, expected_return, get_ifaddr, null_linkedlist, param_count) = GetParam();

    // Perform Test
    actual_return = m_udp_communicator->add_interface_name(fd, addr);

    EXPECT_EQ(expected_return, actual_return);
}

/**
 * \test Tests the behavior of send_message() when transmission is successful and:
 * 
 * 1. errno is 0
 * 2. errno is EIO
 * 3. errno is changed from EIO to 0 (simulation of slow link up)
 * 
 * Test parameters:
 * - fd                 Socket file descriptor
 * - tx_data            Data to be sent
 * - expected_return    Expected return value
 * - expected_errno     Expected errno value
 * - test_index         Test index to determine test name
 * 
 */
INSTANTIATE_TEST_SUITE_P(
    NormalCase,
    UdpCommunicatorSendTest,
    ::testing::Values(
        // Tests normal successful transmission
        std::make_tuple(1, ara::core::Vector<uint8_t>{65}, true, 0, 0),
        // Tests successful transmission with EIO errno return
        std::make_tuple(99, ara::core::Vector<uint8_t>{(uint8_t)e_errno_flag::E_OK_EIO}, true, EIO, 1),
        // Tests successful transmission when errno is changed from EIO to zero during slow link up
        std::make_tuple(99, ara::core::Vector<uint8_t>{(uint8_t)e_errno_flag::E_SLOW_LINK_UP}, true, 0, 2)),
    [](const ::testing::TestParamInfo<UdpCommunicatorSendTest::ParamType>& info) {
        std::vector<std::string> testcase_str;
        testcase_str.push_back("WithoutErrno");
        testcase_str.push_back("WithEioErrno");
        testcase_str.push_back("SlowLinkUp");
        return testcase_str[std::get<4>(info.param)];
    });

/**
 * \test Tests the behavior of send_message() when transmission failed and:
 * 
 * 1. errno is EBADF
 * 2. errno is EAGAIN
 * 3. errno is EIO and max retry is reached
 * 4. errno is EIO and stop() is invoked
 * 
 * Test parameters:
 * - fd                 Socket file descriptor
 * - tx_data            Data to be sent
 * - expected_return    Expected return value
 * - expected_errno     Expected errno value
 * - test_index         Test index to determine test name
 * 
 */
INSTANTIATE_TEST_SUITE_P(
    ErrorCase,
    UdpCommunicatorSendTest,
    ::testing::Values(
        // Tests failed transmission with EBADF return
        std::make_tuple(-1, ara::core::Vector<uint8_t>{(uint8_t)e_errno_flag::E_NOT_OK_EBADF}, false, EBADF, 0),
        // Tests failed transmission with EAGAIN return
        std::make_tuple(11, ara::core::Vector<uint8_t>{(uint8_t)e_errno_flag::E_NOT_OK_EAGAIN}, false, EAGAIN, 1),
        // Tests failed transmission with EIO return when MAX_RETRY is reached
        std::make_tuple(99, ara::core::Vector<uint8_t>{(uint8_t)e_errno_flag::E_MAX_RETRY_EIO}, false, EIO, 2),
        // Tests failed transmission with EIO return when stop flag is called in udp_communicator
        std::make_tuple(99, ara::core::Vector<uint8_t>{(uint8_t)e_errno_flag::E_STOPPED_EIO}, false, EIO, 3)),
    [](const ::testing::TestParamInfo<UdpCommunicatorSendTest::ParamType>& info) {
        std::vector<std::string> testcase_str;
        testcase_str.push_back("WithEbadfErrno");
        testcase_str.push_back("WithEagainErrno");
        testcase_str.push_back("WithEioErrnoMaxRetryReached");
        testcase_str.push_back("WithEioErrnoUponStopCall");
        return testcase_str[std::get<4>(info.param)];
    });

/**
 * \test Tests the behavior of receive_message() when reception is successful and:
 * 
 * 1. errno is 0
 * 2. errno is EIO
 * 3. errno is changed from EIO to 0 (simulation of slow link up)
 * 
 * Test parameters:
 * - fd                 Socket file descriptor
 * - buffer             Buffer for received message
 * - expected_rx_msg    Expected content of received message
 * - expected_errno     Expected errno value
 * - test_index         Test index to determine test name
 * 
 */
INSTANTIATE_TEST_SUITE_P(
    NormalCase,
    UdpCommunicatorReceiveTest,
    ::testing::Values(
        // Tests normal successful reception
        std::make_tuple(
            1,
            0,
            ara::core::Vector<uint8_t>{0x0, 0x1, 0x2, 0x3, 0x4, 0x5, 0x6, 0x7, 0x8, 0x9, 0xa, 0xb, 0xc, 0xd, 0xe, 0xf},
            0,
            0),
        // Tests successful reception with EIO errno return
        std::make_tuple(
            99,
            (uint8_t)e_errno_flag::E_OK_EIO,
            ara::core::Vector<uint8_t>{0x0, 0x1, 0x2, 0x3, 0x4, 0x5, 0x6, 0x7, 0x8, 0x9, 0xa, 0xb, 0xc, 0xd, 0xe, 0xf},
            EIO,
            1),
        // Tests successful transmission when errno is changed from EIO to zero
        std::make_tuple(
            99,
            (uint8_t)e_errno_flag::E_SLOW_LINK_UP,
            ara::core::Vector<uint8_t>{0x0, 0x1, 0x2, 0x3, 0x4, 0x5, 0x6, 0x7, 0x8, 0x9, 0xa, 0xb, 0xc, 0xd, 0xe, 0xf},
            0,
            2)),
    [](const ::testing::TestParamInfo<UdpCommunicatorReceiveTest::ParamType>& info) {
        std::vector<std::string> testcase_str;
        testcase_str.push_back("WithoutErrno");
        testcase_str.push_back("WithEioErrno");
        testcase_str.push_back("SlowLinkUp");
        return testcase_str[std::get<4>(info.param)];
    });

/**
 * \test Tests the behavior of receive_message() when reception failed and:
 * 
 * 1. errno is EBADF
 * 2. errno is EIO
 * 
 * Test parameters:
 * - fd                 Socket file descriptor
 * - buffer             Buffer for received message
 * - expected_rx_msg    Expected content of received message
 * - expected_errno     Expected errno value
 * - test_index         Test index to determine test name
 * 
 */
INSTANTIATE_TEST_SUITE_P(
    ErrorCase,
    UdpCommunicatorReceiveTest,
    ::testing::Values(
        // Tests failed reception with EBADF errno return
        std::make_tuple(-1, (uint8_t)e_errno_flag::E_NOT_OK_EBADF, ara::core::Vector<uint8_t>{}, EBADF, 0),
        // Tests failed reception with EIO errno return
        std::make_tuple(99, (uint8_t)e_errno_flag::E_STOPPED_EIO, ara::core::Vector<uint8_t>{}, EIO, 1)),
    [](const ::testing::TestParamInfo<UdpCommunicatorReceiveTest::ParamType>& info) {
        std::vector<std::string> testcase_str;
        testcase_str.push_back("WithEbadfErrno");
        testcase_str.push_back("WithEioErrnoUponStopCall");
        return testcase_str[std::get<4>(info.param)];
    });

/**
 * \test Tests the behavior of get_link_state() when:
 * 
 * 1. state is up
 * 2. state is down
 * 3. interface name is blank
 * 4. ioctl fails
 * 
 * Test parameters:
 * - interface name     Name of the target interface
 * - fd                 Socket file descriptor
 * - expected_return    Expected return value
 * - set_linkup         Flag to determine whether initial state is link-up
 * - test_index         Test index to determine test name
 * 
 */
INSTANTIATE_TEST_SUITE_P(
    NormalCase,
    UdpCommunicatorGetLinkTest,
    ::testing::Values(
        // Tests target function for link up
        std::make_tuple("interface0", 1, e_link_state_type::E_LINK_UP, true, 0),
        // Tests target function for link down
        std::make_tuple("interface1", 1, e_link_state_type::E_LINK_DOWN, false, 1),
        // Tests target function when interface name is empty
        std::make_tuple("", 99, e_link_state_type::E_LINK_UNKNOWN, false, 2),
        // Tests target function when ioctl is unsuccessful
        std::make_tuple("interface3", 99, e_link_state_type::E_LINK_UNKNOWN, false, 3)),
    [](const ::testing::TestParamInfo<UdpCommunicatorGetLinkTest::ParamType>& info) {
        std::vector<std::string> testcase_str;
        testcase_str.push_back("LinkUp");
        testcase_str.push_back("LinkDown");
        testcase_str.push_back("InterfaceNameNotFound");
        testcase_str.push_back("IoctlFail");
        return testcase_str[std::get<4>(info.param)];
    });

/**
 * \test Tests the behavior of add_interface_name():
 * 
 * 1. getifaddrs returns 0
 * 2. getifaddrs returns 0 but linked list is null
 * 3. address does not match
 * 4. getifaddrs fails
 * 
 * Test parameters:
 * - addr               Target address
 * - fd                 Socket file descriptor
 * - expected_return    Expected return value
 * - get_ifaddr         Flag to determine getifaddrs return value (result)
 * - null_linkedlist    Flag to determine getifaddrs return value (interface name)
 * - test_index         Test index to determine test name
 * 
 */
INSTANTIATE_TEST_SUITE_P(
    NormalCase,
    UdpCommunicatorAddInterfaceNameTest,
    ::testing::Values(
        // Tests target function when getting interface name
        std::make_tuple("192.168.1.1", 99, true, true, false,  0),
        // Tests target function when linked list is null
        std::make_tuple("192.168.1.1", 99, false, true, true,  1),
        // Tests target function when ip_addr does not match
        std::make_tuple("192.168.1.2", 99, false, true, false,  2),
        // Tests target function when getifaddr is unsuccessful
        std::make_tuple("192.168.1.1", 99, false, false, false, 3)),
    [](const ::testing::TestParamInfo<UdpCommunicatorAddInterfaceNameTest::ParamType>& info) {
        std::vector<std::string> testcase_str;
        testcase_str.push_back("RetrieveInterfaceName");
        testcase_str.push_back("LinkListNull");
        testcase_str.push_back("IpdAddrDoesNotMatch");
        testcase_str.push_back("GetIFAddrFail");
        return testcase_str[std::get<5>(info.param)];
    });

///
/// @brief Test the behavior of get_interface_name
/// when the interface map is empty and was given a fd socket to search for
///
/// Expected:
/// - interface_name should be equal to ""
///
TEST_F(UdpCommunicatorSendTest, GetInterfaceMapIsEmpty){
    // Intialize parameter
    ara::core::String interface_name = m_udp_communicator->get_interface_name(168);

    // Perform test
    EXPECT_EQ(interface_name, "");
}

///
/// @brief Test the behavior of get_interface_name
/// when the interface map is not empty but fd socket parameter dont have a match
///
/// Expected:
/// - interface_name should be equal to ""
///
TEST_F(UdpCommunicatorSendTest, GetInterfaceMapInterfaceNameIsNotFound){
    // Intialize parameter
    m_udp_communicator->m_interface_map["Dummy"].emplace_back(255);
    ara::core::String interface_name = m_udp_communicator->get_interface_name(168);

    // Perform test
    EXPECT_EQ(interface_name, "");
}

///
/// @brief Test the behavior of get_interface_name
/// when the interface map is not empty and fd socket parameter have a match
///
/// Expected:
/// - interface_name shouldn't be equal to ""
///
TEST_F(UdpCommunicatorSendTest, GetInterfaceMapInterfaceNameIsFound){
    // Intialize parameter
    m_udp_communicator->m_interface_map["Dummy"].emplace_back(255);
    ara::core::String interface_name = m_udp_communicator->get_interface_name(255);

    // Perform test
    EXPECT_EQ(interface_name, "Dummy");
}

///
/// @brief Test the behavior of delete_interface_name
/// when the interface map is empty and was given a fd socket to delete
///
/// Expected:
/// - should not throw an exception
/// - map size should still be empty
///
TEST_F(UdpCommunicatorSendTest, DeleteInterfaceNameMapIsEmpty){
    // Perform test
    EXPECT_NO_THROW(m_udp_communicator->delete_interface_name(255));
    EXPECT_TRUE(m_udp_communicator->m_interface_map.empty());
}

///
/// @brief Test the behavior of delete_interface_name
/// when the interface map is not empty and no match for the fd socket
///
/// Expected:
/// - m_interface_map.size() original size should remain
///
TEST_F(UdpCommunicatorSendTest, DeleteInterfaceNameMapNameIsNotFound){
    // Intialize dummy map values
    m_udp_communicator->m_interface_map["Dummy1"].emplace_back(255);
    m_udp_communicator->m_interface_map["Dummy2"].emplace_back(192);
    m_udp_communicator->m_interface_map["Dummy2"].emplace_back(191);
    m_udp_communicator->m_interface_map["Dummy3"].emplace_back(198);

    // Perform test
    m_udp_communicator->delete_interface_name(522);
    EXPECT_EQ(m_udp_communicator->m_interface_map.size(), 3);
}

///
/// @brief Test the behavior of delete_interface_name
/// when the interface map is not empty, fd socket has a match, and fd vector was empty,
//  delete the whole interface
///
/// Expected:
/// - matched fd socket should be deleted in m_interface_map
///
TEST_F(UdpCommunicatorSendTest, DeleteInterfaceNameMapNameIsFoundInterfaceDeleted){
    // Intialize dummy map values
    m_udp_communicator->m_interface_map["Dummy1"].emplace_back(255);
    m_udp_communicator->m_interface_map["Dummy2"].emplace_back(192);
    m_udp_communicator->m_interface_map["Dummy3"].emplace_back(198);

    // Perform test
    m_udp_communicator->delete_interface_name(255);
    EXPECT_EQ(m_udp_communicator->get_interface_name(255), "");
    EXPECT_EQ(m_udp_communicator->m_interface_map.size(), 2);
}


///
/// @brief Test the behavior of delete_interface_name
/// when the interface map is not empty, fd socket has a match, and fd vector wasn't empty, 
//  delete matched fd socket only not the whole interface
///
/// Expected:
/// - matched fd socket should be deleted in m_interface_map
///
TEST_F(UdpCommunicatorSendTest, DeleteInterfaceNameMapNameIsFoundInterfaceNotDeleted){
    // Intialize dummy map values
    m_udp_communicator->m_interface_map["Dummy1"].emplace_back(255);
    m_udp_communicator->m_interface_map["Dummy2"].emplace_back(192);
    m_udp_communicator->m_interface_map["Dummy2"].emplace_back(191);
    m_udp_communicator->m_interface_map["Dummy3"].emplace_back(198);

    // Perform test
    m_udp_communicator->delete_interface_name(192);
    EXPECT_EQ(m_udp_communicator->get_interface_name(192), "");
    EXPECT_EQ(m_udp_communicator->get_interface_name(191), "Dummy2");
    EXPECT_EQ(m_udp_communicator->m_interface_map.size(), 3);
    EXPECT_EQ(m_udp_communicator->m_interface_map["Dummy2"].size(), 1);
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
