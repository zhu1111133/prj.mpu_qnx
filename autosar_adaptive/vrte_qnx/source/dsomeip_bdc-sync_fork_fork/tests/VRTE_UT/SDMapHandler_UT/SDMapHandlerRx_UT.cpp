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
class SDMapHandlerRxOfferServiceTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
    }

    virtual void TearDown() override
    {
        m_map_handler.m_rx_offer_map.clear();
    }

    sd_map_handler& m_map_handler = sd_map_handler::get();
    service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x8001};
    const major_version_t major_ver{0x01};
    const minor_version_t minor_ver{0x01};
};

///
/// @brief Tests get_rx_offer_service when offer service is not existing
///
/// Expected:
/// - no exception thrown when get_rx_offer_service is called
/// - get_rx_offer_service is null
/// - get_rx_offer_map is empty
///
TEST_F(SDMapHandlerRxOfferServiceTest, GetRxOfferServiceGetNotExisting)
{
    // Initialize parameters
    std::shared_ptr<rx_offer_service> rx_offer = std::make_shared<rx_offer_service>();

    // Execute test
    EXPECT_NO_THROW(rx_offer = m_map_handler.get_rx_offer_service(service_id, instance_id, major_ver));

    // Assertion
    EXPECT_EQ(rx_offer, nullptr);
    EXPECT_TRUE(m_map_handler.get_rx_offer_map().empty());
}

///
/// @brief Tests add_rx_offer_service when offer service is not existing
///
/// Expected:
/// - get_rx_offer_service is not null
/// - get_rx_offer_map is not empty
///
TEST_F(SDMapHandlerRxOfferServiceTest, AddRxOfferServiceAddNotExisting)
{
    // Initialize parameters
    std::shared_ptr<rx_offer_service> rx_offer = std::make_shared<rx_offer_service>();

    // Execute test
    m_map_handler.add_rx_offer_service(service_id, instance_id, major_ver, minor_ver, rx_offer);

    // Assertion
    EXPECT_NE(m_map_handler.get_rx_offer_service(service_id, instance_id, major_ver), nullptr);
    EXPECT_FALSE(m_map_handler.get_rx_offer_map().empty());
}

///
/// @brief Tests add_rx_offer_service when offer service is existing
///
/// Expected:
/// - get_rx_offer_service is not null
/// - get_rx_offer_map is not empty
///
TEST_F(SDMapHandlerRxOfferServiceTest, AddRxOfferServiceAddExisting)
{
    // Initialize parameters
    const int expected_size{1};
    std::shared_ptr<rx_offer_service> rx_offer = std::make_shared<rx_offer_service>();

    // Add offer service
    m_map_handler.add_rx_offer_service(service_id, instance_id, major_ver, minor_ver, rx_offer);

    // Execute test
    m_map_handler.add_rx_offer_service(service_id, instance_id, major_ver, minor_ver, rx_offer);

    // Assertion
    EXPECT_NE(m_map_handler.get_rx_offer_service(service_id, instance_id, major_ver), nullptr);
    EXPECT_FALSE(m_map_handler.get_rx_offer_map().empty());
    EXPECT_EQ(m_map_handler.get_rx_offer_map().size(), expected_size);
}

///
/// @brief Tests del_rx_offer_service when offer service is not existing
///
/// Expected:
/// - no exception thrown when del_rx_offer_service is called
/// - get_rx_offer_service is not null
/// - get_rx_offer_map is not empty
///
TEST_F(SDMapHandlerRxOfferServiceTest, DelRxOfferServiceDelNotExisting)
{
    // Initialize parameters
    std::shared_ptr<rx_offer_service> rx_offer = std::make_shared<rx_offer_service>();

    // Execute test
    EXPECT_NO_THROW(m_map_handler.del_rx_offer_service(service_id, instance_id, major_ver));

    // Assertion
    EXPECT_EQ(m_map_handler.get_rx_offer_service(service_id, instance_id, major_ver), nullptr);
    EXPECT_TRUE(m_map_handler.get_rx_offer_map().empty());
}

///
/// @brief Tests del_rx_offer_service when offer service is existing
///
/// Expected:
/// - get_rx_offer_service is null
/// - get_rx_offer_map is empty
///
TEST_F(SDMapHandlerRxOfferServiceTest, DelRxOfferServiceDelExisting)
{
    // Initialize parameters
    std::shared_ptr<rx_offer_service> rx_offer = std::make_shared<rx_offer_service>();
    m_map_handler.add_rx_offer_service(service_id, instance_id, major_ver, minor_ver, rx_offer);

    // Execute test
    m_map_handler.del_rx_offer_service(service_id, instance_id, major_ver);

    // Assertion
    EXPECT_EQ(m_map_handler.get_rx_offer_service(service_id, instance_id, major_ver), nullptr);
    EXPECT_TRUE(m_map_handler.get_rx_offer_map().empty());
}

///
/// @brief Tests add_rx_offer_service when offer service is null
///
/// Expected:
/// - no exception thrown when add_rx_offer_service is called
/// - get_rx_offer_service is null
/// - get_rx_offer_map is empty
///
TEST_F(SDMapHandlerRxOfferServiceTest, AddRxOfferServiceAddNullptr)
{
    // Initialize parameters
    std::shared_ptr<rx_offer_service> rx_offer = nullptr;

    // Execute test
    EXPECT_NO_THROW(m_map_handler.add_rx_offer_service(service_id, instance_id, major_ver, minor_ver, rx_offer));

    // Assertion
    EXPECT_EQ(m_map_handler.get_rx_offer_service(service_id, instance_id, major_ver), nullptr);
    EXPECT_TRUE(m_map_handler.get_rx_offer_map().empty());
}

///
/// @brief Tests clear_rx_offer_map when rx_offer_map is not empty
///
/// Expected:
/// - get_rx_offer_map is empty
///
TEST_F(SDMapHandlerRxOfferServiceTest, ClearRxOfferMapNotEmpty)
{
    // Initialize parameters
    std::shared_ptr<rx_offer_service> rx_offer = std::make_shared<rx_offer_service>();
    m_map_handler.add_rx_offer_service(service_id, instance_id, major_ver, minor_ver, rx_offer);

    // Execute test
    m_map_handler.clear_rx_offer_map();

    // Assertion
    EXPECT_TRUE(m_map_handler.get_rx_offer_map().empty());
}

class SDMapHandlerRxSubscribeTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        rx_sub = std::make_shared<rx_subscribe>();
    }

    virtual void TearDown() override
    {
        m_map_handler.m_rx_subscribe_map.clear();
        rx_sub.reset();
        rx_sub = nullptr;
    }

    sd_map_handler& m_map_handler = sd_map_handler::get();
    std::shared_ptr<rx_subscribe> rx_sub;
    service_id_t service_id{0x0063};
    instance_id_t instance_id{0x8001};
    major_version_t major_ver{0x01};
    const eventgroup_id_t eventgroup_id{0x0001};
};

///
/// @brief Tests get_rx_subscribe when rx_subscribe is not existing
///
/// Expected:
/// - no exception thrown when get_rx_subscribe is called
/// - get_rx_subscribe is null
/// - get_rx_subscribe_map is empty
///
TEST_F(SDMapHandlerRxSubscribeTest, GetRxSubscribeGetNotExisting)
{
    // Execute test
    EXPECT_NO_THROW(rx_sub = m_map_handler.get_rx_subscribe(service_id, instance_id, major_ver, eventgroup_id));

    // Assertion
    EXPECT_EQ(rx_sub, nullptr);
    EXPECT_TRUE(m_map_handler.get_rx_subscribe_map().empty());
}

///
/// @brief Tests add_rx_subscribe when rx_subscribe is not existing
///
/// Expected:
/// - get_rx_subscribe is not null
/// - get_rx_subscribe_map is not empty
/// - add_rx_subscribe returns true
///
TEST_F(SDMapHandlerRxSubscribeTest, AddRxSubscribeAddNotExisting)
{
    // Execute test
    EXPECT_TRUE(m_map_handler.add_rx_subscribe(service_id, instance_id, major_ver, eventgroup_id, rx_sub));

    // Assertion
    EXPECT_NE(m_map_handler.get_rx_subscribe(service_id, instance_id, major_ver, eventgroup_id), nullptr);
    EXPECT_FALSE(m_map_handler.get_rx_subscribe_map().empty());
}

///
/// @brief Tests add_rx_subscribe when rx_subscribe is existing
///
/// Expected:
/// - get_rx_subscribe is not null
/// - get_rx_subscribe_map is not empty
/// - add_rx_subscribe returns false
///
TEST_F(SDMapHandlerRxSubscribeTest, AddRxSubscribeAddExisting)
{
    // Initialize parameters
    const int expected_size{1};

    // Add rx subscribe
    m_map_handler.add_rx_subscribe(service_id, instance_id, major_ver, eventgroup_id, rx_sub);

    // Execute test
    EXPECT_FALSE(m_map_handler.add_rx_subscribe(service_id, instance_id, major_ver, eventgroup_id, rx_sub));

    // Assertion
    EXPECT_NE(m_map_handler.get_rx_subscribe(service_id, instance_id, major_ver, eventgroup_id), nullptr);
    EXPECT_FALSE(m_map_handler.get_rx_subscribe_map().empty());
    EXPECT_EQ(m_map_handler.get_rx_subscribe_map().size(), expected_size);
}

///
/// @brief Tests del_rx_subscribe when rx_subscribe is not existing
///
/// Expected:
/// - no exception thrown when del_rx_subscribe is called
/// - get_rx_subscribe is not null
/// - get_rx_subscribe_map is not empty
///
TEST_F(SDMapHandlerRxSubscribeTest, DelRxSubscribeDelNotExisting)
{
    // Execute test
    EXPECT_NO_THROW(m_map_handler.del_rx_subscribe(service_id, instance_id, major_ver, eventgroup_id));

    // Assertion
    EXPECT_EQ(m_map_handler.get_rx_subscribe(service_id, instance_id, major_ver, eventgroup_id), nullptr);
    EXPECT_TRUE(m_map_handler.get_rx_subscribe_map().empty());
}

///
/// @brief Tests del_rx_subscribe when rx_subscribe is existing
///
/// Expected:
/// - get_rx_subscribe is null
/// - get_rx_subscribe_map is empty
///
TEST_F(SDMapHandlerRxSubscribeTest, DelRxSubscribeDelExisting)
{
    // Initialize parameters
    m_map_handler.add_rx_subscribe(service_id, instance_id, major_ver, eventgroup_id, rx_sub);

    // Execute test
    m_map_handler.del_rx_subscribe(service_id, instance_id, major_ver, eventgroup_id);

    // Assertion
    EXPECT_EQ(m_map_handler.get_rx_subscribe(service_id, instance_id, major_ver, eventgroup_id), nullptr);
    EXPECT_TRUE(m_map_handler.get_rx_subscribe_map().empty());
}

///
/// @brief Tests add_rx_subscribe when rx_subscribe is null
///
/// Expected:
/// - no exception thrown when add_rx_subscribe is called
/// - get_rx_subscribe is null
/// - get_rx_subscribe_map is empty
/// - add_rx_subscribe returns false
///
TEST_F(SDMapHandlerRxSubscribeTest, AddRxSubscribeAddNullptr)
{
    // Initialize parameters
    rx_sub      = nullptr;
    bool result = false;

    // Execute test
    EXPECT_NO_THROW(result = m_map_handler.add_rx_subscribe(service_id, instance_id, major_ver, eventgroup_id, rx_sub));

    // Assertion
    EXPECT_EQ(m_map_handler.get_rx_subscribe(service_id, instance_id, major_ver, eventgroup_id), nullptr);
    EXPECT_TRUE(m_map_handler.get_rx_subscribe_map().empty());
    EXPECT_FALSE(result);
}

///
/// @brief Tests clear_rx_subscribe_map when rx_subscribe_map is not empty
///
/// Expected:
/// - get_rx_subscribe_map is empty
///
TEST_F(SDMapHandlerRxSubscribeTest, ClearRxSubscribeMapNotEmpty)
{
    // Initialize parameters
    m_map_handler.add_rx_subscribe(service_id, instance_id, major_ver, eventgroup_id, rx_sub);

    // Execute test
    m_map_handler.clear_rx_subscribe_map();

    // Assertion
    EXPECT_TRUE(m_map_handler.get_rx_subscribe_map().empty());
}

///
/// @brief Tests get_rx_subscribe_list when rx_subscribe_list is empty
///
/// Expected:
/// - no exception thrown when get_rx_subscribe_list is called
/// - rx_subscribe_list returned is empty
/// - get_rx_subscribe_map is empty
///
TEST_F(SDMapHandlerRxSubscribeTest, GetRxSubscribeListGetEmptyMap)
{
    // Initialize parameters
    ara::core::Vector<std::shared_ptr<rx_subscribe>> rx_sub_vector;
    ara::core::Vector<std::shared_ptr<rx_subscribe>> empty_rx_sub_vector;

    // Execute test
    EXPECT_NO_THROW(rx_sub_vector = m_map_handler.get_rx_subscribe_list(service_id, instance_id, major_ver));

    // Assertion
    EXPECT_EQ(rx_sub_vector, empty_rx_sub_vector);
    EXPECT_TRUE(m_map_handler.get_rx_subscribe_map().empty());
}

///
/// @brief Tests get_rx_subscribe_list when service_id is not found
///
/// Expected:
/// - no exception thrown when get_rx_subscribe_list is called
/// - rx_subscribe_list returned is empty
/// - get_rx_subscribe_map is not empty
///
TEST_F(SDMapHandlerRxSubscribeTest, GetRxSubscribeListGetNotExistingServiceId)
{
    // Initialize parameters
    m_map_handler.add_rx_subscribe(service_id, instance_id, major_ver, eventgroup_id, rx_sub);
    ara::core::Vector<std::shared_ptr<rx_subscribe>> rx_sub_vector;
    ara::core::Vector<std::shared_ptr<rx_subscribe>> empty_rx_sub_vector;
    service_id = 0x0064;

    // Execute test
    EXPECT_NO_THROW(rx_sub_vector = m_map_handler.get_rx_subscribe_list(service_id, instance_id, major_ver));

    // Assertion
    EXPECT_EQ(rx_sub_vector, empty_rx_sub_vector);
    EXPECT_FALSE(m_map_handler.get_rx_subscribe_map().empty());
}

///
/// @brief Tests get_rx_subscribe_list when instance_id is not found
///
/// Expected:
/// - no exception thrown when get_rx_subscribe_list is called
/// - rx_subscribe_list returned is empty
/// - get_rx_subscribe_map is not empty
///
TEST_F(SDMapHandlerRxSubscribeTest, GetRxSubscribeListGetNotExistingInstanceId)
{
    // Initialize parameters
    m_map_handler.add_rx_subscribe(service_id, instance_id, major_ver, eventgroup_id, rx_sub);
    ara::core::Vector<std::shared_ptr<rx_subscribe>> rx_sub_vector;
    ara::core::Vector<std::shared_ptr<rx_subscribe>> empty_rx_sub_vector;
    instance_id = 0x8002;

    // Execute test
    EXPECT_NO_THROW(rx_sub_vector = m_map_handler.get_rx_subscribe_list(service_id, instance_id, major_ver));

    // Assertion
    EXPECT_EQ(rx_sub_vector, empty_rx_sub_vector);
    EXPECT_FALSE(m_map_handler.get_rx_subscribe_map().empty());
}

///
/// @brief Tests get_rx_subscribe_list when major_ver is not found
///
/// Expected:
/// - no exception thrown when get_rx_subscribe_list is called
/// - rx_subscribe_list returned is empty
/// - get_rx_subscribe_map is not empty
///
TEST_F(SDMapHandlerRxSubscribeTest, GetRxSubscribeListGetNotExistingMajorVer)
{
    // Initialize parameters
    m_map_handler.add_rx_subscribe(service_id, instance_id, major_ver, eventgroup_id, rx_sub);
    ara::core::Vector<std::shared_ptr<rx_subscribe>> rx_sub_vector;
    ara::core::Vector<std::shared_ptr<rx_subscribe>> empty_rx_sub_vector;
    major_ver = 0x00;

    // Execute test
    EXPECT_NO_THROW(rx_sub_vector = m_map_handler.get_rx_subscribe_list(service_id, instance_id, major_ver));

    // Assertion
    EXPECT_EQ(rx_sub_vector, empty_rx_sub_vector);
    EXPECT_FALSE(m_map_handler.get_rx_subscribe_map().empty());
}

///
/// @brief Tests get_rx_subscribe_list when rx_subscribe_list is not empty
///
/// Expected:
/// - no exception thrown when get_rx_subscribe_list is called
/// - rx_subscribe_list returned is not empty
/// - get_rx_subscribe_map is not empty
///
TEST_F(SDMapHandlerRxSubscribeTest, GetRxSubscribeListGetExisting)
{
    // Initialize parameters
    m_map_handler.add_rx_subscribe(service_id, instance_id, major_ver, eventgroup_id, rx_sub);
    ara::core::Vector<std::shared_ptr<rx_subscribe>> rx_sub_vector;
    ara::core::Vector<std::shared_ptr<rx_subscribe>> empty_rx_sub_vector;

    // Execute test
    EXPECT_NO_THROW(rx_sub_vector = m_map_handler.get_rx_subscribe_list(service_id, instance_id, major_ver));

    // Assertion
    EXPECT_NE(rx_sub_vector, empty_rx_sub_vector);
    EXPECT_FALSE(m_map_handler.get_rx_subscribe_map().empty());
}

///
/// @brief Add a single subscribe counter
///
/// Expected: Tests the basic case for adding a subscribe counter to the map
/// - m_map_handler.m_rx_subscribe_counter_map.empty() returns false
/// - m_map_handler.m_rx_subscribe_counter_map.find({service_id, instance_id, major_ver, eventgroup_id}) is not iterator::end
TEST_F(SDMapHandlerRxSubscribeTest, AddRxSubscribeCounter)
{
    EXPECT_TRUE(m_map_handler.add_rx_susbcribe_counter(service_id, instance_id, major_ver, eventgroup_id, {"", 0}, 1));

    EXPECT_FALSE(m_map_handler.m_rx_subscribe_counter_map.empty());
    const auto it = m_map_handler.m_rx_subscribe_counter_map.find({service_id, instance_id, major_ver, eventgroup_id});
    EXPECT_NE(it, m_map_handler.m_rx_subscribe_counter_map.end());
}

///
/// @brief Add a counter that already exists for that key
///
/// Expected:
/// - the function should return true because the counter already exists and the rest of the expectations don't change from the previous UT
TEST_F(SDMapHandlerRxSubscribeTest, AddRxSubscribeCounterAddExisting)
{
    EXPECT_TRUE(m_map_handler.add_rx_susbcribe_counter(service_id, instance_id, major_ver, eventgroup_id, {"", 0}, 1));

    EXPECT_FALSE(m_map_handler.m_rx_subscribe_counter_map.empty());
    const auto it = m_map_handler.m_rx_subscribe_counter_map.find({service_id, instance_id, major_ver, eventgroup_id});
    EXPECT_NE(it, m_map_handler.m_rx_subscribe_counter_map.end());
}

///
/// @brief Adding a different counter with the same key should be successful
///
/// Expected:
/// - add_rx_susbcribe_counter should return true
/// - there should be 2 elements in the counter set
TEST_F(SDMapHandlerRxSubscribeTest, AddRxSubscribeCounterDifferentCounter)
{
    EXPECT_TRUE(m_map_handler.add_rx_susbcribe_counter(service_id, instance_id, major_ver, eventgroup_id, {"", 0}, 2));

    EXPECT_EQ(m_map_handler.m_rx_subscribe_counter_map.find({service_id, instance_id, major_ver, eventgroup_id, {"", 0}})->second.size(), 2);
}

/// @brief Delete one Subscribe Counter(counter 2) from the Subscribe
///
/// Expected
/// - there should be one counter left after counter 2 gets deleted
TEST_F(SDMapHandlerRxSubscribeTest, DelRxSubscribeCounterRemainOne)
{
    EXPECT_EQ(m_map_handler.del_rx_subscribe_counter(service_id, instance_id, major_ver, eventgroup_id, {"", 0}, 2), 1);
}

///
/// @brief Try to delete counter 2 again
///
/// Expected:
/// - del_rx_subscribe_counter returns 1 because it couldn't delete any counter
TEST_F(SDMapHandlerRxSubscribeTest, DelRxSubscribeCounterNotExisting)
{
    EXPECT_EQ(m_map_handler.del_rx_subscribe_counter(service_id, instance_id, major_ver, eventgroup_id, {"", 0}, 2), 1);
}

///
/// @brief Delete the remaining Subscribe Counter(counter 1) from the Subscribe
///
/// Expected:
/// - del_rx_subscribe_counter should return 0 because there are 0 counters left for the Subscribe
/// - expect that the map entry doesn't actually get deleted, just that the set from the value is empty
TEST_F(SDMapHandlerRxSubscribeTest, DelRxSubscribeCounterRemainNone)
{
    EXPECT_EQ(m_map_handler.del_rx_subscribe_counter(service_id, instance_id, major_ver, eventgroup_id, {"", 0}, 1), 0);

    EXPECT_FALSE(m_map_handler.m_rx_subscribe_counter_map.find({service_id, instance_id, major_ver, eventgroup_id}) ==
        m_map_handler.m_rx_subscribe_counter_map.end());
    EXPECT_TRUE(m_map_handler.m_rx_subscribe_counter_map.find({service_id, instance_id, major_ver, eventgroup_id})->second.empty());
}

class SDMapHandlerRxFindServiceTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
    }

    virtual void TearDown() override
    {
        m_map_handler.m_rx_find_map.clear();
    }

    sd_map_handler& m_map_handler = sd_map_handler::get();
    service_id_t service_id{0x0063};
    instance_id_t instance_id{0x8001};
    major_version_t major_ver{0x01};
    minor_version_t minor_ver{0x00};
};

///
/// @brief Tests get_rx_find_service when find service is not existing
///
/// Expected:
/// - no exception thrown when get_rx_find_service is called
/// - get_rx_find_service is null
/// - get_rx_find_map is empty
///
TEST_F(SDMapHandlerRxFindServiceTest, GetRxFindServiceGetNotExisting)
{
    // Initialize parameters
    std::shared_ptr<rx_find_service> get_rx_find = std::make_shared<rx_find_service>();

    // Execute test
    EXPECT_NO_THROW(get_rx_find = m_map_handler.get_rx_find_service(service_id, instance_id, major_ver, minor_ver));

    // Assertion
    EXPECT_EQ(get_rx_find, nullptr);
    EXPECT_TRUE(m_map_handler.get_rx_find_map().empty());
}

///
/// @brief Tests add_rx_find_service when find service is not existing
///
/// Expected:
/// - get_rx_find_service is not null
/// - get_rx_find_map is not empty
///
TEST_F(SDMapHandlerRxFindServiceTest, AddRxFindServiceAddNotExisting)
{
    // Initialize parameters
    std::shared_ptr<rx_find_service> get_rx_find = std::make_shared<rx_find_service>();

    // Execute test
    m_map_handler.add_rx_find_service(service_id, instance_id, major_ver, minor_ver, get_rx_find);

    // Assertion
    EXPECT_NE(m_map_handler.get_rx_find_service(service_id, instance_id, major_ver, minor_ver), nullptr);
    EXPECT_FALSE(m_map_handler.get_rx_find_map().empty());
}

///
/// @brief Tests add_rx_find_service when find service is existing
///
/// Expected:
/// - no exception thrown when add_rx_find_service is called
/// - get_rx_find_service is not null
/// - get_rx_find_map is not empty
///
TEST_F(SDMapHandlerRxFindServiceTest, AddRxFindServiceAddExisting)
{
    // Initialize parameters
    const int expected_size{1};
    std::shared_ptr<rx_find_service> get_rx_find = std::make_shared<rx_find_service>();

    // Add rx find
    m_map_handler.add_rx_find_service(service_id, instance_id, major_ver, minor_ver, get_rx_find);

    // Execute test
    m_map_handler.add_rx_find_service(service_id, instance_id, major_ver, minor_ver, get_rx_find);

    // Assertion
    EXPECT_NE(m_map_handler.get_rx_find_service(service_id, instance_id, major_ver, minor_ver), nullptr);
    EXPECT_FALSE(m_map_handler.get_rx_find_map().empty());
    EXPECT_EQ(m_map_handler.get_rx_find_map().size(), expected_size);
}

///
/// @brief Tests del_rx_find_service when find service is not existing (not ANY minor)
///
/// Expected:
/// - no exception thrown when del_rx_find_service is called
/// - get_rx_find_service is not null
/// - get_rx_find_map is not empty
///
TEST_F(SDMapHandlerRxFindServiceTest, DelRxFindServiceDelNotExisting)
{
    // Initialize parameters
    std::shared_ptr<rx_find_service> get_rx_find = std::make_shared<rx_find_service>();

    // Execute test
    EXPECT_NO_THROW(m_map_handler.del_rx_find_service(service_id, instance_id, major_ver, minor_ver));

    // Assertion
    EXPECT_EQ(m_map_handler.get_rx_find_service(service_id, instance_id, major_ver, minor_ver), nullptr);
    EXPECT_TRUE(m_map_handler.get_rx_find_map().empty());
}

///
/// @brief Tests del_rx_find_service when find service is existing (not ANY minor)
///
/// Expected:
/// - get_rx_find_service is null
/// - get_rx_find_map is empty
///
TEST_F(SDMapHandlerRxFindServiceTest, DelRxFindServiceDelExisting)
{
    // Initialize parameters
    std::shared_ptr<rx_find_service> get_rx_find = std::make_shared<rx_find_service>();
    m_map_handler.add_rx_find_service(service_id, instance_id, major_ver, minor_ver, get_rx_find);

    // Execute test
    m_map_handler.del_rx_find_service(service_id, instance_id, major_ver, minor_ver);

    // Assertion
    EXPECT_EQ(m_map_handler.get_rx_find_service(service_id, instance_id, major_ver, minor_ver), nullptr);
    EXPECT_TRUE(m_map_handler.get_rx_find_map().empty());
}

///
/// @brief Tests clear_rx_find_map when rx_find_map is not empty (ANY minor)
///
/// Expected:
/// - get_rx_find_map is empty
///
TEST_F(SDMapHandlerRxFindServiceTest, ClearRxFindMapNotEmpty)
{
    // Initialize parameters
    std::shared_ptr<rx_find_service> get_rx_find = std::make_shared<rx_find_service>();
    minor_ver                                    = 0xFFFFFFFF;
    m_map_handler.add_rx_find_service(service_id, instance_id, major_ver, minor_ver, get_rx_find);

    // Execute test
    m_map_handler.clear_rx_find_map();

    // Assertion
    EXPECT_TRUE(m_map_handler.get_rx_find_map().empty());
}

///
/// @brief Tests del_rx_find_service when service id is not found (ANY minor)
///
/// Expected:
/// - no exception thrown when del_rx_find_service is called
/// - get_rx_find_service is not null
/// - get_rx_find_map is not empty
///
TEST_F(SDMapHandlerRxFindServiceTest, DelRxFindServiceDelNotExistingServiceNotFound)
{
    // Initialize parameters
    std::shared_ptr<rx_find_service> get_rx_find = std::make_shared<rx_find_service>();
    minor_ver                                    = 0xFFFFFFFF;
    m_map_handler.add_rx_find_service(service_id, instance_id, major_ver, minor_ver, get_rx_find);

    // Execute test
    service_id = 0x0064;
    EXPECT_NO_THROW(m_map_handler.del_rx_find_service(service_id, instance_id, major_ver, minor_ver));

    // Assertion
    service_id = 0x0063;
    EXPECT_NE(m_map_handler.get_rx_find_service(service_id, instance_id, major_ver, minor_ver), nullptr);
    EXPECT_FALSE(m_map_handler.get_rx_find_map().empty());
}

///
/// @brief Tests del_rx_find_service when instance id is not found (ANY minor)
///
/// Expected:
/// - no exception thrown when del_rx_find_service is called
/// - get_rx_find_service is not null
/// - get_rx_find_map is not empty
///
TEST_F(SDMapHandlerRxFindServiceTest, DelRxFindServiceDelNotExistingInstanceNotFound)
{
    // Initialize parameters
    std::shared_ptr<rx_find_service> get_rx_find = std::make_shared<rx_find_service>();
    minor_ver                                    = 0xFFFFFFFF;
    m_map_handler.add_rx_find_service(service_id, instance_id, major_ver, minor_ver, get_rx_find);

    // Execute test
    instance_id = 0x8000;
    EXPECT_NO_THROW(m_map_handler.del_rx_find_service(service_id, instance_id, major_ver, minor_ver));

    // Assertion
    instance_id = 0x8001;
    EXPECT_NE(m_map_handler.get_rx_find_service(service_id, instance_id, major_ver, minor_ver), nullptr);
    EXPECT_FALSE(m_map_handler.get_rx_find_map().empty());
}

///
/// @brief Tests del_rx_find_service when major is not found (ANY minor)
///
/// Expected:
/// - no exception thrown when del_rx_find_service is called
/// - get_rx_find_service is not null
/// - get_rx_find_map is not empty
///
TEST_F(SDMapHandlerRxFindServiceTest, DelRxFindServiceDelNotExistingMajorNotFound)
{
    // Initialize parameters
    std::shared_ptr<rx_find_service> get_rx_find = std::make_shared<rx_find_service>();
    minor_ver                                    = 0xFFFFFFFF;
    m_map_handler.add_rx_find_service(service_id, instance_id, major_ver, minor_ver, get_rx_find);

    // Execute test
    major_ver = 0x00;
    EXPECT_NO_THROW(m_map_handler.del_rx_find_service(service_id, instance_id, major_ver, minor_ver));

    // Assertion
    major_ver = 0x01;
    EXPECT_NE(m_map_handler.get_rx_find_service(service_id, instance_id, major_ver, minor_ver), nullptr);
    EXPECT_FALSE(m_map_handler.get_rx_find_map().empty());
}

///
/// @brief Tests del_rx_find_service when find service is existing (ANY minor)
///
/// Expected:
/// - get_rx_find_service is null
/// - get_rx_find_map is empty
///
TEST_F(SDMapHandlerRxFindServiceTest, DelRxFindServiceDelExistingAnyMinor)
{
    // Initialize parameters
    std::shared_ptr<rx_find_service> get_rx_find = std::make_shared<rx_find_service>();
    minor_ver                                    = 0xFFFFFFFF;
    m_map_handler.add_rx_find_service(service_id, instance_id, major_ver, minor_ver, get_rx_find);

    // Execute test
    m_map_handler.del_rx_find_service(service_id, instance_id, major_ver, minor_ver);

    // Assertion
    EXPECT_EQ(m_map_handler.get_rx_find_service(service_id, instance_id, major_ver, minor_ver), nullptr);
    EXPECT_TRUE(m_map_handler.get_rx_find_map().empty());
}

///
/// @brief Tests del_rx_find_service_any when instance id is not found
///
/// Expected:
/// - get_rx_find_service is not null
/// - get_rx_find_map is not empty
///
TEST_F(SDMapHandlerRxFindServiceTest, DelRxFindServiceAnyDelNotExistingServiceNotFound)
{
    // Initialize parameters
    std::shared_ptr<rx_find_service> get_rx_find = std::make_shared<rx_find_service>();
    m_map_handler.add_rx_find_service(service_id, ANY_INSTANCE, major_ver, minor_ver, get_rx_find);

    // Execute test
    m_map_handler.del_rx_find_service_any(service_id, instance_id, major_ver, minor_ver);

    // Assertion
    EXPECT_NE(m_map_handler.get_rx_find_service(service_id, ANY_INSTANCE, major_ver, minor_ver), nullptr);
    EXPECT_FALSE(m_map_handler.get_rx_find_map().empty());
}

///
/// @brief Tests del_rx_find_service_any when find service is existing
///
/// Expected:
/// - get_rx_find_service is null
/// - get_rx_find_map is empty
///
TEST_F(SDMapHandlerRxFindServiceTest, DelRxFindServiceAnyDelExisting)
{
    // Initialize parameters
    std::shared_ptr<rx_find_service> get_rx_find = std::make_shared<rx_find_service>();
    m_map_handler.add_rx_find_service(service_id, instance_id, major_ver, minor_ver, get_rx_find);

    // Execute test
    m_map_handler.del_rx_find_service_any(service_id, instance_id, major_ver, minor_ver);

    // Assertion
    EXPECT_EQ(m_map_handler.get_rx_find_service(service_id, instance_id, major_ver, minor_ver), nullptr);
    EXPECT_TRUE(m_map_handler.get_rx_find_map().empty());
}

///
/// @brief Tests del_rx_find_service_any when find service is existing (ANY instance)
///
/// Expected:
/// - get_rx_find_service is null
/// - get_rx_find_map is empty
///
TEST_F(SDMapHandlerRxFindServiceTest, DelRxFindServiceAnyDelExistingForAnyInstance)
{
    service_id_t service_id_2{0x0064};

    // Initialize parameters
    std::shared_ptr<rx_find_service> get_rx_find = std::make_shared<rx_find_service>();
    m_map_handler.add_rx_find_service(service_id, instance_id, major_ver, minor_ver, get_rx_find);
    m_map_handler.add_rx_find_service(service_id_2, instance_id, major_ver, minor_ver, get_rx_find);

    // Execute test
    m_map_handler.del_rx_find_service_any(service_id, ANY_INSTANCE, major_ver, minor_ver);
    m_map_handler.del_rx_find_service_any(service_id_2, ANY_INSTANCE, major_ver, minor_ver);

    // Assertion
    EXPECT_EQ(m_map_handler.get_rx_find_service(service_id, instance_id, major_ver, minor_ver), nullptr);
    EXPECT_TRUE(m_map_handler.get_rx_find_map().empty());
}

///
/// @brief Tests del_rx_find_service_any when when find service is existing (ANY minor)
///
/// Expected:
/// - get_rx_find_service is null
/// - get_rx_find_map is empty
///
TEST_F(SDMapHandlerRxFindServiceTest, DelRxFindServiceAnyDelExistingForAnyMinor)
{
    // Initialize parameters
    std::shared_ptr<rx_find_service> get_rx_find = std::make_shared<rx_find_service>();
    m_map_handler.add_rx_find_service(service_id, instance_id, major_ver, minor_ver, get_rx_find);

    // Execute test
    m_map_handler.del_rx_find_service_any(service_id, instance_id, major_ver, ANY_MINOR);

    // Assertion
    EXPECT_EQ(m_map_handler.get_rx_find_service(service_id, instance_id, major_ver, minor_ver), nullptr);
    EXPECT_TRUE(m_map_handler.get_rx_find_map().empty());
}

///
/// @brief Tests add_rx_find_service when find service is null
///
/// Expected:
/// - no exception thrown when add_rx_find_service is called
/// - get_rx_find_service is null
/// - get_rx_find_map is empty
///
TEST_F(SDMapHandlerRxFindServiceTest, AddRxFindServiceAddNullptr)
{
    // Initialize parameters
    std::shared_ptr<rx_find_service> get_rx_find = nullptr;

    // Execute test
    EXPECT_NO_THROW(m_map_handler.add_rx_find_service(service_id, instance_id, major_ver, minor_ver, get_rx_find));

    // Assertion
    EXPECT_EQ(m_map_handler.get_rx_find_service(service_id, instance_id, major_ver, minor_ver), nullptr);
    EXPECT_TRUE(m_map_handler.get_rx_find_map().empty());
}

class SDMapHandlerRxSessionTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        src_endpoint = std::make_pair("192.168.1.11", 6000);
        dst_endpoint = std::make_pair("192.168.1.10", 5000);
        key_endpoint = {src_endpoint, dst_endpoint};
    }

    virtual void TearDown() override
    {
        m_map_handler.m_rx_session_map.clear();
    }

    sd_map_handler& m_map_handler = sd_map_handler::get();
    ip_endpoint_t src_endpoint, dst_endpoint;
    src_dst_endpoint_s key_endpoint;
};

///
/// @brief Tests get_rx_session when endpoint is not existing
///
/// Expected:
/// - no exception thrown when get_rx_session is called
/// - get_rx_session returns nullptr
/// - m_rx_session_map is empty
///
TEST_F(SDMapHandlerRxSessionTest, GetRxSessionGetNotExisting)
{
    // Initialize parameters
    std::shared_ptr<reboot_session_s> rx_session;

    // Execute test
    EXPECT_NO_THROW(rx_session = m_map_handler.get_rx_session(key_endpoint));

    // Assertion
    EXPECT_EQ(rx_session, nullptr);
    EXPECT_TRUE(m_map_handler.m_rx_session_map.empty());
}

///
/// @brief Tests get_rx_session when endpoint is existing
///
/// Expected:
/// - no exception thrown when get_rx_session is called
/// - get_rx_session does not return nullptr
/// - m_rx_session_map is not empty
///
TEST_F(SDMapHandlerRxSessionTest, GetRxSessionGetExisting)
{
    // Initialize parameters
    std::shared_ptr<reboot_session_s> session = std::make_shared<reboot_session_s>();
    m_map_handler.set_rx_session(key_endpoint, session);
    std::shared_ptr<reboot_session_s> session_ret;

    // Execute test
    EXPECT_NO_THROW(session_ret = m_map_handler.get_rx_session(key_endpoint));

    // Assertion
    EXPECT_NE(session_ret, nullptr);
    EXPECT_FALSE(m_map_handler.m_rx_session_map.empty());
}

///
/// @brief Tests set_rx_session when session is nullptr
///
/// Expected:
/// - no exception thrown when set_rx_session is called
/// - get_rx_session returns nullptr
/// - m_rx_session_map is empty
///
TEST_F(SDMapHandlerRxSessionTest, SetRxSessionSetNullptr)
{
    // Initialize parameters
    std::shared_ptr<reboot_session_s> session = nullptr;

    // Execute test
    EXPECT_NO_THROW(m_map_handler.set_rx_session(key_endpoint, session));

    // Assertion
    EXPECT_EQ(m_map_handler.get_rx_session(key_endpoint), nullptr);
    EXPECT_TRUE(m_map_handler.m_rx_session_map.empty());
}

///
/// @brief Tests clear_rx_session when m_rx_session_map is not empty
///
/// Expected:
/// - no exception thrown when clear_rx_session is called
/// - clear_rx_session returns nullptr
/// - m_rx_session_map is empty
///
TEST_F(SDMapHandlerRxSessionTest, ClearRxSessionClearMap)
{
    // Initialize parameters
    std::shared_ptr<reboot_session_s> session = std::make_shared<reboot_session_s>();
    m_map_handler.set_rx_session(key_endpoint, session);

    // Execute test
    EXPECT_NO_THROW(m_map_handler.clear_rx_session());

    // Assertion
    EXPECT_EQ(m_map_handler.get_rx_session(key_endpoint), nullptr);
    EXPECT_TRUE(m_map_handler.m_rx_session_map.empty());
}

class SDMapHandlerRxRebootTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        src_endpoint  = std::make_pair("192.168.1.11", 6000);
        src_diff_addr = std::make_pair("192.168.1.12", 6000);
        src_diff_port = std::make_pair("192.168.1.11", 6001);
        dst_endpoint  = std::make_pair("192.168.1.10", 5000);
        dst_diff_addr = std::make_pair("192.168.1.13", 5000);
        dst_diff_port = std::make_pair("192.168.1.10", 5001);
    }

    virtual void TearDown() override
    {
        m_map_handler.m_rx_session_map.clear();
    }

    sd_map_handler& m_map_handler = sd_map_handler::get();
    ip_endpoint_t src_endpoint, src_diff_addr, src_diff_port;
    ip_endpoint_t dst_endpoint, dst_diff_addr, dst_diff_port;
};

///
/// @brief Tests update_rx_reboot when m_rx_session_map is empty
///
/// Expected:
/// - no exception thrown when update_rx_reboot is called
/// - get_rx_session does not return nullptr
/// - m_rx_session_map is empty
///
TEST_F(SDMapHandlerRxRebootTest, UpdateRxRebootUpdateEmptyMap)
{
    // Initialize parameters
    src_dst_endpoint_s key_endpoint = {src_endpoint, dst_endpoint};

    // Execute test
    EXPECT_NO_THROW(m_map_handler.update_rx_reboot(src_endpoint, dst_endpoint));

    // Assertion
    EXPECT_EQ(m_map_handler.get_rx_session(key_endpoint), nullptr);
    EXPECT_TRUE(m_map_handler.m_rx_session_map.empty());
}

///
/// @brief Tests update_rx_reboot when src address is not the same
///
/// Expected:
/// - no exception thrown when update_rx_reboot is called
/// - session_id(0) of first_session is not modified
/// - reboot_flag(true) of first_session is not modified
/// - session_id(1) of second_session is not modified
/// - reboot_flag(false) of second_session is not modified
///
TEST_F(SDMapHandlerRxRebootTest, UpdateRxRebootDiffSrcAddr)
{
    // Initialize parameters
    src_dst_endpoint_s first_endpoint               = {src_endpoint, dst_endpoint};
    std::shared_ptr<reboot_session_s> first_session = std::make_shared<reboot_session_s>();
    first_session->session_id                       = 0;
    first_session->reboot_flag                      = true;
    m_map_handler.set_rx_session(first_endpoint, first_session);

    src_dst_endpoint_s second_endpoint               = {src_diff_addr, dst_endpoint};
    std::shared_ptr<reboot_session_s> second_session = std::make_shared<reboot_session_s>();
    second_session->session_id                       = 1;
    second_session->reboot_flag                      = false;
    m_map_handler.set_rx_session(second_endpoint, second_session);

    // Execute tests
    EXPECT_NO_THROW(m_map_handler.update_rx_reboot(src_endpoint, dst_endpoint));

    // Assertion
    EXPECT_EQ(m_map_handler.m_rx_session_map[first_endpoint]->session_id, 0);
    EXPECT_TRUE(m_map_handler.m_rx_session_map[first_endpoint]->reboot_flag);
    EXPECT_EQ(m_map_handler.m_rx_session_map[second_endpoint]->session_id, 1);
    EXPECT_FALSE(m_map_handler.m_rx_session_map[second_endpoint]->reboot_flag);
}

///
/// @brief Tests update_rx_reboot when src address is not the same
///
/// Expected:
/// - no exception thrown when update_rx_reboot is called
/// - session_id(0) of first_session is not modified
/// - reboot_flag(true) of first_session is not modified
/// - session_id(1) of second_session is not modified
/// - reboot_flag(false) of second_session is not modified
///
TEST_F(SDMapHandlerRxRebootTest, UpdateRxRebootDiffSrcPort)
{
    // Initialize parameters
    src_dst_endpoint_s first_endpoint               = {src_endpoint, dst_endpoint};
    std::shared_ptr<reboot_session_s> first_session = std::make_shared<reboot_session_s>();
    first_session->session_id                       = 0;
    first_session->reboot_flag                      = true;
    m_map_handler.set_rx_session(first_endpoint, first_session);

    src_dst_endpoint_s second_endpoint               = {src_diff_port, dst_endpoint};
    std::shared_ptr<reboot_session_s> second_session = std::make_shared<reboot_session_s>();
    second_session->session_id                       = 1;
    second_session->reboot_flag                      = false;
    m_map_handler.set_rx_session(second_endpoint, second_session);

    // Execute tests
    EXPECT_NO_THROW(m_map_handler.update_rx_reboot(src_endpoint, dst_endpoint));

    // Assertion
    EXPECT_EQ(m_map_handler.m_rx_session_map[first_endpoint]->session_id, 0);
    EXPECT_TRUE(m_map_handler.m_rx_session_map[first_endpoint]->reboot_flag);
    EXPECT_EQ(m_map_handler.m_rx_session_map[second_endpoint]->session_id, 1);
    EXPECT_FALSE(m_map_handler.m_rx_session_map[second_endpoint]->reboot_flag);
}

///
/// @brief Tests update_rx_reboot when dst address is not the same
///
/// Expected:
/// - no exception thrown when update_rx_reboot is called
/// - session_id of first_session is set to 0
/// - reboot_flag of first_session is set to true
/// - session_id of second_session is set to 0
/// - reboot_flag of second_session is set to true
///
TEST_F(SDMapHandlerRxRebootTest, UpdateRxRebootDiffDstAddr)
{
    // Initialize parameters
    src_dst_endpoint_s first_endpoint               = {src_endpoint, dst_endpoint};
    std::shared_ptr<reboot_session_s> first_session = std::make_shared<reboot_session_s>();
    first_session->session_id                       = 0;
    first_session->reboot_flag                      = true;
    m_map_handler.set_rx_session(first_endpoint, first_session);

    src_dst_endpoint_s second_endpoint               = {src_endpoint, dst_diff_addr};
    std::shared_ptr<reboot_session_s> second_session = std::make_shared<reboot_session_s>();
    second_session->session_id                       = 1;
    second_session->reboot_flag                      = false;
    m_map_handler.set_rx_session(second_endpoint, second_session);

    // Execute tests
    EXPECT_NO_THROW(m_map_handler.update_rx_reboot(src_endpoint, dst_endpoint));

    // Assertion
    EXPECT_EQ(m_map_handler.m_rx_session_map[second_endpoint]->session_id, 0);
    EXPECT_TRUE(m_map_handler.m_rx_session_map[second_endpoint]->reboot_flag);
}

///
/// @brief Tests update_rx_reboot when dst port is not the same
///
/// Expected:
/// - no exception thrown when update_rx_reboot is called
/// - session_id is set to 0
/// - reboot_flag is set to true
///
TEST_F(SDMapHandlerRxRebootTest, UpdateRxRebootDiffDstPort)
{
    // Initialize parameters
    src_dst_endpoint_s first_endpoint               = {src_endpoint, dst_endpoint};
    std::shared_ptr<reboot_session_s> first_session = std::make_shared<reboot_session_s>();
    first_session->session_id                       = 0;
    first_session->reboot_flag                      = true;
    m_map_handler.set_rx_session(first_endpoint, first_session);

    src_dst_endpoint_s second_endpoint               = {src_endpoint, dst_diff_port};
    std::shared_ptr<reboot_session_s> second_session = std::make_shared<reboot_session_s>();
    second_session->session_id                       = 1;
    second_session->reboot_flag                      = false;
    m_map_handler.set_rx_session(second_endpoint, second_session);

    // Execute tests
    EXPECT_NO_THROW(m_map_handler.update_rx_reboot(src_endpoint, dst_endpoint));

    // Assertion
    EXPECT_EQ(m_map_handler.m_rx_session_map[second_endpoint]->session_id, 0);
    EXPECT_TRUE(m_map_handler.m_rx_session_map[second_endpoint]->reboot_flag);
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara