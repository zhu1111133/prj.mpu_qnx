#include "message_impl.h"

#include "gtest/gtest.h"

#define private public
#include "someip_map_handler.h"
#undef private

namespace ara
{
namespace com
{
namespace someip
{
someip_map_handler m_someip_map_handler;

namespace testing
{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SomeIpMapHandlerTest
///     :id: TS_UT_SomeIpMapHandler
///
///         .. doxygengroup:: SomeIpMapHandler_Test_Cases
///             :project: VRTE
class SomeIpMapHandlerTest : public ::testing::Test
{
public:
    ///
    /// @brief Sample callback function to use with threads
    ///
    static void msg_hndlr_cbk_function(const std::shared_ptr<message>&)
    {
    }

    ///
    /// @brief Sample callback function to use for availability handler
    ///
    static void avail_hndlr_cbk_function(service_id_t, instance_id_t, major_version_t, minor_version_t, bool, bool)
    {
    }

    ///
    /// @brief Sample callback function to use for subscriptionstate handler
    ///
    static void subs_state_hndlr_cbk_function(service_id_t, instance_id_t, major_version_t, event_id_t, bool)
    {
    }

    ///
    /// @brief Sample callback function to use for rx request route handler
    ///
    static void rx_request_route_hndlr_cbk_function(const rx_route_key_s& route_key,
                                                    rx_request_route_ptr_t route_info,
                                                    e_map_entry_state state)
    {
        m_map_entry_state = state;
    }

    ///
    /// @brief Sample callback function to use for tx request route handler
    ///
    static void tx_request_route_hndlr_cbk_function(tx_route_key_s route_key,
                                                    tx_request_route_ptr_t route_info,
                                                    e_map_entry_state state)
    {
        m_map_entry_state = state;
    }

    static e_map_entry_state m_map_entry_state;

protected:
    virtual void SetUp() override
    {
    }

    virtual void TearDown() override
    {
        m_someip_map_handler.clear_all_someip_maps();
    }
};

e_map_entry_state SomeIpMapHandlerTest::m_map_entry_state = e_map_entry_state::E_ADDED;

///
/// @brief Tests that the someip_map_handler::add_message_handler() executes correctly
/// when the method_id parameter is greater than ANY_METHOD (0x7FFF)
///
/// Expected:
/// - Obtained message_handler_t from expected_handler.first is not a nullptr
///
TEST_F(SomeIpMapHandlerTest, AddMessageHandlerForEvents)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const method_id_t method_id{0x8FFF};
    const major_version_t major_ver{0x00};
    std::function<void(const std::shared_ptr<message>&)> handler = msg_hndlr_cbk_function;

    // Perform Test
    m_someip_map_handler.add_message_handler(service_id, instance_id, method_id, major_ver, handler);
    std::pair<message_handler_t, bool> expected_handler
        = m_someip_map_handler.get_message_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP);
    EXPECT_NE(nullptr, expected_handler.first);

    // Perform Cleanup
    m_someip_map_handler.del_message_handler(service_id, instance_id, method_id, major_ver);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);
}

///
/// @brief Tests that the someip_map_handler::add_message_handler() executes correctly
/// when the method_id parameter is less than or equal to ANY_METHOD (0x7FFF)
///
/// Expected:
/// - Obtained message_handler_t from expected_handler.first is not a nullptr
///
TEST_F(SomeIpMapHandlerTest, AddMessageHandlerForMethods)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const method_id_t method_id{0x7FFE};
    const major_version_t major_ver{0x00};
    std::function<void(const std::shared_ptr<message>&)> handler = msg_hndlr_cbk_function;

    // Perform Test
    m_someip_map_handler.add_message_handler(service_id, instance_id, method_id, major_ver, handler);
    std::pair<message_handler_t, bool> expected_handler
        = m_someip_map_handler.get_message_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP);
    EXPECT_NE(nullptr, expected_handler.first);

    // Perform Cleanup
    m_someip_map_handler.del_message_handler(service_id, instance_id, method_id, major_ver);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);
}

///
/// @brief Tests that the someip_map_handler::del_message_handler() executes correctly
/// when the method_id parameter is greater than ANY_METHOD (0x7FFF)
///
/// Expected:
/// - Obtained message_handler_t from expected_handler.first is a nullptr
///
TEST_F(SomeIpMapHandlerTest, DelMessageHandlerForEvents)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const method_id_t method_id{0x8FFF};
    const major_version_t major_ver{0x00};
    std::function<void(const std::shared_ptr<message>&)> handler = msg_hndlr_cbk_function;

    m_someip_map_handler.add_message_handler(service_id, instance_id, method_id, major_ver, handler);

    std::pair<message_handler_t, bool> expected_handler
        = m_someip_map_handler.get_message_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP);
    EXPECT_NE(nullptr, expected_handler.first);

    // Perform Test
    m_someip_map_handler.del_message_handler(service_id, instance_id, method_id, major_ver);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);

    // Perform Cleanup
    m_someip_map_handler.del_message_handler(service_id, instance_id, method_id, major_ver);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);
}

///
/// @brief Tests that the someip_map_handler::del_message_handler() executes correctly
/// when the method_id parameter is less than or equal to ANY_METHOD (0x7FFF)
///
/// Expected:
/// - Obtained message_handler_t from expected_handler.first is a nullptr
///
TEST_F(SomeIpMapHandlerTest, DelMessageHandlerForMethods)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const method_id_t method_id{0x7FFE};
    const major_version_t major_ver{0x00};
    std::function<void(const std::shared_ptr<message>&)> handler = msg_hndlr_cbk_function;

    m_someip_map_handler.add_message_handler(service_id, instance_id, method_id, major_ver, handler);

    std::pair<message_handler_t, bool> expected_handler
        = m_someip_map_handler.get_message_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP);
    EXPECT_NE(nullptr, expected_handler.first);

    // Perform Test
    m_someip_map_handler.del_message_handler(service_id, instance_id, method_id, major_ver);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);

    // Perform Cleanup
    m_someip_map_handler.del_message_handler(service_id, instance_id, method_id, major_ver);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);
}

///
/// @brief Tests that the someip_map_handler::del_message_handler() executes correctly
/// when the method_id parameter is equal to ANY_METHOD (0x7FFF)
/// and instance_id parameter is equal to ANY_INSTANCE (0xFFFF)
///
/// Expected:
/// - Obtained message_handler_t from expected_handler.first is a nullptr
///
TEST_F(SomeIpMapHandlerTest, DelMessageHandlerForAnyInstanceAnyMethod)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0xFFFF};
    const method_id_t method_id{0x7FFF};
    const major_version_t major_ver{0x00};
    std::function<void(const std::shared_ptr<message>&)> handler = msg_hndlr_cbk_function;

    m_someip_map_handler.add_message_handler(service_id, instance_id, method_id, major_ver, handler);

    std::pair<message_handler_t, bool> expected_handler
        = m_someip_map_handler.get_message_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP);
    EXPECT_NE(nullptr, expected_handler.first);

    // Perform Test
    m_someip_map_handler.del_message_handler(service_id, instance_id, method_id, major_ver);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);

    // Perform Cleanup
    m_someip_map_handler.del_message_handler(service_id, instance_id, method_id, major_ver);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);
}

///
/// @brief Tests that the someip_map_handler::del_message_handler() executes correctly
/// when the method_id parameter is less than ANY_METHOD (0x7FFF)
/// but m_method_handlers map does not contain the message_handler specified
/// and is not empty
///
/// Expected:
/// - Obtained message_handler_t from expected_handler.first is a nullptr
///
TEST_F(SomeIpMapHandlerTest, DelMessageHandlerForAnyMethodNotFound)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0xFFFF};
    const method_id_t method_id{0x7FFE};
    const major_version_t major_ver{0x00};
    std::function<void(const std::shared_ptr<message>&)> handler = msg_hndlr_cbk_function;

    const service_id_t diff_service_id{0x64};
    const instance_id_t diff_instance_id{0x14};

    m_someip_map_handler.add_message_handler(diff_service_id, diff_instance_id, method_id, major_ver, handler);

    std::pair<message_handler_t, bool> expected_handler = m_someip_map_handler.get_message_handler(
        diff_service_id, diff_instance_id, method_id, major_ver, e_serializer::E_SOMEIP);
    EXPECT_NE(nullptr, expected_handler.first);

    // Perform Test using service_id and instance_id
    m_someip_map_handler.del_message_handler(service_id, instance_id, method_id, major_ver);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);

    // Perform Cleanup
    m_someip_map_handler.del_message_handler(diff_service_id, diff_instance_id, method_id, major_ver);
    expected_handler = m_someip_map_handler.get_message_handler(diff_service_id,
                                                                diff_instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);
}

///
/// @brief Tests that the someip_map_handler::del_message_handler() executes correctly
/// when the method_id parameter is equal to ANY_EVENT (0xFFFF)
/// and instance_id parameter is equal to ANY_INSTANCE (0xFFFF)
///
/// Expected:
/// - Obtained message_handler_t from expected_handler.first is a nullptr
///
TEST_F(SomeIpMapHandlerTest, DelMessageHandlerForAnyInstanceAnyEvent)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0xFFFF};
    const method_id_t method_id{0xFFFF};
    const major_version_t major_ver{0x00};
    std::function<void(const std::shared_ptr<message>&)> handler = msg_hndlr_cbk_function;

    m_someip_map_handler.add_message_handler(service_id, instance_id, method_id, major_ver, handler);

    std::pair<message_handler_t, bool> expected_handler
        = m_someip_map_handler.get_message_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP);
    EXPECT_NE(nullptr, expected_handler.first);

    // Perform Test
    m_someip_map_handler.del_message_handler(service_id, instance_id, method_id, major_ver);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);

    // Perform Cleanup
    m_someip_map_handler.del_message_handler(service_id, instance_id, method_id, major_ver);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);
}

///
/// @brief Tests that the someip_map_handler::del_message_handler() executes correctly
/// when the method_id parameter is less than or equal to ANY_EVENT (0xFFFF)
/// but m_method_handlers map does not contain the message_handler specified
/// and is not empty
///
/// Expected:
/// - Obtained message_handler_t from expected_handler.first is a nullptr
/// - Obtained message_handler_t from expected_handler.first using diff_service_id
///   and diff_method_id is not a nullptr
///
TEST_F(SomeIpMapHandlerTest, DelMessageHandlerForAnyEventNotFound)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0xFFFF};
    const method_id_t method_id{0xFFFF};
    const major_version_t major_ver{0x00};
    std::function<void(const std::shared_ptr<message>&)> handler = msg_hndlr_cbk_function;

    const service_id_t diff_service_id{0x64};
    const method_id_t diff_method_id{0x8FFF};
    const major_version_t diff_major_ver{0x00};

    m_someip_map_handler.add_message_handler(diff_service_id, instance_id, diff_method_id, diff_major_ver, handler);

    std::pair<message_handler_t, bool> expected_handler = m_someip_map_handler.get_message_handler(
        diff_service_id, instance_id, diff_method_id, diff_major_ver, e_serializer::E_SOMEIP);
    EXPECT_NE(nullptr, expected_handler.first);

    // Perform Test using service_id and instance_id
    m_someip_map_handler.del_message_handler(service_id, instance_id, method_id, major_ver);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);

    // Perform Cleanup
    m_someip_map_handler.del_message_handler(diff_service_id, instance_id, diff_method_id, diff_major_ver);
    expected_handler = m_someip_map_handler.get_message_handler(diff_service_id,
                                                                instance_id,
                                                                diff_method_id,
                                                                diff_major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);
}

///
/// @brief Tests that the someip_map_handler::get_message_handler() executes correctly
/// when the method_id parameter is greater than ANY_METHOD (0x7FFF)
///
/// Expected:
/// - Obtained message_handler_t from expected_handler.first is not a nullptr
///
TEST_F(SomeIpMapHandlerTest, GetMessageHandlerForEvents)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const method_id_t method_id{0x8FFF};
    const major_version_t major_ver{0x00};
    std::function<void(const std::shared_ptr<message>&)> handler = msg_hndlr_cbk_function;

    m_someip_map_handler.add_message_handler(service_id, instance_id, method_id, major_ver, handler);

    // Perform Test
    std::pair<message_handler_t, bool> expected_handler
        = m_someip_map_handler.get_message_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP);
    EXPECT_NE(nullptr, expected_handler.first);

    // Perform Cleanup
    m_someip_map_handler.del_message_handler(service_id, instance_id, method_id, major_ver);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);
}

///
/// @brief Tests that the someip_map_handler::get_message_handler() executes correctly
/// when the method_id parameter is less than or equal to ANY_METHOD (0x7FFF)
///
/// Expected:
/// - Obtained message_handler_t from expected_handler.first is not a nullptr
///
TEST_F(SomeIpMapHandlerTest, GetMessageHandlerForMethods)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const method_id_t method_id{0x7FFE};
    const major_version_t major_ver{0x00};
    std::function<void(const std::shared_ptr<message>&)> handler = msg_hndlr_cbk_function;

    m_someip_map_handler.add_message_handler(service_id, instance_id, method_id, major_ver, handler);

    // Perform Test
    std::pair<message_handler_t, bool> expected_handler
        = m_someip_map_handler.get_message_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP);
    EXPECT_NE(nullptr, expected_handler.first);

    // Perform Cleanup
    m_someip_map_handler.del_message_handler(service_id, instance_id, method_id, major_ver);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);
}

///
/// @brief Tests that the someip_map_handler::get_message_handler() executes correctly
/// when the method_id parameter is less than ANY_METHOD (0x7FFF)
/// but added message handler makes use of ANY_METHOD as its method_id parameter
///
/// Expected:
/// - Obtained message_handler_t from expected_handler.first is not a nullptr
///
TEST_F(SomeIpMapHandlerTest, GetMessageHandlerMethodIdNotFoundButAnyMethodOnly)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const method_id_t method_id{0x7FFE};
    const major_version_t major_ver{0x00};
    std::function<void(const std::shared_ptr<message>&)> handler = msg_hndlr_cbk_function;

    const method_id_t any_method_id{0x7FFF};

    m_someip_map_handler.add_message_handler(service_id, instance_id, any_method_id, major_ver, handler);

    std::pair<message_handler_t, bool> expected_handler = m_someip_map_handler.get_message_handler(
        service_id, instance_id, any_method_id, major_ver, e_serializer::E_SOMEIP);
    EXPECT_NE(nullptr, expected_handler.first);

    // Perform Test using method_id
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_NE(nullptr, expected_handler.first);

    // Perform Cleanup
    m_someip_map_handler.del_message_handler(service_id, instance_id, any_method_id, major_ver);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                any_method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);
}

///
/// @brief Tests that the someip_map_handler::get_message_handler() executes correctly
/// when the method_id parameter is less than ANY_METHOD (0x7FFF)
/// but added message handler makes use of a different value for its method_id parameter
///
/// Expected:
/// - Obtained message_handler_t from expected_handler.first is a nullptr
/// - Obtained message_handler_t from expected_handler.first using diff_method_id is not a nullptr
///
TEST_F(SomeIpMapHandlerTest, GetMessageHandlerMethodIdNotFound)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const method_id_t method_id{0x7FFE};
    const major_version_t major_ver{0x00};
    std::function<void(const std::shared_ptr<message>&)> handler = msg_hndlr_cbk_function;

    const method_id_t diff_method_id{0x7FFD};

    m_someip_map_handler.add_message_handler(service_id, instance_id, diff_method_id, major_ver, handler);

    std::pair<message_handler_t, bool> expected_handler = m_someip_map_handler.get_message_handler(
        service_id, instance_id, diff_method_id, major_ver, e_serializer::E_SOMEIP);
    EXPECT_NE(nullptr, expected_handler.first);

    // Perform Test using method_id
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);

    // Perform Cleanup
    m_someip_map_handler.del_message_handler(service_id, instance_id, diff_method_id, major_ver);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                diff_method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);
}

///
/// @brief Tests that the someip_map_handler::get_message_handler() executes correctly
/// when the method_id parameter is less than ANY_METHOD (0x7FFF)
/// but added message handler makes use of a different value as its instance_id parameter
///
/// Expected:
/// - Obtained message_handler_t from expected_handler.first is a nullptr
///
TEST_F(SomeIpMapHandlerTest, GetMessageHandlerForMethodInstanceIdNotFound)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const method_id_t method_id{0x7FFE};
    const major_version_t major_ver{0x00};
    std::function<void(const std::shared_ptr<message>&)> handler = msg_hndlr_cbk_function;

    const instance_id_t diff_instance_id{0x14};

    m_someip_map_handler.add_message_handler(service_id, diff_instance_id, method_id, major_ver, handler);

    std::pair<message_handler_t, bool> expected_handler = m_someip_map_handler.get_message_handler(
        service_id, diff_instance_id, method_id, major_ver, e_serializer::E_SOMEIP);
    EXPECT_NE(nullptr, expected_handler.first);

    // Perform Test using instance_id
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);

    // Perform Cleanup
    m_someip_map_handler.del_message_handler(service_id, diff_instance_id, method_id, major_ver);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                diff_instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);
}

///
/// @brief Tests that the someip_map_handler::get_message_handler() executes correctly
/// when the method_id parameter is greater ANY_METHOD (0x7FFF)
/// but added message handler makes use of ANY_EVENT (0xFFFF) as its method_id parameter
///
/// Expected:
/// - Obtained message_handler_t from expected_handler.first is not a nullptr
///
TEST_F(SomeIpMapHandlerTest, GetMessageHandlerEventIdNotFoundButAnyEventOnly)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const method_id_t method_id{0x8FFF};
    const major_version_t major_ver{0x00};
    std::function<void(const std::shared_ptr<message>&)> handler = msg_hndlr_cbk_function;

    const method_id_t any_event_id{0xFFFF};

    m_someip_map_handler.add_message_handler(service_id, instance_id, any_event_id, major_ver, handler);

    std::pair<message_handler_t, bool> expected_handler = m_someip_map_handler.get_message_handler(
        service_id, instance_id, any_event_id, major_ver, e_serializer::E_SOMEIP);
    EXPECT_NE(nullptr, expected_handler.first);

    // Perform Test using method_id
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_NE(nullptr, expected_handler.first);

    // Perform Cleanup
    m_someip_map_handler.del_message_handler(service_id, instance_id, any_event_id, major_ver);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                any_event_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);
}

///
/// @brief Tests that the someip_map_handler::get_message_handler() executes correctly
/// when the method_id parameter is greater than ANY_METHOD (0x7FFF)
/// but added message handler makes use of a different value for its method_id parameter
///
/// Expected:
/// - Obtained message_handler_t from expected_handler.first is a nullptr
///
TEST_F(SomeIpMapHandlerTest, GetMessageHandlerEventIdNotFound)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const method_id_t method_id{0x8FFF};
    const major_version_t major_ver{0x00};
    std::function<void(const std::shared_ptr<message>&)> handler = msg_hndlr_cbk_function;

    const method_id_t diff_event_id{0x8FFD};

    m_someip_map_handler.add_message_handler(service_id, instance_id, diff_event_id, major_ver, handler);

    std::pair<message_handler_t, bool> expected_handler = m_someip_map_handler.get_message_handler(
        service_id, instance_id, diff_event_id, major_ver, e_serializer::E_SOMEIP);
    EXPECT_NE(nullptr, expected_handler.first);

    // Perform Test using method_id
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);

    // Perform Cleanup
    m_someip_map_handler.del_message_handler(service_id, instance_id, method_id, major_ver);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);
}

///
/// @brief Tests that the someip_map_handler::get_message_handler() executes correctly
/// when the method_id parameter is greater than ANY_METHOD (0x7FFF)
/// but added message handler makes use of a different value for its instance_id parameter
///
/// Expected:
/// - Obtained message_handler_t from expected_handler.first is a nullptr
///
TEST_F(SomeIpMapHandlerTest, GetMessageHandlerForEventInstanceIdNotFound)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const method_id_t method_id{0x8FFF};
    const major_version_t major_ver{0x00};
    std::function<void(const std::shared_ptr<message>&)> handler = msg_hndlr_cbk_function;

    const instance_id_t diff_instance_id{0x14};

    m_someip_map_handler.add_message_handler(service_id, diff_instance_id, method_id, major_ver, handler);

    std::pair<message_handler_t, bool> expected_handler = m_someip_map_handler.get_message_handler(
        service_id, diff_instance_id, method_id, major_ver, e_serializer::E_SOMEIP);
    EXPECT_NE(nullptr, expected_handler.first);

    // Perform Test using instance_id
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);

    // Perform Cleanup
    m_someip_map_handler.del_message_handler(service_id, instance_id, method_id, major_ver);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);
}

///
/// @brief Tests that the someip_map_handler::set_available_handler() executes correctly
/// when the method_id parameter is greater than or equal to ANY_METHOD (0x7FFF)
/// and is_available parameter is equal to true
///
/// Expected:
/// - Obtained message_handler from get_message_handler is not a nullptr
/// - expected_handler.second is equal to true
///
TEST_F(SomeIpMapHandlerTest, SetAvailableHandlerEventIdIsAvailable)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const method_id_t method_id{0x8FFF};
    const major_version_t major_ver{0x00};
    std::function<void(const std::shared_ptr<message>&)> handler = msg_hndlr_cbk_function;

    m_someip_map_handler.add_message_handler(service_id, instance_id, method_id, major_ver, handler);

    std::pair<message_handler_t, bool> expected_handler
        = m_someip_map_handler.get_message_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP);
    EXPECT_TRUE(expected_handler.second);

    // Perform Test
    m_someip_map_handler
        .set_available_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP, true);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_TRUE(expected_handler.second);

    // Perform Cleanup
    m_someip_map_handler.del_message_handler(service_id, instance_id, method_id, major_ver);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);
}

///
/// @brief Tests that the someip_map_handler::set_available_handler() executes correctly
/// when the method_id parameter is greater than or equal to ANY_METHOD (0x7FFF)
/// and is_available parameter is equal to false
///
/// Expected:
/// - Obtained message_handler from get_message_handler is not a nullptr
/// - expected_handler.second is equal to false
///
TEST_F(SomeIpMapHandlerTest, SetAvailableHandlerEventIdIsNotAvailable)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const method_id_t method_id{0x8FFF};
    const major_version_t major_ver{0x00};
    std::function<void(const std::shared_ptr<message>&)> handler = msg_hndlr_cbk_function;

    m_someip_map_handler.add_message_handler(service_id, instance_id, method_id, major_ver, handler);

    std::pair<message_handler_t, bool> expected_handler
        = m_someip_map_handler.get_message_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP);
    EXPECT_TRUE(expected_handler.second);

    // Perform Test
    m_someip_map_handler
        .set_available_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP, false);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_FALSE(expected_handler.second);

    // Perform Cleanup
    m_someip_map_handler.del_message_handler(service_id, instance_id, method_id, major_ver);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);
}

///
/// @brief Tests that the someip_map_handler::set_available_handler() executes correctly
/// when the method_id parameter is greater than or equal to ANY_METHOD (0x7FFF)
/// and is_available parameter is set to false at the start then set to true
///
/// Expected:
/// - Obtained message_handler from get_message_handler is not a nullptr
/// - expected_handler.second will match the last parameter of set_available_handler()
///
TEST_F(SomeIpMapHandlerTest, SetAvailableHandlerEventIdIsNotAvailableThenAvailable)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const method_id_t method_id{0x8FFF};
    const major_version_t major_ver{0x00};
    std::function<void(const std::shared_ptr<message>&)> handler = msg_hndlr_cbk_function;

    m_someip_map_handler.add_message_handler(service_id, instance_id, method_id, major_ver, handler);

    std::pair<message_handler_t, bool> expected_handler
        = m_someip_map_handler.get_message_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP);
    EXPECT_TRUE(expected_handler.second);

    // Perform Test
    // Test when handler is not available
    m_someip_map_handler
        .set_available_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP, false);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_FALSE(expected_handler.second);

    // Test when handler is available
    m_someip_map_handler
        .set_available_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP, true);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_TRUE(expected_handler.second);

    // Perform Cleanup
    m_someip_map_handler.del_message_handler(service_id, instance_id, method_id, major_ver);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);
}

///
/// @brief Tests that the someip_map_handler::set_available_handler() executes correctly
/// when the message handler key's major version does not exist in the available handler list but
/// a corresponding ANY_MAJOR major version exists
///
/// Expected:
/// - Obtained message_handler from get_message_handler is not a nullptr
/// - expected_handler.second is equal to true
///
TEST_F(SomeIpMapHandlerTest, SetAvailableHandlerEventIdIsAvailableUsesAnyMajor)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const method_id_t method_id{0x8FFF};
    const major_version_t major_ver{0x01};
    std::function<void(const std::shared_ptr<message>&)> handler = msg_hndlr_cbk_function;

    m_someip_map_handler.add_message_handler(service_id, instance_id, method_id, ANY_MAJOR, handler);

    std::pair<message_handler_t, bool> expected_handler
        = m_someip_map_handler.get_message_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP);
    EXPECT_TRUE(expected_handler.second);

    // Perform Test
    m_someip_map_handler
        .set_available_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP, true);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_TRUE(expected_handler.second);

    // Perform Cleanup
    m_someip_map_handler.del_message_handler(service_id, instance_id, method_id, ANY_MAJOR);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);
}

///
/// @brief Tests that the someip_map_handler::set_available_handler() executes correctly
/// when the message handler key's event ID does not exist in the available handler list but
/// a corresponding ANY_EVENT event ID exists
///
/// Expected:
/// - Obtained message_handler from get_message_handler is not a nullptr
/// - expected_handler.second will match the last parameter of set_available_handler()
///
TEST_F(SomeIpMapHandlerTest, SetAvailableHandlerEventUsesAnyEvent)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const method_id_t method_id{0x8001};
    const major_version_t major_ver{0x01};
    std::function<void(const std::shared_ptr<message>&)> handler = msg_hndlr_cbk_function;

    m_someip_map_handler.add_message_handler(service_id, instance_id, ANY_EVENT, major_ver, handler);

    std::pair<message_handler_t, bool> expected_handler
        = m_someip_map_handler.get_message_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP);
    EXPECT_TRUE(expected_handler.second);

    // Perform Test
    // Test when handler is not available
    m_someip_map_handler
        .set_available_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP, false);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_FALSE(expected_handler.second);

    // Test when handler is available
    m_someip_map_handler
        .set_available_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP, true);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_TRUE(expected_handler.second);

    // Perform Cleanup
    m_someip_map_handler.del_message_handler(service_id, instance_id, ANY_EVENT, major_ver);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);
}

///
/// @brief Tests that the someip_map_handler::set_available_handler() executes correctly
/// when the message handler key's event ID and major version does not exist in the available
/// handler list but a corresponding ANY_METHOD event ID and ANY_MAJOR major version exist
///
/// Expected:
/// - Obtained message_handler from get_message_handler is not a nullptr
/// - expected_handler.second will match the last parameter of set_available_handler()
///
TEST_F(SomeIpMapHandlerTest, SetAvailableHandlerEventUsesAnyEventAndAnyMajor)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const method_id_t method_id{0x8001};
    const major_version_t major_ver{0x01};
    std::function<void(const std::shared_ptr<message>&)> handler = msg_hndlr_cbk_function;

    m_someip_map_handler.add_message_handler(service_id, instance_id, ANY_EVENT, ANY_MAJOR, handler);

    std::pair<message_handler_t, bool> expected_handler
        = m_someip_map_handler.get_message_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP);
    EXPECT_TRUE(expected_handler.second);

    // Perform Test
    // Test when handler is not available
    m_someip_map_handler
        .set_available_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP, false);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_FALSE(expected_handler.second);

    // Test when handler is available
    m_someip_map_handler
        .set_available_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP, true);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_TRUE(expected_handler.second);

    // Perform Cleanup
    m_someip_map_handler.del_message_handler(service_id, instance_id, ANY_EVENT, ANY_MAJOR);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);
}

///
/// @brief Tests that the someip_map_handler::set_available_handler() executes correctly
/// when the method_id parameter is less than ANY_METHOD (0x7FFF)
/// and is_available parameter is equal to true
///
/// Expected:
/// - Obtained message_handler from get_message_handler is not a nullptr
/// - expected_handler.second is equal to true
///
TEST_F(SomeIpMapHandlerTest, SetAvailableHandlerMethodIdIsAvailable)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const method_id_t method_id{0x7FFE};
    const major_version_t major_ver{0x00};
    std::function<void(const std::shared_ptr<message>&)> handler = msg_hndlr_cbk_function;

    m_someip_map_handler.add_message_handler(service_id, instance_id, method_id, major_ver, handler);

    std::pair<message_handler_t, bool> expected_handler
        = m_someip_map_handler.get_message_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP);
    EXPECT_TRUE(expected_handler.second);

    // Perform Test
    m_someip_map_handler
        .set_available_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP, true);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_TRUE(expected_handler.second);

    // Perform Cleanup
    m_someip_map_handler.del_message_handler(service_id, instance_id, method_id, major_ver);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);
}

///
/// @brief Tests that the someip_map_handler::set_available_handler() executes correctly
/// when the method_id parameter is less than ANY_METHOD (0x7FFF)
/// and is_available parameter is equal to false
///
/// Expected:
/// - Obtained message_handler from get_message_handler is not a nullptr
/// - expected_handler.second is equal to false
///
TEST_F(SomeIpMapHandlerTest, SetAvailableHandlerMethodIdIsNotAvailable)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const method_id_t method_id{0x7FFE};
    const major_version_t major_ver{0x00};
    std::function<void(const std::shared_ptr<message>&)> handler = msg_hndlr_cbk_function;

    m_someip_map_handler.add_message_handler(service_id, instance_id, method_id, major_ver, handler);

    std::pair<message_handler_t, bool> expected_handler
        = m_someip_map_handler.get_message_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP);
    EXPECT_TRUE(expected_handler.second);

    // Perform Test
    m_someip_map_handler
        .set_available_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP, false);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_FALSE(expected_handler.second);

    // Perform Cleanup
    m_someip_map_handler.del_message_handler(service_id, instance_id, method_id, major_ver);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);
}

///
/// @brief Tests that the someip_map_handler::set_available_handler() executes correctly
/// when the method_id parameter is less than ANY_METHOD (0x7FFF)
/// and is_available parameter is set to false at the start then set to true
///
/// Expected:
/// - Obtained message_handler from get_message_handler is not a nullptr
/// - expected_handler.second will match the last parameter of set_available_handler()
///
TEST_F(SomeIpMapHandlerTest, SetAvailableHandlerMethodIdIsNotAvailableThenAvailable)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const method_id_t method_id{0x7FFE};
    const major_version_t major_ver{0x00};
    std::function<void(const std::shared_ptr<message>&)> handler = msg_hndlr_cbk_function;

    m_someip_map_handler.add_message_handler(service_id, instance_id, method_id, major_ver, handler);

    std::pair<message_handler_t, bool> expected_handler
        = m_someip_map_handler.get_message_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP);
    EXPECT_TRUE(expected_handler.second);

    // Perform Test
    // Test when handler is not available
    m_someip_map_handler
        .set_available_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP, false);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_FALSE(expected_handler.second);

    // Test when handler is available
    m_someip_map_handler
        .set_available_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP, true);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_TRUE(expected_handler.second);

    // Perform Cleanup
    m_someip_map_handler.del_message_handler(service_id, instance_id, method_id, major_ver);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);
}

///
/// @brief Tests that the someip_map_handler::set_available_handler() executes correctly
/// when the message handler key's major version does not exist in the available handler list but
/// a corresponding ANY_MAJOR major version exists
///
/// Expected:
/// - Obtained message_handler from get_message_handler is not a nullptr
/// - expected_handler.second is equal to true
///
TEST_F(SomeIpMapHandlerTest, SetAvailableHandlerMethodIdIsAvailableUsesAnyMajor)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const method_id_t method_id{0x7FFE};
    const major_version_t major_ver{0x01};
    std::function<void(const std::shared_ptr<message>&)> handler = msg_hndlr_cbk_function;

    m_someip_map_handler.add_message_handler(service_id, instance_id, method_id, ANY_MAJOR, handler);

    std::pair<message_handler_t, bool> expected_handler
        = m_someip_map_handler.get_message_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP);
    EXPECT_TRUE(expected_handler.second);

    // Perform Test
    m_someip_map_handler
        .set_available_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP, true);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_TRUE(expected_handler.second);

    // Perform Cleanup
    m_someip_map_handler.del_message_handler(service_id, instance_id, method_id, ANY_MAJOR);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);
}

///
/// @brief Tests that the someip_map_handler::set_available_handler() executes correctly
/// when the message handler key's method ID does not exist in the available handler list but
/// a corresponding ANY_METHOD method ID exists
///
/// Expected:
/// - Obtained message_handler from get_message_handler is not a nullptr
/// - expected_handler.second will match the last parameter of set_available_handler()
///
TEST_F(SomeIpMapHandlerTest, SetAvailableHandlerMethodUsesAnyMethod)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const method_id_t method_id{0x0001};
    const major_version_t major_ver{0x01};
    std::function<void(const std::shared_ptr<message>&)> handler = msg_hndlr_cbk_function;

    m_someip_map_handler.add_message_handler(service_id, instance_id, ANY_METHOD, major_ver, handler);

    std::pair<message_handler_t, bool> expected_handler
        = m_someip_map_handler.get_message_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP);
    EXPECT_TRUE(expected_handler.second);

    // Perform Test
    // Test when handler is not available
    m_someip_map_handler
        .set_available_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP, false);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_FALSE(expected_handler.second);

    // Test when handler is available
    m_someip_map_handler
        .set_available_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP, true);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_TRUE(expected_handler.second);

    // Perform Cleanup
    m_someip_map_handler.del_message_handler(service_id, instance_id, ANY_METHOD, major_ver);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);
}

///
/// @brief Tests that the someip_map_handler::set_available_handler() executes correctly
/// when the message handler key's method ID and major version does not exist in the available
/// handler list but a corresponding ANY_METHOD method ID and ANY_MAJOR major version exist
///
/// Expected:
/// - Obtained message_handler from get_message_handler is not a nullptr
/// - expected_handler.second will match the last parameter of set_available_handler()
///
TEST_F(SomeIpMapHandlerTest, SetAvailableHandlerMethodUsesAnyMethodAndAnyMajor)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const method_id_t method_id{0x0001};
    const major_version_t major_ver{0x01};
    std::function<void(const std::shared_ptr<message>&)> handler = msg_hndlr_cbk_function;

    m_someip_map_handler.add_message_handler(service_id, instance_id, ANY_METHOD, ANY_MAJOR, handler);

    std::pair<message_handler_t, bool> expected_handler
        = m_someip_map_handler.get_message_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP);
    EXPECT_TRUE(expected_handler.second);

    // Perform Test
    // Test when handler is not available
    m_someip_map_handler
        .set_available_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP, false);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_FALSE(expected_handler.second);

    // Test when handler is available
    m_someip_map_handler
        .set_available_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP, true);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_TRUE(expected_handler.second);

    // Perform Cleanup
    m_someip_map_handler.del_message_handler(service_id, instance_id, ANY_METHOD, ANY_MAJOR);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);
}

///
/// @brief Tests that the someip_map_handler::add_message_handler() executes correctly
/// when the same event key adds two different message handlers
///
/// Expected:
/// - Obtained message_handler_t from expected_handler.first after addition
///   of first message handler is invoked and msg_hndlr_cbk_1_flag is equal to true
///   while msg_hndlr_cbk_2_flag is still equal to false
/// - After reinitialization of cbk flags, the obtained message_handler_t from
///   expected_handler.first after addition of second message handler is invoked and
///   msg_hndlr_cbk_1_flag is equal to true while msg_hndlr_cbk_2_flag is still equal to false
///
TEST_F(SomeIpMapHandlerTest, SameEventIdDifferentHandlers)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major_ver{0x00};
    const method_id_t event_id{0x8FFF};

    bool msg_hndlr_cbk_1_flag    = false;
    bool msg_hndlr_cbk_2_flag    = false;
    std::shared_ptr<message> msg = std::make_shared<message_impl>();

    std::function<void(const std::shared_ptr<message>&)> msg_hndlr_cbk_function_1;
    msg_hndlr_cbk_function_1 = [&msg_hndlr_cbk_1_flag](const std::shared_ptr<message>& msg) {
        msg_hndlr_cbk_1_flag = true;
    };

    std::function<void(const std::shared_ptr<message>&)> msg_hndlr_cbk_function_2;
    msg_hndlr_cbk_function_2 = [&msg_hndlr_cbk_2_flag](const std::shared_ptr<message>& msg) {
        msg_hndlr_cbk_2_flag = true;
    };

    // Perform Test
    m_someip_map_handler.add_message_handler(service_id, instance_id, event_id, major_ver, msg_hndlr_cbk_function_1);
    std::pair<message_handler_t, bool> expected_handler
        = m_someip_map_handler.get_message_handler(service_id, instance_id, event_id, major_ver, e_serializer::E_SOMEIP);

    if (expected_handler.first != nullptr)
    {
        expected_handler.first(msg);
    }
    EXPECT_TRUE(msg_hndlr_cbk_1_flag);
    EXPECT_FALSE(msg_hndlr_cbk_2_flag);

    // Reinitialize the cbk flags to false and test using new cbk
    msg_hndlr_cbk_1_flag = false;
    msg_hndlr_cbk_2_flag = false;

    m_someip_map_handler.add_message_handler(service_id, instance_id, event_id, major_ver, msg_hndlr_cbk_function_2);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                event_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);

    if (expected_handler.first != nullptr)
    {
        expected_handler.first(msg);
    }
    EXPECT_TRUE(msg_hndlr_cbk_1_flag);
    EXPECT_FALSE(msg_hndlr_cbk_2_flag);

    // Perform Cleanup
    m_someip_map_handler.del_message_handler(service_id, instance_id, event_id, major_ver);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                event_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);
}

///
/// @brief Tests that the someip_map_handler::add_message_handler() executes correctly
/// when the same method key adds two different message handlers
///
/// Expected:
/// - Obtained message_handler_t from expected_handler.first after addition
///   of first message handler is invoked and msg_hndlr_cbk_1_flag is equal to true
///   while msg_hndlr_cbk_2_flag is still equal to false
/// - After reinitialization of cbk flags, the obtained message_handler_t from
///   expected_handler.first after addition of second message handler is invoked and
///   msg_hndlr_cbk_1_flag is equal to true while msg_hndlr_cbk_2_flag is still equal to false
///
TEST_F(SomeIpMapHandlerTest, SameMethodIdDifferentHandlers)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major_ver{0x00};
    const method_id_t method_id{0x7FFE};

    bool msg_hndlr_cbk_1_flag    = false;
    bool msg_hndlr_cbk_2_flag    = false;
    std::shared_ptr<message> msg = std::make_shared<message_impl>();

    std::function<void(const std::shared_ptr<message>&)> msg_hndlr_cbk_function_1;
    msg_hndlr_cbk_function_1 = [&msg_hndlr_cbk_1_flag](const std::shared_ptr<message>& msg) {
        msg_hndlr_cbk_1_flag = true;
    };

    std::function<void(const std::shared_ptr<message>&)> msg_hndlr_cbk_function_2;
    msg_hndlr_cbk_function_2 = [&msg_hndlr_cbk_2_flag](const std::shared_ptr<message>& msg) {
        msg_hndlr_cbk_2_flag = true;
    };

    // Perform Test
    m_someip_map_handler.add_message_handler(service_id, instance_id, method_id, major_ver, msg_hndlr_cbk_function_1);
    std::pair<message_handler_t, bool> expected_handler
        = m_someip_map_handler.get_message_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP);

    if (expected_handler.first != nullptr)
    {
        expected_handler.first(msg);
    }
    EXPECT_TRUE(msg_hndlr_cbk_1_flag);
    EXPECT_FALSE(msg_hndlr_cbk_2_flag);

    // Reinitialize the cbk flags to false and test using new cbk
    msg_hndlr_cbk_1_flag = false;
    msg_hndlr_cbk_2_flag = false;

    m_someip_map_handler.add_message_handler(service_id, instance_id, method_id, major_ver, msg_hndlr_cbk_function_2);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);

    if (expected_handler.first != nullptr)
    {
        expected_handler.first(msg);
    }
    EXPECT_TRUE(msg_hndlr_cbk_1_flag);
    EXPECT_FALSE(msg_hndlr_cbk_2_flag);

    // Perform Cleanup
    m_someip_map_handler.del_message_handler(service_id, instance_id, method_id, major_ver);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);
}

///
/// @brief Tests that the someip_map_handler::add_message_handler() executes correctly
/// when different event keys use the same message handler
///
/// Expected:
/// - Obtained message_handler_t from first_expected_handler.first
///   is equal to the added message handler
/// - Obtained message_handler_t from second_expected_handler.first
///   is equal to the added message handler
///
TEST_F(SomeIpMapHandlerTest, DifferentEventIdsSameHandler)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major_ver{0x00};
    const method_id_t event_id{0x8FFF};

    const service_id_t second_service_id{0x64};
    const instance_id_t second_instance_id{0x14};
    const major_version_t second_major_ver{0x01};
    const method_id_t second_event_id{0x8FFE};

    int msg_hndlr_cbk_invoke_count = 0;
    std::shared_ptr<message> msg   = std::make_shared<message_impl>();

    std::function<void(const std::shared_ptr<message>&)> msg_hndlr_cbk_function;
    msg_hndlr_cbk_function = [&msg_hndlr_cbk_invoke_count](const std::shared_ptr<message>& msg) {
        msg_hndlr_cbk_invoke_count++;
    };

    // Perform Test
    m_someip_map_handler.add_message_handler(service_id, instance_id, event_id, major_ver, msg_hndlr_cbk_function);
    std::pair<message_handler_t, bool> first_expected_handler
        = m_someip_map_handler.get_message_handler(service_id, instance_id, event_id, major_ver, e_serializer::E_SOMEIP);

    if (first_expected_handler.first != nullptr)
    {
        first_expected_handler.first(msg);
    }
    EXPECT_EQ(msg_hndlr_cbk_invoke_count, 1);

    m_someip_map_handler.add_message_handler(second_service_id,
                                             second_instance_id,
                                             second_event_id,
                                             second_major_ver,
                                             msg_hndlr_cbk_function);
    std::pair<message_handler_t, bool> second_expected_handler = m_someip_map_handler.get_message_handler(
        second_service_id, second_instance_id, second_event_id, second_major_ver, e_serializer::E_SOMEIP);

    if (second_expected_handler.first != nullptr)
    {
        second_expected_handler.first(msg);
    }
    EXPECT_EQ(msg_hndlr_cbk_invoke_count, 2);

    // Perform Cleanup
    m_someip_map_handler.del_message_handler(service_id, instance_id, event_id, major_ver);
    first_expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                      instance_id,
                                                                      event_id,
                                                                      major_ver,
                                                                      e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, first_expected_handler.first);

    m_someip_map_handler.del_message_handler(second_service_id, second_instance_id, second_event_id, second_major_ver);
    second_expected_handler = m_someip_map_handler.get_message_handler(second_service_id,
                                                                       second_instance_id,
                                                                       second_event_id,
                                                                       second_major_ver,
                                                                       e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, second_expected_handler.first);
}

///
/// @brief Tests that the someip_map_handler::add_message_handler() executes correctly
/// when different method keys use the same message handler
///
/// Expected:
/// - Obtained message_handler_t from first_expected_handler.first
///   is equal to the added message handler
/// - Obtained message_handler_t from second_expected_handler.first
///   is equal to the added message handler
///
TEST_F(SomeIpMapHandlerTest, DifferentMethodIdsSameHandler)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major_ver{0x00};
    const method_id_t method_id{0x7FFE};

    const service_id_t second_service_id{0x64};
    const instance_id_t second_instance_id{0x14};
    const major_version_t second_major_ver{0x01};
    const method_id_t second_method_id{0x7FFD};

    int msg_hndlr_cbk_invoke_count = 0;
    std::shared_ptr<message> msg   = std::make_shared<message_impl>();

    std::function<void(const std::shared_ptr<message>&)> msg_hndlr_cbk_function;
    msg_hndlr_cbk_function = [&msg_hndlr_cbk_invoke_count](const std::shared_ptr<message>& msg) {
        msg_hndlr_cbk_invoke_count++;
    };

    // Perform Test
    m_someip_map_handler.add_message_handler(service_id, instance_id, method_id, major_ver, msg_hndlr_cbk_function);
    std::pair<message_handler_t, bool> first_expected_handler
        = m_someip_map_handler.get_message_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP);

    if (first_expected_handler.first != nullptr)
    {
        first_expected_handler.first(msg);
    }
    EXPECT_EQ(msg_hndlr_cbk_invoke_count, 1);

    m_someip_map_handler.add_message_handler(second_service_id,
                                             second_instance_id,
                                             second_method_id,
                                             second_major_ver,
                                             msg_hndlr_cbk_function);
    std::pair<message_handler_t, bool> second_expected_handler = m_someip_map_handler.get_message_handler(
        second_service_id, second_instance_id, second_method_id, second_major_ver, e_serializer::E_SOMEIP);

    if (second_expected_handler.first != nullptr)
    {
        second_expected_handler.first(msg);
    }
    EXPECT_EQ(msg_hndlr_cbk_invoke_count, 2);

    // Perform Cleanup
    m_someip_map_handler.del_message_handler(service_id, instance_id, method_id, major_ver);
    first_expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                      instance_id,
                                                                      method_id,
                                                                      major_ver,
                                                                      e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, first_expected_handler.first);

    m_someip_map_handler.del_message_handler(second_service_id, second_instance_id, second_method_id, second_major_ver);
    second_expected_handler = m_someip_map_handler.get_message_handler(second_service_id,
                                                                       second_instance_id,
                                                                       second_method_id,
                                                                       second_major_ver,
                                                                       e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, second_expected_handler.first);
}

///
/// @brief Tests that the someip_map_handler::add_event_handler() executes correctly
/// when the method_id parameter is equal to ANY_EVENT (0xFFFF)
///
/// Expected:
/// - Obtained message_handler_t from someip_map_handler
///
TEST_F(SomeIpMapHandlerTest, AddEventHandlerForAnyEvents)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const method_id_t method_id{0xFFFF};
    const major_version_t major_ver{0x00};
    std::function<void(const std::shared_ptr<message>&)> handler = msg_hndlr_cbk_function;

    // Perform Test
    m_someip_map_handler.add_message_handler(service_id, instance_id, method_id, major_ver, handler);
    std::pair<message_handler_t, bool> expected_handler
        = m_someip_map_handler.get_message_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP);
    EXPECT_NE(nullptr, expected_handler.first);

    // Perform Cleanup
    m_someip_map_handler.del_message_handler(service_id, instance_id, method_id, major_ver);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);
}

///
/// @brief Tests that the someip_map_handler::add_event_handler() executes correctly
/// when the major_version parameter is equal to ANY_MAJOR (0xFF)
///
/// Expected:
/// - Obtained message_handler_t from someip_map_handler
///
TEST_F(SomeIpMapHandlerTest, AddEventHandlerForAnyMajor)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const method_id_t method_id{0x8001};
    const major_version_t major_ver{0xFF};
    std::function<void(const std::shared_ptr<message>&)> handler = msg_hndlr_cbk_function;

    // Perform Test
    m_someip_map_handler.add_message_handler(service_id, instance_id, method_id, major_ver, handler);
    std::pair<message_handler_t, bool> expected_handler
        = m_someip_map_handler.get_message_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP);
    EXPECT_NE(nullptr, expected_handler.first);

    // Perform Cleanup
    m_someip_map_handler.del_message_handler(service_id, instance_id, method_id, major_ver);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);
}

///
/// @brief Tests that the someip_map_handler::add_method_handler() executes correctly
/// when the method_id parameter is equal to ANY_METHOD (0x7FFF)
///
/// Expected:
/// - Obtained message_handler_t from someip_map_handler
///
TEST_F(SomeIpMapHandlerTest, AddMethodHandlerForAnyMethod)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const method_id_t method_id{0x7FFF};
    const major_version_t major_ver{0x00};
    std::function<void(const std::shared_ptr<message>&)> handler = msg_hndlr_cbk_function;

    // Perform Test
    m_someip_map_handler.add_message_handler(service_id, instance_id, method_id, major_ver, handler);
    std::pair<message_handler_t, bool> expected_handler
        = m_someip_map_handler.get_message_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP);
    EXPECT_NE(nullptr, expected_handler.first);

    // Perform Cleanup
    m_someip_map_handler.del_message_handler(service_id, instance_id, method_id, major_ver);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);
}

///
/// @brief Tests that the someip_map_handler::add_method_handler() executes correctly
/// when the major_version parameter is equal to ANY_MAJOR (0xFF)
///
/// Expected:
/// - Obtained message_handler_t from someip_map_handler
///
TEST_F(SomeIpMapHandlerTest, AddMethodHandlerForAnyMajor)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const method_id_t method_id{0x7FFE};
    const major_version_t major_ver{0xFF};
    std::function<void(const std::shared_ptr<message>&)> handler = msg_hndlr_cbk_function;

    // Perform Test
    m_someip_map_handler.add_message_handler(service_id, instance_id, method_id, major_ver, handler);
    std::pair<message_handler_t, bool> expected_handler
        = m_someip_map_handler.get_message_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP);
    EXPECT_NE(nullptr, expected_handler.first);

    // Perform Cleanup
    m_someip_map_handler.del_message_handler(service_id, instance_id, method_id, major_ver);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);
}

///
/// @brief Tests that the someip_map_handler::delete_event_handler() executes correctly
/// when the method_id parameter is equal to ANY_EVENT (0xFFFF)
///
/// Expected:
/// - Successfully deleted message_handler_t from someip_map_handler
///
TEST_F(SomeIpMapHandlerTest, DelEventHandlerForAnyEvents)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const method_id_t method_id{0x8001};
    const major_version_t major_ver{0x00};
    std::function<void(const std::shared_ptr<message>&)> handler = msg_hndlr_cbk_function;

    const method_id_t any_method_id{0xFFFF};
    std::function<void(const std::shared_ptr<message>&)> any_handler = msg_hndlr_cbk_function;

    // Perform Test
    m_someip_map_handler.add_message_handler(service_id, instance_id, any_method_id, major_ver, any_handler);
    std::pair<message_handler_t, bool> expected_handler = m_someip_map_handler.get_message_handler(
        service_id, instance_id, any_method_id, major_ver, e_serializer::E_SOMEIP);
    EXPECT_NE(nullptr, expected_handler.first);

    m_someip_map_handler.add_message_handler(service_id, instance_id, method_id, major_ver, handler);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_NE(nullptr, expected_handler.first);

    m_someip_map_handler.del_message_handler(service_id, instance_id, any_method_id, major_ver);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                any_method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_NE(nullptr, expected_handler.first);

    // Perform Cleanup
    m_someip_map_handler.del_message_handler(service_id, instance_id, method_id, major_ver);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);
}

///
/// @brief Tests that the someip_map_handler::delete_method_handler() executes correctly
/// when the method_id parameter is equal to ANY_METHOD (0x7FFF)
///
/// Expected:
/// - Successfully deleted message_handler_t from someip_map_handler
///
TEST_F(SomeIpMapHandlerTest, DelMethodHandlerForAnyMethods)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const method_id_t method_id{0x7FFE};
    const major_version_t major_ver{0x00};
    std::function<void(const std::shared_ptr<message>&)> handler = msg_hndlr_cbk_function;

    const method_id_t any_method_id{0x7FFF};
    std::function<void(const std::shared_ptr<message>&)> any_handler = msg_hndlr_cbk_function;

    // Perform Test
    m_someip_map_handler.add_message_handler(service_id, instance_id, any_method_id, major_ver, any_handler);
    std::pair<message_handler_t, bool> expected_handler = m_someip_map_handler.get_message_handler(
        service_id, instance_id, any_method_id, major_ver, e_serializer::E_SOMEIP);
    EXPECT_NE(nullptr, expected_handler.first);

    m_someip_map_handler.add_message_handler(service_id, instance_id, method_id, major_ver, handler);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_NE(nullptr, expected_handler.first);

    m_someip_map_handler.del_message_handler(service_id, instance_id, any_method_id, major_ver);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                any_method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_NE(nullptr, expected_handler.first);

    // Perform Cleanup
    m_someip_map_handler.del_message_handler(service_id, instance_id, method_id, major_ver);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);
}

///
/// @brief Tests that the someip_map_handler::delete_event_handler() executes correctly
/// when the major_ver parameter is equal to ANY_MAJOR (0xFF)
///
/// Expected:
/// - Successfully deleted message_handler_t from someip_map_handler
///
TEST_F(SomeIpMapHandlerTest, DelEventHandlerForAnyMajor)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const method_id_t method_id{0x8001};
    const major_version_t major_ver{0x00};
    std::function<void(const std::shared_ptr<message>&)> handler = msg_hndlr_cbk_function;

    const method_id_t any_major_ver{0xFF};
    std::function<void(const std::shared_ptr<message>&)> any_handler = msg_hndlr_cbk_function;

    // Perform Test
    m_someip_map_handler.add_message_handler(service_id, instance_id, method_id, any_major_ver, any_handler);
    std::pair<message_handler_t, bool> expected_handler
        = m_someip_map_handler.get_message_handler(service_id, instance_id, method_id, major_ver, e_serializer::E_SOMEIP);
    EXPECT_NE(nullptr, expected_handler.first);

    m_someip_map_handler.add_message_handler(service_id, instance_id, method_id, major_ver, handler);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_NE(nullptr, expected_handler.first);

    m_someip_map_handler.del_message_handler(service_id, instance_id, method_id, any_major_ver);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                any_major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_NE(nullptr, expected_handler.first);

    // Perform Cleanup
    m_someip_map_handler.del_message_handler(service_id, instance_id, method_id, major_ver);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);
}

///
/// @brief Tests that the someip_map_handler::delete_method_handler() executes correctly
/// when the major_ver parameter is equal to ANY_MAJOR(0xFF)
///
/// Expected:
/// - Successfully deleted message_handler_t from someip_map_handler
///
TEST_F(SomeIpMapHandlerTest, DelMethodHandlerForAnyMajor)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const method_id_t method_id{0x7FFE};
    const major_version_t major_ver{0x00};
    std::function<void(const std::shared_ptr<message>&)> handler = msg_hndlr_cbk_function;

    const method_id_t any_major_ver{0xFF};
    std::function<void(const std::shared_ptr<message>&)> any_handler = msg_hndlr_cbk_function;

    // Perform Test
    m_someip_map_handler.add_message_handler(service_id, instance_id, method_id, any_major_ver, any_handler);
    std::pair<message_handler_t, bool> expected_handler = m_someip_map_handler.get_message_handler(
        service_id, instance_id, method_id, any_major_ver, e_serializer::E_SOMEIP);
    EXPECT_NE(nullptr, expected_handler.first);

    m_someip_map_handler.add_message_handler(service_id, instance_id, method_id, major_ver, handler);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_NE(nullptr, expected_handler.first);

    m_someip_map_handler.del_message_handler(service_id, instance_id, method_id, any_major_ver);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                any_major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_NE(nullptr, expected_handler.first);

    // Perform Cleanup
    m_someip_map_handler.del_message_handler(service_id, instance_id, method_id, major_ver);
    expected_handler = m_someip_map_handler.get_message_handler(service_id,
                                                                instance_id,
                                                                method_id,
                                                                major_ver,
                                                                e_serializer::E_SOMEIP);
    EXPECT_EQ(nullptr, expected_handler.first);
}

///
/// @brief Tests that the handler with ANY_INSTANCE is added to availability handler map
///
/// Expected:
/// - Added handler can be retrieved in availability handler map
/// - Added ANY_INSTANCE handler can be retrieved when no instance id is matched
///
TEST_F(SomeIpMapHandlerTest, AddAvailabilityHandlerForAnyInstance)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{ANY_INSTANCE};
    const major_version_t major{0x00};
    const minor_version_t minor{0x00};
    const bool any_flag{false};
    availability_handler_t handler = avail_hndlr_cbk_function;

    // Perform Test
    m_someip_map_handler.add_availability_handler(service_id, instance_id, major, minor, any_flag, handler);

    EXPECT_FALSE(m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor).empty());
    EXPECT_FALSE(m_someip_map_handler.get_availability_handler(service_id, 0x00, major, minor).empty());
    // Perform Cleanup
    m_someip_map_handler.del_availability_handler(service_id, instance_id, major, minor, any_flag);
    EXPECT_TRUE(m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor).empty());
}

///
/// @brief Tests that the handler with ANY_MAJOR is added to availability handler map
///
/// Expected:
/// - Added handler can be retrieved in availability handler map
///
TEST_F(SomeIpMapHandlerTest, AddAvailabilityHandlerForAnyMajor)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major{ANY_MAJOR};
    const minor_version_t minor{0x00};
    const bool any_flag{false};
    availability_handler_t handler = avail_hndlr_cbk_function;

    // Perform Test
    m_someip_map_handler.add_availability_handler(service_id, instance_id, major, minor, any_flag, handler);

    EXPECT_FALSE(m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor).empty());
    // Perform Cleanup
    m_someip_map_handler.del_availability_handler(service_id, instance_id, major, minor, any_flag);
    EXPECT_TRUE(m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor).empty());
}

///
/// @brief Tests that the handler with ANY_MINOR is added to availability handler map
///
/// Expected:
/// - Added handler can be retrieved in availability handler map
///
TEST_F(SomeIpMapHandlerTest, AddAvailabilityHandlerForAnyMinor)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major{0x00};
    const minor_version_t minor{ANY_MINOR};
    const bool any_flag{false};
    availability_handler_t handler = avail_hndlr_cbk_function;

    // Perform Test
    m_someip_map_handler.add_availability_handler(service_id, instance_id, major, minor, any_flag, handler);

    EXPECT_FALSE(m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor).empty());
    // Perform Cleanup
    m_someip_map_handler.del_availability_handler(service_id, instance_id, major, minor, any_flag);
    EXPECT_TRUE(m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor).empty());
}

///
/// @brief Tests that the handler with Non-ANY fields is added to availability handler map
///
/// Expected:
/// - Added handler can be retrieved in availability handler map
///
TEST_F(SomeIpMapHandlerTest, AddAvailabilityHandlerForNonAny)
{
    // Test Parameters
    // Below are the values of the key structure of availability handler map
    const service_id_t service_id1{0x01};
    const instance_id_t instance_id1{0x01};
    const major_version_t major1{0x01};

    const service_id_t service_id2{0x63};
    const instance_id_t instance_id2{0x13};
    const major_version_t major2{0x02};

    // Below are the values of the structure that is the key of the nested map
    const minor_version_t minor1{0x01};
    const minor_version_t minor2{0x02};
    const minor_version_t minor3{0x03};
    const minor_version_t minor4{0x04};
    const minor_version_t minor5{0x05};
    const bool any_flag{false};

    availability_handler_t handler = avail_hndlr_cbk_function;

    // Perform Test
    m_someip_map_handler.add_availability_handler(service_id1, instance_id1, major1, minor1, any_flag, handler);
    m_someip_map_handler.add_availability_handler(service_id1, instance_id1, major1, minor2, any_flag, handler);
    m_someip_map_handler.add_availability_handler(service_id2, instance_id2, major2, minor3, any_flag, handler);
    m_someip_map_handler.add_availability_handler(service_id2, instance_id2, major2, minor4, any_flag, handler);
    m_someip_map_handler.add_availability_handler(service_id2, instance_id2, major2, minor5, any_flag, handler);

    EXPECT_FALSE(m_someip_map_handler.get_availability_handler(service_id2, instance_id2, major2, minor5).empty());
    // Perform Cleanup
    m_someip_map_handler.del_availability_handler(service_id2, instance_id2, major2, minor5, any_flag);
    EXPECT_TRUE(m_someip_map_handler.get_availability_handler(service_id2, instance_id2, major2, minor5).empty());
}

///
/// @brief Tests del_availability_handler when availability map is empty
///
/// Expected:
/// - No handler will be deleted
/// - No exception will be thrown by the deletion
///
TEST_F(SomeIpMapHandlerTest, DelAvailabilityHandlerEmptyMap)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major{0x00};
    const minor_version_t minor{0x00};
    const bool any_flag{false};

    EXPECT_NO_THROW(m_someip_map_handler.del_availability_handler(service_id, instance_id, major, minor, any_flag));
}

///
/// @brief Tests del_availability_handler when target handler is not in map
///
/// Expected:
/// - No handler will be deleted
///
TEST_F(SomeIpMapHandlerTest, DelAvailabilityHandlerNotExists)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major{0x01};
    const minor_version_t minor{0x02};
    const bool any_flag{false};
    availability_handler_t handler = avail_hndlr_cbk_function;

    // Perform Test
    m_someip_map_handler.add_availability_handler(service_id, instance_id, major, minor, any_flag, handler);
    // confirm handler is added
    EXPECT_FALSE(m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor).empty());

    // No matching ANY
    m_someip_map_handler.del_availability_handler(ANY_SERVICE, ANY_INSTANCE, ANY_MAJOR, ANY_MINOR, any_flag);
    EXPECT_FALSE(m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor).empty());
}

///
/// @brief Test del_availability_handler if minor does not match map of target handlers
///
/// Expected:
/// - No handler will be deleted
///
TEST_F(SomeIpMapHandlerTest, DelAvailabilityHandlerNotExistForMinorNotMatch)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major{0x01};
    const minor_version_t minor{0x02};
    const bool any_flag{false};
    availability_handler_t handler = avail_hndlr_cbk_function;

    // Perform Test
    m_someip_map_handler.add_availability_handler(service_id, instance_id, major, minor, any_flag, handler);
    // Confirm handler is added
    EXPECT_FALSE(m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor).empty());

    // No matching ANY_MINOR
    m_someip_map_handler.del_availability_handler(service_id, instance_id, major, ANY_MINOR, any_flag);
    EXPECT_FALSE(m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor).empty());
}

///
/// @brief Tests del_availability_handler when target handler is in the map
///
/// Expected:
/// - handler will be deleted
///
TEST_F(SomeIpMapHandlerTest, DelAvailabilityHandlerExists)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major{0x01};
    const minor_version_t minor{0x02};
    const bool any_flag{false};
    availability_handler_t handler = avail_hndlr_cbk_function;

    // Perform Test
    m_someip_map_handler.add_availability_handler(service_id, instance_id, major, minor, any_flag, handler);
    // Confirm handler is added
    EXPECT_FALSE(m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor).empty());

    // Delete handler
    m_someip_map_handler.del_availability_handler(service_id, instance_id, major, minor, any_flag);
    EXPECT_TRUE(m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor).empty());
}

///
/// @brief Tests get_availability_handler when target handler is not in map
///
/// Expected:
/// - No handler will be retrieved
///
TEST_F(SomeIpMapHandlerTest, GetAvailabilityHandlerNotExists)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major{0x01};
    const minor_version_t minor{0x02};
    const bool any_flag{false};
    availability_handler_t handler = avail_hndlr_cbk_function;

    // Perform Test
    // Unregistered
    EXPECT_TRUE(m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor).empty());

    // confirm handler is added
    m_someip_map_handler.add_availability_handler(service_id, instance_id, major, minor, any_flag, handler);
    EXPECT_FALSE(m_someip_map_handler.get_availability_handler(service_id, instance_id, major, minor).empty());

    // No matching minor
    EXPECT_TRUE(m_someip_map_handler.get_availability_handler(service_id, instance_id, major, 0x00).empty());

    // No matching major
    EXPECT_TRUE(m_someip_map_handler.get_availability_handler(service_id, instance_id, 0x00, minor).empty());

    // No matching instance id
    EXPECT_TRUE(m_someip_map_handler.get_availability_handler(service_id, 0x00, major, minor).empty());

    // No matching service id
    EXPECT_TRUE(m_someip_map_handler.get_availability_handler(0x00, instance_id, major, minor).empty());
}

///
/// @brief Tests add_subscriptionstate_handler to add handler successfully
///
/// Expected:
/// - Set handler wil be added successfully
///
TEST_F(SomeIpMapHandlerTest, AddSubscriptionStateHandlerAddValid)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major{0x01};
    const event_id_t event{0x05};
    sub_state_handler_t handler = subs_state_hndlr_cbk_function;

    // Perform Test
    m_someip_map_handler.add_subscriptionstate_handler(service_id, instance_id, major, event, handler);
    // confirm handler is added
    EXPECT_NE(nullptr, m_someip_map_handler.get_subscriptionstate_handler(service_id, instance_id, major, event));
    // Perform cleanup
    m_someip_map_handler.del_subscriptionstate_handler(service_id, instance_id, major, event);
    EXPECT_EQ(nullptr, m_someip_map_handler.get_subscriptionstate_handler(service_id, instance_id, major, event));
}

///
/// @brief Tests get_subscriptionstate_handler when target handler is not in map
///
/// Expected:
/// - No handler will be retrieved
///
TEST_F(SomeIpMapHandlerTest, GetSubscriptionStateHandlerNotExists)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major{0x01};
    const event_id_t event{0x05};
    sub_state_handler_t handler = subs_state_hndlr_cbk_function;

    // Perform Test
    m_someip_map_handler.add_subscriptionstate_handler(service_id, instance_id, major, event, handler);
    // confirm handler is added
    EXPECT_NE(nullptr, m_someip_map_handler.get_subscriptionstate_handler(service_id, instance_id, major, event));
    // retrieve and delete handler not existing in map
    EXPECT_EQ(nullptr, m_someip_map_handler.get_subscriptionstate_handler(service_id, instance_id, major, 0x06));
    m_someip_map_handler.del_subscriptionstate_handler(service_id, instance_id, major, 0x06);
    // confirm added handler still exists
    EXPECT_NE(nullptr, m_someip_map_handler.get_subscriptionstate_handler(service_id, instance_id, major, event));
}

///
/// @brief Tests get_subscriptionstate_handler and del_subscriptionstate_handler when handler map is empty
///
/// Expected:
/// - No handler will be retrieved
/// - No exception will be thrown by the deletion
///
TEST_F(SomeIpMapHandlerTest, GetSubscriptionStateHandlerEmptyMap)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major{0x01};
    const event_id_t event{0x05};

    EXPECT_EQ(nullptr, m_someip_map_handler.get_subscriptionstate_handler(service_id, instance_id, major, event));
    EXPECT_NO_THROW(m_someip_map_handler.del_subscriptionstate_handler(service_id, instance_id, major, event));
}

///
/// @brief Tests that specified tx request route key is added to the container
/// when the tx request route key does not exist in the container. Addition is
/// confirmed by using someip_map_handler::get_tx_request_route
///
/// Expected:
/// - nullptr is not returned by get_tx_request_route
/// - tx request route map is not empty
/// - e_map_entry_state::E_ADDED is set after add_tx_request_route is invoked
///
TEST_F(SomeIpMapHandlerTest, AddTxRequestRouteNewRoute)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major_version{0x01};
    tx_request_route_ptr_t route_info{nullptr}, result{nullptr};
    route_info                         = std::make_shared<tx_request_route_s>();
    tx_request_route_handler_t handler = tx_request_route_hndlr_cbk_function;
    m_map_entry_state                  = e_map_entry_state::E_DELETED;

    // Set tx method route handler
    m_someip_map_handler.set_tx_method_route_handler(handler);

    // Perform Test
    m_someip_map_handler.add_tx_request_route(service_id, instance_id, major_version, route_info);
    EXPECT_EQ(e_map_entry_state::E_ADDED, m_map_entry_state);

    // Confirm added route info still exists and map is not empty
    result = m_someip_map_handler.get_tx_request_route(service_id, instance_id, major_version);
    EXPECT_NE(nullptr, result);
    EXPECT_FALSE(m_someip_map_handler.get_tx_request_route_map().empty());
}

///
/// @brief Tests that specified tx request route key is not added to the container
/// when the tx request route key exists in the container. Addition is confirmed by
/// using someip_map_handler::get_tx_request_route
///
/// Expected:
/// - nullptr is not returned by get_tx_request_route
/// - tx request route map is not empty
/// - e_map_entry_state::E_ADDED is set after add_tx_request_route is invoked
/// - values of the first route_info should not been overidden
///
TEST_F(SomeIpMapHandlerTest, AddTxRequestRouteExistingRoute)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major_version{0x01};
    tx_request_route_ptr_t route_info{nullptr}, route_info_new{nullptr}, result{nullptr};
    tx_request_route_handler_t handler = tx_request_route_hndlr_cbk_function;
    m_map_entry_state                  = e_map_entry_state::E_DELETED;

    route_info                = std::make_shared<tx_request_route_s>();
    route_info->minor         = 0x0013;
    route_info->udp.is_server = true;
    route_info->tcp.is_server = true;

    route_info_new                = std::make_shared<tx_request_route_s>();
    route_info_new->minor         = 0x0014;
    route_info_new->udp.is_server = false;
    route_info_new->tcp.is_server = false;

    // Set tx method route handler
    m_someip_map_handler.set_tx_method_route_handler(handler);

    // Perform Test
    m_someip_map_handler.add_tx_request_route(service_id, instance_id, major_version, route_info);
    EXPECT_EQ(e_map_entry_state::E_ADDED, m_map_entry_state);

    // Confirm added route info still exists
    result = m_someip_map_handler.get_tx_request_route(service_id, instance_id, major_version);
    EXPECT_NE(nullptr, result);

    // Add existing rx request route key with new route info
    m_someip_map_handler.add_tx_request_route(service_id, instance_id, major_version, route_info_new);

    // Confirm added route info still exists and map is not empty
    result = m_someip_map_handler.get_tx_request_route(service_id, instance_id, major_version);
    EXPECT_NE(nullptr, result);
    EXPECT_FALSE(m_someip_map_handler.get_tx_request_route_map().empty());
    // Check if values is not modified or overridden
    EXPECT_EQ(route_info->minor, result->minor);
    EXPECT_TRUE(result->udp.is_server);
    EXPECT_TRUE(result->tcp.is_server);
}

///
/// @brief Tests that specified tx request route key is added to the container
/// when the tx request route key does not exist in the container even if handler
/// is null. Addition is confirmed by using someip_map_handler::get_tx_request_route.
/// map_entry_state::E_DELETED should not be modified since handler is null.
///
/// Expected:
/// - nullptr is not returned by get_tx_request_route
/// - tx request route map is not empty
/// - map_entry_state should still be E_DELETED
///
TEST_F(SomeIpMapHandlerTest, AddTxRequestRouteHandlerIsNull)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major_version{0x01};
    tx_request_route_ptr_t route_info{nullptr}, result{nullptr};
    route_info                         = std::make_shared<tx_request_route_s>();
    tx_request_route_handler_t handler = nullptr;
    m_map_entry_state                  = e_map_entry_state::E_DELETED;

    // Set tx method route handler
    m_someip_map_handler.set_tx_method_route_handler(handler);

    // Perform Test
    m_someip_map_handler.add_tx_request_route(service_id, instance_id, major_version, route_info);

    // m_map_entry_state should still be deleted
    // key and route info should still be added in map
    EXPECT_EQ(e_map_entry_state::E_DELETED, m_map_entry_state);
    result = m_someip_map_handler.get_tx_request_route(service_id, instance_id, major_version);
    EXPECT_NE(nullptr, result);
    EXPECT_FALSE(m_someip_map_handler.get_tx_request_route_map().empty());
}

///
/// @brief Tests that specified request route key is deleted from the container
/// when the tx request route key exists in the container but still has subscribers.
/// Deletion is confirmed by using someip_map_handler::get_tx_request_route.
///
/// Expected:
/// - e_map_entry_state::E_ADDED is set after add_tx_request_route is invoked
/// - nullptr is returned by get_tx_request_route
/// - tx request route map is empty
/// - map_entry_state should still be E_ADDED after invoking del_tx_request_route
///
TEST_F(SomeIpMapHandlerTest, DelTxRequestRouteSubscribersStillExist)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const eventgroup_id_t eventgroup_id{0x0001};
    const major_version_t major_version{0x01};
    const event_id_t event{0x01};

    tx_request_route_ptr_t route_info{nullptr}, result{nullptr};
    route_info                                         = std::make_shared<tx_request_route_s>();
    tx_request_route_handler_t handler                 = tx_request_route_hndlr_cbk_function;
    m_map_entry_state                                  = e_map_entry_state::E_DELETED;
    std::shared_ptr<tx_subscribe_info> eventgroup_info = std::make_shared<tx_subscribe_info>();

    // Set tx method route handler
    m_someip_map_handler.set_tx_method_route_handler(handler);

    // Perform Test
    m_someip_map_handler.add_tx_request_route(service_id, instance_id, major_version, route_info);
    EXPECT_EQ(e_map_entry_state::E_ADDED, m_map_entry_state);

    // Add subscription to tx request key
    eventgroup_info->state       = e_subscriber_state::PENDING;
    eventgroup_info->service_id  = service_id;
    eventgroup_info->instance_id = instance_id;
    eventgroup_info->major       = major_version;
    eventgroup_info->eventgroup  = eventgroup_id;
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major_version, event, eventgroup_info);
    std::shared_ptr<tx_subscribe_info> actual_eventgroup_info = m_someip_map_handler.get_tx_subscribe(service_id,
                                                                                                      instance_id,
                                                                                                      eventgroup_id,
                                                                                                      major_version);

    actual_eventgroup_info->state = e_subscriber_state::SUBSCRIBED;

    // Delete existing route info
    m_someip_map_handler.del_tx_request_route(service_id, instance_id, major_version);
    // map_entry_state should still be E_ADDED
    EXPECT_EQ(e_map_entry_state::E_ADDED, m_map_entry_state);

    // Confirm added request info does not exist and map is empty
    result = m_someip_map_handler.get_tx_request_route(service_id, instance_id, major_version);
    EXPECT_EQ(nullptr, result);
    EXPECT_TRUE(m_someip_map_handler.get_tx_request_route_map().empty());
}

///
/// @brief Tests that specified request route key is deleted from the container
/// when the tx request route key exists in the container. Deletion is
/// confirmed by using someip_map_handler::get_tx_request_route
///
/// Expected:
/// - nullptr is returned by get_tx_request_route
/// - tx request route map is empty
///
TEST_F(SomeIpMapHandlerTest, DelTxRequestRouteExistingRoute)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major_version{0x01};
    tx_request_route_ptr_t route_info{nullptr}, result{nullptr};
    route_info                         = std::make_shared<tx_request_route_s>();
    tx_request_route_handler_t handler = tx_request_route_hndlr_cbk_function;
    m_map_entry_state                  = e_map_entry_state::E_DELETED;

    // Set tx method route handler
    m_someip_map_handler.set_tx_method_route_handler(handler);

    // Perform Test
    m_someip_map_handler.add_tx_request_route(service_id, instance_id, major_version, route_info);
    EXPECT_EQ(e_map_entry_state::E_ADDED, m_map_entry_state);

    // Confirm added route info still exists
    result = m_someip_map_handler.get_tx_request_route(service_id, instance_id, major_version);
    EXPECT_NE(nullptr, result);

    // Delete existing route info
    m_someip_map_handler.del_tx_request_route(service_id, instance_id, major_version);
    EXPECT_EQ(e_map_entry_state::E_DELETED, m_map_entry_state);

    // Confirm added request info does not exist and map is empty
    result = m_someip_map_handler.get_tx_request_route(service_id, instance_id, major_version);
    EXPECT_EQ(nullptr, result);
    EXPECT_TRUE(m_someip_map_handler.get_tx_request_route_map().empty());
}

///
/// @brief Tests that specified rx request route key is added to the container
/// when the rx request route key does not exist in the container. Addition is
/// confirmed by using someip_map_handler::get_rx_request_route
///
/// Expected:
/// - e_map_entry_state::E_ADDED is set after add_rx_request_route is invoked
/// - nullptr is not returned by get_rx_request_route
///
TEST_F(SomeIpMapHandlerTest, AddRxRequestRouteNewRoute)
{
    // Test Parameters
    ip_endpoint_sock_s src;
    src.addr = "192.168.1.1";
    src.port = 5001;
    const bool is_reliable{true};
    const service_id_t service_id{0x63};
    const major_version_t major{0x01};
    rx_request_route_ptr_t route_info{nullptr}, result{nullptr};
    route_info                         = std::make_shared<rx_request_route_s>();
    rx_request_route_handler_t handler = rx_request_route_hndlr_cbk_function;
    m_map_entry_state                  = e_map_entry_state::E_DELETED;

    // Set rx method route handler
    m_someip_map_handler.set_rx_method_route_handler(handler);

    // Perform Test
    m_someip_map_handler.add_rx_request_route(src, is_reliable, service_id, major, route_info);
    EXPECT_EQ(e_map_entry_state::E_ADDED, m_map_entry_state);

    // Confirm added route info still exists
    result = m_someip_map_handler.get_rx_request_route(src, is_reliable, service_id, major);
    EXPECT_NE(nullptr, result);
}

///
/// @brief Tests that the existing rx request route info is not overridden in the container
/// when the rx request route key exists in the container. This behavior is confirmed by
/// using someip_map_handler::get_rx_request_route
///
/// Expected:
/// - e_map_entry_state::E_ADDED is set after add_rx_request_route is invoked
/// - nullptr is not returned by get_rx_request_route
/// - 0x0013 is retrieved from result->instance
/// - true is retrieved from result->is_server
///
TEST_F(SomeIpMapHandlerTest, AddRxRequestRouteExistingRoute)
{
    // Test Parameters
    ip_endpoint_sock_s src;
    src.addr = "192.168.1.1";
    src.port = 5001;
    const bool is_reliable{true};
    const service_id_t service_id{0x63};
    const major_version_t major{0x01};
    rx_request_route_ptr_t route_info{nullptr}, route_info_new{nullptr}, result{nullptr};
    rx_request_route_handler_t handler = rx_request_route_hndlr_cbk_function;
    m_map_entry_state                  = e_map_entry_state::E_DELETED;

    // Set route info
    route_info            = std::make_shared<rx_request_route_s>();
    route_info->instance  = 0x0013;
    route_info->is_server = true;

    route_info_new            = std::make_shared<rx_request_route_s>();
    route_info_new->instance  = 0x0014;
    route_info_new->is_server = false;

    // Set rx method route handler
    m_someip_map_handler.set_rx_method_route_handler(handler);

    // Perform Test
    m_someip_map_handler.add_rx_request_route(src, is_reliable, service_id, major, route_info);
    EXPECT_EQ(e_map_entry_state::E_ADDED, m_map_entry_state);

    // Confirm added route info still exists
    result = m_someip_map_handler.get_rx_request_route(src, is_reliable, service_id, major);
    EXPECT_NE(nullptr, result);

    // Add existing rx request route key with new route info
    m_someip_map_handler.add_rx_request_route(src, is_reliable, service_id, major, route_info_new);

    // Confirm first route info is not overridden
    result = m_someip_map_handler.get_rx_request_route(src, is_reliable, service_id, major);
    ASSERT_NE(nullptr, result);
    EXPECT_EQ(route_info->instance, result->instance);
    EXPECT_TRUE(result->is_server);
}

///
/// @brief Tests that specified rx request route key is added to the container when the rx request
/// route info is a nullptr and rx request route key does not exist in the container.
/// Addition is confirmed by using someip_map_handler::get_rx_request_route
///
/// Expected:
/// - e_map_entry_state::E_ADDED is set after add_rx_request_route is invoked
/// - nullptr is returned by get_rx_request_route
///
TEST_F(SomeIpMapHandlerTest, AddRxRequestRouteNullptrRoute)
{
    // Test Parameters
    ip_endpoint_sock_s src;
    src.addr = "192.168.1.1";
    src.port = 5001;
    const bool is_reliable{true};
    const service_id_t service_id{0x63};
    const major_version_t major{0x01};
    rx_request_route_ptr_t route_info{nullptr}, result{nullptr};
    rx_request_route_handler_t handler = rx_request_route_hndlr_cbk_function;
    m_map_entry_state                  = e_map_entry_state::E_DELETED;

    // Set rx method route handler
    m_someip_map_handler.set_rx_method_route_handler(handler);

    // Perform Test
    m_someip_map_handler.add_rx_request_route(src, is_reliable, service_id, major, route_info);
    EXPECT_EQ(e_map_entry_state::E_ADDED, m_map_entry_state);

    // Confirm nullptr route info still is returned
    result = m_someip_map_handler.get_rx_request_route(src, is_reliable, service_id, major);
    EXPECT_EQ(nullptr, result);
}

///
/// @brief Tests that specified request route key is deleted from the container
/// when the rx request route key exists in the container. Deletion is
/// confirmed by using someip_map_handler::get_rx_request_route
///
/// Expected:
/// - e_map_entry_state::E_ADDED is set after add_rx_request_route is invoked
/// - e_map_entry_state::E_DELETED is set after del_rx_request_route is invoked
/// - nullptr is returned by get_rx_request_route
///
TEST_F(SomeIpMapHandlerTest, DelRxRequestRouteExistingRoute)
{
    // Test Parameters
    ip_endpoint_sock_s src;
    src.addr = "192.168.1.1";
    src.port = 5001;
    const bool is_reliable{true};
    const service_id_t service_id{0x63};
    const major_version_t major{0x01};
    rx_request_route_ptr_t route_info{nullptr}, result{nullptr};
    route_info                         = std::make_shared<rx_request_route_s>();
    rx_request_route_handler_t handler = rx_request_route_hndlr_cbk_function;
    m_map_entry_state                  = e_map_entry_state::E_DELETED;

    // Set rx method route handler
    m_someip_map_handler.set_rx_method_route_handler(handler);

    // Perform Test
    m_someip_map_handler.add_rx_request_route(src, is_reliable, service_id, major, route_info);
    EXPECT_EQ(e_map_entry_state::E_ADDED, m_map_entry_state);

    // Confirm added route info still exists
    result = m_someip_map_handler.get_rx_request_route(src, is_reliable, service_id, major);
    EXPECT_NE(nullptr, result);

    // Delete existing route info
    m_someip_map_handler.del_rx_request_route(src, is_reliable, service_id, major);
    EXPECT_EQ(e_map_entry_state::E_DELETED, m_map_entry_state);

    // Confirm added request info does not exist
    result = m_someip_map_handler.get_rx_request_route(src, is_reliable, service_id, major);
    EXPECT_EQ(nullptr, result);
}

///
/// @brief Tests that specified tx route event key is added to the container when the
/// tx request key does not exist in the container. Addition is confirmed by
/// using someip_map_handler::get_tx_route_event
///
/// Expected:
/// - nullptr is not returned by get_tx_route_event
///
TEST_F(SomeIpMapHandlerTest, AddTxRouteEventNewRoute)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major{0x01};
    const event_id_t event_id{0x8001};
    tx_route_event_ptr_t route_info{nullptr}, result{nullptr};
    route_info = std::make_shared<tx_route_event_s>();

    // Perform Test
    m_someip_map_handler.add_tx_route_event(service_id, instance_id, major, event_id, route_info);

    // Confirm added route info still exists
    result = m_someip_map_handler.get_tx_route_event(service_id, instance_id, major, event_id);
    EXPECT_NE(nullptr, result);
}

///
/// @brief Tests that the existing tx route event info is not overridden in the container when
/// the tx route event key exists in the container. This behavior is confirmed by using
/// someip_map_handler::get_tx_route_event
///
/// Expected:
/// - nullptr is not returned by get_tx_route_event
/// - 0x8001 is retrieved from result->event_id
/// - true is retrieved from result->is_field
/// - true is retrieved from result->is_reliable
///
TEST_F(SomeIpMapHandlerTest, AddTxRouteEventExistingRoute)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major{0x01};
    const event_id_t event_id{0x8001};
    tx_route_event_ptr_t route_info{nullptr}, route_info_new{nullptr}, result{nullptr};

    // Set route info
    route_info              = std::make_shared<tx_route_event_s>();
    route_info->event_id    = 0x8001;
    route_info->is_field    = true;
    route_info->is_reliable = true;

    route_info_new              = std::make_shared<tx_route_event_s>();
    route_info_new->event_id    = 0x8002;
    route_info_new->is_field    = false;
    route_info_new->is_reliable = false;

    // Perform Test
    m_someip_map_handler.add_tx_route_event(service_id, instance_id, major, event_id, route_info);

    // Confirm added route info still exists
    result = m_someip_map_handler.get_tx_route_event(service_id, instance_id, major, event_id);
    EXPECT_NE(nullptr, result);

    // Add existing tx route key with new route info
    m_someip_map_handler.add_tx_route_event(service_id, instance_id, major, event_id, route_info_new);

    // Confirm first route info is not overridden
    result = m_someip_map_handler.get_tx_route_event(service_id, instance_id, major, event_id);
    ASSERT_NE(nullptr, result);
    EXPECT_EQ(route_info->event_id, result->event_id);
    EXPECT_TRUE(result->is_field);
    EXPECT_TRUE(result->is_reliable);
}

///
/// @brief Tests that specified tx request route key is added to the container when the tx request
/// route info is a nullptr and tx request route key does not exist in the container.
/// Addition is confirmed by using someip_map_handler::get_tx_request_route
///
/// Expected:
/// - e_map_entry_state::E_ADDED is set after add_tx_request_route is invoked
/// - nullptr is returned by get_tx_request_route
///
TEST_F(SomeIpMapHandlerTest, AddTxRequestRouteNullptrRoute)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major_version{0x01};
    tx_request_route_ptr_t route_info{nullptr}, result{nullptr};
    tx_request_route_handler_t handler = tx_request_route_hndlr_cbk_function;
    m_map_entry_state                  = e_map_entry_state::E_DELETED;

    // Set tx method route handler
    m_someip_map_handler.set_tx_method_route_handler(handler);

    // Perform Test
    m_someip_map_handler.add_tx_request_route(service_id, instance_id, major_version, route_info);
    EXPECT_EQ(e_map_entry_state::E_ADDED, m_map_entry_state);

    // Confirm nullptr route info still is returned
    result = m_someip_map_handler.get_tx_request_route(service_id, instance_id, major_version);
    EXPECT_EQ(nullptr, result);
}

///
/// @brief Tests that specified tx route event key is added to the container when the tx
/// route event info is a nullptr and tx route event key does not exist in the container.
/// Addition is confirmed by using someip_map_handler::get_tx_route_event
///
/// Expected:
/// - nullptr is returned by get_tx_route_event
///
TEST_F(SomeIpMapHandlerTest, AddTxRouteEventNullptrRoute)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major{0x01};
    const event_id_t event_id{0x8001};
    tx_route_event_ptr_t route_info{nullptr}, result{nullptr};

    // Perform Test
    m_someip_map_handler.add_tx_route_event(service_id, instance_id, major, event_id, route_info);

    // Confirm added route info still exists
    result = m_someip_map_handler.get_tx_route_event(service_id, instance_id, major, event_id);
    EXPECT_EQ(nullptr, result);
}

///
/// @brief Tests that specified tx route event info is retrieved from the container when the
/// tx route event key does not exist in the container. Retrieved tx route event info is
/// confirmed by using someip_map_handler::get_tx_route_event
///
/// Expected:
/// - nullptr is returned by get_tx_route_event
///
TEST_F(SomeIpMapHandlerTest, GetTxRouteEventNotExisting)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const service_id_t service_id_not_existing{0x64};
    const instance_id_t instance_id{0x13};
    const major_version_t major{0x01};
    const event_id_t event_id{0x8001};
    tx_route_event_ptr_t route_info{nullptr}, result{nullptr};
    route_info = std::make_shared<tx_route_event_s>();

    // Perform Test
    m_someip_map_handler.add_tx_route_event(service_id, instance_id, major, event_id, route_info);

    // Confirm added route info still exists
    result = m_someip_map_handler.get_tx_route_event(service_id, instance_id, major, event_id);
    EXPECT_NE(nullptr, result);

    // Confirm if key does not exist
    result = m_someip_map_handler.get_tx_route_event(service_id_not_existing, instance_id, major, event_id);
    EXPECT_EQ(nullptr, result);
}

///
/// @brief Tests that specified request key is added to the container
/// when the request key does not exist in the container. Addition is
/// confirmed by using someip_map_handler::get_rx_request
///
/// Expected:
/// - nullptr is not returned by get_rx_request
///
TEST_F(SomeIpMapHandlerTest, AddRxRequestNewInfo)
{
    // Test Parameters
    const request_id_t request_id{0x00000001};
    const message_id_t message_id{0x00630bbe};
    const instance_id_t instance_id{0x13};
    rx_request_key_s request_key       = {request_id, message_id, instance_id};
    rx_request_info_ptr_t request_info{nullptr}, result{nullptr};
    request_info = std::make_shared<rx_request_info_s>();

    // Perform Test
    m_someip_map_handler.add_rx_request(request_key, request_info);

    // Confirm added request info still exists
    result = m_someip_map_handler.get_rx_request(request_key);
    EXPECT_NE(nullptr, result);
}

///
/// @brief Tests that requests with the same request_id, message_id 
/// and different instance_id are added to the container
/// Addition is confirmed by using someip_map_handler::get_rx_request
///
/// :tags: test_interface, test_equi_class
///
/// Expected:
/// - nullptr is not returned by get_rx_request
///
TEST_F(SomeIpMapHandlerTest, AddRxRequestWithDifferentInstanceId)
{
    // Test Parameters
    const request_id_t request_id{0x00000001};
    const message_id_t message_id{0x00630bbe};
    const instance_id_t instance_id{0x13};
    const instance_id_t instance_id2{0x12};

    rx_request_key_s request_key       = {request_id, message_id, instance_id};
    rx_request_key_s request_key2       = {request_id, message_id, instance_id2};

    rx_request_info_ptr_t request_info{nullptr}, request_info2{nullptr}, result{nullptr};

    // Set request info
    request_info              = std::make_shared<rx_request_info_s>();
    request_info->is_reliable = true;
    request_info->src.addr    = "192.168.1.1";
    request_info->src.port    = 5001;

    request_info2             = std::make_shared<rx_request_info_s>();
    request_info2->is_reliable = false;
    request_info2->src.addr    = "192.168.1.2";
    request_info2->src.port    = 6001;

    // Confirm that both requests are added to the container
    m_someip_map_handler.add_rx_request(request_key, request_info);
    result = m_someip_map_handler.get_rx_request(request_key);
    ASSERT_NE(nullptr, result);
    EXPECT_TRUE(result->is_reliable);
    EXPECT_EQ(request_info->src.addr, result->src.addr);
    EXPECT_EQ(request_info->src.port, result->src.port);

    m_someip_map_handler.add_rx_request(request_key2, request_info2);   
    result = m_someip_map_handler.get_rx_request(request_key2);
    ASSERT_NE(nullptr, result);
    EXPECT_FALSE(result->is_reliable);
    EXPECT_EQ(request_info2->src.addr, result->src.addr);
    EXPECT_EQ(request_info2->src.port, result->src.port);
}

///
/// @brief Tests that requests with the same request_id, instance_id 
/// and different message_id are added to the container
/// Addition is confirmed by using someip_map_handler::get_rx_request
///
/// :tags: test_interface, test_equi_class
///
/// Expected:
/// - nullptr is not returned by get_rx_request
///
TEST_F(SomeIpMapHandlerTest, AddRxRequestWithDifferentMessageId)
{
    // Test Parameters
    const request_id_t request_id{0x00000001};
    const message_id_t message_id{0x00620bba};
    const instance_id_t instance_id{0x13};
    const message_id_t message_id2{0x00630bbe};
    
    rx_request_key_s request_key       = {request_id, message_id, instance_id};
    rx_request_key_s request_key2       = {request_id, message_id2, instance_id};

    rx_request_info_ptr_t request_info{nullptr}, request_info2{nullptr}, result{nullptr};

    // Set request info
    request_info              = std::make_shared<rx_request_info_s>();
    request_info->is_reliable = true;
    request_info->src.addr    = "192.168.1.1";
    request_info->src.port    = 5001;

    request_info2             = std::make_shared<rx_request_info_s>();
    request_info2->is_reliable = false;
    request_info2->src.addr    = "192.168.1.2";
    request_info2->src.port    = 6001;

    // Confirm that both requests are added to the container
    m_someip_map_handler.add_rx_request(request_key, request_info);
    result = m_someip_map_handler.get_rx_request(request_key);
    ASSERT_NE(nullptr, result);
    EXPECT_TRUE(result->is_reliable);
    EXPECT_EQ(request_info->src.addr, result->src.addr);
    EXPECT_EQ(request_info->src.port, result->src.port);

    m_someip_map_handler.add_rx_request(request_key2, request_info2);   
    result = m_someip_map_handler.get_rx_request(request_key2);
    ASSERT_NE(nullptr, result);
    EXPECT_FALSE(result->is_reliable);
    EXPECT_EQ(request_info2->src.addr, result->src.addr);
    EXPECT_EQ(request_info2->src.port, result->src.port);
}

///
/// @brief Tests that the existing request info is not overridden in the container
/// when the request key exists in the container. This behavior is confirmed
/// by using someip_map_handler::get_rx_request
///
/// :tags: test_interface, test_equi_class
///
/// Expected:
/// - nullptr is not returned by get_rx_request
/// - true is retrieved from result->is_reliable
/// - "192.168.1.1" is retrieved from result->src.addr
/// - 5001 is retrieved from result->src.port
///
TEST_F(SomeIpMapHandlerTest, AddRxRequestExistingInfo)
{
    // Test Parameters
    const request_id_t request_id{0x00000001};
    const message_id_t message_id{0x00630bbe};
    const instance_id_t instance_id{0x13};
    rx_request_key_s request_key       = {request_id, message_id, instance_id};
    rx_request_info_ptr_t request_info{nullptr}, request_info_new{nullptr}, result{nullptr};

    // Set request info
    request_info              = std::make_shared<rx_request_info_s>();
    request_info->is_reliable = true;
    request_info->src.addr    = "192.168.1.1";
    request_info->src.port    = 5001;

    request_info_new              = std::make_shared<rx_request_info_s>();
    request_info_new->is_reliable = false;
    request_info_new->src.addr    = "192.168.1.2";
    request_info_new->src.port    = 6001;

    // Perform Test
    m_someip_map_handler.add_rx_request(request_key, request_info);

    // Confirm added request info still exists
    result = m_someip_map_handler.get_rx_request(request_key);
    EXPECT_NE(nullptr, result);

    // Add existing request id with new request info
    m_someip_map_handler.add_rx_request(request_key, request_info_new);

    // Confirm first request info is not overridden
    result = m_someip_map_handler.get_rx_request(request_key);
    ASSERT_NE(nullptr, result);
    EXPECT_TRUE(result->is_reliable);
    EXPECT_EQ(request_info->src.addr, result->src.addr);
    EXPECT_EQ(request_info->src.port, result->src.port);
}

///
/// @brief Tests that specified request key is added to the container when the
/// rx request info is a nullptr and request key does not exist in the container.
/// Addition is confirmed by using someip_map_handler::get_rx_request
/// 
/// :tags: test_interface, test_boundary
///
/// Expected:
/// - nullptr is not returned by get_rx_request
///
TEST_F(SomeIpMapHandlerTest, AddRxRequestNullptrInfo)
{
    // Test Parameters
    const request_id_t request_id{0x00000001};
    const message_id_t message_id{0x00630bbe};
    const instance_id_t instance_id{0x13};
    rx_request_key_s request_key       = {request_id, message_id, instance_id};
    rx_request_info_ptr_t request_info{nullptr}, result{nullptr};

    // Perform Test
    m_someip_map_handler.add_rx_request(request_key, request_info);

    // Confirm added request info does not exist
    result = m_someip_map_handler.get_rx_request(request_key);
    EXPECT_EQ(nullptr, result);
}

///
/// @brief Tests that specified request key is deleted from the container
/// when the request key exists. Deletion is confirmed by using
/// someip_map_handler::get_rx_request
///
/// Expected:
/// - nullptr is returned by get_rx_request
///
TEST_F(SomeIpMapHandlerTest, DelRxRequestKeyExists)
{
    // Test Parameters
    const request_id_t request_id{0x00000001};
    const message_id_t message_id{0x00630bbe};
    const instance_id_t instance_id{0x13};
    rx_request_key_s request_key       = {request_id, message_id, instance_id};
    rx_request_info_ptr_t request_info{nullptr}, result{nullptr};
    request_info = std::make_shared<rx_request_info_s>();

    // Perform Test
    m_someip_map_handler.add_rx_request(request_key, request_info);

    // Confirm added request info still exists
    result = m_someip_map_handler.get_rx_request(request_key);
    EXPECT_NE(nullptr, result);

    m_someip_map_handler.del_rx_request(request_key);

    // Confirm added request info does not exist
    result = m_someip_map_handler.get_rx_request(request_key);
    EXPECT_EQ(nullptr, result);
}

///
/// @brief Tests the behavior of del_rx_request()
/// when the request key does not exists. Deletion is confirmed by using
/// someip_map_handler::get_rx_request
///
/// :tags: test_interface, test_equi_class
///
/// Expected:
/// - nullptr is returned by get_rx_request
///
TEST_F(SomeIpMapHandlerTest, DelRxRequestKeyNotExists)
{
    // Test Parameters
    const request_id_t request_id{0x00000001};
    const message_id_t message_id{0x00630bbe};
    const instance_id_t instance_id{0x13};
    rx_request_key_s request_key       = {request_id, message_id, instance_id};
    rx_request_info_ptr_t request_info{nullptr}, result{nullptr};

    m_someip_map_handler.del_rx_request(request_key);

    result = m_someip_map_handler.get_rx_request(request_key);
    EXPECT_EQ(nullptr, result);
}

///
/// @brief Tests that specified request id is added to the container
/// when the request id does not exist in the container. Addition is
/// confirmed by using someip_map_handler::get_tx_request
///
/// Expected:
/// - nullptr is not returned by get_tx_request
///
TEST_F(SomeIpMapHandlerTest, AddTxRequestNewInfo)
{
    // Test Parameters
    const request_id_t request_id{0x00000001};
    tx_request_info_ptr_t request_info{nullptr}, result{nullptr};
    request_info = std::make_shared<tx_request_info_s>();

    // Perform Test
    m_someip_map_handler.add_tx_request(request_id, request_info);

    // Confirm added request info still exists
    result = m_someip_map_handler.get_tx_request(request_id);
    EXPECT_NE(nullptr, result);
}

///
/// @brief Tests that the existing request info is not overridden in the container
/// when the request id exists in the container. This behavior is confirmed
/// by using someip_map_handler::get_tx_request
///
/// Expected:
/// - nullptr is not returned by get_tx_request
/// - true is retrieved from result->is_reliable
/// - "192.168.1.1" is retrieved from result->src.addr
/// - 5001 is retrieved from result->src.port
/// - 1 is returned when size of map is retrieved using get_tx_request_map
///
TEST_F(SomeIpMapHandlerTest, AddTxRequestExistingInfo)
{
    // Test Parameters
    const request_id_t request_id{0x00000001};
    tx_request_info_ptr_t request_info{nullptr}, request_info_new{nullptr}, result{nullptr};
    tx_request_map_t result_map;

    // Set request info
    request_info              = std::make_shared<tx_request_info_s>();
    request_info->is_reliable = true;
    request_info->src.addr    = "192.168.1.1";
    request_info->src.port    = 5001;

    request_info_new              = std::make_shared<tx_request_info_s>();
    request_info_new->is_reliable = false;
    request_info_new->src.addr    = "192.168.1.2";
    request_info_new->src.port    = 6001;

    // Perform Test
    m_someip_map_handler.add_tx_request(request_id, request_info);

    // Confirm added request info still exists
    result = m_someip_map_handler.get_tx_request(request_id);
    EXPECT_NE(nullptr, result);

    // Add existing request id with new request info
    m_someip_map_handler.add_tx_request(request_id, request_info_new);

    // Confirm first request info is not overridden
    result = m_someip_map_handler.get_tx_request(request_id);
    ASSERT_NE(nullptr, result);
    EXPECT_TRUE(result->is_reliable);
    EXPECT_EQ(request_info->src.addr, result->src.addr);
    EXPECT_EQ(request_info->src.port, result->src.port);

    // Confirm if map size is still 1
    result_map = m_someip_map_handler.get_tx_request_map();
    EXPECT_EQ(1, result_map.size());
}

///
/// @brief Tests that specified request id is added to the container when the
/// tx request info is a nullptr and request id does not exist in the container.
/// Addition is confirmed by using someip_map_handler::get_tx_request
///
/// Expected:
/// - nullptr is returned by get_tx_request
///
TEST_F(SomeIpMapHandlerTest, AddTxRequestNullptrInfo)
{
    // Test Parameters
    const request_id_t request_id{0x00000001};
    tx_request_info_ptr_t request_info{nullptr}, result{nullptr};

    // Perform Test
    m_someip_map_handler.add_tx_request(request_id, request_info);

    // Confirm added request info still exists
    result = m_someip_map_handler.get_tx_request(request_id);
    EXPECT_EQ(nullptr, result);
}

/// @addtogroup SomeipMapHandler_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SomeipMapHandlerTest
///     :id: TS_UT_SomeipMapHandler_DelTxRequestKeyExists
///     :status: accepted
///     :tags: test_interface, test_equi_class
///
///     **Test Case:**
///
///     Tests that specified request id is deleted from the container
///     when the request id exists in the container. Deletion is confirmed
///     by using someip_map_handler::get_tx_request and checking that the tx
///     request map is empty.
///
///     **Expected Result:**
///
///     - nullptr is returned by get_tx_request after deletion of the single entry in map
///     - tx request map is empty
///
/// @endverbatim
TEST_F(SomeIpMapHandlerTest, DelTxRequestKeyExists)
{
    // Valid request id to be added to map
    const request_id_t request_id{0x00000001};
    tx_request_info_ptr_t request_info{nullptr}, result{nullptr};
    request_info = std::make_shared<tx_request_info_s>();

    // Add request to map.
    m_someip_map_handler.add_tx_request(request_id, request_info);

    // Confirm added request info still exists.
    result = m_someip_map_handler.get_tx_request(request_id);
    EXPECT_NE(nullptr, result);

    // Delete the added valid request.
    m_someip_map_handler.del_tx_request(request_id);

    // Confirm added request info does not exist.
    result = m_someip_map_handler.get_tx_request(request_id);
    EXPECT_EQ(nullptr, result);

    // Confirm map is empty.
    auto request_map = m_someip_map_handler.get_tx_request_map();
    EXPECT_TRUE(request_map.empty());
}

/// @addtogroup SomeipMapHandler_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SomeipMapHandlerTest
///     :id: TS_UT_SomeipMapHandler_DelTxRequestInexistentRequestIdEmptyMap
///     :status: accepted
///     :tags: test_interface, test_equi_class
///
///     **Test Case:**
///
///     Tests that attempt to delete inexistent request_id while request map
///     is empty has no effect.
///
///     **Expected Result:**
///
///     - map remains empty after attempt to delete inexistent request_id
///
/// @endverbatim
TEST_F(SomeIpMapHandlerTest, DelTxRequestInexistentRequestIdEmptyMap)
{
    // Inexistent request id
    const request_id_t inexistent_request_id{42};

    // Attempt to delete the inexistent request id while map is empty
    m_someip_map_handler.del_tx_request(inexistent_request_id);

    // Ensure map is still empty
    auto request_map = m_someip_map_handler.get_tx_request_map();
    EXPECT_TRUE(request_map.empty());
}

/// @addtogroup SomeipMapHandler_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SomeipMapHandlerTest
///     :id: TS_UT_SomeipMapHandler_DelTxRequestInexistentRequestIdNonEmptyMap
///     :status: accepted
///     :tags: test_interface, test_equi_class
///
///     **Test Case:**
///
///     Tests that attempt to delete inexistent request_id while request map
///     is not empty has no effect.
///
///     **Expected Result:**
///
///     - existing request id still present in map after attempt to delete
///       inexistent request id
///     - map size remains unchanged after attempt to delete inexistent request_id
///
/// @endverbatim
TEST_F(SomeIpMapHandlerTest, DelTxRequestInexistentRequestIdNonEmptyMap)
{
    // Valid request id to be added to map
    const request_id_t request_id{0x00000001};
    tx_request_info_ptr_t request_info{nullptr}, result{nullptr};
    request_info = std::make_shared<tx_request_info_s>();

    // Add request to map
    m_someip_map_handler.add_tx_request(request_id, request_info);

    {
        // Confirm map size is 1
        auto request_map = m_someip_map_handler.get_tx_request_map();
        EXPECT_EQ(request_map.size(), 1);
    }

    // Inexistent request id
    const request_id_t inexistent_request_id{42};

    // Attempt to delete inexistent request id
    m_someip_map_handler.del_tx_request(inexistent_request_id);

    // Confirm existent request id is preserved
    result = m_someip_map_handler.get_tx_request(request_id);
    EXPECT_NE(nullptr, result);

    {
        // Confirm map size is unchanged
        auto request_map = m_someip_map_handler.get_tx_request_map();
        EXPECT_EQ(request_map.size(), 1);
    }
}

///
/// @brief Tests that specified request info is not retrieved from the container
/// when the request_id does not exist. Retrieved value is confirmed by
/// using someip_map_handler::get_tx_request
///
/// Expected:
/// - nullptr is returned by get_tx_request
///
TEST_F(SomeIpMapHandlerTest, GetTxRequestNotExisting)
{
    // Test Parameters
    const request_id_t request_id{0x00000001};
    const request_id_t request_id_not_existing{0x00000002};
    tx_request_info_ptr_t request_info{nullptr}, result{nullptr};
    request_info = std::make_shared<tx_request_info_s>();

    // Perform Test
    m_someip_map_handler.add_tx_request(request_id, request_info);

    // Confirm added request info still exists
    result = m_someip_map_handler.get_tx_request(request_id);
    EXPECT_NE(nullptr, result);

    // Confirm request_id_not_existing does not exist in the map
    result = m_someip_map_handler.get_tx_request(request_id_not_existing);
    EXPECT_EQ(nullptr, result);
}

///
/// @brief Tests that specified session id is added to container using
/// someip_map_handler::add_tx_session. Addition is confirmed by
/// using someip_map_handler::get_tx_session
///
/// Expected:
/// - e_session_flag::E_FOUND flag is returned by get_tx_session
///
TEST_F(SomeIpMapHandlerTest, AddTxSessionAddInstance)
{
    // Test Parameters
    const session_id_t session_id{0x1};
    e_session_flag result{e_session_flag::E_NOT_FOUND};

    // Perform Test
    m_someip_map_handler.add_tx_session(session_id);

    // Confirm added session_id exists
    result = m_someip_map_handler.get_tx_session(session_id);
    EXPECT_EQ(e_session_flag::E_FOUND, result);
}

///
/// @brief Tests that specified session id is deleted from container using
/// someip_map_handler::del_tx_session. Deletion is confirmed by
/// using someip_map_handler::get_tx_session
///
/// Expected:
/// - e_session_flag::E_NOT_FOUND is returned by get_tx_session
///
TEST_F(SomeIpMapHandlerTest, DelTxSessionKeyExists)
{
    // Test Parameters
    const session_id_t session_id{0x1};
    e_session_flag result{e_session_flag::E_NOT_FOUND};

    // Perform Test
    m_someip_map_handler.add_tx_session(session_id);

    // Confirm added session_id exists
    result = m_someip_map_handler.get_tx_session(session_id);
    EXPECT_EQ(e_session_flag::E_FOUND, result);

    m_someip_map_handler.del_tx_session(session_id);

    // Confirm added session_id does not exist
    result = m_someip_map_handler.get_tx_session(session_id);
    EXPECT_EQ(e_session_flag::E_NOT_FOUND, result);
}

///
/// @brief Tests that the session id is deleted from container using
/// someip_map_handler::del_tx_session and session id is set to 0.
/// Deletion is confirmed by using someip_map_handler::get_tx_session
///
/// Expected:
/// - e_session_flag::E_NOT_FOUND is returned by get_tx_session
///
TEST_F(SomeIpMapHandlerTest, DelTxSessionKeySetToZero)
{
    // Test Parameters
    const session_id_t session_id{0x1};
    const session_id_t session_id_zero{0};
    e_session_flag result{e_session_flag::E_NOT_FOUND};

    // Perform Test
    m_someip_map_handler.add_tx_session(session_id);

    result = m_someip_map_handler.get_tx_session(session_id);
    EXPECT_EQ(e_session_flag::E_FOUND, result);

    m_someip_map_handler.del_tx_session(session_id_zero);

    // Confirm added session_id does not exist
    result = m_someip_map_handler.get_tx_session(session_id);
    EXPECT_EQ(e_session_flag::E_NOT_FOUND, result);
}

///
/// @brief Tests that the session flag is E_MAX_SIZE when the container is full
/// Retrieved value is confirmed by using someip_map_handler::get_tx_session
///
/// Expected:
/// - e_session_flag::E_MAX_SIZE is returned by get_tx_session
///
TEST_F(SomeIpMapHandlerTest, GetTxSessionSizeSetToMax)
{
    // Test Parameters
    const session_id_t session_id{0x1};
    e_session_flag result{e_session_flag::E_NOT_FOUND};

    // Perform Test
    for (uint16_t i = 0; i < MAX_SESSION_ID; i++)
    {
        m_someip_map_handler.add_tx_session(session_id_t(session_id + i));
    }

    // Confirm if session flag returns E_MAX_SIZE
    result = m_someip_map_handler.get_tx_session(session_id);
    EXPECT_EQ(e_session_flag::E_MAX_SIZE, result);
}

///
/// @brief Tests add_tx_offer() to add instance in tx offer map
///
/// Expected:
/// - Instance added to tx offer map can be retrieved using get_tx_offer()
///
TEST_F(SomeIpMapHandlerTest, AddTxOfferAddInstance)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major{0x01};
    const minor_version_t minor{0x02};

    // Perform Test
    m_someip_map_handler.add_tx_offer(service_id, instance_id, major, minor);

    // retrieve added instance
    EXPECT_TRUE(m_someip_map_handler.get_tx_offer(service_id, instance_id, major));
    // Perform cleanup
    m_someip_map_handler.del_tx_offer(service_id, instance_id, major, minor);
    EXPECT_FALSE(m_someip_map_handler.get_tx_offer(service_id, instance_id, major));
}

///
/// @brief Tests to retrieve and delete instance not existing in tx offer map
///
/// Expected:
/// - No instance will be retrieved by get_tx_offer()
///
TEST_F(SomeIpMapHandlerTest, GetTxOfferDelNonExistingInstance)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major{0x01};
    const minor_version_t minor{0x02};

    // Add and check if successfully added
    m_someip_map_handler.add_tx_offer(service_id, instance_id, major, minor);
    EXPECT_TRUE(m_someip_map_handler.get_tx_offer(service_id, instance_id, major));

    // retrieve and delete not existing instance
    m_someip_map_handler.del_tx_offer(service_id, instance_id, major, 0x00);
    EXPECT_FALSE(m_someip_map_handler.get_tx_offer(service_id, instance_id, major));
}

///
/// @brief Tests to retrieve and delete instance from an empty tx offer map
///
/// Expected:
/// - No instance will be retrieved by get_tx_offer()
/// - No exception will be thrown by the deletion
///
TEST_F(SomeIpMapHandlerTest, DelTxOfferGetFromEmptyMap)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major{0x01};
    const minor_version_t minor{0x02};

    EXPECT_FALSE(m_someip_map_handler.get_tx_offer(service_id, instance_id, major));
    EXPECT_NO_THROW(m_someip_map_handler.del_tx_offer(service_id, instance_id, major, minor));
}

///
/// @brief Tests add_rx_offer() to add instance in rx offer map
///
/// Expected:
/// - Instance added to rx offer map can be retrieved using get_rx_offer()
///
TEST_F(SomeIpMapHandlerTest, AddRxOfferAddInstance)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major{0x01};
    const minor_version_t minor{0x02};

    // Perform Test
    m_someip_map_handler.add_rx_offer(service_id, instance_id, major, minor);

    // retrieve added instance
    EXPECT_FALSE(m_someip_map_handler.get_rx_offer_map(service_id, instance_id, major, minor).empty());
    // Perform cleanup
    m_someip_map_handler.del_rx_offer(service_id, instance_id, major, minor);
    EXPECT_TRUE(m_someip_map_handler.get_rx_offer_map(service_id, instance_id, major, minor).empty());
}

///
/// @brief Tests to retrieve and delete instance not existing in rx offer map
///
/// Expected:
/// - No instance will be retrieved by get_rx_offer_map()
///
TEST_F(SomeIpMapHandlerTest, GetRxOfferDelNonExistingInstance)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major{0x01};
    const minor_version_t minor{0x02};

    // Add and check if successfully added
    m_someip_map_handler.add_rx_offer(service_id, instance_id, major, minor);
    EXPECT_FALSE(m_someip_map_handler.get_rx_offer_map(service_id, instance_id, major, minor).empty());

    // retrieve and delete not existing instance
    m_someip_map_handler.del_rx_offer(service_id, instance_id, major, 0x00);
    EXPECT_TRUE(m_someip_map_handler.get_rx_offer_map(service_id, instance_id, major, 0x00).empty());
}

///
/// @brief Test to get an instance of an InstanceId that does not exist in the rx offer map
///
/// Expected:
/// - No instance will be retrieved by get_rx_offer_map()
///
TEST_F(SomeIpMapHandlerTest, GetRxOfferNotMatchInstanceId)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major{0x01};
    const minor_version_t minor{0x02};

    // verify that it cannot be retrieved due to an InstanceId mismatch
    m_someip_map_handler.add_rx_offer(service_id, ANY_INSTANCE, major, minor);
    EXPECT_TRUE(m_someip_map_handler.get_rx_offer_map(service_id, instance_id, major, minor).empty());
}

///
/// @brief Test to get an instance of ANY_INSTANCE that exists in the rx offer map
///
/// Expected:
/// - No instance will be retrieved by get_rx_offer_map()
///
TEST_F(SomeIpMapHandlerTest, GetRxOfferForAnyInstanceId)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const major_version_t major{0x01};
    const minor_version_t minor{0x02};

    // Add and check if successfully added
    m_someip_map_handler.add_rx_offer(service_id, ANY_INSTANCE, major, minor);
    EXPECT_FALSE(m_someip_map_handler.get_rx_offer_map(service_id, ANY_INSTANCE, major, minor).empty());
}

///
/// @brief Test to get an instance not present in the rx offer map
///
/// Expected:
/// - No instance will be retrieved by get_rx_offer_map()
///
TEST_F(SomeIpMapHandlerTest, GetRxOfferAnyInstanceIdNotExistForMajorNotMatch)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t add_major{0x01};
    const major_version_t get_major{0x02};
    const minor_version_t minor{0x02};

    // verify that it cannot be retrieved due to an InstanceId mismatch
    m_someip_map_handler.add_rx_offer(service_id, instance_id, add_major, minor);
    EXPECT_TRUE(m_someip_map_handler.get_rx_offer_map(service_id, ANY_INSTANCE, get_major, minor).empty());
}

///
/// @brief Tests to retrieve and delete instance from an empty rx offer map
///
/// Expected:
/// - No instance will be retrieved by get_rx_offer_map()
/// - No exception will be thrown by the deletion
///
TEST_F(SomeIpMapHandlerTest, DelRxOfferGetFromEmptyMap)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major{0x01};
    const minor_version_t minor{0x02};

    EXPECT_TRUE(m_someip_map_handler.get_rx_offer_map(service_id, instance_id, major, minor).empty());
    EXPECT_NO_THROW(m_someip_map_handler.del_rx_offer(service_id, instance_id, major, minor));
}

///
/// @brief Tests that specified subscribe info is added to the container when it
/// is not yet existing in the m_rx_subscribe_someip_map. Added subscribe info is
/// confirmed by using someip_map_handler::get_rx_subscribe_endpoints
///
/// Expected:
/// - event_endpoints added in subscribe info will match the retrieved subscribe endpoints
/// - 1 is returned when size of the endpoints is retrieved from get_rx_subscribe_endpoints
///
TEST_F(SomeIpMapHandlerTest, AddRxSubscribeNewInfo)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const eventgroup_id_t eventgroup_id{0x0001};
    const major_version_t major_version{0x01};
    const minor_version_t minor_version{0x00000000};
    const bool request_flag{false};
    event_endpoint_s event_endpoints;
    event_endpoints.multicast.first  = "224.244.224.245";
    event_endpoints.multicast.second = 6000;
    event_endpoints.tcp.first        = "192.168.102.21";
    event_endpoints.tcp.second       = 5000;
    event_endpoints.udp.first        = "192.168.102.22";
    event_endpoints.udp.second       = 5001;

    // Perform Test
    m_someip_map_handler
        .add_rx_subscribe(service_id, instance_id, eventgroup_id, major_version, event_endpoints, request_flag);

    // Confirm subscribe info is successfully added and matches the passed parameters
    const rx_eventgroup_endpoints_t actual_endpoints = m_someip_map_handler.get_rx_subscribe_endpoints(service_id,
                                                                                                       instance_id,
                                                                                                       major_version,
                                                                                                       eventgroup_id);
    for (const auto& endpoints : actual_endpoints)
    {
        EXPECT_EQ(event_endpoints, endpoints);
    }

    // Confirm returned endpoints vector size is equal to one
    EXPECT_EQ(1, actual_endpoints.size());
}

///
/// @brief Tests that specified subscribe info is not added to the container
/// when it already exists. Current subscribe info is confirmed by using
/// someip_map_handler::get_rx_subscribe_endpoints
///
/// Expected:
/// - 1 is returned when size of the endpoints is retrieved from get_rx_subscribe_endpoints
///
TEST_F(SomeIpMapHandlerTest, AddRxSubscribeExistingInfo)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const eventgroup_id_t eventgroup_id{0x0001};
    const major_version_t major_version{0x01};
    const minor_version_t minor_version{0x00000000};
    event_endpoint_s event_endpoints;
    event_endpoints.multicast.first  = "224.244.224.245";
    event_endpoints.multicast.second = 6000;
    event_endpoints.tcp.first        = "192.168.102.21";
    event_endpoints.tcp.second       = 5000;
    event_endpoints.udp.first        = "192.168.102.22";
    event_endpoints.udp.second       = 5001;

    // Perform Test
    m_someip_map_handler.add_rx_subscribe(service_id, instance_id, eventgroup_id, major_version, event_endpoints, true);
    m_someip_map_handler.add_rx_subscribe(service_id, instance_id, eventgroup_id, major_version, event_endpoints, false);

    // Confirm subscribe info is added
    const rx_eventgroup_endpoints_t actual_endpoints = m_someip_map_handler.get_rx_subscribe_endpoints(service_id,
                                                                                                       instance_id,
                                                                                                       major_version,
                                                                                                       eventgroup_id);
    for (const auto& endpoints : actual_endpoints)
    {
        EXPECT_EQ(event_endpoints, endpoints);
    }

    // Confirm returned endpoints vector size is equal to one
    EXPECT_EQ(1, actual_endpoints.size());
}

///
/// @brief Tests that specified subscribe info is not retrieved from the container
/// when the key combination does not exist. Retrieved value is confirmed by
/// using someip_map_handler::get_rx_subscribe_endpoints
///
/// Expected:
/// - 0 is returned when size of the endpoints is retrieved from get_rx_subscribe_endpoints
///
TEST_F(SomeIpMapHandlerTest, GetRxSubscribeEndpointsNonExistentInfo)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const service_id_t non_existent_service_id{0x64};
    const instance_id_t instance_id{0x13};
    const eventgroup_id_t eventgroup_id{0x0001};
    const major_version_t major_version{0x01};
    const minor_version_t minor_version{0x00000000};
    const bool request_flag{false};

    // Perform Test
    m_someip_map_handler
        .add_rx_subscribe(service_id, instance_id, eventgroup_id, major_version, event_endpoint_s(), request_flag);
    rx_eventgroup_endpoints_t actual_endpoints = m_someip_map_handler.get_rx_subscribe_endpoints(non_existent_service_id,
                                                                                                 instance_id,
                                                                                                 major_version,
                                                                                                 eventgroup_id);

    // Confirm returned endpoints vector size is equal to zero
    EXPECT_EQ(0, actual_endpoints.size());
}

///
/// @brief Tests that specified subscribe info from multiple subscribers are deleted from the container
/// when they are existing. Deletion is confirmed by using someip_map_handler::get_rx_subscribe_endpoints
///
/// Expected:
/// - 0 is returned when size of the endpoints is retrieved from the sum of retrieved subscribe endpoints of the
/// multiple subscribers
///
TEST_F(SomeIpMapHandlerTest, DelRxSubscribersMultipleExistingInfo)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const service_id_t unknown_service_id{0x00};
    const instance_id_t instance_id{0x13};
    const instance_id_t unknown_instance_id{0x00};
    const eventgroup_id_t eventgroup_id_1{0x0001};
    const eventgroup_id_t eventgroup_id_2{0x0002};
    const major_version_t major_version{0x01};
    const major_version_t unknown_major_version{0x00};
    const minor_version_t minor_version{0x00000000};
    const bool request_flag{false};

    m_someip_map_handler
        .add_rx_subscribe(service_id, instance_id, eventgroup_id_1, major_version, event_endpoint_s(), request_flag);
    m_someip_map_handler
        .add_rx_subscribe(service_id, instance_id, eventgroup_id_2, major_version, event_endpoint_s(), request_flag);
    rx_eventgroup_endpoints_t actual_endpoints_1 = m_someip_map_handler.get_rx_subscribe_endpoints(service_id,
                                                                                                   instance_id,
                                                                                                   major_version,
                                                                                                   eventgroup_id_1);
    rx_eventgroup_endpoints_t actual_endpoints_2 = m_someip_map_handler.get_rx_subscribe_endpoints(service_id,
                                                                                                   instance_id,
                                                                                                   major_version,
                                                                                                   eventgroup_id_2);

    // Confirm returned endpoints vector size is two before deletion
    EXPECT_EQ(2, (actual_endpoints_1.size() + actual_endpoints_2.size()));

    // Perform Test
    m_someip_map_handler.del_rx_subscribers(unknown_service_id, instance_id, major_version);
    actual_endpoints_1 = m_someip_map_handler.get_rx_subscribe_endpoints(service_id,
                                                                         instance_id,
                                                                         major_version,
                                                                         eventgroup_id_1);
    actual_endpoints_2 = m_someip_map_handler.get_rx_subscribe_endpoints(service_id,
                                                                         instance_id,
                                                                         major_version,
                                                                         eventgroup_id_2);

    // Confirm returned endpoints vector size will remain as 2 when service id is not matched
    EXPECT_EQ(2, (actual_endpoints_1.size() + actual_endpoints_2.size()));

    m_someip_map_handler.del_rx_subscribers(service_id, unknown_instance_id, major_version);
    actual_endpoints_1 = m_someip_map_handler.get_rx_subscribe_endpoints(service_id,
                                                                         instance_id,
                                                                         major_version,
                                                                         eventgroup_id_1);
    actual_endpoints_2 = m_someip_map_handler.get_rx_subscribe_endpoints(service_id,
                                                                         instance_id,
                                                                         major_version,
                                                                         eventgroup_id_2);

    // Confirm returned endpoints vector size will remain as 2 when instance id is not matched
    EXPECT_EQ(2, (actual_endpoints_1.size() + actual_endpoints_2.size()));

    m_someip_map_handler.del_rx_subscribers(service_id, instance_id, unknown_major_version);
    actual_endpoints_1 = m_someip_map_handler.get_rx_subscribe_endpoints(service_id,
                                                                         instance_id,
                                                                         major_version,
                                                                         eventgroup_id_1);
    actual_endpoints_2 = m_someip_map_handler.get_rx_subscribe_endpoints(service_id,
                                                                         instance_id,
                                                                         major_version,
                                                                         eventgroup_id_2);

    // Confirm returned endpoints vector size will remain as 2 when major version is not matched
    EXPECT_EQ(2, (actual_endpoints_1.size() + actual_endpoints_2.size()));
}

///
/// @brief Tests that deletion of rx subscribers when specified keys are not existing
/// Deletion is confirmed by using someip_map_handler::get_rx_subscribe_endpoints
///
/// Expected:
/// - 2 will remain as the returned size from the sum of retrieved subscribe endpoints of the multiple subscribers
///
TEST_F(SomeIpMapHandlerTest, DelRxSubscribersFail)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const eventgroup_id_t eventgroup_id_1{0x0001};
    const eventgroup_id_t eventgroup_id_2{0x0002};
    const major_version_t major_version{0x01};
    const minor_version_t minor_version{0x00000000};
    const bool request_flag{false};

    m_someip_map_handler
        .add_rx_subscribe(service_id, instance_id, eventgroup_id_1, major_version, event_endpoint_s(), request_flag);
    m_someip_map_handler
        .add_rx_subscribe(service_id, instance_id, eventgroup_id_2, major_version, event_endpoint_s(), request_flag);
    rx_eventgroup_endpoints_t actual_endpoints_1 = m_someip_map_handler.get_rx_subscribe_endpoints(service_id,
                                                                                                   instance_id,
                                                                                                   major_version,
                                                                                                   eventgroup_id_1);
    rx_eventgroup_endpoints_t actual_endpoints_2 = m_someip_map_handler.get_rx_subscribe_endpoints(service_id,
                                                                                                   instance_id,
                                                                                                   major_version,
                                                                                                   eventgroup_id_2);

    // Confirm returned endpoints vector size is two before deletion
    EXPECT_EQ(2, (actual_endpoints_1.size() + actual_endpoints_2.size()));

    // Perform Test
    m_someip_map_handler.del_rx_subscribers(service_id, instance_id, major_version);
    actual_endpoints_1 = m_someip_map_handler.get_rx_subscribe_endpoints(service_id,
                                                                         instance_id,
                                                                         major_version,
                                                                         eventgroup_id_1);
    actual_endpoints_2 = m_someip_map_handler.get_rx_subscribe_endpoints(service_id,
                                                                         instance_id,
                                                                         major_version,
                                                                         eventgroup_id_2);

    // Confirm returned endpoints vector size is equal to zero after deletion
    EXPECT_EQ(0, (actual_endpoints_1.size() + actual_endpoints_2.size()));
}

///
/// @brief Tests that specified subscribe info is deleted from the container
/// when it is existing. Deletion is confirmed by using someip_map_handler::get_rx_subscribe_endpoints
///
/// Expected:
/// - 0 is returned when size of the endpoints is retrieved from a single subscriber
///
TEST_F(SomeIpMapHandlerTest, DelRxSubscribeExistingInfo)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const eventgroup_id_t eventgroup_id{0x0001};
    const major_version_t major_version{0x01};
    const minor_version_t minor_version{0x00000001};
    const bool request_flag{false};

    m_someip_map_handler
        .add_rx_subscribe(service_id, instance_id, eventgroup_id, major_version, event_endpoint_s(), request_flag);
    rx_eventgroup_endpoints_t actual_endpoints = m_someip_map_handler.get_rx_subscribe_endpoints(service_id,
                                                                                                 instance_id,
                                                                                                 major_version,
                                                                                                 eventgroup_id);

    // Confirm returned endpoints vector size is one before deletion
    EXPECT_EQ(1, actual_endpoints.size());

    // Perform Test
    m_someip_map_handler.del_rx_subscribe(service_id, instance_id, eventgroup_id, major_version, event_endpoint_s());
    actual_endpoints = m_someip_map_handler.get_rx_subscribe_endpoints(service_id,
                                                                       instance_id,
                                                                       major_version,
                                                                       eventgroup_id);

    // Confirm returned endpoints vector size is equal to zero after deletion
    EXPECT_EQ(0, actual_endpoints.size());
}

///
/// @brief Tests that specified subscribe info is not deleted from the container when it is
/// not existing. Deletion is confirmed by using someip_map_handler::get_rx_subscribe_endpoints
///
/// Expected:
/// - 1 is returned when size of the endpoints is retrieved from a single subscriber
///
TEST_F(SomeIpMapHandlerTest, DelRxSubscribeNonExistingInfo)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const service_id_t unknown_service_id{0x00};
    const instance_id_t instance_id{0x13};
    const eventgroup_id_t eventgroup_id{0x0001};
    const major_version_t major_version{0x01};
    const minor_version_t minor_version{0x00000001};
    const bool request_flag{false};

    m_someip_map_handler
        .add_rx_subscribe(service_id, instance_id, eventgroup_id, major_version, event_endpoint_s(), request_flag);
    rx_eventgroup_endpoints_t actual_endpoints = m_someip_map_handler.get_rx_subscribe_endpoints(service_id,
                                                                                                 instance_id,
                                                                                                 major_version,
                                                                                                 eventgroup_id);

    // Confirm returned endpoints vector size is one before deletion
    EXPECT_EQ(1, actual_endpoints.size());

    // Perform Test
    m_someip_map_handler.del_rx_subscribe(unknown_service_id,
                                          instance_id,
                                          eventgroup_id,
                                          major_version,
                                          event_endpoint_s());
    actual_endpoints = m_someip_map_handler.get_rx_subscribe_endpoints(service_id,
                                                                       instance_id,
                                                                       major_version,
                                                                       eventgroup_id);

    // Confirm returned endpoints vector size will remain to one since key does not exist in del_rx_subscribe
    EXPECT_EQ(1, actual_endpoints.size());
}

///
/// @brief Tests is_available() to check if added rx offer instance can be found in map
///
/// Expected:
/// - is_available() will return true bool value
///
TEST_F(SomeIpMapHandlerTest, IsAvailableAddedInstance)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major{0x01};
    const minor_version_t minor{0x02};

    std::shared_ptr<available_instance_map_t> instances = std::make_shared<available_instance_map_t>();

    // Perform Test
    m_someip_map_handler.add_rx_offer(service_id, instance_id, major, minor);

    // check if successfully added
    m_someip_map_handler.get_available_instances(instances);
    EXPECT_EQ(std::make_tuple(service_id, instance_id, major, minor), instances->begin()->first);

    EXPECT_TRUE(m_someip_map_handler.is_available(service_id, instance_id, major, minor));
}

///
/// @brief Tests is_available() where target rx offer is not in map
///
/// Expected:
/// - is_available() will return false bool value
///
TEST_F(SomeIpMapHandlerTest, IsAvailableInstanceNotExists)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major{0x01};
    const minor_version_t minor{0x02};

    std::shared_ptr<available_instance_map_t> instances = std::make_shared<available_instance_map_t>();

    // Perform Test
    m_someip_map_handler.add_rx_offer(service_id, instance_id, major, minor);

    // check if successfully added
    m_someip_map_handler.get_available_instances(instances);
    EXPECT_EQ(std::make_tuple(service_id, instance_id, major, minor), instances->begin()->first);
    // Test fn with different set of param values
    EXPECT_FALSE(m_someip_map_handler.is_available(0x64, instance_id, major, minor));
}

///
/// @brief Tests that uninitialized or nullptr parameter is checked and initialized correctly
/// in get_available_instances()
///
/// Expected:
/// - added rx offer instance can be retrieved in map returned by get_available_instances()
///
TEST_F(SomeIpMapHandlerTest, DISABLED_GetAvailableInstancesUninitNullPtr)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major{0x01};
    const minor_version_t minor{0x02};

    std::shared_ptr<available_instance_map_t> uninit_ptr_instance;
    std::shared_ptr<available_instance_map_t> null_ptr_instance{nullptr};

    // Perform Test
    m_someip_map_handler.add_rx_offer(service_id, instance_id, major, minor);

    // Test uninitialized ptr of available_instance_map_t
    m_someip_map_handler.get_available_instances(uninit_ptr_instance);
    EXPECT_EQ(std::make_tuple(service_id, instance_id, major, minor), uninit_ptr_instance->begin()->first);

    // Test null value ptr of available_instance_map_t
    m_someip_map_handler.get_available_instances(null_ptr_instance);
    EXPECT_EQ(std::make_tuple(service_id, instance_id, major, minor), null_ptr_instance->begin()->first);
}

///
/// @brief Tests is_available() using ANY_MAJOR and ANY_MINOR values
///
/// Expected:
/// - is_available() will return true bool value
///
TEST_F(SomeIpMapHandlerTest, IsAvailableInstanceAnyValues)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major{ANY_MAJOR};
    const minor_version_t minor{ANY_MINOR};

    std::shared_ptr<available_instance_map_t> instances = std::make_shared<available_instance_map_t>();

    // Perform Test
    m_someip_map_handler.add_rx_offer(service_id, instance_id, major, minor);

    // check if successfully added
    m_someip_map_handler.get_available_instances(instances);
    EXPECT_EQ(std::make_tuple(service_id, instance_id, major, minor), instances->begin()->first);

    EXPECT_TRUE(m_someip_map_handler.is_available(service_id, instance_id, major, minor));
}

///
/// @brief Tests is_available() using ANY_MAJOR and ANY_MINOR values but with different service and instance id
///
/// Expected:
/// - is_available() will return false bool value
///
TEST_F(SomeIpMapHandlerTest, IsAvailableInstanceAnyValuesNotExists)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major{ANY_MAJOR};
    const minor_version_t minor{ANY_MINOR};

    std::shared_ptr<available_instance_map_t> instances = std::make_shared<available_instance_map_t>();

    // Perform Test
    m_someip_map_handler.add_rx_offer(service_id, instance_id, major, minor);

    // check if successfully added
    m_someip_map_handler.get_available_instances(instances);
    EXPECT_EQ(std::make_tuple(service_id, instance_id, major, minor), instances->begin()->first);
    // Test fn with different set of param values
    EXPECT_FALSE(m_someip_map_handler.is_available(0x64, 0x14, major, minor));
}

///
/// @brief Tests to call is_available() even rx offer map is empty
///
/// Expected:
/// - is_available() will return true bool value
///
TEST_F(SomeIpMapHandlerTest, IsAvailableInstanceEmptyMap)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const major_version_t major{0x01};
    const minor_version_t minor{0x02};

    // Perform Test
    EXPECT_FALSE(m_someip_map_handler.is_available(service_id, instance_id, major, minor));
}

///
/// @brief Tests that specified subscribe info is added to the container when it
/// is not yet existing in the m_tx_subscribe_someip_map. Added subscribe info is
/// confirmed by using someip_map_handler::get_tx_subscribe.
///
/// Expected:
/// - added subscribe info is retrieved by get_tx_subscribe
/// - eventgroup_info added by add_tx_subscribe will match the retrieved subscribe info
///
TEST_F(SomeIpMapHandlerTest, AddTxSubscribeNewInfo)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const eventgroup_id_t eventgroup_id{0x0001};
    const major_version_t major_version{0x01};
    const minor_version_t minor_version{0x00000000};
    const event_id_t event{0x01};
    std::shared_ptr<tx_subscribe_info> eventgroup_info = std::make_shared<tx_subscribe_info>();
    eventgroup_info->state                             = e_subscriber_state::PENDING;
    eventgroup_info->service_id                        = service_id;
    eventgroup_info->instance_id                       = instance_id;
    eventgroup_info->major                             = major_version;
    eventgroup_info->eventgroup                        = eventgroup_id;

    // Perform Test
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major_version, event, eventgroup_info);
    std::shared_ptr<tx_subscribe_info> actual_eventgroup_info = m_someip_map_handler.get_tx_subscribe(service_id,
                                                                                                      instance_id,
                                                                                                      eventgroup_id,
                                                                                                      major_version);

    // Confirm that nullptr is not returned by get_tx_subscribe
    EXPECT_NE(nullptr, actual_eventgroup_info);

    // Confirm subscribe info is successfully added
    EXPECT_EQ(eventgroup_info, actual_eventgroup_info);
}

///
/// @brief Tests that specified null subscribe info is added to the container when the
/// keys are not yet existing in the m_tx_subscribe_someip_map. Added subscribe info is
/// confirmed by using someip_map_handler::get_tx_subscribe.
///
/// Expected:
/// - nullptr is returned by get_tx_subscribe
///
TEST_F(SomeIpMapHandlerTest, DISABLED_AddTxSubscribeNullInfo)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const eventgroup_id_t eventgroup_id{0x0001};
    const major_version_t major_version{0x01};
    const event_id_t event{0x01};
    std::shared_ptr<tx_subscribe_info> eventgroup_info = nullptr;

    // Perform Test
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major_version, event, eventgroup_info);
    std::shared_ptr<tx_subscribe_info> actual_eventgroup_info = m_someip_map_handler.get_tx_subscribe(service_id,
                                                                                                      instance_id,
                                                                                                      eventgroup_id,
                                                                                                      major_version);

    // Confirm that nullptr is retrieved
    EXPECT_EQ(nullptr, actual_eventgroup_info);
}

///
/// @brief Tests that specified subscribe info is not added to the container
/// when the subscribe info already exists. Added subscribe info is confirmed
/// by using someip_map_handler::get_tx_subscribe_map.
///
/// Expected:
/// - 1 is returned when size of map is retrieved using get_tx_subscribe_map
///
TEST_F(SomeIpMapHandlerTest, AddTxSubscribeExistingInfoSameEvent)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const eventgroup_id_t eventgroup_id{0x0001};
    const major_version_t major_version{0x01};
    const event_id_t event{0x01};
    std::shared_ptr<tx_subscribe_info> eventgroup_info = std::make_shared<tx_subscribe_info>();
    eventgroup_info->state                             = e_subscriber_state::PENDING;
    eventgroup_info->service_id                        = service_id;
    eventgroup_info->instance_id                       = instance_id;
    eventgroup_info->major                             = major_version;
    eventgroup_info->eventgroup                        = eventgroup_id;

    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major_version, event, eventgroup_info);
    std::shared_ptr<tx_subscribe_info> actual_eventgroup_info = m_someip_map_handler.get_tx_subscribe(service_id,
                                                                                                      instance_id,
                                                                                                      eventgroup_id,
                                                                                                      major_version);

    // Confirm that nullptr is not returned by get_tx_subscribe
    EXPECT_NE(nullptr, actual_eventgroup_info);

    // Confirm subscribe info is successfully added
    EXPECT_EQ(eventgroup_info, actual_eventgroup_info);

    // Perform Test
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major_version, event, eventgroup_info);
    tx_subscribe_map_t tx_subscribe_map = m_someip_map_handler.get_tx_subscribe_map();

    // Confirm if size is still 1
    EXPECT_EQ(1, tx_subscribe_map.size());
}

///
/// @brief Tests that specified subscribe info is not added to the container
/// when the subscribe info already exists and tests addition of multiple events.
/// Added subscribe info is confirmed by using someip_map_handler::get_tx_subscribe_map.
/// Added multiple events is confirmed by using someip_map_handler::get_tx_subscribe.
///
/// Expected:
/// - 1 is returned when size of map is retrieved using get_tx_subscribe_map
/// - 2 is returned when size of event list is retrieved using get_tx_subscribe
/// - event_list added by add_tx_subscribe will match the retrieved event_list
///
TEST_F(SomeIpMapHandlerTest, AddTxSubscribeExistingInfoDifferentEvent)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const eventgroup_id_t eventgroup_id{0x0001};
    const major_version_t major_version{0x01};
    const minor_version_t minor_version{0x00000000};
    rx_event_map_t rx_event_list;
    rx_event_list.emplace(0x01, nullptr);
    rx_event_list.emplace(0x02, nullptr);
    const ara::core::Vector<event_id_t> event_list{0x01, 0x02};
    std::shared_ptr<tx_subscribe_info> eventgroup_info = std::make_shared<tx_subscribe_info>();
    eventgroup_info->state                             = e_subscriber_state::PENDING;
    eventgroup_info->service_id                        = service_id;
    eventgroup_info->instance_id                       = instance_id;
    eventgroup_info->major                             = major_version;
    eventgroup_info->eventgroup                        = eventgroup_id;

    m_someip_map_handler
        .add_tx_subscribe(service_id, instance_id, eventgroup_id, major_version, event_list[0], eventgroup_info);
    std::shared_ptr<tx_subscribe_info> actual_eventgroup_info = m_someip_map_handler.get_tx_subscribe(service_id,
                                                                                                      instance_id,
                                                                                                      eventgroup_id,
                                                                                                      major_version);

    // Confirm that nullptr is not returned by get_tx_subscribe
    EXPECT_NE(nullptr, actual_eventgroup_info);

    // Confirm subscribe info is successfully added
    EXPECT_EQ(eventgroup_info, actual_eventgroup_info);

    // Perform Test
    e_subscriber_state state            = m_someip_map_handler.add_tx_subscribe(service_id,
                                                                     instance_id,
                                                                     eventgroup_id,
                                                                     major_version,
                                                                     event_list[1],
                                                                     eventgroup_info);
    tx_subscribe_map_t tx_subscribe_map = m_someip_map_handler.get_tx_subscribe_map();

    // Confirm if size is still 1
    EXPECT_EQ(1, tx_subscribe_map.size());

    // Confirm if state is not equal to the default value of state in add_tx_subscribe
    EXPECT_NE(e_subscriber_state::UNSUBSCRIBED, state);
    // Confirm if state is set to the passed parameter in eventgroup_info
    EXPECT_EQ(eventgroup_info->state, state);

    actual_eventgroup_info = m_someip_map_handler.get_tx_subscribe(service_id,
                                                                   instance_id,
                                                                   eventgroup_id,
                                                                   major_version);

    // Confirm multiple events were added and is equal to 2
    EXPECT_EQ(2, actual_eventgroup_info->rx_event_list.size());

    // Confirm the correctness of retrieved event ids
    EXPECT_EQ(rx_event_list, actual_eventgroup_info->rx_event_list);
}

///
/// @brief Tests that specified subscribe info is deleted from the container
/// when the key combination exists. Deletion is confirmed by using
/// someip_map_handler::get_tx_subscribe.
///
/// Expected:
/// - nullptr is returned by get_tx_subscribe
///
TEST_F(SomeIpMapHandlerTest, DelTxSubscribeExistingInfo)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const eventgroup_id_t eventgroup_id{0x0001};
    const major_version_t major_version{0x01};
    const event_id_t event{0x01};
    std::shared_ptr<tx_subscribe_info> eventgroup_info = std::make_shared<tx_subscribe_info>();
    eventgroup_info->state                             = e_subscriber_state::PENDING;
    eventgroup_info->service_id                        = service_id;
    eventgroup_info->instance_id                       = instance_id;
    eventgroup_info->major                             = major_version;
    eventgroup_info->eventgroup                        = eventgroup_id;

    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major_version, event, eventgroup_info);
    std::shared_ptr<tx_subscribe_info> actual_eventgroup_info = m_someip_map_handler.get_tx_subscribe(service_id,
                                                                                                      instance_id,
                                                                                                      eventgroup_id,
                                                                                                      major_version);

    // Confirm that nullptr is not returned by get_tx_subscribe
    EXPECT_NE(nullptr, actual_eventgroup_info);

    // Confirm subscribe info is successfully added
    EXPECT_EQ(eventgroup_info, actual_eventgroup_info);

    // Perform Test
    m_someip_map_handler.del_tx_subscribe(service_id, instance_id, eventgroup_id, major_version);
    actual_eventgroup_info = m_someip_map_handler.get_tx_subscribe(service_id,
                                                                   instance_id,
                                                                   eventgroup_id,
                                                                   major_version);

    // Confirm that nullptr is returned by get_tx_subscribe
    EXPECT_EQ(nullptr, actual_eventgroup_info);
}

///
/// @brief Tests that previously added subscribe info is not deleted from the
/// container when the key combination passed to del_tx_subscribe does not match
/// the added subscribe info. Deletion is confirmed by using someip_map_handler::get_tx_subscribe_map.
///
/// Expected:
/// - subscribe map size will remain 1
///
TEST_F(SomeIpMapHandlerTest, DelTxSubscribeNonExistingInfo)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const service_id_t unknown_service_id{0x00};
    const instance_id_t instance_id{0x13};
    const eventgroup_id_t eventgroup_id{0x0001};
    const major_version_t major_version{0x01};
    const event_id_t event{0x01};
    std::shared_ptr<tx_subscribe_info> eventgroup_info = std::make_shared<tx_subscribe_info>();

    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major_version, event, eventgroup_info);
    tx_subscribe_map_t subscribe_map = m_someip_map_handler.get_tx_subscribe_map();

    // Confirm size of m_tx_subscribe_someip_map is equal to 1 after add_stx_subscribe
    EXPECT_EQ(1, subscribe_map.size());

    // Perform Test
    m_someip_map_handler.del_tx_subscribe(unknown_service_id, instance_id, eventgroup_id, major_version);
    subscribe_map = m_someip_map_handler.get_tx_subscribe_map();

    // Confirm size of m_tx_subscribe_someip_map is still 1 after non existent key deletion
    EXPECT_EQ(1, subscribe_map.size());
}

///
/// @brief Tests that the eventgroup and event pair is retrieved when the keys
/// exist in the m_tx_subscribe_someip_map. Retrieved value is confirmed by
/// using someip_map_handler::get_tx_eventgroup_event_list_pair.
///
/// Expected:
/// - eventgroup-event pair added by add_tx_subscribe will match the retrieved eventgroup-event pair
///
TEST_F(SomeIpMapHandlerTest, GetTxEventgroupEventListPairNotEmpty)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const service_id_t unknown_service_id{0x00};
    const instance_id_t instance_id{0x13};
    const instance_id_t unknown_instance_id{0x00};
    const eventgroup_id_t eventgroup_id_1{0x0001};
    const eventgroup_id_t eventgroup_id_2{0x0002};
    const major_version_t major_version{0x01};
    const major_version_t unknown_major_version{0x00};
    const ara::core::Vector<event_id_t> event_list{0x01, 0x02};
    std::shared_ptr<tx_subscribe_info> eventgroup_info = std::make_shared<tx_subscribe_info>();

    m_someip_map_handler
        .add_tx_subscribe(service_id, instance_id, eventgroup_id_1, major_version, event_list[0], eventgroup_info);
    m_someip_map_handler
        .add_tx_subscribe(service_id, instance_id, eventgroup_id_1, major_version, event_list[0], eventgroup_info);
    m_someip_map_handler
        .add_tx_subscribe(service_id, instance_id, eventgroup_id_2, major_version, event_list[1], eventgroup_info);
    m_someip_map_handler
        .add_tx_subscribe(service_id, instance_id, eventgroup_id_2, major_version, event_list[1], eventgroup_info);

    tx_subscribe_map_t tx_subscribe_map = m_someip_map_handler.get_tx_subscribe_map();

    // Confirm if map size is 2
    EXPECT_EQ(2, tx_subscribe_map.size());

    std::shared_ptr<tx_subscribe_info> eventgroup_info_1 = m_someip_map_handler.get_tx_subscribe(service_id,
                                                                                                 instance_id,
                                                                                                 eventgroup_id_1,
                                                                                                 major_version);
    std::shared_ptr<tx_subscribe_info> eventgroup_info_2 = m_someip_map_handler.get_tx_subscribe(service_id,
                                                                                                 instance_id,
                                                                                                 eventgroup_id_1,
                                                                                                 major_version);

    // Confirm multiple events were added and is equal to 4
    EXPECT_EQ(4, eventgroup_info_1->rx_event_list.size() + eventgroup_info_2->rx_event_list.size());

    // Perform Test

    // Get size when service id is not matched
    eventgroup_event_list_pair_t actual_eventgroup_event_list_pair
        = m_someip_map_handler.get_tx_eventgroup_event_list_pair(unknown_service_id, instance_id, major_version);
    // Confirm that size is 0
    EXPECT_EQ(0, actual_eventgroup_event_list_pair.size());

    // Get size when instance id is not matched
    actual_eventgroup_event_list_pair = m_someip_map_handler.get_tx_eventgroup_event_list_pair(service_id,
                                                                                               unknown_instance_id,
                                                                                               major_version);
    // Confirm that size is 0
    EXPECT_EQ(0, actual_eventgroup_event_list_pair.size());

    // Get size when major version is not matched
    actual_eventgroup_event_list_pair = m_someip_map_handler.get_tx_eventgroup_event_list_pair(service_id,
                                                                                               instance_id,
                                                                                               unknown_major_version);
    // Confirm that size is 0
    EXPECT_EQ(0, actual_eventgroup_event_list_pair.size());

    // Get size when all keys are mayched
    actual_eventgroup_event_list_pair = m_someip_map_handler.get_tx_eventgroup_event_list_pair(service_id,
                                                                                               instance_id,
                                                                                               major_version);
    // Confirm that size is 2
    EXPECT_EQ(2, actual_eventgroup_event_list_pair.size());

    // Confirm if correct eventgroup and event pair is retrieved
    EXPECT_EQ(std::make_pair(eventgroup_id_1, event_list), actual_eventgroup_event_list_pair[0]);
    EXPECT_EQ(std::make_pair(eventgroup_id_2, event_list), actual_eventgroup_event_list_pair[1]);
}

///
/// @brief Tests that all values from the m_tx_subscribe_someip_map is deleted.
/// Deletion is confirmed by using someip_map_handler::get_tx_subscribe_map.
///
/// Expected:
/// - 0 is returned when size of map is retrieved using get_tx_subscribe_map
///
TEST_F(SomeIpMapHandlerTest, ClearTxSubscribeMapNotEmpty)
{
    // Test Parameters
    const service_id_t service_id_1{0x63};
    const service_id_t service_id_2{0x64};
    const instance_id_t instance_id{0x13};
    const eventgroup_id_t eventgroup_id{0x0001};
    const major_version_t major_version{0x01};
    const event_id_t event{0x01};
    std::shared_ptr<tx_subscribe_info> eventgroup_info = std::make_shared<tx_subscribe_info>();

    m_someip_map_handler
        .add_tx_subscribe(service_id_1, instance_id, eventgroup_id, major_version, event, eventgroup_info);
    m_someip_map_handler
        .add_tx_subscribe(service_id_2, instance_id, eventgroup_id, major_version, event, eventgroup_info);
    tx_subscribe_map_t tx_subscribe_map = m_someip_map_handler.get_tx_subscribe_map();

    // Confirm if map size is 2
    EXPECT_EQ(2, tx_subscribe_map.size());

    // Perform Test
    m_someip_map_handler.clear_tx_subscribe_map();
    tx_subscribe_map = m_someip_map_handler.get_tx_subscribe_map();

    // Confirm if map size is 0
    EXPECT_EQ(0, tx_subscribe_map.size());
}

///
/// @brief Tests that specified event is deleted from the subscribe info in the
/// container when the key combination exists. Deletion is confirmed by using
/// someip_map_handler::get_tx_subscribe.
///
/// Expected:
/// - 1 is returned when size of events is retrieved from del_event_in_tx_subscribe
/// - 0x1 is deleted from the event list and 0x2 remains
///
TEST_F(SomeIpMapHandlerTest, DelEventInTxSubscribeNotEmpty)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const eventgroup_id_t eventgroup_id{0x0001};
    const major_version_t major_version{0x01};
    rx_event_map_t rx_event_list;
    rx_event_list.emplace(0x01, nullptr);
    rx_event_list.emplace(0x02, nullptr);
    const ara::core::Vector<event_id_t> event_list{0x01, 0x02};
    std::shared_ptr<tx_subscribe_info> eventgroup_info = std::make_shared<tx_subscribe_info>();

    m_someip_map_handler
        .add_tx_subscribe(service_id, instance_id, eventgroup_id, major_version, event_list[0], eventgroup_info);
    m_someip_map_handler
        .add_tx_subscribe(service_id, instance_id, eventgroup_id, major_version, event_list[1], eventgroup_info);

    std::shared_ptr<tx_subscribe_info> actual_eventgroup_info = m_someip_map_handler.get_tx_subscribe(service_id,
                                                                                                      instance_id,
                                                                                                      eventgroup_id,
                                                                                                      major_version);

    // Confirm multiple events were added and is equal to 2
    EXPECT_EQ(2, actual_eventgroup_info->rx_event_list.size());

    // Perform Test
    // Test when event is not matched
    int event_list_count = m_someip_map_handler.del_event_in_tx_subscribe(service_id,
                                                                          instance_id,
                                                                          eventgroup_id,
                                                                          major_version,
                                                                          3);

    // Confirm that no event is deleted in the container
    EXPECT_EQ(-1, event_list_count);

    // Test when event is matched
    event_list_count = m_someip_map_handler.del_event_in_tx_subscribe(service_id,
                                                                      instance_id,
                                                                      eventgroup_id,
                                                                      major_version,
                                                                      event_list[0]);

    // Confirm if one event is deleted from the event list
    EXPECT_EQ(1, event_list_count);

    // Confirm if correct event is deleted from the event list
    actual_eventgroup_info = m_someip_map_handler.get_tx_subscribe(service_id,
                                                                   instance_id,
                                                                   eventgroup_id,
                                                                   major_version);
    EXPECT_EQ(actual_eventgroup_info->rx_event_list.find(0x01), actual_eventgroup_info->rx_event_list.end());
    EXPECT_NE(actual_eventgroup_info->rx_event_list.find(0x02), actual_eventgroup_info->rx_event_list.end());
}

///
/// @brief Tests that no event is deleted from the subscribe info in the container
/// when the key combination does exists. Deletion is confirmed by using
/// someip_map_handler::del_event_in_tx_subscribe.
///
/// Expected:
/// - -1 is returned when size of events is retrieved from del_event_in_tx_subscribe
///
TEST_F(SomeIpMapHandlerTest, DelEventInTxSubscribeNonExisting)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const eventgroup_id_t eventgroup_id{0x0001};
    const major_version_t major_version{0x01};
    const ara::core::Vector<event_id_t> event_list{0x01, 0x02};

    // Perform Test
    int event_list_count = m_someip_map_handler.del_event_in_tx_subscribe(service_id,
                                                                          instance_id,
                                                                          eventgroup_id,
                                                                          major_version,
                                                                          event_list[0]);

    // Confirm that no event is deleted in the container
    EXPECT_EQ(-1, event_list_count);
}

///
/// @brief Tests that correct multicast instance will not be retrieved when
/// conditions are not met using the E_NOT_OK return code. Validity
/// of instance is confirmed by someip_map_handler::get_multicast_instance.
///
/// Expected:
/// - E_NOT_OK is returned when the multicast instance with matched endpoints is not found
///
TEST_F(SomeIpMapHandlerTest, GetMulticastInstanceNotOk)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    instance_id_t instance_id{0x13};
    const instance_id_t copy_instance_id = instance_id;
    const eventgroup_id_t eventgroup_id{0x0001};
    major_version_t major_version{0x01};
    const event_id_t event{0x01};
    const ip_endpoint_t multicast_endpoints("224.244.224.245", 6000);
    std::shared_ptr<tx_subscribe_info> eventgroup_info = std::make_shared<tx_subscribe_info>();
    eventgroup_info->endpoints.multicast               = multicast_endpoints;

    // Perform Test
    e_return_code return_code = m_someip_map_handler.get_multicast_instance(service_id,
                                                                            event,
                                                                            multicast_endpoints,
                                                                            instance_id,
                                                                            major_version);

    // Confirm that E_NOT_OK is returned when the container is empty
    EXPECT_EQ(e_return_code::E_NOT_OK, return_code);

    // Confirm that instance id is updated to 0
    EXPECT_NE(copy_instance_id, instance_id);
    EXPECT_EQ(0, instance_id);

    instance_id = 0x13;
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major_version, event, eventgroup_info);
    return_code = m_someip_map_handler.get_multicast_instance(service_id,
                                                              event,
                                                              ip_endpoint_t("", 0),
                                                              instance_id,
                                                              major_version);

    // Confirm that E_NOT_OK is returned when the multicast endpoints are not matched
    EXPECT_EQ(e_return_code::E_NOT_OK, return_code);

    // Confirm that instance id is updated to 0
    EXPECT_NE(copy_instance_id, instance_id);
    EXPECT_EQ(0, instance_id);
}

///
/// @brief Tests that correct multicast instance will not be retrieved when
/// conditions are not met using the E_UNKNOWN_SERVICE return code. Validity
/// of instance is confirmed by someip_map_handler::get_multicast_instance.
///
/// Expected:
/// - E_UNKNOWN_SERVICE is returned when the multicast instance with matched service id is not found
///
TEST_F(SomeIpMapHandlerTest, GetMulticastInstanceUnknownService)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const service_id_t unknown_service_id{0x00};
    instance_id_t instance_id{0x13};
    const instance_id_t copy_instance_id = instance_id;
    const eventgroup_id_t eventgroup_id{0x0001};
    major_version_t major_version{0x01};
    const event_id_t event{0x01};
    const ip_endpoint_t multicast_endpoints("224.244.224.245", 6000);
    std::shared_ptr<tx_subscribe_info> eventgroup_info = std::make_shared<tx_subscribe_info>();
    eventgroup_info->endpoints.multicast               = multicast_endpoints;

    // Perform Test
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major_version, event, eventgroup_info);
    e_return_code return_code = m_someip_map_handler.get_multicast_instance(unknown_service_id,
                                                                            event,
                                                                            multicast_endpoints,
                                                                            instance_id,
                                                                            major_version);

    // Confirm that E_UNKNOWN_SERVICE is returned when the service id is not matched
    EXPECT_EQ(e_return_code::E_UNKNOWN_SERVICE, return_code);

    // Confirm that instance id is updated to 0
    EXPECT_NE(copy_instance_id, instance_id);
    EXPECT_EQ(0, instance_id);
}

///
/// @brief Tests that correct multicast instance will not be retrieved when
/// conditions are not met using the E_UNKNOWN_METHOD return code. Validity
/// of instance is confirmed by someip_map_handler::get_multicast_instance.
///
/// Expected:
/// - E_UNKNOWN_METHOD is returned when the multicast instance with matched method id is not found
///
TEST_F(SomeIpMapHandlerTest, GetMulticastInstanceUnknownMethod)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    instance_id_t instance_id{0x13};
    const instance_id_t copy_instance_id = instance_id;
    const eventgroup_id_t eventgroup_id{0x0001};
    major_version_t major_version{0x01};
    const event_id_t event{0x01};
    const event_id_t unknown_event{0x00};
    const ip_endpoint_t multicast_endpoints("224.244.224.245", 6000);
    std::shared_ptr<tx_subscribe_info> eventgroup_info = std::make_shared<tx_subscribe_info>();
    eventgroup_info->endpoints.multicast               = multicast_endpoints;

    // Perform Test
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major_version, event, eventgroup_info);
    e_return_code return_code = m_someip_map_handler.get_multicast_instance(service_id,
                                                                            unknown_event,
                                                                            multicast_endpoints,
                                                                            instance_id,
                                                                            major_version);

    // Confirm that E_UNKNOWN_METHOD is returned when the event id is not matched
    EXPECT_EQ(e_return_code::E_UNKNOWN_METHOD, return_code);

    // Confirm that instance id is updated to 0
    EXPECT_NE(copy_instance_id, instance_id);
    EXPECT_EQ(0, instance_id);
}

///
/// @brief Tests that correct multicast instance will be retrieved when
/// conditions are met using the E_OK return code. Validity of instance
/// is confirmed by someip_map_handler::get_multicast_instance.
///
/// Expected:
/// - E_OK is returned when the multicast instance is found
///
TEST_F(SomeIpMapHandlerTest, GetMulticastInstanceOk)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    instance_id_t instance_id{0x13};
    const instance_id_t copy_instance_id = instance_id;
    const eventgroup_id_t eventgroup_id{0x0001};
    major_version_t major_version{0x01};
    const event_id_t event{0x01};
    const ip_endpoint_t multicast_endpoints("224.244.224.245", 6000);
    std::shared_ptr<tx_subscribe_info> eventgroup_info = std::make_shared<tx_subscribe_info>();
    eventgroup_info->endpoints.multicast               = multicast_endpoints;

    // Perform Test
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major_version, event, eventgroup_info);
    e_return_code return_code = m_someip_map_handler.get_multicast_instance(service_id,
                                                                            event,
                                                                            multicast_endpoints,
                                                                            instance_id,
                                                                            major_version);

    // Confirm that E_OK is returned when all conditions are met
    EXPECT_EQ(e_return_code::E_OK, return_code);

    // Confirm that correct instance id is used
    EXPECT_NE(0, instance_id);
    EXPECT_EQ(copy_instance_id, instance_id);
}

///
/// @brief Tests that specified keys provided to someip_map_handler::has_subscribers will return
/// false when the keys provided does not match the container keys. Subscriber information is
/// confirmed by using someip_map_handler::has_subscribers.
///
/// Expected:
/// - false is returned when the keys provided does not have a subscriber
///
TEST_F(SomeIpMapHandlerTest, HasSubscribersFalse)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const service_id_t unknown_service_id{0x00};
    const instance_id_t instance_id{0x13};
    const instance_id_t unknown_instance_id{0x00};
    const eventgroup_id_t eventgroup_id{0x0001};
    const major_version_t major_version{0x01};
    const major_version_t unknown_major_version{0x00};
    const event_id_t event{0x01};
    std::shared_ptr<tx_subscribe_info> eventgroup_info = std::make_shared<tx_subscribe_info>();
    eventgroup_info->state                             = e_subscriber_state::SUBSCRIBED;

    // Perform Test
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major_version, event, eventgroup_info);

    bool subscriber_found = m_someip_map_handler.has_subscribers(unknown_service_id, instance_id, major_version);
    // Confirm that no subscriber is found when service id is not matched
    ASSERT_EQ(false, subscriber_found);

    subscriber_found = m_someip_map_handler.has_subscribers(service_id, unknown_instance_id, major_version);
    // Confirm that no subscriber is found when instance id is not matched
    ASSERT_EQ(false, subscriber_found);

    subscriber_found = m_someip_map_handler.has_subscribers(service_id, instance_id, unknown_major_version);
    // Confirm that no subscriber is found when major version is not matched
    ASSERT_EQ(false, subscriber_found);

    m_someip_map_handler.del_tx_subscribe(service_id, instance_id, eventgroup_id, major_version);
    eventgroup_info->state = e_subscriber_state::UNSUBSCRIBED;
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major_version, event, eventgroup_info);
    subscriber_found = m_someip_map_handler.has_subscribers(service_id, instance_id, major_version);
    // Confirm that no subscriber is found when state is not SUBSCRIBED
    ASSERT_EQ(false, subscriber_found);

    m_someip_map_handler.del_event_in_tx_subscribe(service_id, instance_id, eventgroup_id, major_version, event);
    subscriber_found = m_someip_map_handler.has_subscribers(service_id, instance_id, major_version);
    // Confirm that no subscriber is found when event list is empty
    ASSERT_EQ(false, subscriber_found);
}

///
/// @brief Tests that specified keys provided to someip_map_handler::has_subscribers
/// will return true when the conditions are met. Subscriber information is
/// confirmed by using someip_map_handler::has_subscribers.
///
/// Expected:
/// - true is returned when the keys provided have a subscriber
///
TEST_F(SomeIpMapHandlerTest, HasSubscribersTrue)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const eventgroup_id_t eventgroup_id{0x0001};
    const major_version_t major_version{0x01};
    const event_id_t event{0x01};
    std::shared_ptr<tx_subscribe_info> eventgroup_info = std::make_shared<tx_subscribe_info>();
    eventgroup_info->state                             = e_subscriber_state::SUBSCRIBED;

    // Perform Test
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major_version, event, eventgroup_info);

    bool subscriber_found = m_someip_map_handler.has_subscribers(service_id, instance_id, major_version);
    // Confirm that subscriber is found when all conditions are met
    ASSERT_EQ(true, subscriber_found);
}

///
/// @brief Tests that specified keys provided to someip_map_handler::set_tx_subscribers_status will not
/// set the passed state parameter when the keys provided does not match the container keys. Subscriber
/// state is confirmed by using someip_map_handler::get_tx_subscribe.
///
/// Expected:
/// - e_subscriber_state::SUBSCRIBED is not returned by get_tx_subscribe
///
TEST_F(SomeIpMapHandlerTest, SetTxSubscribersStatusFail)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const service_id_t unknown_service_id{0x00};
    const instance_id_t instance_id{0x13};
    const instance_id_t unknown_instance_id{0x00};
    const eventgroup_id_t eventgroup_id{0x0001};
    const major_version_t major_version{0x01};
    const major_version_t unknown_major_version{0x00};
    const event_id_t event{0x01};
    std::shared_ptr<tx_subscribe_info> eventgroup_info = std::make_shared<tx_subscribe_info>();
    eventgroup_info->state                             = e_subscriber_state::UNSUBSCRIBED;

    // Perform Test
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major_version, event, eventgroup_info);

    // invalid service
    m_someip_map_handler.set_tx_subscribers_status(unknown_service_id,
                                                   instance_id,
                                                   major_version,
                                                   e_subscriber_state::SUBSCRIBED);
    std::shared_ptr<tx_subscribe_info> actual_eventgroup_info = m_someip_map_handler.get_tx_subscribe(service_id,
                                                                                                      instance_id,
                                                                                                      eventgroup_id,
                                                                                                      major_version);
    // Confirm that state is not subscribed when service id is not matched
    EXPECT_NE(e_subscriber_state::SUBSCRIBED, actual_eventgroup_info->state);

    // invalid instance
    m_someip_map_handler.set_tx_subscribers_status(service_id,
                                                   unknown_instance_id,
                                                   major_version,
                                                   e_subscriber_state::SUBSCRIBED);
    actual_eventgroup_info = m_someip_map_handler.get_tx_subscribe(service_id,
                                                                   instance_id,
                                                                   eventgroup_id,
                                                                   major_version);
    // Confirm that state is not subscribed when instance id is not matched
    EXPECT_NE(e_subscriber_state::SUBSCRIBED, actual_eventgroup_info->state);

    // invalid major_version
    m_someip_map_handler.set_tx_subscribers_status(service_id,
                                                   instance_id,
                                                   unknown_major_version,
                                                   e_subscriber_state::SUBSCRIBED);
    actual_eventgroup_info = m_someip_map_handler.get_tx_subscribe(service_id,
                                                                   instance_id,
                                                                   eventgroup_id,
                                                                   major_version);
    // Confirm that state is not subscribed when major version is not matched
    EXPECT_NE(e_subscriber_state::SUBSCRIBED, actual_eventgroup_info->state);
}

///
/// @brief Tests that specified keys provided to someip_map_handler::set_tx_subscribers_status
/// will set the passed state parameter when conditions are met. Subscriber state is
/// confirmed by using someip_map_handler::get_tx_subscribe.
///
/// Expected:
/// - e_subscriber_state::SUBSCRIBED is returned by get_tx_subscribe
///
TEST_F(SomeIpMapHandlerTest, SetTxSubscribersStatusSuccess)
{
    // Test Parameters
    const service_id_t service_id{0x63};
    const instance_id_t instance_id{0x13};
    const eventgroup_id_t eventgroup_id{0x0001};
    const major_version_t major_version{0x01};
    const event_id_t event{0x01};
    std::shared_ptr<tx_subscribe_info> eventgroup_info = std::make_shared<tx_subscribe_info>();
    eventgroup_info->state                             = e_subscriber_state::UNSUBSCRIBED;
    eventgroup_info->retry_connect                     = false;

    // Perform Test
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major_version, event, eventgroup_info);

    m_someip_map_handler.set_tx_subscribers_status(service_id,
                                                   instance_id,
                                                   major_version,
                                                   e_subscriber_state::SUBSCRIBED);
    std::shared_ptr<tx_subscribe_info> actual_eventgroup_info = m_someip_map_handler.get_tx_subscribe(service_id,
                                                                                                      instance_id,
                                                                                                      eventgroup_id,
                                                                                                      major_version);
    // Confirm that state is subscribed when keys are matched
    EXPECT_EQ(e_subscriber_state::SUBSCRIBED, actual_eventgroup_info->state);

    // Confirm that retry_connect and stopped members are not modified
    EXPECT_EQ(false, actual_eventgroup_info->retry_connect);
    EXPECT_EQ(false, actual_eventgroup_info->stopped);

    m_someip_map_handler.del_tx_subscribe(service_id, instance_id, eventgroup_id, major_version);
    eventgroup_info->retry_connect = true;
    m_someip_map_handler.add_tx_subscribe(service_id, instance_id, eventgroup_id, major_version, event, eventgroup_info);
    m_someip_map_handler.set_tx_subscribers_status(service_id,
                                                   instance_id,
                                                   major_version,
                                                   e_subscriber_state::SUBSCRIBED);
    actual_eventgroup_info = m_someip_map_handler.get_tx_subscribe(service_id,
                                                                   instance_id,
                                                                   eventgroup_id,
                                                                   major_version);

    // Confirm that state is still subscribed
    EXPECT_EQ(e_subscriber_state::SUBSCRIBED, actual_eventgroup_info->state);

    // Confirm that retry_connect and stopped members are set to correct value swhen all conditions are met
    EXPECT_EQ(false, actual_eventgroup_info->retry_connect);
    EXPECT_EQ(true, actual_eventgroup_info->stopped);
}

///
/// @brief Tests that someip_map_handler::set_tx_subscribers_status will modify
/// state from subscribed to pending and initial event is not deleted when
/// e_subscriber_state::PENDING is set as new state
///
/// Expected:
/// - No exception will be thrown by set_tx_subscribers_status
/// - State is modified to e_subscriber_state::PENDING
/// - Initial event (rx_init_event_info_s) is not deleted
///
TEST_F(SomeIpMapHandlerTest, SetTxSubscribersStatusPendingState)
{
    // Test Parameters
    const service_id_t service{0x63};
    const instance_id_t instance{0x13};
    const eventgroup_id_t eventgroup{0x0001};
    const major_version_t major{0x01};
    const event_id_t event{0x01};

    tx_subscribe_map_key_s key;
    key.service    = service;
    key.instance   = instance;
    key.major      = major;
    key.eventgroup = eventgroup;

    std::shared_ptr<tx_subscribe_info> value = std::make_shared<tx_subscribe_info>();
    value->rx_event_list[event]              = std::make_shared<rx_init_event_info_s>();
    value->state                             = e_subscriber_state::SUBSCRIBED;

    // Check if map is empty
    EXPECT_TRUE(m_someip_map_handler.m_tx_subscribe_someip_map.empty());
    m_someip_map_handler.m_tx_subscribe_someip_map[key] = value;

    // Check if event is in map
    EXPECT_NE(m_someip_map_handler.m_tx_subscribe_someip_map[key]->rx_event_list.find(event),
              m_someip_map_handler.m_tx_subscribe_someip_map[key]->rx_event_list.end());
    EXPECT_EQ(e_subscriber_state::SUBSCRIBED, m_someip_map_handler.m_tx_subscribe_someip_map[key]->state);

    EXPECT_NO_THROW(
        m_someip_map_handler.set_tx_subscribers_status(service, instance, major, e_subscriber_state::PENDING));

    // Check if state is changed to pending
    EXPECT_EQ(e_subscriber_state::PENDING, m_someip_map_handler.m_tx_subscribe_someip_map[key]->state);
    // Check if initial event instance is not deleted
    EXPECT_NE(m_someip_map_handler.m_tx_subscribe_someip_map[key]->rx_event_list[event], nullptr);
}

///
/// @brief Tests that someip_map_handler::set_tx_subscribers_status will not modify
/// state when service id and/or instance are unknown
///
/// Expected:
/// - No exception will be thrown by set_tx_subscribers_status
/// - State is not modified to e_subscriber_state::PENDING when service and instance ids are unknown
/// - Initial event (rx_init_event_info_s) is not deleted  when service and instance ids are unknown
///
TEST_F(SomeIpMapHandlerTest, SetTxSubscribersStatusUnknownIds)
{
    // Test Parameters
    const service_id_t service{0x63};
    const instance_id_t instance{0x13};
    const service_id_t unknown_service{0x64};
    const instance_id_t unknown_instance{0x14};
    const eventgroup_id_t eventgroup{0x0001};
    const major_version_t major{0x01};
    const event_id_t event{0x01};

    tx_subscribe_map_key_s key;
    key.service    = service;
    key.instance   = instance;
    key.major      = major;
    key.eventgroup = eventgroup;

    std::shared_ptr<tx_subscribe_info> value = std::make_shared<tx_subscribe_info>();
    value->rx_event_list[event]              = std::make_shared<rx_init_event_info_s>();
    value->state                             = e_subscriber_state::SUBSCRIBED;

    // Check if map is empty
    EXPECT_TRUE(m_someip_map_handler.m_tx_subscribe_someip_map.empty());
    m_someip_map_handler.m_tx_subscribe_someip_map[key] = value;

    // Check if event is in map
    EXPECT_NE(m_someip_map_handler.m_tx_subscribe_someip_map[key]->rx_event_list.find(event),
              m_someip_map_handler.m_tx_subscribe_someip_map[key]->rx_event_list.end());
    EXPECT_EQ(e_subscriber_state::SUBSCRIBED, m_someip_map_handler.m_tx_subscribe_someip_map[key]->state);

    {
        // Test when service id is unknown
        EXPECT_NO_THROW(m_someip_map_handler.set_tx_subscribers_status(unknown_service,
                                                                       instance,
                                                                       major,
                                                                       e_subscriber_state::PENDING));
        // State should not be changed
        EXPECT_EQ(e_subscriber_state::SUBSCRIBED, m_someip_map_handler.m_tx_subscribe_someip_map[key]->state);
        // Initial event should not be deleted
        EXPECT_NE(m_someip_map_handler.m_tx_subscribe_someip_map[key]->rx_event_list[event], nullptr);
    }
    {
        // Test when instance id is unknown
        EXPECT_NO_THROW(m_someip_map_handler.set_tx_subscribers_status(service,
                                                                       unknown_instance,
                                                                       major,
                                                                       e_subscriber_state::PENDING));
        // State should not be changed
        EXPECT_EQ(e_subscriber_state::SUBSCRIBED, m_someip_map_handler.m_tx_subscribe_someip_map[key]->state);
        // Initial event should not be deleted
        EXPECT_NE(m_someip_map_handler.m_tx_subscribe_someip_map[key]->rx_event_list[event], nullptr);
    }
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
