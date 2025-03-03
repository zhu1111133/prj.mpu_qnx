#include "gtest/gtest.h"

#define private public
#include "sd_validator.h"
#undef private

#include "ara/core/vector.h"

namespace ara
{
namespace com
{
namespace someip
{
bool m_throw_exception;
namespace testing
{
class SDValidateServiceEntryTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        // Initialize config
        config_manager::get_instance().services[service_instance] = std::make_shared<service_instance_config_s>();
        config_manager::get_instance().services[service_instance]->major_version.value        = major;
        config_manager::get_instance().services[service_instance]->minor_version.value        = minor;
        config_manager::get_instance().services[service_instance]->sd_config.src_ipv4_address = "192.168.1.10";
        config_manager::get_instance().services[service_instance]->sd_config.network_mask     = "224.244.224.245";
        config_manager::get_instance().services[service_instance]->eventgroups[eventgroup_id]
            = std::make_shared<eventgroup_config_s>();

        // Initialize entry
        m_entry                                  = std::make_shared<service_entry_impl>();
        m_entry->m_service_id                    = service_id;
        m_entry->m_instance_id                   = instance_id;
        m_entry->m_major_version_id              = major;
        m_entry->m_minor_version                 = minor;
        m_entry->m_first_option.m_num_of_options = 1;

        // Initialize options
        m_option_1             = std::make_shared<ip_option_impl>();
        m_option_1->m_type     = option_type::IPv4_ENDPOINT;
        m_option_1->m_port     = 117;
        m_option_1->m_length   = 0x0009;
        m_option_1->m_protocol = protocol_type::TCP;
        m_option_1->m_ip_address.emplace_back(192);
        m_option_1->m_ip_address.emplace_back(168);
        m_option_1->m_ip_address.emplace_back(0);
        m_option_1->m_ip_address.emplace_back(1);

        m_options.emplace_back(m_option_1);

        m_throw_exception = false;
    }

    virtual void TearDown() override
    {
        m_entry.reset();
        m_option_1.reset();
        m_options.clear();
        config_manager::get_instance().services.clear();

        m_throw_exception = false;
    }

    std::shared_ptr<service_entry_impl> m_entry;
    ara::core::Vector<option_ptr_t> m_options;
    std::shared_ptr<ip_option_impl> m_option_1;
    sd_map_handler& m_map_handler = sd_map_handler::get();

    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x8001};
    const major_version_t major{0x01};
    const minor_version_t minor{0x00000001};
    const eventgroup_id_t eventgroup_id{0x0001};
    service_instance_t service_instance{service_id, instance_id, major};
};

///
/// @brief Tests that FIND_SERVICE entry is valid when all configurations are
///        set
/// Expected:
/// - is_valid_find_service will return true
///
TEST_F(SDValidateServiceEntryTest, IsValidFindService)
{
    // Set entry_type
    m_entry->m_type = entry_type::FIND_SERVICE;

    // Perform Test
    EXPECT_TRUE(sd_validator::is_valid_find_service(m_entry, m_options));
}

///
/// @brief Tests that is_valid_find_service will return false when
///        entry is nullptr
///
/// Expected:
/// - No exception is thrown when is_valid_find_service is invoked
/// - is_valid is false
///
TEST_F(SDValidateServiceEntryTest, IsValidFindServiceEntryIsNull)
{
    // Initialize expected return
    bool is_valid{true};

    // Perform Test
    EXPECT_NO_THROW(is_valid = sd_validator::is_valid_find_service(nullptr, m_options));
    EXPECT_FALSE(is_valid);
}

///
/// @brief Tests that FIND_SERVICE entry is invalid when exception is thrown
///
/// Expected:
/// - is_valid_find_service will return false
///
TEST_F(SDValidateServiceEntryTest, IsValidFindServiceExceptionThrown)
{
    // Set entry_type
    m_entry->m_type = entry_type::FIND_SERVICE;

    // Make config_manager throw an exception
    m_throw_exception = true;

    // Perform Test
    EXPECT_FALSE(sd_validator::is_valid_find_service(m_entry, m_options));
}

///
/// @brief Tests that OFFER_SERVICE entry is valid when all configurations are
///        set
/// Expected:
/// - is_valid_offer_service will return true
///
TEST_F(SDValidateServiceEntryTest, IsValidOfferService)
{
    // Set entry_type
    m_entry->m_type = entry_type::OFFER_SERVICE;

    // Perform Test
    EXPECT_TRUE(sd_validator::is_valid_offer_service(m_entry, m_options));
}

///
/// @brief Tests that is_valid_offer_service will return false when
///        dynamic_pointer_cast fails for entry
///
/// Expected:
/// - is_valid_offer_service will return true
///
TEST_F(SDValidateServiceEntryTest, IsValidOfferServiceDynamicPointerCastFails)
{
    // Create dummy
    entry_ptr_t dummy_entry                      = std::make_shared<entry_impl>();
    dummy_entry->m_service_id                    = 0x0063;
    dummy_entry->m_instance_id                   = 0x8001;
    dummy_entry->m_major_version_id              = 0x01;
    dummy_entry->m_first_option.m_num_of_options = 1;
    dummy_entry->m_type                          = entry_type::OFFER_SERVICE;

    // Perform Test
    EXPECT_TRUE(sd_validator::is_valid_offer_service(dummy_entry, m_options));
}

///
/// @brief Tests that is_valid_offer_service will return false when
///        entry is nullptr
///
/// Expected:
/// - No exception is thrown when is_valid_offer_service is invoked
/// - is_valid is false
///
TEST_F(SDValidateServiceEntryTest, IsValidOfferServiceEntryIsNull)
{
    // Initialize expected return
    bool is_valid{true};

    // Perform Test
    EXPECT_NO_THROW(is_valid = sd_validator::is_valid_offer_service(nullptr, m_options));
    EXPECT_FALSE(is_valid);
}

///
/// @brief Tests that is_valid_offer_service will return false when
///        not matching the minor of rx_offer_service
///
/// Expected:
/// - No exception is thrown when is_valid_offer_service is invoked
/// - is_valid is false
///
TEST_F(SDValidateServiceEntryTest, IsValidOfferServiceMinorNotMatch)
{
    // Initialize constants
    std::shared_ptr<rx_offer_service> rx_offer = std::make_shared<rx_offer_service>();

    // Initialize expected return
    bool is_valid{true};

    // Set entry_type
    m_entry->m_type = entry_type::OFFER_SERVICE;

    // Perform Test
    m_map_handler.add_rx_offer_service(service_id, instance_id, major, minor, rx_offer);
    EXPECT_NO_THROW(is_valid = sd_validator::is_valid_offer_service(m_entry, m_options));
    EXPECT_FALSE(is_valid);
}

///
/// @brief Tests that OFFER_SERVICE entry is invalid when exception is thrown
///
/// Expected:
/// - is_valid_offer_service will return false
///
TEST_F(SDValidateServiceEntryTest, IsValidOfferServiceExceptionThrown)
{
    // Set entry_type
    m_entry->m_type = entry_type::OFFER_SERVICE;

    // Make config_manager throw an exception
    m_throw_exception = true;

    // Perform Test
    EXPECT_FALSE(sd_validator::is_valid_offer_service(m_entry, m_options));
}
class SDValidateEventgroupEntryTest : public ::testing::Test
{
protected:
    virtual void SetUp() override
    {
        // Initialize config
        config_manager::get_instance().services[service_instance] = std::make_shared<service_instance_config_s>();
        config_manager::get_instance().services[service_instance]->major_version.value        = major;
        config_manager::get_instance().services[service_instance]->minor_version.value        = minor;
        config_manager::get_instance().services[service_instance]->sd_config.src_ipv4_address = "192.168.1.10";
        config_manager::get_instance().services[service_instance]->sd_config.network_mask     = "224.244.224.245";
        config_manager::get_instance().services[service_instance]->eventgroups[eventgroup_id]
            = std::make_shared<eventgroup_config_s>();

        // Initialize entry
        m_entry                                  = std::make_shared<eventgroup_entry_impl>();
        m_entry->m_service_id                    = service_id;
        m_entry->m_instance_id                   = instance_id;
        m_entry->m_major_version_id              = major;
        m_entry->m_eventgroup_id                 = eventgroup_id;
        m_entry->m_first_option.m_num_of_options = 1;

        // Initialize options
        m_endpoint_option             = std::make_shared<ip_option_impl>();
        m_endpoint_option->m_type     = option_type::IPv4_ENDPOINT;
        m_endpoint_option->m_port     = 117;
        m_endpoint_option->m_length   = 0x0009;
        m_endpoint_option->m_protocol = protocol_type::TCP;
        m_endpoint_option->m_ip_address.emplace_back(192);
        m_endpoint_option->m_ip_address.emplace_back(168);
        m_endpoint_option->m_ip_address.emplace_back(0);
        m_endpoint_option->m_ip_address.emplace_back(1);

        m_multicast_option             = std::make_shared<ip_option_impl>();
        m_multicast_option->m_type     = option_type::IPv4_MULTICAST;
        m_multicast_option->m_port     = 701;
        m_multicast_option->m_length   = 0x0009;
        m_multicast_option->m_protocol = protocol_type::UDP;
        m_multicast_option->m_ip_address.emplace_back(224);
        m_multicast_option->m_ip_address.emplace_back(0);
        m_multicast_option->m_ip_address.emplace_back(0);
        m_multicast_option->m_ip_address.emplace_back(1);

        m_throw_exception = false;
    }

    virtual void TearDown() override
    {
        m_entry.reset();
        m_endpoint_option.reset();
        m_multicast_option.reset();
        m_options.clear();
        config_manager::get_instance().services.clear();

        m_throw_exception = false;
    }

    std::shared_ptr<eventgroup_entry_impl> m_entry;
    ara::core::Vector<option_ptr_t> m_options;
    std::shared_ptr<ip_option_impl> m_endpoint_option, m_multicast_option;

    const service_id_t service_id{0x0063};
    const instance_id_t instance_id{0x8001};
    const major_version_t major{0x01};
    const minor_version_t minor{0x00000001};
    const eventgroup_id_t eventgroup_id{0x0001};
    service_instance_t service_instance{service_id, instance_id, major};
};

///
/// @brief Tests that SUBS_EVENT_GRP entry is valid when all configurations are
///        set
/// Expected:
/// - is_valid_subscribe will return true
///
TEST_F(SDValidateEventgroupEntryTest, IsValidSubscribe)
{
    // Set entry_type
    m_entry->m_type = entry_type::SUBS_EVENT_GRP;

    // Set endpoint option
    m_options.emplace_back(m_endpoint_option);

    // Perform Test
    EXPECT_TRUE(sd_validator::is_valid_subscribe(m_entry, m_options));
}

///
/// @brief Tests that is_valid_subscribe will return false when
///        entry is nullptr
///
/// Expected:
/// - No exception is thrown when is_valid_subscribe is invoked
/// - is_valid is false
///
TEST_F(SDValidateEventgroupEntryTest, IsValidSubscribeEntryIsNull)
{
    // Initialize expected return
    bool is_valid{true};

    // Perform Test
    EXPECT_NO_THROW(is_valid = sd_validator::is_valid_subscribe(nullptr, m_options));
    EXPECT_FALSE(is_valid);
}

///
/// @brief Tests that SUBS_EVENT_GRP entry is invalid when exception is thrown
///
/// Expected:
/// - is_valid_subscribe will return false
///
TEST_F(SDValidateEventgroupEntryTest, IsValidSubscribeExceptionThrown)
{
    // Set entry_type
    m_entry->m_type = entry_type::SUBS_EVENT_GRP;

    // Set endpoint option
    m_options.emplace_back(m_endpoint_option);

    // Make config_manager throw an exception
    m_throw_exception = true;

    // Perform Test
    EXPECT_FALSE(sd_validator::is_valid_subscribe(m_entry, m_options));
}

///
/// @brief Tests that SUBS_EVENT_GRP_ACK entry is valid when all configurations are
///        set
/// Expected:
/// - is_valid_subscribe_ack_nack will return true
///
TEST_F(SDValidateEventgroupEntryTest, IsValidSubscribeAckNack)
{
    // Set entry_type
    m_entry->m_type = entry_type::SUBS_EVENT_GRP_ACK;

    // Set multicast option
    m_options.emplace_back(m_multicast_option);

    // Perform Test
    EXPECT_TRUE(sd_validator::is_valid_subscribe_ack_nack(m_entry, m_options));
}

///
/// @brief Tests that is_valid_subscribe_ack_nack will return false when
///        entry is nullptr
///
/// Expected:
/// - No exception is thrown when is_valid_subscribe_ack_nack is invoked
/// - is_valid is false
///
TEST_F(SDValidateEventgroupEntryTest, IsValidSubscribeAckNackEntryIsNull)
{
    // Initialize expected return
    bool is_valid{true};

    // Perform Test
    EXPECT_NO_THROW(is_valid = sd_validator::is_valid_subscribe_ack_nack(nullptr, m_options));
    EXPECT_FALSE(is_valid);
}

///
/// @brief Tests that SUBS_EVENT_GRP_ACK entry is invalid when exception is thrown
///
/// Expected:
/// - is_valid_subscribe_ack_nack will return false
///
TEST_F(SDValidateEventgroupEntryTest, IsValidSubscribeAckNackExceptionThrown)
{
    // Set entry_type
    m_entry->m_type = entry_type::SUBS_EVENT_GRP_ACK;

    // Set multicast option
    m_options.emplace_back(m_multicast_option);

    // Make config_manager throw an exception
    m_throw_exception = true;

    // Perform Test
    EXPECT_FALSE(sd_validator::is_valid_subscribe_ack_nack(m_entry, m_options));
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
