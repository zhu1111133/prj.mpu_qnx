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

namespace testing
{
class SDMapHandlerTxTest : public ::testing::Test
{
public:
protected:
    virtual void SetUp() override
    {
        expected_tx_offer = std::make_shared<tx_offer_service>(app_name, service_id, instance_id, major_ver, minor_ver);
        expected_tx_find  = std::make_shared<tx_find_service>(service_id, instance_id, major_ver, minor_ver);
        expected_tx_subscribe = std::make_shared<tx_subscribe>(service_id, instance_id, major_ver, eventgroup_id);
        m_map_handler.m_tx_offer_map.clear();
        m_map_handler.m_tx_find_map.clear();
        m_map_handler.m_tx_subscribe_map.clear();
        m_map_handler.m_sd_message_map.clear();
    }

    virtual void TearDown() override
    {
        expected_tx_offer.reset();
        expected_tx_offer = nullptr;
        expected_tx_find.reset();
        expected_tx_find = nullptr;
        expected_tx_subscribe.reset();
        expected_tx_subscribe = nullptr;
    }
    sd_map_handler& m_map_handler    = sd_map_handler::get();
    const ip_endpoint_t dst_endpoint = std::make_pair<ara::core::String, port_t>("192.168.1.10", 0x1010);
    std::shared_ptr<tx_offer_service> expected_tx_offer;
    std::shared_ptr<tx_find_service> expected_tx_find;
    std::shared_ptr<tx_subscribe> expected_tx_subscribe;
    const ara::core::String app_name{"SDMapHandlerTestApp"};
    const service_id_t service_id{0x0062};
    const instance_id_t instance_id{0x0011};
    const major_version_t major_ver{0x01};
    const minor_version_t minor_ver{0x00000002};
    const eventgroup_id_t eventgroup_id{0x0015};
};

/// @brief Tests that the tx_offer_service will not be added to
/// offer service map when it is null
///
/// Expected:
/// - No exception thrown when add_tx_offer_service() is invoked
/// - Offer Map is empty
///
TEST_F(SDMapHandlerTxTest, AddTxOfferServiceAddNull)
{
    // Intialize variable
    expected_tx_offer.reset();
    expected_tx_offer = nullptr;

    // Execute Test and Assertions
    EXPECT_NO_THROW(
        m_map_handler.add_tx_offer_service(service_id, instance_id, major_ver, minor_ver, expected_tx_offer));
    EXPECT_TRUE(m_map_handler.get_tx_offer_map().empty());
}

/// @brief Tests that add_tx_offer_service will add tx_offer_service
/// to offer service map when there is no duplicate
///
/// Expected:
/// - expected_tx_offer is equal to actual_tx_offer
/// - Properties of expected_tx_offer is equal to actual_tx_offer and actual_minor_ver
///
TEST_F(SDMapHandlerTxTest, AddTxOfferServiceAddNotExisting)
{
    // Initialize variable
    std::shared_ptr<tx_offer_service> actual_tx_offer = nullptr;
    minor_version_t actual_minor_ver;

    // Execute Test
    m_map_handler.add_tx_offer_service(service_id, instance_id, major_ver, minor_ver, expected_tx_offer);
    actual_tx_offer  = m_map_handler.get_tx_offer_service(service_id, instance_id, major_ver);
    actual_minor_ver = m_map_handler.get_tx_offer_minor(service_id, instance_id, major_ver);

    // Assertions
    EXPECT_EQ(expected_tx_offer, actual_tx_offer);
    EXPECT_EQ(expected_tx_offer->get_service_id(), actual_tx_offer->get_service_id());
    EXPECT_EQ(expected_tx_offer->get_instance_id(), actual_tx_offer->get_instance_id());
    EXPECT_EQ(expected_tx_offer->get_major_ver(), actual_tx_offer->get_major_ver());
    EXPECT_EQ(expected_tx_offer->get_minor_ver(), actual_minor_ver);
}

/// @brief Tests that add_tx_offer_service will not add
/// tx_offer_service to offer service map when it has duplicate
///
/// Expected:
/// - Offer map is not empty after adding a tx offer service instance
/// - The number of element in the map remains 1
///
TEST_F(SDMapHandlerTxTest, AddTxOfferServiceAddExisting)
{
    // Initialize variable
    const int expected_size{1};

    // Execute Test
    m_map_handler.add_tx_offer_service(service_id, instance_id, major_ver, minor_ver, expected_tx_offer);
    m_map_handler.add_tx_offer_service(service_id, instance_id, major_ver, minor_ver, expected_tx_offer);

    // Assertions
    EXPECT_FALSE(m_map_handler.get_tx_offer_map().empty());
    EXPECT_EQ(m_map_handler.get_tx_offer_map().size(), expected_size);
}

/// @brief Tests that the get_tx_offer_service() will execute
/// properly when tx_offer_service is not existing in the map
///
/// Expected:
/// - Offer map is not empty
/// - actual_tx_offer is equal to nullptr
/// - actual_minor_ver is equal to 0
///
TEST_F(SDMapHandlerTxTest, AddTxOfferServiceGetNotExisting)
{
    // Initialize variable
    major_version_t major_ver_2{0x04};
    std::shared_ptr<tx_offer_service> actual_tx_offer = nullptr;
    minor_version_t actual_minor_ver;

    // Execute Test
    m_map_handler.add_tx_offer_service(service_id, instance_id, major_ver, minor_ver, expected_tx_offer);
    actual_tx_offer  = m_map_handler.get_tx_offer_service(service_id, instance_id, major_ver_2);
    actual_minor_ver = m_map_handler.get_tx_offer_minor(service_id, instance_id, major_ver_2);

    // Assertions
    EXPECT_FALSE(m_map_handler.get_tx_offer_map().empty());
    EXPECT_EQ(actual_tx_offer, nullptr);
    EXPECT_EQ(actual_minor_ver, 0);
}

/// @brief Tests that del_tx_offer_service will delete
/// existing tx_offer_service in the map
///
/// Expected:
/// - offer_service_keys_s is found in the map
/// - Delete existing tx_offer_service from the map
/// - Reduce number of elements in the map
///
TEST_F(SDMapHandlerTxTest, DelTxOfferServiceDelExisting)
{
    // Execute Test
    m_map_handler.add_tx_offer_service(service_id, instance_id, major_ver, minor_ver, expected_tx_offer);
    m_map_handler.del_tx_offer_service(service_id, instance_id, major_ver);

    // Assertions
    EXPECT_TRUE(m_map_handler.get_tx_offer_map().empty());
    EXPECT_EQ(m_map_handler.get_tx_offer_service(service_id, instance_id, major_ver), nullptr);
    EXPECT_EQ(m_map_handler.get_tx_offer_minor(service_id, instance_id, major_ver), 0);
}

/// @brief Tests that del_tx_offer_service will execute
/// properly when tx_offer_service is not existing in the map
///
/// Expected:
/// - Number of elements in the map is retained(1)
///
TEST_F(SDMapHandlerTxTest, DelTxOfferServiceDelNotExisting)
{
    // Initialize variable
    const int expected_size{1};
    major_version_t major_ver_2{0x04};

    // Execute Test
    m_map_handler.add_tx_offer_service(service_id, instance_id, major_ver, minor_ver, expected_tx_offer);
    m_map_handler.del_tx_offer_service(service_id, instance_id, major_ver_2);

    // Assertion
    EXPECT_EQ(m_map_handler.get_tx_offer_map().size(), expected_size);
}

/// @brief Tests that clear_tx_offer_map erase all
/// elements in the map
///
/// Expected:
/// - Number of elements in the map becomes zero
///
TEST_F(SDMapHandlerTxTest, ClearTxOfferMap)
{
    // Initialize Tx Offer Map
    m_map_handler.add_tx_offer_service(service_id, instance_id, major_ver, minor_ver, expected_tx_offer);

    ASSERT_FALSE(m_map_handler.get_tx_offer_map().empty());

    // Execute Test
    m_map_handler.clear_tx_offer_map();

    // Assertion
    EXPECT_TRUE(m_map_handler.get_tx_offer_map().empty());
}

/// @brief Tests that add_tx_find_service will not
/// add tx_find_service to offer find map when it is null
///
/// Expected:
/// - No exception thrown when add_tx_find_service() is invoked
/// - Find Map is empty
///
TEST_F(SDMapHandlerTxTest, AddTxFindServiceAddNull)
{
    // Intialize variable
    expected_tx_find.reset();
    expected_tx_find = nullptr;

    // Execute Test and Assertions
    EXPECT_NO_THROW(m_map_handler.add_tx_find_service(service_id, instance_id, major_ver, minor_ver, expected_tx_find));
    EXPECT_TRUE(m_map_handler.get_tx_find_map().empty());
}

/// @brief Tests that add_tx_find_service will add tx_find_service
/// to offer find map when there is no duplicate
///
/// Expected:
/// - expected_tx_find is equal to actual_tx_find
/// - Properties of expected_tx_find is equal to actual_tx_find
///
TEST_F(SDMapHandlerTxTest, AddTxFindServiceAddNotExisting)
{
    // Intialize variable
    std::shared_ptr<tx_find_service> actual_tx_find = nullptr;

    // Execute Test
    m_map_handler.add_tx_find_service(service_id, instance_id, major_ver, minor_ver, expected_tx_find);
    actual_tx_find = m_map_handler.get_tx_find_service(service_id, instance_id, major_ver, minor_ver);

    // Assertions
    EXPECT_EQ(expected_tx_find, actual_tx_find);
    EXPECT_EQ(expected_tx_find->get_service_id(), actual_tx_find->get_service_id());
    EXPECT_EQ(expected_tx_find->get_instance_id(), actual_tx_find->get_instance_id());
    EXPECT_EQ(expected_tx_find->get_major_ver(), actual_tx_find->get_major_ver());
    EXPECT_EQ(expected_tx_find->get_minor_ver(), actual_tx_find->get_minor_ver());
}

/// @brief Tests that add_tx_find_service will not add
/// tx_find service to offer find map when it has duplicate
///
/// Expected:
/// - Find map is not empty after adding a tx find service instance
/// - The number of element in the map remains 1
///
TEST_F(SDMapHandlerTxTest, AddTxFindServiceAddExisting)
{
    // Intialize variable
    const int expected_size{1};

    // Execute Test
    m_map_handler.add_tx_find_service(service_id, instance_id, major_ver, minor_ver, expected_tx_find);
    m_map_handler.add_tx_find_service(service_id, instance_id, major_ver, minor_ver, expected_tx_find);

    // Assertions
    EXPECT_FALSE(m_map_handler.get_tx_find_map().empty());
    EXPECT_EQ(m_map_handler.get_tx_find_map().size(), expected_size);
}

/// @brief Tests that the get_tx_find_service will execute
/// properly when tx_find_service is not existing in the map
///
/// Expected:
/// - Find map is not empty
/// - ret_tx_find is equal to nullptr
///
TEST_F(SDMapHandlerTxTest, AddTxFindServiceGetNotExisting)
{
    // Intialize variable
    major_version_t major_ver_2{0x04};
    std::shared_ptr<tx_find_service> actual_tx_find = nullptr;

    // Execute Test
    m_map_handler.add_tx_find_service(service_id, instance_id, major_ver, minor_ver, expected_tx_find);
    actual_tx_find = m_map_handler.get_tx_find_service(service_id, instance_id, major_ver_2, minor_ver);

    // Assertions
    EXPECT_FALSE(m_map_handler.get_tx_find_map().empty());
    EXPECT_EQ(actual_tx_find, nullptr);
}

///
/// @brief Tests that the get_tx_find_service_any will execute
/// properly when tx_find_service is existing in the map
///
/// Expected:
/// - Find map is not empty
/// - ret_tx_find is not empty
///
TEST_F(SDMapHandlerTxTest, GetTxfindServiceAnyExisting)
{
    // Intialize variable
    ara::core::Vector<std::shared_ptr<tx_find_service>> actual_tx_find;

    // Execute Test
    m_map_handler.add_tx_find_service(service_id, instance_id, major_ver, minor_ver, expected_tx_find);
    actual_tx_find = m_map_handler.get_tx_find_service_any(service_id, instance_id, major_ver, minor_ver);

    // Assertions
    EXPECT_FALSE(m_map_handler.get_tx_find_map().empty());
    EXPECT_FALSE(actual_tx_find.empty());
}

///
/// @brief Tests that the get_tx_find_service_any will execute
/// properly when tx_find_service with any instatnce in the map
///
/// Expected:
/// - Find map is not empty
/// - ret_tx_find is not empty
///
TEST_F(SDMapHandlerTxTest, GetTxfindServiceAnyExistingAnyInstance)
{
    // Intialize variable
    ara::core::Vector<std::shared_ptr<tx_find_service>> actual_tx_find;

    // Execute Test
    m_map_handler.add_tx_find_service(service_id, ANY_INSTANCE, major_ver, minor_ver, expected_tx_find);
    actual_tx_find = m_map_handler.get_tx_find_service_any(service_id, instance_id, major_ver, minor_ver);

    // Assertions
    EXPECT_FALSE(m_map_handler.get_tx_find_map().empty());
    EXPECT_FALSE(actual_tx_find.empty());
}

///
/// @brief Tests that the get_tx_find_service_any will execute
/// properly when tx_find_service with any minor in the map
///
/// Expected:
/// - Find map is not empty
/// - ret_tx_find is not empty
///
TEST_F(SDMapHandlerTxTest, GetTxfindServiceAnyExistingAnyMinor)
{
    // Intialize variable
    ara::core::Vector<std::shared_ptr<tx_find_service>> actual_tx_find;

    // Execute Test
    m_map_handler.add_tx_find_service(service_id, instance_id, major_ver, ANY_MINOR, expected_tx_find);
    actual_tx_find = m_map_handler.get_tx_find_service_any(service_id, instance_id, major_ver, minor_ver);

    // Assertions
    EXPECT_FALSE(m_map_handler.get_tx_find_map().empty());
    EXPECT_FALSE(actual_tx_find.empty());
}

///
/// @brief Tests that the get_tx_find_service_any will execute
/// properly when tx_find_service with any instatnce and any minor in the map
///
/// Expected:
/// - Find map is not empty
/// - ret_tx_find is not empty
///
TEST_F(SDMapHandlerTxTest, GetTxfindServiceAnyExistingAnyInstaceAndAnyMinor)
{
    // Intialize variable
    ara::core::Vector<std::shared_ptr<tx_find_service>> actual_tx_find;

    // Execute Test
    m_map_handler.add_tx_find_service(service_id, ANY_INSTANCE, major_ver, ANY_MINOR, expected_tx_find);
    actual_tx_find = m_map_handler.get_tx_find_service_any(service_id, instance_id, major_ver, minor_ver);

    // Assertions
    EXPECT_FALSE(m_map_handler.get_tx_find_map().empty());
    EXPECT_FALSE(actual_tx_find.empty());
}

/// @brief Tests that del_tx_find_service will delete
/// existing tx_find_service in the map
///
/// Expected:
/// - find_service_keys_s is found in the map
/// - Delete existing tx_find_service from the map
/// - Reduce number of elements in the map
///
TEST_F(SDMapHandlerTxTest, DelTxFindServiceDelExisting)
{
    // Execute Test
    m_map_handler.add_tx_find_service(service_id, instance_id, major_ver, minor_ver, expected_tx_find);
    m_map_handler.del_tx_find_service(service_id, instance_id, major_ver, minor_ver);

    // Assertions
    EXPECT_TRUE(m_map_handler.get_tx_find_map().empty());
    EXPECT_EQ(m_map_handler.get_tx_find_service(service_id, instance_id, major_ver, minor_ver), nullptr);
}

/// @brief Tests that del_tx_find_service will execute
/// properly when tx_find_service is not existing in the map
///
/// Expected:
/// - Number of elements in the map is retained(1)
///
TEST_F(SDMapHandlerTxTest, DelTxFindServiceDelNotExisting)
{
    // Intialize variable
    const int expected_size{1};
    major_version_t major_ver_2{0x04};

    // Execute Test
    m_map_handler.add_tx_find_service(service_id, instance_id, major_ver, minor_ver, expected_tx_find);
    m_map_handler.del_tx_find_service(service_id, instance_id, major_ver_2, minor_ver);

    // Assertion
    EXPECT_EQ(m_map_handler.get_tx_find_map().size(), expected_size);
}

/// @brief Tests that clear_tx_find_map erase all
/// elements in the map
///
/// Expected:
/// - Number of elements in the map becomes zero
///
TEST_F(SDMapHandlerTxTest, ClearTxFindMap)
{
    // Initialize Tx Find Map
    m_map_handler.add_tx_find_service(service_id, instance_id, major_ver, minor_ver, expected_tx_find);

    ASSERT_FALSE(m_map_handler.get_tx_find_map().empty());

    // Execute Test
    m_map_handler.clear_tx_find_map();

    // Assertion
    EXPECT_TRUE(m_map_handler.get_tx_find_map().empty());
}

/// @brief Tests that the tx_subscribe will not be added to
/// subscribe map when it is null
///
/// Expected:
/// - No exception thrown when add_tx_subscribe() is invoked
/// - is_added is false
///
TEST_F(SDMapHandlerTxTest, AddTxSubscribeAddNull)
{
    // Initialize variable
    expected_tx_subscribe.reset();
    expected_tx_subscribe = nullptr;
    bool is_added{true};

    // Execute Test and Assertions
    EXPECT_NO_THROW(is_added = m_map_handler.add_tx_subscribe(service_id,
                                                              instance_id,
                                                              major_ver,
                                                              eventgroup_id,
                                                              expected_tx_subscribe));
    EXPECT_FALSE(is_added);
}

/// @brief Tests that add_tx_subscribe will add tx_subscribe
/// to subscribe map when there is no duplicate
///
/// Expected:
/// - expected_tx_offer is equal to actual_tx_offer
/// - Properties of expected_tx_subscribe is equal to actual_tx_subscribe
///
TEST_F(SDMapHandlerTxTest, AddTxSubscribeAddNotExisting)
{
    // Initialize variable
    bool is_added{false};
    std::shared_ptr<tx_subscribe> actual_tx_subscribe = nullptr;

    // Execute Test
    is_added = m_map_handler.add_tx_subscribe(service_id, instance_id, major_ver, eventgroup_id, expected_tx_subscribe);
    actual_tx_subscribe = m_map_handler.get_tx_subscribe(service_id, instance_id, major_ver, eventgroup_id);

    // Assertion
    EXPECT_TRUE(is_added);
    EXPECT_EQ(actual_tx_subscribe, expected_tx_subscribe);
    EXPECT_EQ(actual_tx_subscribe->get_service_id(), expected_tx_subscribe->get_service_id());
    EXPECT_EQ(actual_tx_subscribe->get_instance_id(), expected_tx_subscribe->get_instance_id());
    EXPECT_EQ(actual_tx_subscribe->get_major_ver(), expected_tx_subscribe->get_major_ver());
    EXPECT_EQ(actual_tx_subscribe->get_eventgroup_id(), expected_tx_subscribe->get_eventgroup_id());
}

/// @brief Tests that add_tx_subscribe will not add
/// tx_subscribe to subscribe map when it has duplicate
///
/// Expected:
/// - Subscribe map is not empty after adding a tx_subscribe instance
/// - The number of element in the map remains 1
///
TEST_F(SDMapHandlerTxTest, AddTxSubscribeAddExisting)
{
    // Initialize variable
    bool is_added_1{false}, is_added_2{true};
    const int expected_size{1};

    // Execute Test
    is_added_1 = m_map_handler.add_tx_subscribe(service_id, instance_id, major_ver, eventgroup_id, expected_tx_subscribe);
    is_added_2 = m_map_handler.add_tx_subscribe(service_id, instance_id, major_ver, eventgroup_id, expected_tx_subscribe);

    // Assertions
    EXPECT_TRUE(is_added_1);
    EXPECT_FALSE(is_added_2);
    EXPECT_EQ(m_map_handler.get_tx_subscribe_map().size(), expected_size);
}

/// @brief Tests that the get_tx_subscribe() will execute
/// properly when tx_subscribe is not existing in the map
///
/// Expected:
/// - Subscribe map is not empty
/// - expected_tx_subscribe is equal to nullptr
///
TEST_F(SDMapHandlerTxTest, AddTxSubscribeGetNotExisting)
{
    // Intialize variable
    major_version_t major_ver_2{0x04};
    std::shared_ptr<tx_subscribe> actual_tx_subscribe = nullptr;

    // Execute Test
    m_map_handler.add_tx_subscribe(service_id, instance_id, major_ver, eventgroup_id, expected_tx_subscribe);
    actual_tx_subscribe = m_map_handler.get_tx_subscribe(service_id, instance_id, major_ver_2, eventgroup_id);

    // Assertions
    EXPECT_FALSE(m_map_handler.get_tx_subscribe_map().empty());
    EXPECT_EQ(actual_tx_subscribe, nullptr);
}

/// @brief Tests that del_tx_subscribe will delete
/// existing tx_subscribe in the map
///
/// Expected:
/// - eventgroup_entry_key_s is found in the map
/// - Delete existing tx_subscribe from the map
/// - Reduce number of elements in the map
///
TEST_F(SDMapHandlerTxTest, DelTxSubscribeDelExisting)
{
    // Execute Test
    m_map_handler.add_tx_subscribe(service_id, instance_id, major_ver, eventgroup_id, expected_tx_subscribe);
    m_map_handler.del_tx_subscribe(service_id, instance_id, major_ver, eventgroup_id);

    // Assertions
    EXPECT_TRUE(m_map_handler.get_tx_subscribe_map().empty());
    EXPECT_EQ(m_map_handler.get_tx_subscribe(service_id, instance_id, major_ver, eventgroup_id), nullptr);
}

/// @brief Tests that del_tx_subscribe will execute
/// properly when tx_subscribe is not existing in the map
///
/// Expected:
/// - Number of elements in the map is retained(1)
///
TEST_F(SDMapHandlerTxTest, DelTxSubscribeDelNotExisting)
{
    // Initialize variable
    const int expected_size{1};
    major_version_t major_ver_2{0x04};

    // Execute Test
    m_map_handler.add_tx_subscribe(service_id, instance_id, major_ver, eventgroup_id, expected_tx_subscribe);
    m_map_handler.del_tx_subscribe(service_id, instance_id, major_ver_2, eventgroup_id);

    // Asertion
    EXPECT_EQ(m_map_handler.get_tx_subscribe_map().size(), expected_size);
}

/// @brief Tests that clear_tx_subscribe_map
/// erase all elements in the map
///
/// Expected:
/// - Number of elements in the map becomes zero
///
TEST_F(SDMapHandlerTxTest, ClearTxSubscribeMap)
{
    // Initialize Tx Subscribe Map
    m_map_handler.add_tx_subscribe(service_id, instance_id, major_ver, eventgroup_id, expected_tx_subscribe);

    ASSERT_FALSE(m_map_handler.get_tx_subscribe_map().empty());

    // Execute Test
    m_map_handler.clear_tx_subscribe_map();

    // Assertion
    EXPECT_TRUE(m_map_handler.get_tx_subscribe_map().empty());
}

/// @brief Tests that get_tx_subscribe_list
/// executes properly when map is empty
///
/// Expected:
/// - tx_subscribe vector is empty
TEST_F(SDMapHandlerTxTest, GetTxSubscribeListGetEmptyMap)
{
    // Initialize variable
    ara::core::Vector<std::shared_ptr<tx_subscribe>> tx_subscribe_list;

    // Execute Test
    tx_subscribe_list = m_map_handler.get_tx_subscribe_list(service_id, instance_id, major_ver);

    // Assertion
    EXPECT_TRUE(tx_subscribe_list.empty());
}

/// @brief Tests that get_tx_subscribe_list executes
/// properly when map is not empty but service_id is not found
///
/// Expected:
/// - m_tx_subscribe_map is not empty
/// - tx_subscribe vector is empty
TEST_F(SDMapHandlerTxTest, GetTxSubscribeListServiceNotFound)
{
    // Initialize variable
    const service_id_t service_id_2{0x0072};
    ara::core::Vector<std::shared_ptr<tx_subscribe>> tx_subscribe_list;

    // Initialize map
    m_map_handler.add_tx_subscribe(service_id, instance_id, major_ver, eventgroup_id, expected_tx_subscribe);

    // Execute Test
    tx_subscribe_list = m_map_handler.get_tx_subscribe_list(service_id_2, instance_id, major_ver);

    // Assertion
    EXPECT_FALSE(m_map_handler.get_tx_subscribe_map().empty());
    EXPECT_TRUE(tx_subscribe_list.empty());
}

/// @brief Tests that get_tx_subscribe_list executes
/// properly when map is not empty but instance_id is not found
///
/// Expected:
/// - m_tx_subscribe_map is not empty
/// - tx_subscribe vector is empty
TEST_F(SDMapHandlerTxTest, GetTxSubscribeListInstanceNotFound)
{
    // Initialize variable
    const service_id_t instance_id_2{0x0012};
    ara::core::Vector<std::shared_ptr<tx_subscribe>> tx_subscribe_list;

    // Initialize map
    m_map_handler.add_tx_subscribe(service_id, instance_id, major_ver, eventgroup_id, expected_tx_subscribe);

    // Execute Test
    tx_subscribe_list = m_map_handler.get_tx_subscribe_list(service_id, instance_id_2, major_ver);

    // Assertion
    EXPECT_FALSE(m_map_handler.get_tx_subscribe_map().empty());
    EXPECT_TRUE(tx_subscribe_list.empty());
}

/// @brief Tests that get_tx_subscribe_list executes
/// properly when map is not empty but major_ver is not found
///
/// Expected:
/// - m_tx_subscribe_map is not empty
/// - tx_subscribe vector is empty
TEST_F(SDMapHandlerTxTest, GetTxSubscribeListMajorNotFound)
{
    // Initialize variable
    const service_id_t major_ver_2{0x04};
    ara::core::Vector<std::shared_ptr<tx_subscribe>> tx_subscribe_list;

    // Initialize map
    m_map_handler.add_tx_subscribe(service_id, instance_id, major_ver, eventgroup_id, expected_tx_subscribe);

    // Execute Test
    tx_subscribe_list = m_map_handler.get_tx_subscribe_list(service_id, instance_id, major_ver_2);

    // Assertion
    EXPECT_FALSE(m_map_handler.get_tx_subscribe_map().empty());
    EXPECT_TRUE(tx_subscribe_list.empty());
}

/// @brief Tests that get_tx_subscribe_list returns array of
/// tx_subscribe that match the service_id, instance_id, and major_ver
///
/// Expected:
/// - tx_subscribe vector is empty
/// - returned tx_subscribe's property matches service_id,
///   instance_id, and major_id
TEST_F(SDMapHandlerTxTest, GetTxSubscribeListGetExisting)
{
    // Initialize variable
    ara::core::Vector<std::shared_ptr<tx_subscribe>> tx_subscribe_list;

    // Initialize map
    m_map_handler.add_tx_subscribe(service_id, instance_id, major_ver, eventgroup_id, expected_tx_subscribe);

    // Execute Test
    tx_subscribe_list = m_map_handler.get_tx_subscribe_list(service_id, instance_id, major_ver);

    // Assertion
    for (auto& subscribe : tx_subscribe_list)
    {
        EXPECT_EQ(subscribe->get_service_id(), service_id);
        EXPECT_EQ(subscribe->get_instance_id(), instance_id);
        EXPECT_EQ(subscribe->get_major_ver(), major_ver);
    }
}

/// @brief Tests that get_tx_subscribe_list
/// executes properly when map is empty
///
/// Expected:
/// - tx_subscribe vector is empty
TEST_F(SDMapHandlerTxTest, GetTxSubscribeListAppGetEmptyMap)
{
    // Initialize variable
    ara::core::Vector<std::shared_ptr<tx_subscribe>> tx_subscribe_list;

    // Execute Test
    tx_subscribe_list = m_map_handler.get_tx_subscribe_list(app_name);

    // Assertion
    EXPECT_TRUE(tx_subscribe_list.empty());
}

/// @brief Tests that get_tx_subscribe_list executes
/// properly when map is not empty and endpoint list is empty
///
/// Expected:
/// - m_tx_subscribe_map is not empty
/// - tx_subscribe vector is empty
TEST_F(SDMapHandlerTxTest, GetTxSubscribeListAppEmptyEndpointList)
{
    // Intialize variable
    ara::core::Vector<std::shared_ptr<tx_subscribe>> tx_subscribe_list;

    m_map_handler.add_tx_subscribe(service_id, instance_id, major_ver, eventgroup_id, expected_tx_subscribe);

    // Execute Test
    tx_subscribe_list = m_map_handler.get_tx_subscribe_list(app_name);

    // Assertion
    EXPECT_FALSE(m_map_handler.get_tx_subscribe_map().empty());
    EXPECT_TRUE(tx_subscribe_list.empty());
}

/// @brief Tests that get_tx_subscribe_list executes
/// properly when map is not empty and client list is empty
///
/// Expected:
/// - m_tx_subscribe_map is not empty
/// - tx_subscribe vector is empty
TEST_F(SDMapHandlerTxTest, GetTxSubscribeListAppEmptyClientList)
{
    // Intialize variable
    std::shared_ptr<local_subscriber_s> local_subscriber = std::make_shared<local_subscriber_s>();
    source_endpoint_s src_endpoint;
    ara::core::Vector<std::shared_ptr<tx_subscribe>> tx_subscribe_list;

    // Initialize tx_subscribe
    src_endpoint.ip_addr  = "192.168.0.1";
    src_endpoint.tcp_port = 0x0015;
    src_endpoint.udp_port = 0x0016;
    expected_tx_subscribe->add_client_endpoint(src_endpoint, local_subscriber);

    // Initialize Map
    m_map_handler.add_tx_subscribe(service_id, instance_id, major_ver, eventgroup_id, expected_tx_subscribe);

    // Execute Test
    tx_subscribe_list = m_map_handler.get_tx_subscribe_list(app_name);

    // Assertion
    EXPECT_FALSE(m_map_handler.get_tx_subscribe_map().empty());
    EXPECT_TRUE(tx_subscribe_list.empty());
}

/// @brief Tests that get_tx_subscribe_list executes
/// properly when map is not empty and app_name has no match
///
/// Expected:
/// - m_tx_subscribe_map is not empty
/// - tx_subscribe vector is empty
TEST_F(SDMapHandlerTxTest, GetTxSubscribeListAppNotSameClt)
{
    // Intialize variable
    std::shared_ptr<local_subscriber_s> local_subscriber = std::make_shared<local_subscriber_s>();
    source_endpoint_s src_endpoint;
    ara::core::Vector<std::shared_ptr<tx_subscribe>> tx_subscribe_list;

    // Initialize tx_subscribe
    src_endpoint.ip_addr  = "192.168.0.1";
    src_endpoint.tcp_port = 0x0015;
    src_endpoint.udp_port = 0x0016;
    local_subscriber->client_name_list.insert(local_subscriber->client_name_list.end(), "TxSubscribeListNotMatch");
    expected_tx_subscribe->add_client_endpoint(src_endpoint, local_subscriber);

    // Initialize Map
    m_map_handler.add_tx_subscribe(service_id, instance_id, major_ver, eventgroup_id, expected_tx_subscribe);

    // Execute Test
    tx_subscribe_list = m_map_handler.get_tx_subscribe_list(app_name);

    // Assertion
    EXPECT_FALSE(m_map_handler.get_tx_subscribe_map().empty());
    EXPECT_TRUE(tx_subscribe_list.empty());
}

/// @brief Tests that get_tx_subscribe_list returns array of
/// tx_subscribe that match the service_id, instance_id, and major_ver
///
/// Expected:
/// - tx_subscribe vector is not empty
/// - returned tx_subscribe's property matches service_id,
///   instance_id, and major_id
TEST_F(SDMapHandlerTxTest, GetTxSubscribeListAppGetExisting)
{
    // Intialize variable
    std::shared_ptr<local_subscriber_s> local_subscriber = std::make_shared<local_subscriber_s>();
    source_endpoint_s src_endpoint;
    ara::core::Vector<std::shared_ptr<tx_subscribe>> tx_subscribe_list;

    // Initialize tx_subscribe
    src_endpoint.ip_addr  = "192.168.0.1";
    src_endpoint.tcp_port = 0x0015;
    src_endpoint.udp_port = 0x0016;
    local_subscriber->client_name_list.insert(local_subscriber->client_name_list.end(), app_name);
    expected_tx_subscribe->add_client_endpoint(src_endpoint, local_subscriber);

    // Initialize Map
    m_map_handler.add_tx_subscribe(service_id, instance_id, major_ver, eventgroup_id, expected_tx_subscribe);

    // Execute Test
    tx_subscribe_list = m_map_handler.get_tx_subscribe_list(app_name);

    // Assertion
    EXPECT_FALSE(tx_subscribe_list.empty());
    for (auto& subscribe : tx_subscribe_list)
    {
        EXPECT_EQ(subscribe->get_service_id(), service_id);
        EXPECT_EQ(subscribe->get_instance_id(), instance_id);
        EXPECT_EQ(subscribe->get_major_ver(), major_ver);
    }
}

/// @brief Tests that add_sd_message will not add sd_msg_collection
/// to sd_message_map when it is null
///
/// Expected:
/// - No exception thrown when add_sd_message() is invoked
/// - sd_message_map is empty
///
TEST_F(SDMapHandlerTxTest, AddSdMessageAddNull)
{
    // Initialize variable
    src_dst_endpoint_s key_endpoint;
    std::shared_ptr<sd_msg_collection_s> sd_msg_collection = nullptr;

    key_endpoint.src_endpoint = std::make_pair("192.168.0.1", 0x0016);
    key_endpoint.dst_endpoint = std::make_pair("192.168.0.0", 0x0015);

    // Execute Test
    m_map_handler.add_sd_message(key_endpoint, sd_msg_collection);

    // Assertion
    EXPECT_TRUE(m_map_handler.m_sd_message_map.empty());
}

/// @brief Tests that add_sd_message will add sd_msg_collection
/// to sd_message_map when there is no duplicate
///
/// Expected:
/// - sd_message_map is not empty
/// - Properties of actual_msg_collection is equal to expected variables
///
TEST_F(SDMapHandlerTxTest, AddSdMessageAddNotExisting)
{
    // Initialize variable
    src_dst_endpoint_s key_endpoint;
    source_endpoint_s src_endpoint;
    const port_t expected_tcp{0x0020}, expected_udp{0x0021};
    ara::core::String expected_ip_addr{"255.255.255.255"};
    std::shared_ptr<sd_msg_collection_s> actual_msg_collection;
    std::shared_ptr<sd_msg_collection_s> expected_msg_collection = std::make_shared<sd_msg_collection_s>();

    // Initialize src_dst_endpoint_s
    key_endpoint.src_endpoint = std::make_pair("192.168.0.1", 0x0016);
    key_endpoint.dst_endpoint = std::make_pair("192.168.0.0", 0x0015);

    // Initialize source_endpoint_s
    src_endpoint.ip_addr  = expected_ip_addr;
    src_endpoint.tcp_port = expected_tcp;
    src_endpoint.udp_port = expected_udp;

    expected_msg_collection->src_endpoint_map.emplace(0x01, src_endpoint);

    // Execute Test
    m_map_handler.add_sd_message(key_endpoint, expected_msg_collection);

    // Assertion
    EXPECT_FALSE(m_map_handler.m_sd_message_map.empty());
    actual_msg_collection = m_map_handler.get_sd_message(key_endpoint);

    for (auto& endpoint : actual_msg_collection->src_endpoint_map)
    {
        EXPECT_EQ(endpoint.second.ip_addr, expected_ip_addr);
        EXPECT_EQ(endpoint.second.tcp_port, expected_tcp);
        EXPECT_EQ(endpoint.second.udp_port, expected_udp);
    }
}

/// @brief Tests that add_sd_message will not add
/// sd_msg_collection to sd_message_map when there is duplicate
///
/// Expected:
/// - Number of elements in the map is retained(1)
///
TEST_F(SDMapHandlerTxTest, AddSdMessageAddExisting)
{
    // Initialize variable
    const int expected_size{1};
    src_dst_endpoint_s key_endpoint;
    std::shared_ptr<sd_msg_collection_s> sd_msg_collection = std::make_shared<sd_msg_collection_s>();

    key_endpoint.src_endpoint = std::make_pair("192.168.0.1", 0x0016);
    key_endpoint.dst_endpoint = std::make_pair("192.168.0.0", 0x0015);

    // Execute Test
    m_map_handler.add_sd_message(key_endpoint, sd_msg_collection);
    m_map_handler.add_sd_message(key_endpoint, sd_msg_collection);

    // Assertion
    EXPECT_EQ(m_map_handler.m_sd_message_map.size(), expected_size);
}

/// @brief Tests that the get_sd_message() will execute
/// properly when sd_msg_collection is not existing in the map
///
/// Expected:
/// - Offer map is not empty
/// - actual_msg_collection is equal to nullptr
///
TEST_F(SDMapHandlerTxTest, GetSdMessageNotExisting)
{
    // Initialize variable
    src_dst_endpoint_s key_endpoint;
    std::shared_ptr<sd_msg_collection_s> actual_msg_collection;
    std::shared_ptr<sd_msg_collection_s> expected_msg_collection = std::make_shared<sd_msg_collection_s>();

    key_endpoint.src_endpoint = std::make_pair("192.168.0.1", 0x0016);
    key_endpoint.dst_endpoint = std::make_pair("192.168.0.0", 0x0015);

    m_map_handler.add_sd_message(key_endpoint, expected_msg_collection);

    key_endpoint.src_endpoint = std::make_pair("192.168.0.1", 0x0017);

    // Execute Test
    actual_msg_collection = m_map_handler.get_sd_message(key_endpoint);

    // Assertion
    EXPECT_FALSE(m_map_handler.m_sd_message_map.empty());
    EXPECT_EQ(actual_msg_collection, nullptr);
}

/// @brief Tests that del_sd_message will execute
/// properly when sd_msg_collection is not existing in the map
///
/// Expected:
/// - Number of elements in the map is retained(1)
///
TEST_F(SDMapHandlerTxTest, DelSdMessageDelNotExisting)
{
    // Initialize variable
    const int expected_size{1};
    src_dst_endpoint_s key_endpoint;
    std::shared_ptr<sd_msg_collection_s> sd_msg_collection = std::make_shared<sd_msg_collection_s>();

    key_endpoint.src_endpoint = std::make_pair("192.168.0.1", 0x0016);
    key_endpoint.dst_endpoint = std::make_pair("192.168.0.0", 0x0015);

    // Execute Test
    m_map_handler.add_sd_message(key_endpoint, sd_msg_collection);
    key_endpoint.src_endpoint = std::make_pair("192.168.0.1", 0x0017);
    m_map_handler.del_sd_message(key_endpoint);

    // Assertion
    EXPECT_EQ(m_map_handler.m_sd_message_map.size(), expected_size);
}

/// @brief Tests that del_sd_message will delete
/// existing sd_msg_collection in the map
///
/// Expected:
/// - Delete existing sd_msg_collection from the map
/// - Map is empty
///
TEST_F(SDMapHandlerTxTest, DelSdMessageDelExisting)
{
    // Initialize variable
    src_dst_endpoint_s key_endpoint;
    std::shared_ptr<sd_msg_collection_s> sd_msg_collection = std::make_shared<sd_msg_collection_s>();

    key_endpoint.src_endpoint = std::make_pair("192.168.0.1", 0x0016);
    key_endpoint.dst_endpoint = std::make_pair("192.168.0.0", 0x0015);

    // Execute Test
    m_map_handler.add_sd_message(key_endpoint, sd_msg_collection);
    m_map_handler.del_sd_message(key_endpoint);

    // Assertion
    EXPECT_EQ(m_map_handler.get_sd_message(key_endpoint), nullptr);
    EXPECT_TRUE(m_map_handler.m_sd_message_map.empty());
}

/// @brief Tests that get_tx_session_id returns new or 1 count for session id
/// when no instance is stored in the map yet
///
/// Expected:
/// - get_tx_session_id() will return 1
/// - session instance is stored in map
/// - reboot flag is initialized to true
/// - session map is empty after executing clear_tx_session()
TEST_F(SDMapHandlerTxTest, GetTxSessionIdAddNewInstance)
{
    EXPECT_EQ(1, m_map_handler.get_tx_session_id(dst_endpoint));
    auto it_session = m_map_handler.m_tx_session_map.find(dst_endpoint);
    ASSERT_NE(it_session, m_map_handler.m_tx_session_map.end());
    EXPECT_TRUE(it_session->second->reboot_flag);

    m_map_handler.clear_tx_session();
    EXPECT_TRUE(m_map_handler.m_tx_session_map.empty());
}

/// @brief Tests that get_tx_session_id returns new or 1 count for session id
/// when no instance is stored in the map yet and will return an incremented value
/// when executed again with same dst endpoint
///
/// Expected:
/// - get_tx_session_id() will return 1 for the first call
/// - get_tx_session_id() will return 2 (increment of the first return value) for the 2nd call
/// - session map is empty after executing clear_tx_session()
TEST_F(SDMapHandlerTxTest, GetTxSessionIdGetNextId)
{
    session_id_t session_id = 0;

    EXPECT_EQ(1, (session_id = m_map_handler.get_tx_session_id(dst_endpoint)));
    EXPECT_EQ(++session_id, m_map_handler.get_tx_session_id(dst_endpoint));

    m_map_handler.clear_tx_session();
    EXPECT_TRUE(m_map_handler.m_tx_session_map.empty());
}

/// @brief Tests that get_tx_session_id returns new or 1 count for session id
/// when previous session id reached the max (0xffff) value
///
/// Expected:
/// - session instance is stored in map
/// - get_tx_session_id() will session id to
/// - get_tx_session_id() will reset reboot flag to false
/// - session map is empty after executing clear_tx_session()
TEST_F(SDMapHandlerTxTest, GetTxSessionIdWrappedAround)
{
    m_map_handler.get_tx_session_id(dst_endpoint);
    auto it_session = m_map_handler.m_tx_session_map.find(dst_endpoint);
    ASSERT_NE(it_session, m_map_handler.m_tx_session_map.end());
    it_session->second->session_id = 0xFFFF;

    EXPECT_NE(0, m_map_handler.get_tx_session_id(dst_endpoint));
    EXPECT_EQ(1, it_session->second->session_id);
    EXPECT_FALSE(it_session->second->reboot_flag);

    m_map_handler.clear_tx_session();
    EXPECT_TRUE(m_map_handler.m_tx_session_map.empty());
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara