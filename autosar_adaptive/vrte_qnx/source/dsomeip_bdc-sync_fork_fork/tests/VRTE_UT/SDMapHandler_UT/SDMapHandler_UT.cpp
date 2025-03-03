#include "gtest/gtest.h"

#define private public
#include "sd_map_handler.h"
#undef private


namespace ara
{
namespace com
{
namespace someip
{
timer_thread_pool m_tmr_thr_pool;

namespace testing
{
class SDMapHandlerTest : public ::testing::Test
{
public:
protected:
    sd_map_handler& m_map_handler = sd_map_handler::get();

    virtual void SetUp() override
    {
    }

    virtual void TearDown() override
    {
    }
};

/// @brief Tests that gets rx_find_map values when map is empty
///
/// Expected:
/// - get_rx_find_map should not throw an exception
/// - rx_find_map size is 0
///
TEST_F(SDMapHandlerTest, GetRxFindMapEmpty)
{
    // Test Parameters
    rx_find_map_t rx_find_map;
    int expected_map_size{0};

    // Perform Test
    EXPECT_NO_THROW(rx_find_map = m_map_handler.get_rx_find_map());

    EXPECT_EQ(expected_map_size, rx_find_map.size());

    // Clean-up
    m_map_handler.m_rx_find_map.clear();
}

/// @brief Tests that gets rx_find_map values when map is not empty
///
/// Expected:
/// - get_rx_find_map should not throw an exception
/// - rx_find_map size is 1
/// - rx_find_map value is not nullptr
///
TEST_F(SDMapHandlerTest, GetRxFindMapNotEmpty)
{
    // Test Parameters
    rx_find_map_t rx_find_map;
    int expected_map_size{1};
    service_id_t service_id{0x63};
    instance_id_t instance_id{0x13};
    major_version_t major_version{0x01};
    minor_version_t minor_version{0x00};
    find_service_keys_s key_s{service_id, instance_id, major_version, minor_version};

    std::shared_ptr<rx_find_service> rx_find_service_ptr = std::make_shared<rx_find_service>(service_id,
                                                                                             instance_id,
                                                                                             major_version,
                                                                                             minor_version);
    m_map_handler.m_rx_find_map.emplace(key_s, rx_find_service_ptr);

    // Perform Test
    EXPECT_NO_THROW(rx_find_map = m_map_handler.get_rx_find_map());

    EXPECT_EQ(expected_map_size, rx_find_map.size());
    EXPECT_NE(nullptr, rx_find_map.find(key_s)->second);

    // Clean-up
    m_map_handler.m_rx_find_map.clear();
}

class SDMapHandlerMapOperationTest : public ::testing::Test
{
public:
protected:
    virtual void SetUp() override
    {
        service_id = 0x0062;
        instance_id = 0x0011;
        major_ver = 0x01;
    }

    virtual void TearDown() override
    {
    }
    sd_map_handler& m_map_handler = sd_map_handler::get();
    service_id_t service_id;
    instance_id_t instance_id;
    major_version_t major_ver;
};

///
/// @brief Tests the behavior of operator== from offer_service_keys_s
/// when comparing different struct values
///
/// Expected:
/// - return TRUE when offer_service_keys_s are equal
/// - return FALSE when offer_service_keys_s are not equal
///
TEST_F(SDMapHandlerMapOperationTest, OfferServiceKeysSEqualOperator)
{
    offer_service_keys_s temp_offer_service_keys1;
    offer_service_keys_s temp_offer_service_keys2;

    temp_offer_service_keys1.service_id = service_id;
    temp_offer_service_keys1.instance_id = instance_id;
    temp_offer_service_keys1.major_ver = major_ver;

    temp_offer_service_keys2.service_id = service_id;
    temp_offer_service_keys2.instance_id = instance_id;
    temp_offer_service_keys2.major_ver = major_ver;

    // Test operator when first param is equal to second param
    EXPECT_TRUE(temp_offer_service_keys1 == temp_offer_service_keys2);

    // Test operator when left operand is not equal to right operand
    // Set value2 > value1
    temp_offer_service_keys2.service_id = 0x0063;

    // Test operator when left operand (value1) is less than right operand (value2)
    EXPECT_FALSE(temp_offer_service_keys1 == temp_offer_service_keys2);

    // Test operator when left operand (value2) is greater than right operand (value1)
    EXPECT_FALSE(temp_offer_service_keys2 == temp_offer_service_keys1);
}

///
/// @brief Tests the behavior of operator< from offer_service_keys_s
/// when comparing different struct values
///
/// Expected:
/// - return TRUE when temp_offer_service_keys1 < temp_offer_service_keys2
/// - return FALSE when temp_offer_service_keys1 >= temp_offer_service_keys2
///
TEST_F(SDMapHandlerMapOperationTest, OfferServiceKeysSLessThanOperator)
{
    offer_service_keys_s temp_offer_service_keys1;
    offer_service_keys_s temp_offer_service_keys2;

    temp_offer_service_keys1.service_id = service_id;
    temp_offer_service_keys1.instance_id = instance_id;
    temp_offer_service_keys1.major_ver = major_ver;

    temp_offer_service_keys2.service_id = service_id;
    temp_offer_service_keys2.instance_id = instance_id;
    temp_offer_service_keys2.major_ver = major_ver;

    // Test operator when first param is equal to second param
    EXPECT_FALSE(temp_offer_service_keys1 < temp_offer_service_keys2);

    // Test operator when left operand is not equal to right operand
    // Set value2 > value1
    temp_offer_service_keys2.service_id = 0x0063;

    // Test operator when left operand (value1) is less than right operand (value2)
    EXPECT_TRUE(temp_offer_service_keys1 < temp_offer_service_keys2);

    // Test operator when left operand (value2) is greater than right operand (value1)
    EXPECT_FALSE(temp_offer_service_keys2 < temp_offer_service_keys1);
}

///
/// @brief Tests the behavior of operator== from find_service_keys_s
/// when comparing different struct values
///
/// Expected:
/// - return TRUE when find_service_keys_s are equal
/// - return FALSE when find_service_keys_s are not equal
///
TEST_F(SDMapHandlerMapOperationTest, FindServiceKeysSEqualOperator)
{
    find_service_keys_s temp_find_service_keys1;
    find_service_keys_s temp_find_service_keys2;
    minor_version_t minor_ver{0x00000001};

    temp_find_service_keys1.service_id = service_id;
    temp_find_service_keys1.instance_id = instance_id;
    temp_find_service_keys1.major_ver = major_ver;
    temp_find_service_keys1.minor_ver = minor_ver;

    temp_find_service_keys2.service_id = service_id;
    temp_find_service_keys2.instance_id = instance_id;
    temp_find_service_keys2.major_ver = major_ver;
    temp_find_service_keys2.minor_ver = minor_ver;

    // Test operator when first param is equal to second param
    EXPECT_TRUE(temp_find_service_keys1 == temp_find_service_keys2);

    // Test operator when left operand is not equal to right operand
    // Set value2 > value1
    temp_find_service_keys2.service_id = 0x0063;

    // Test operator when left operand (value1) is less than right operand (value2)
    EXPECT_FALSE(temp_find_service_keys1 == temp_find_service_keys2);
    
    // Test operator when left operand (value2) is greater than right operand (value1)
    EXPECT_FALSE(temp_find_service_keys2 == temp_find_service_keys1);
}

///
/// @brief Tests the behavior of operator< from find_service_keys_s
/// when comparing different struct values
///
/// Expected:
/// - return TRUE when temp_find_service_keys1 < temp_find_service_keys2
/// - return FALSE when temp_find_service_keys1 >= temp_find_service_keys2
///
TEST_F(SDMapHandlerMapOperationTest, FindServiceKeysSLessThanOperator)
{
    find_service_keys_s temp_find_service_keys1;
    find_service_keys_s temp_find_service_keys2;
    minor_version_t minor_ver{0x00000001};

    temp_find_service_keys1.service_id = service_id;
    temp_find_service_keys1.instance_id = instance_id;
    temp_find_service_keys1.major_ver = major_ver;
    temp_find_service_keys1.minor_ver = minor_ver;

    temp_find_service_keys2.service_id = service_id;
    temp_find_service_keys2.instance_id = instance_id;
    temp_find_service_keys2.major_ver = major_ver;
    temp_find_service_keys2.minor_ver = minor_ver;

    // Test operator when when left and right operands are equal
    EXPECT_FALSE(temp_find_service_keys1 < temp_find_service_keys2);

    // Test operator when left operand is not equal to right operand
    // Set value2 > value1
    temp_find_service_keys2.service_id = 0x0063;

    // Test operator when left operand (value1) is less than right operand (value2)
    EXPECT_TRUE(temp_find_service_keys1 < temp_find_service_keys2);

    // Test operator when left operand (value2) is greater than right operand (value1)
    EXPECT_FALSE(temp_find_service_keys2 < temp_find_service_keys1);
}

///
/// @brief Tests the behavior of operator== from eventgroup_entry_key_s
/// when comparing different struct values
///
/// Expected:
/// - return TRUE when eventgroup_entry_key_s are equal
/// - return FALSE when eventgroup_entry_key_s are not equal
///
TEST_F(SDMapHandlerMapOperationTest, EventgroupEntryKeySEqualOperator)
{
    eventgroup_entry_key_s temp_eventgroup_keys1;
    eventgroup_entry_key_s temp_eventgroup_keys2;
    eventgroup_id_t eventgroup_id{0x0001};

    temp_eventgroup_keys1.service_id = service_id;
    temp_eventgroup_keys1.instance_id = instance_id;
    temp_eventgroup_keys1.major_ver = major_ver;
    temp_eventgroup_keys1.eventgroup_id = eventgroup_id;

    temp_eventgroup_keys2.service_id = service_id;
    temp_eventgroup_keys2.instance_id = instance_id;
    temp_eventgroup_keys2.major_ver = major_ver;
    temp_eventgroup_keys2.eventgroup_id = eventgroup_id;

    // Test operator when first param is equal to second param
    EXPECT_TRUE(temp_eventgroup_keys1 == temp_eventgroup_keys2);

    // Test operator when left operand is not equal to right operand
    // Set value2 > value1
    temp_eventgroup_keys2.service_id = 0x0063;

    // Test operator when left operand (value1) is less than right operand (value2)
    EXPECT_FALSE(temp_eventgroup_keys1 == temp_eventgroup_keys2);
    
    // Test operator when left operand (value2) is greater than right operand (value1)
    EXPECT_FALSE(temp_eventgroup_keys2 == temp_eventgroup_keys1);
}

///
/// @brief Tests the behavior of operator< from eventgroup_entry_key_s
/// when comparing different struct values
///
/// Expected:
/// - return TRUE when temp_eventgroup_keys1 < temp_eventgroup_keys2
/// - return FALSE when temp_eventgroup_keys1 >= temp_eventgroup_keys2
///
TEST_F(SDMapHandlerMapOperationTest, EventgroupEntryKeysSLessThanOperator)
{
    eventgroup_entry_key_s temp_eventgroup_keys1;
    eventgroup_entry_key_s temp_eventgroup_keys2;
    eventgroup_id_t eventgroup_id{0x0001};

    temp_eventgroup_keys1.service_id = service_id;
    temp_eventgroup_keys1.instance_id = instance_id;
    temp_eventgroup_keys1.major_ver = major_ver;
    temp_eventgroup_keys1.eventgroup_id = eventgroup_id;

    temp_eventgroup_keys2.service_id = service_id;
    temp_eventgroup_keys2.instance_id = instance_id;
    temp_eventgroup_keys2.major_ver = major_ver;
    temp_eventgroup_keys2.eventgroup_id = eventgroup_id;

    // Test operator when when left and right operands are equal
    EXPECT_FALSE(temp_eventgroup_keys1 < temp_eventgroup_keys2);

    // Test operator when left operand is not equal to right operand
    // Set value2 > value1
    temp_eventgroup_keys2.service_id = 0x0063;

    // Test operator when left operand (value1) is less than right operand (value2)
    EXPECT_TRUE(temp_eventgroup_keys1 < temp_eventgroup_keys2);

    // Test operator when left operand (value2) is greater than right operand (value1)
    EXPECT_FALSE(temp_eventgroup_keys2 < temp_eventgroup_keys1);
}

///
/// @brief Tests the behavior of operator== from eventgroup_entry_counter_key_s
/// when comparing different struct values
///
/// :tags: test_interface, test_equi_class
///
/// Expected:
/// - return TRUE when eventgroup_entry_counter_key_s are equal
/// - return FALSE when eventgroup_entry_counter_key_s are not equal
///
TEST_F(SDMapHandlerMapOperationTest, EventgroupEntryCounterKeySEqualOperator)
{
    eventgroup_entry_counter_key_s eventgroup_entry_counter_keys1;
    eventgroup_entry_counter_key_s eventgroup_entry_counter_keys2;
    eventgroup_id_t eventgroup_id{0x0001};
    ip_endpoint_t src("192.168.1.10", 5000);

    eventgroup_entry_counter_keys1.service_id = service_id;
    eventgroup_entry_counter_keys1.instance_id = instance_id;
    eventgroup_entry_counter_keys1.major_ver = major_ver;
    eventgroup_entry_counter_keys1.eventgroup_id = eventgroup_id;
    eventgroup_entry_counter_keys1.src_endpoint = src;

    eventgroup_entry_counter_keys2.service_id = service_id;
    eventgroup_entry_counter_keys2.instance_id = instance_id;
    eventgroup_entry_counter_keys2.major_ver = major_ver;
    eventgroup_entry_counter_keys2.eventgroup_id = eventgroup_id;
    eventgroup_entry_counter_keys2.src_endpoint = src;

    // Test operator when the values are equal
    EXPECT_TRUE(eventgroup_entry_counter_keys1 == eventgroup_entry_counter_keys2);

    // Test operator when the values are not equal
    eventgroup_entry_counter_keys2.service_id = 0x0063;
    EXPECT_FALSE(eventgroup_entry_counter_keys1 == eventgroup_entry_counter_keys2);
}

///
/// @brief Tests the behavior of operator< from eventgroup_entry_counter_key_s
/// when comparing different struct values
///
/// :tags: test_interface, test_equi_class
///
/// Expected:
/// - return TRUE when eventgroup_entry_counter_keys1 < eventgroup_entry_counter_keys2
/// - return FALSE when eventgroup_entry_counter_keys1 >= eventgroup_entry_counter_keys2
///
TEST_F(SDMapHandlerMapOperationTest, EventgroupEntryCounterKeySLessThanOperator)
{
    eventgroup_entry_counter_key_s eventgroup_entry_counter_keys1;
    eventgroup_entry_counter_key_s eventgroup_entry_counter_keys2;
    eventgroup_id_t eventgroup_id{0x0001};
    ip_endpoint_t src("192.168.1.10", 5000);

    eventgroup_entry_counter_keys1.service_id = service_id;
    eventgroup_entry_counter_keys1.instance_id = instance_id;
    eventgroup_entry_counter_keys1.major_ver = major_ver;
    eventgroup_entry_counter_keys1.eventgroup_id = eventgroup_id;
    eventgroup_entry_counter_keys1.src_endpoint = src;

    eventgroup_entry_counter_keys2.service_id = service_id;
    eventgroup_entry_counter_keys2.instance_id = instance_id;
    eventgroup_entry_counter_keys2.major_ver = major_ver;
    eventgroup_entry_counter_keys2.eventgroup_id = eventgroup_id;
    eventgroup_entry_counter_keys2.src_endpoint = src;

    // Test operator when when left and right operands are equal
    EXPECT_FALSE(eventgroup_entry_counter_keys1 < eventgroup_entry_counter_keys2);

    eventgroup_entry_counter_keys2.service_id = 0x0063;

    // Test operator when left operand is less than right operand
    EXPECT_TRUE(eventgroup_entry_counter_keys1 < eventgroup_entry_counter_keys2);

    // Test operator when left operand is greater than right operand
    EXPECT_FALSE(eventgroup_entry_counter_keys2 < eventgroup_entry_counter_keys1);
}

class SDMapHandlerMessageMapTest : public ::testing::Test
{
public:
protected:
    virtual void SetUp() override
    {
        ip_endpoint_t src("192.168.1.10", 5000);
        ip_endpoint_t dst("192.168.1.11", 6000);
        key_endpoint = {src, dst};
    }

    virtual void TearDown() override
    {
        m_map_handler.m_sd_message_map.clear();
    }
    sd_map_handler& m_map_handler = sd_map_handler::get();
    src_dst_endpoint_s key_endpoint;
};

///
/// @brief Tests clear_sd_message_map when m_sd_message_map is empty
///
/// Expected:
/// - no exception thrown when clear_sd_message_map is called
/// - m_sd_message_map is empty
///
TEST_F(SDMapHandlerMessageMapTest, ClearSdMessageMapEmptyMap)
{
    // Execute tests
    EXPECT_NO_THROW(m_map_handler.clear_sd_message_map());

    // Assertion
    EXPECT_TRUE(m_map_handler.m_sd_message_map.empty());
}

///
/// @brief Tests clear_sd_message_map when timer is not expired
///
/// Expected:
/// - no exception thrown when clear_sd_message_map is called
/// - m_sd_message_map is empty
///
TEST_F(SDMapHandlerMessageMapTest, ClearSdMessageMapNotExpiredTimer)
{
    // Initialize parameters
    std::shared_ptr<sd_msg_collection_s> sd_msg_collection = std::make_shared<sd_msg_collection_s>();
    auto timer_ptr = std::make_shared<timer_thread_impl>(thread_state::E_IN_USE);
    sd_msg_collection->timer_ptr = std::weak_ptr<timer_thread_impl>(timer_ptr);
    m_map_handler.add_sd_message(key_endpoint, sd_msg_collection);
    
    // Execute tests
    EXPECT_NO_THROW(m_map_handler.clear_sd_message_map());

    // Assertion
    EXPECT_TRUE(m_map_handler.m_sd_message_map.empty());
}

///
/// @brief Tests clear_sd_message_map when timer is expired
///
/// Expected:
/// - no exception thrown when clear_sd_message_map is called
/// - m_sd_message_map is empty
///
TEST_F(SDMapHandlerMessageMapTest, ClearSdMessageMapExpiredTimer)
{
    // Initialize parameters
    std::shared_ptr<sd_msg_collection_s> sd_msg_collection = std::make_shared<sd_msg_collection_s>();
    sd_msg_collection->timer_ptr = std::make_shared<timer_thread_impl>(thread_state::E_AVAILABLE);
    m_map_handler.add_sd_message(key_endpoint, sd_msg_collection);
    
    // Execute tests
    EXPECT_NO_THROW(m_map_handler.clear_sd_message_map());

    // Assertion
    EXPECT_TRUE(m_map_handler.m_sd_message_map.empty());
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara