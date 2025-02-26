#include "gtest/gtest.h"

#define private public
#include "sd_map_handler.h"
#undef private
#include "constants.h"

namespace ara
{
namespace com
{
namespace someip
{

namespace testing
{
class SDMapHandlerTxOfferServiceListTest : public ::testing::Test
{
public:
protected:
    virtual void SetUp() override
    {
    }

    virtual void TearDown() override
    {
        m_map_handler.m_tx_offer_map.clear();
        tx_offer_list.clear();
    }

    sd_map_handler& m_map_handler = sd_map_handler::get();
    tx_offer_list_t tx_offer_list;
    const service_id_t service_id{0x0062};
    const instance_id_t instance_id{0x0011};
    const major_version_t major_ver{0x01};
    const minor_version_t minor_ver{0x00000002};

    const ara::core::String app_name{"SDMapHandlerTestApp"};
};

///
/// @brief Tests get_active_tx_offer_service_list when m_tx_offer_map is empty
///
/// Expected:
/// - no exception thrown when get_active_tx_offer_service_list is called
/// - tx_offer_list is empty
///
TEST_F(SDMapHandlerTxOfferServiceListTest, GetActiveTxOfferServiceListEmptyMap)
{
    // Initialize parameters
    tx_offer_list_t tx_offer_list_instance;
    tx_offer_list_t tx_offer_list_major;
    tx_offer_list_t tx_offer_list_minor;
    tx_offer_list_t tx_offer_list_specific;

    // Execute test
    EXPECT_NO_THROW(tx_offer_list_instance = m_map_handler.get_active_tx_offer_service_list(service_id,
                                                                                            ANY_INSTANCE,
                                                                                            major_ver,
                                                                                            minor_ver));
    EXPECT_NO_THROW(tx_offer_list_major = m_map_handler.get_active_tx_offer_service_list(service_id,
                                                                                         instance_id,
                                                                                         ANY_MAJOR,
                                                                                         minor_ver));
    EXPECT_NO_THROW(tx_offer_list_minor = m_map_handler.get_active_tx_offer_service_list(service_id,
                                                                                         instance_id,
                                                                                         major_ver,
                                                                                         ANY_MINOR));
    EXPECT_NO_THROW(tx_offer_list_specific = m_map_handler.get_active_tx_offer_service_list(service_id,
                                                                                            instance_id,
                                                                                            major_ver,
                                                                                            minor_ver));

    // Assertion
    EXPECT_TRUE(tx_offer_list_instance.empty());
    EXPECT_TRUE(tx_offer_list_major.empty());
    EXPECT_TRUE(tx_offer_list_minor.empty());
    EXPECT_TRUE(tx_offer_list_specific.empty());
}

///
/// @brief Tests get_active_tx_offer_service_list when instance_id is ANY_INSTANCE
///
/// Expected:
/// - no exception thrown when get_active_tx_offer_service_list is called
/// - tx_offer_list has size of 2
///
TEST_F(SDMapHandlerTxOfferServiceListTest, GetActiveTxOfferServiceListAnyInstance)
{
    // Initialize parameters
    // Different service
    offer_service_keys_s offer_key = {0x0063, instance_id, major_ver};
    tx_offer_minor_map_t tx_offer_minor_map;
    tx_offer_minor_map[minor_ver]                                       = std::make_shared<tx_offer_service>(app_name,
                                                                       service_id,
                                                                       instance_id,
                                                                       major_ver,
                                                                       minor_ver);
    m_map_handler.m_tx_offer_map[offer_key]                             = tx_offer_minor_map;
    m_map_handler.m_tx_offer_map[offer_key][minor_ver]->m_service_phase = service_phase::MAIN;

    // Same service, INITIAL_WAIT phase
    offer_service_keys_s offer_key_init = {service_id, 0x0012, major_ver};
    tx_offer_minor_map_t tx_offer_minor_map_init;
    tx_offer_minor_map_init[minor_ver]           = std::make_shared<tx_offer_service>(app_name,
                                                                            service_id,
                                                                            instance_id,
                                                                            major_ver,
                                                                            minor_ver);
    m_map_handler.m_tx_offer_map[offer_key_init] = tx_offer_minor_map_init;
    m_map_handler.m_tx_offer_map[offer_key_init][minor_ver]->m_service_phase = service_phase::INITIAL_WAIT;

    // Same service, MAIN phase
    offer_service_keys_s offer_key_main = {service_id, 0x0013, major_ver};
    tx_offer_minor_map_t tx_offer_minor_map_main;
    tx_offer_minor_map_main[minor_ver]           = std::make_shared<tx_offer_service>(app_name,
                                                                            service_id,
                                                                            instance_id,
                                                                            major_ver,
                                                                            minor_ver);
    m_map_handler.m_tx_offer_map[offer_key_main] = tx_offer_minor_map_main;
    m_map_handler.m_tx_offer_map[offer_key_main][minor_ver]->m_service_phase = service_phase::MAIN;

    // Same service, REPETITION phase
    offer_service_keys_s offer_key_rep = {service_id, 0x0014, major_ver};
    tx_offer_minor_map_t tx_offer_minor_map_rep;
    tx_offer_minor_map_rep[minor_ver]           = std::make_shared<tx_offer_service>(app_name,
                                                                           service_id,
                                                                           instance_id,
                                                                           major_ver,
                                                                           minor_ver);
    m_map_handler.m_tx_offer_map[offer_key_rep] = tx_offer_minor_map_rep;
    m_map_handler.m_tx_offer_map[offer_key_rep][minor_ver]->m_service_phase = service_phase::REPETITION;

    // Execute test
    EXPECT_NO_THROW(
        tx_offer_list = m_map_handler.get_active_tx_offer_service_list(service_id, ANY_INSTANCE, major_ver, minor_ver));

    // Assertion
    EXPECT_EQ(tx_offer_list.size(), 2);
}

///
/// @brief Tests that get_active_tx_offer_service_list returns a non-empty list
/// when tx offer is in map and service phase is either in MAIN or REPETITION
///
/// Expected:
/// - get_active_tx_offer_service_list() will return a non-empty list for valid parameters and service phase is in MAIN
/// - get_active_tx_offer_service_list() will return a non-empty list for valid parameters and service phase is in REPETITION
/// - get_active_tx_offer_service_list() will return an empty list for valid parameters and service phase is in INITIAL_WAIT
///
TEST_F(SDMapHandlerTxOfferServiceListTest, GetActiveTxOfferServiceListSpecificInstance)
{
    std::shared_ptr<tx_offer_service> tx_offer = std::make_shared<tx_offer_service>(app_name,
                                                                                    service_id,
                                                                                    instance_id,
                                                                                    major_ver,
                                                                                    minor_ver);
    m_map_handler.add_tx_offer_service(service_id, instance_id, major_ver, minor_ver, tx_offer);

    {
        // Test function when service phase is at service_phase::MAIN
        tx_offer->m_service_phase = service_phase::MAIN;
        EXPECT_FALSE(
            m_map_handler.get_active_tx_offer_service_list(service_id, instance_id, major_ver, minor_ver).empty());
    }
    {
        // Test function when service phase is at service_phase::REPETITION
        tx_offer->m_service_phase = service_phase::REPETITION;
        EXPECT_FALSE(
            m_map_handler.get_active_tx_offer_service_list(service_id, instance_id, major_ver, minor_ver).empty());
    }
    {
        // Test function when service phase is at service_phase::INITIAL_WAIT
        tx_offer->m_service_phase = service_phase::INITIAL_WAIT;
        EXPECT_TRUE(
            m_map_handler.get_active_tx_offer_service_list(service_id, instance_id, major_ver, minor_ver).empty());
    }
}

///
/// @brief Tests that get_active_tx_offer_service_list returns an empty list when tx offer is not in map
///
/// Expected:
/// - get_active_tx_offer_service_list() will return an empty list
///
TEST_F(SDMapHandlerTxOfferServiceListTest, GetActiveTxOfferServiceListSpecificInstanceNotFound)
{
    std::shared_ptr<tx_offer_service> tx_offer = std::make_shared<tx_offer_service>(app_name,
                                                                                    service_id,
                                                                                    instance_id,
                                                                                    major_ver,
                                                                                    minor_ver);
    m_map_handler.add_tx_offer_service(service_id, instance_id, major_ver, minor_ver, tx_offer);
    tx_offer->m_service_phase = service_phase::MAIN;

    const service_id_t invalid_service_id{0x0065};

    EXPECT_TRUE(
        m_map_handler.get_active_tx_offer_service_list(invalid_service_id, instance_id, major_ver, minor_ver).empty());
}

///
/// @brief Tests get_active_tx_offer_service_list when minor_ver is ANY_MINOR
/// and tx offer is found and not found in map
/// Expected:
/// - no exception thrown when get_active_tx_offer_service_list is called
/// - tx_offer_list is empty when service_phase in INITIAL_WAIT
/// - tx_offer_list has size of 1 when service_phase in MAIN or in REPETITION
///
TEST_F(SDMapHandlerTxOfferServiceListTest, GetActiveTxOfferServiceListAnyMinor)
{
    // Initialize variables
    const int expected_size{1};

    // Initialize content of the map
    // Different service_id, service_phase at MAIN
    offer_service_keys_s diff_service_key = {0x0063, instance_id, major_ver};
    minor_version_t minor                 = 0x01;
    tx_offer_minor_map_t tx_offer_minor_map_service;
    tx_offer_minor_map_service[minor]              = std::make_shared<tx_offer_service>(app_name,
                                                                           service_id,
                                                                           instance_id,
                                                                           major_ver,
                                                                           minor_ver);
    m_map_handler.m_tx_offer_map[diff_service_key] = tx_offer_minor_map_service;
    m_map_handler.m_tx_offer_map[diff_service_key][minor]->m_service_phase = service_phase::MAIN;

    // Different instance_id, service_phase at MAIN
    offer_service_keys_s diff_instance_key = {service_id, 0x0012, major_ver};
    tx_offer_minor_map_t tx_offer_minor_map_instance;
    tx_offer_minor_map_instance[minor]              = std::make_shared<tx_offer_service>(app_name,
                                                                            service_id,
                                                                            instance_id,
                                                                            major_ver,
                                                                            minor_ver);
    m_map_handler.m_tx_offer_map[diff_instance_key] = tx_offer_minor_map_instance;
    m_map_handler.m_tx_offer_map[diff_instance_key][minor]->m_service_phase = service_phase::MAIN;

    // Different major_ver, service_phase at MAIN
    offer_service_keys_s diff_major_key = {service_id, instance_id, 0x03};
    tx_offer_minor_map_t tx_offer_minor_map_major;
    tx_offer_minor_map_major[minor]                                      = std::make_shared<tx_offer_service>(app_name,
                                                                         service_id,
                                                                         instance_id,
                                                                         major_ver,
                                                                         minor_ver);
    m_map_handler.m_tx_offer_map[diff_major_key]                         = tx_offer_minor_map_major;
    m_map_handler.m_tx_offer_map[diff_major_key][minor]->m_service_phase = service_phase::MAIN;

    // Match key, service_phase at INITIAL_WAIT
    offer_service_keys_s same_service_key = {service_id, instance_id, major_ver};
    tx_offer_minor_map_t tx_offer_minor_map_same;
    tx_offer_minor_map_service[minor]              = std::make_shared<tx_offer_service>(app_name,
                                                                           service_id,
                                                                           instance_id,
                                                                           major_ver,
                                                                           minor_ver);
    m_map_handler.m_tx_offer_map[same_service_key] = tx_offer_minor_map_service;
    m_map_handler.m_tx_offer_map[same_service_key][minor]->m_service_phase = service_phase::INITIAL_WAIT;

    // Execute test and Assertions
    EXPECT_NO_THROW(
        tx_offer_list = m_map_handler.get_active_tx_offer_service_list(service_id, instance_id, major_ver, ANY_MINOR));
    EXPECT_TRUE(tx_offer_list.empty());

    // Change tx_offer_service service_phase to MAIN
    m_map_handler.m_tx_offer_map[same_service_key][minor]->m_service_phase = service_phase::MAIN;

    EXPECT_NO_THROW(
        tx_offer_list = m_map_handler.get_active_tx_offer_service_list(service_id, instance_id, major_ver, ANY_MINOR));
    EXPECT_EQ(tx_offer_list.size(), expected_size);

    // Change tx_offer_service service_phase to REPETITION
    m_map_handler.m_tx_offer_map[same_service_key][minor]->m_service_phase = service_phase::REPETITION;

    EXPECT_NO_THROW(
        tx_offer_list = m_map_handler.get_active_tx_offer_service_list(service_id, instance_id, major_ver, ANY_MINOR));
    EXPECT_EQ(tx_offer_list.size(), expected_size);
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara