//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#define private public
//#define protected public
#include "config_storer.h"
//#undef protected
#undef private

#include "gtest/gtest.h"
#include <cstdlib>
#include <ctime>

namespace ara
{
namespace com
{
namespace someip
{
namespace testing
{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer
///
///         .. doxygengroup:: ConfigStorer_Test_Cases
///             :project: VRTE
///
/// @endverbatim
class ConfigStorerTest : public ::testing::Test
{
public:
protected:
    std::shared_ptr<ara::com::someip::someip_config_s> aa_config_local
        = std::make_shared<ara::com::someip::someip_config_s>();
    std::shared_ptr<ara::com::someip::someip_config_s> sd_config_local
        = std::make_shared<ara::com::someip::someip_config_s>();

    virtual void SetUp() override
    {
    }

    virtual void TearDown() override
    {
    }
};

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkInitConfiguration
///     :status: accepted
///     :tags: test_interface
///     :tests: CUSTOM_PARAM_SOMEIP_00001, SC_DSOMEIP_LIB, SC_DSOMEIP_CFG_MNGR_LIB
///
///     **Test Case:**
///
///     Tests the behavior of init_configuration() when
///     passing AA and SD config types
///
///     **Expected Result:**
///
///     - m_config_type matches the type passed to init_configuration()
///     - default values for config top-level values are set correctly for AA and SD
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkInitConfiguration)
{
    config_storer m_config_storer(aa_config_local);
    e_config_app config_type = e_config_app::AA;
    m_config_storer.init_configuration(config_type);
    EXPECT_EQ(m_config_storer.m_config_type, e_config_app::AA);
    EXPECT_EQ(m_config_storer.m_config->m_method_response_timeout, D_CONFIG_METHOD_RESPONSE_TIMEOUT_DEF);

    config_storer m_config_storer_sd(sd_config_local);
    config_type = e_config_app::SD;
    m_config_storer_sd.init_configuration(config_type);
    EXPECT_EQ(m_config_storer_sd.m_config_type, e_config_app::SD);
    EXPECT_EQ(m_config_storer_sd.m_config->m_method_response_timeout, static_cast<uint32_t>(0));
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkInitApplication
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of init_application()
///
///     **Expected Result:**
///
///     - m_app_cfg is initialized
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkInitApplication)
{
    config_storer m_config_storer(aa_config_local);
    m_config_storer.init_application();
    EXPECT_NE(m_config_storer.m_app_cfg, nullptr);
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkInitClientDefs
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of init_client_defs()
///
///     **Expected Result:**
///
///     - m_client_def is initialized
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkInitClientDefs)
{
    config_storer m_config_storer(aa_config_local);
    m_config_storer.init_client_defs();
    EXPECT_NE(m_config_storer.m_client_def, nullptr);
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkAddApplicationValue
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of add_application_value() when
///     testing valid and invalid parameter names
///
///     **Expected Result:**
///
///     - valid parameter names will be added and will return True
///     - parameter values with valid parameter names will match the container value
///     - invalid parameter names will not be added and will return False
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkAddApplicationValue)
{
    config_storer m_config_storer(aa_config_local);
    m_config_storer.init_application();
    m_config_storer.init_client_defs();
    EXPECT_NE(m_config_storer.m_app_cfg, nullptr);

    ara::core::StringView name = "name";
    EXPECT_TRUE(m_config_storer.add_application_value(name, "application_name"));
    EXPECT_EQ(m_config_storer.m_app_cfg->name, "application_name");

    name = "client_id";
    EXPECT_TRUE(m_config_storer.add_application_value(name, "0xbbe"));
    EXPECT_EQ(m_config_storer.m_client_def->client_id, 3006);

    name = "service_id";
    EXPECT_TRUE(m_config_storer.add_application_value(name, "0xbac"));
    EXPECT_EQ(m_config_storer.m_client_def->service_id, 2988);

    name = "instance_id";
    EXPECT_TRUE(m_config_storer.add_application_value(name, "0x09"));
    EXPECT_EQ(m_config_storer.m_client_def->instance_id, 9);

    name = "major";
    EXPECT_TRUE(m_config_storer.add_application_value(name, "0x0a"));
    EXPECT_EQ(m_config_storer.m_client_def->major_version, 10);

    name = "minor";
    EXPECT_TRUE(m_config_storer.add_application_value(name, "0xabc"));
    EXPECT_EQ(m_config_storer.m_client_def->minor_version, 2748);

    name = "method_id";
    EXPECT_TRUE(m_config_storer.add_application_value(name, "0x04"));
    EXPECT_EQ(m_config_storer.m_client_def->method_ids[m_config_storer.m_client_def->method_ids.size() - 1], 4);

    name = "name_id";
    EXPECT_FALSE(m_config_storer.add_application_value(name, "0x21"));
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkAddApplicationClientDef
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of add_application_client_def() when
///     1 client_ids containing 2 method_ids exist
///
///     **Expected Result:**
///
///     - client_ids map size is 1 and will return True
///     - client_ids map value size is 2
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkAddApplicationClientDef)
{
    config_storer m_config_storer(aa_config_local);
    m_config_storer.init_application();
    m_config_storer.init_client_defs();
    EXPECT_EQ(m_config_storer.m_app_cfg->client_ids.size(), 0);
    m_config_storer.m_client_def->service_id  = 1;
    m_config_storer.m_client_def->instance_id = 2;
    m_config_storer.m_client_def->client_id   = 3;
    m_config_storer.m_client_def->method_ids.push_back(10);
    m_config_storer.m_client_def->method_ids.push_back(11);
    EXPECT_TRUE(m_config_storer.add_application_client_def());
    EXPECT_EQ(m_config_storer.m_app_cfg->client_ids.size(), 1);
    EXPECT_EQ(m_config_storer.m_app_cfg->client_ids.begin()->second.size(), 2);
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkAddApplicationClientDef_False
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of add_application_client_def() when
///     no client_ids exist
///
///     **Expected Result:**
///
///     - client_ids map size is 0 and will return False
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkAddApplicationClientDef_False)
{
    config_storer m_config_storer(aa_config_local);
    m_config_storer.init_application();
    m_config_storer.init_client_defs();
    EXPECT_EQ(m_config_storer.m_app_cfg->client_ids.size(), 0);
    EXPECT_FALSE(m_config_storer.add_application_client_def());
    EXPECT_EQ(m_config_storer.m_app_cfg->client_ids.size(), 0);
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkStoreApplication
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of store_application() when
///     1 application name exists
///
///     **Expected Result:**
///
///     - existing application name is added in m_applications
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkStoreApplication)
{
    config_storer m_config_storer(aa_config_local);
    m_config_storer.init_application();
    m_config_storer.m_app_cfg->name = "test_name";
    m_config_storer.store_application();
    bool found = false;
    for (auto const& it : m_config_storer.m_config->m_applications)
    {
        if (it.first == "test_name")
        {
            found = true;
        }
    }
    EXPECT_TRUE(found);
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkInitServices
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of init_services() when
///     passing a valid service type
///
///     **Expected Result:**
///
///     - m_srv_cfg is initialized
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkInitServices)
{
    config_storer m_config_storer(aa_config_local);
    m_config_storer.init_services(service_type::SERVICES);
    EXPECT_NE(m_config_storer.m_srv_cfg, nullptr);
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkAddServiceValue
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of add_services_value() when
///     testing valid and invalid parameter names
///
///     **Expected Result:**
///
///     - valid parameter names will be added and will return True
///     - parameter values with valid parameter names will match the container value
///     - invalid parameter names will not be added and will return False
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkAddServiceValue)
{
    config_storer m_config_storer(aa_config_local);
    m_config_storer.init_services(service_type::SERVICES);
    EXPECT_NE(m_config_storer.m_srv_cfg, nullptr);
    m_config_storer.m_srv_cfg->major_version.is_set = false;
    m_config_storer.m_srv_cfg->minor_version.is_set = false;
    m_config_storer.m_srv_cfg->ttl.is_set           = false;

    ara::core::StringView name = "service_id";
    EXPECT_TRUE(m_config_storer.add_services_value(name, "0x14"));
    EXPECT_EQ(m_config_storer.m_srv_cfg->service_id, 20);

    name = "instance_id";
    EXPECT_TRUE(m_config_storer.add_services_value(name, "0x13"));
    EXPECT_EQ(m_config_storer.m_srv_cfg->instance_id, 19);

    name = "major";
    EXPECT_TRUE(m_config_storer.add_services_value(name, "123"));
    EXPECT_EQ(m_config_storer.m_srv_cfg->major_version.value, 123);
    EXPECT_TRUE(m_config_storer.m_srv_cfg->major_version.is_set);

    name = "minor";
    EXPECT_TRUE(m_config_storer.add_services_value(name, "1234"));
    EXPECT_EQ(m_config_storer.m_srv_cfg->minor_version.value, 1234);
    EXPECT_TRUE(m_config_storer.m_srv_cfg->minor_version.is_set);

    m_config_storer.m_config_type = e_config_app::SD;
    name                          = "offer_ttl";
    EXPECT_TRUE(m_config_storer.add_services_value(name, "0x13"));
    EXPECT_EQ(m_config_storer.m_srv_cfg->ttl.value, 19);
    EXPECT_TRUE(m_config_storer.m_srv_cfg->ttl.is_set);

    m_config_storer.m_config_type = e_config_app::AA;
    EXPECT_FALSE(m_config_storer.add_services_value(name, "0x0"));
    EXPECT_NE(m_config_storer.m_srv_cfg->ttl.value, 0);

    m_config_storer.m_srv_cfg->ttl.is_set = false;
    name                                  = "find_ttl";
    EXPECT_TRUE(m_config_storer.add_services_value(name, "0xEA"));
    EXPECT_EQ(m_config_storer.m_srv_cfg->ttl.value, 234);
    EXPECT_TRUE(m_config_storer.m_srv_cfg->ttl.is_set);

    m_config_storer.m_config_type = e_config_app::SD;
    EXPECT_FALSE(m_config_storer.add_services_value(name, "0x0"));

    name                          = "cyclic_offer";
    m_config_storer.m_config_type = e_config_app::SD;
    EXPECT_TRUE(m_config_storer.add_services_value(name, "12.0"));
    EXPECT_EQ(m_config_storer.m_srv_cfg->cyclic_offer_delay.value, 12000);

    m_config_storer.m_config_type = e_config_app::AA;
    EXPECT_FALSE(m_config_storer.add_services_value(name, "0x0"));
    EXPECT_NE(m_config_storer.m_srv_cfg->cyclic_offer_delay.value, 0);

    name = "static_sd_enable";
    EXPECT_TRUE(m_config_storer.add_services_value(name, "false"));
    EXPECT_EQ(m_config_storer.m_srv_cfg->static_sd_enabled, false);
    EXPECT_EQ(m_config_storer.m_config_type, e_config_app::AA);

    name = "protocol";
    EXPECT_FALSE(m_config_storer.add_services_value(name, "tcp"));
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkInitVlans
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of init_services_vlan()
///
///     **Expected Result:**
///
///     - m_delay_cfg is initialized
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkInitServicesVlan)
{
    config_storer m_config_storer(aa_config_local);
    m_config_storer.init_services_vlan();
    EXPECT_NE(m_config_storer.m_vlan, nullptr);
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkStoreServicesVlan
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of store_services_vlan().
///
///     **Expected Result:**
///
///     - the m_vlan value is added to m_srv_cfg->vlans.
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkStoreServicesVlan)
{
    config_storer m_config_storer(aa_config_local);
    m_config_storer.init_services(service_type::SERVICES);
    EXPECT_NE(m_config_storer.m_srv_cfg, nullptr);
    m_config_storer.m_vlan = std::make_shared<vlans_element_s>();
    const ara::core::String IP_ADDR{"1.2.3.4"};
    constexpr ara::com::someip::port_t TCP_PORT{1337};
    constexpr ara::com::someip::port_t UDP_PORT{31337};
    m_config_storer.m_vlan->src_ports.ip_addr  = IP_ADDR;
    m_config_storer.m_vlan->src_ports.tcp_port = TCP_PORT;
    m_config_storer.m_vlan->src_ports.udp_port = UDP_PORT;
    m_config_storer.store_services_vlan();
    auto vlan = m_config_storer.m_srv_cfg->vlans.cbegin();
    EXPECT_EQ(vlan->src_ports.ip_addr, IP_ADDR);
    EXPECT_EQ(vlan->src_ports.tcp_port, TCP_PORT);
    EXPECT_EQ(vlan->src_ports.udp_port, UDP_PORT);
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkAddServiceVlanValue
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of add_services_vlan_value when
///     testing valid and invalid parameter names
///
///     **Expected Result:**
///
///     - valid parameter names will be added and will return True
///     - parameter values with valid parameter names will match the container value
///     - invalid parameter names will not be added and will return False
///     - invalid parameter values will reset the value to default and will return False
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkAddServiceVlanValue)
{
    config_storer m_config_storer(aa_config_local);
    m_config_storer.init_services_vlan();
    EXPECT_NE(m_config_storer.m_vlan, nullptr);

    ara::core::StringView name = "udp_collection_buffer_size_threshold";
    EXPECT_TRUE(m_config_storer.add_services_vlan_value(name, "0x12"));
    EXPECT_EQ(m_config_storer.m_vlan->accumulation_buffer_size, 18);
    EXPECT_EQ(m_config_storer.m_config_type, e_config_app::AA);
    ara::core::StringView wrong_name = ara::core::String(name) + ara::core::String("_wrong");
    EXPECT_FALSE(m_config_storer.add_services_vlan_value(wrong_name, "0x12"));
    EXPECT_FALSE(m_config_storer.add_services_vlan_value(name, "abc"));
    EXPECT_EQ(m_config_storer.m_vlan->accumulation_buffer_size, D_CONFIG_UDP_BUFFER_SIZE_TRESH_DEF);
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkInitServicesInitialOfferFind
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of init_services_initial_offer_find()
///
///     **Expected Result:**
///
///     - m_delay_cfg is initialized
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkInitServicesInitialOfferFind)
{
    config_storer m_config_storer(aa_config_local);
    m_config_storer.init_services_initial_offer_find();
    EXPECT_NE(m_config_storer.m_delay_cfg, nullptr);
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkAddServicesMethodValue
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of add_services_method_value() when
///     testing valid and invalid parameter names
///
///     **Expected Result:**
///
///     - valid parameter names will be added and will return True
///     - parameter values with valid parameter names will match the container value
///     - invalid parameter names will not be added and will return False
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkAddServicesMethodValue)
{
    config_storer m_config_storer(aa_config_local);
    m_config_storer.init_services_method();

    ara::core::StringView name = "method_id";
    EXPECT_TRUE(m_config_storer.add_services_method_value(name, "0x21"));
    EXPECT_EQ(m_config_storer.m_method->method_id, 33);

    name = "is_field";
    EXPECT_TRUE(m_config_storer.add_services_method_value(name, "true"));
    EXPECT_EQ(m_config_storer.m_method->is_field, true);

    EXPECT_FALSE(m_config_storer.add_services_method_value(name, "IsNotTrue"));

    name = "is_reliable";
    EXPECT_TRUE(m_config_storer.add_services_method_value(name, "false"));
    EXPECT_EQ(m_config_storer.m_method->is_reliable, false);

    name = "method_burstSize_response";
    EXPECT_TRUE(m_config_storer.add_services_method_value(name, "0x3E8"));
    EXPECT_EQ(m_config_storer.m_method->tp_burst_size, 0x3E8);

    name = "method_burstSize_request";
    EXPECT_TRUE(m_config_storer.add_services_method_value(name, "0x10"));
    EXPECT_EQ(m_config_storer.m_method->tp_burst_size, 0x10);

    name = "method_maximum_segment_length_response";
    EXPECT_TRUE(m_config_storer.add_services_method_value(name, "76"));
    EXPECT_EQ(m_config_storer.m_method->tp_max_segment_len, 64);

    name = "method_maximum_segment_length_request";
    EXPECT_TRUE(m_config_storer.add_services_method_value(name, "0x2C"));
    EXPECT_EQ(m_config_storer.m_method->tp_max_segment_len, 32);

    name = "method_separation_time_response";
    EXPECT_TRUE(m_config_storer.add_services_method_value(name, "10"));
    EXPECT_EQ(m_config_storer.m_method->tp_separation_time.value, 10000);

    name = "method_separation_time_request";
    EXPECT_TRUE(m_config_storer.add_services_method_value(name, "811"));
    EXPECT_EQ(m_config_storer.m_method->tp_separation_time.value, 811000);

    name = "udp_collection_trigger";
    EXPECT_TRUE(m_config_storer.add_services_method_value(name, "0x1"));
    EXPECT_EQ(m_config_storer.m_method->accumulation_trigger, 1);

    name = "udp_collection_buffer_timeout";
    EXPECT_TRUE(m_config_storer.add_services_method_value(name, "987"));
    EXPECT_EQ(m_config_storer.m_method->accumulation_timeout.value, 987000);

    name = "repetition_min";
    EXPECT_FALSE(m_config_storer.add_services_method_value(name, "2"));
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkAddsServicesInitialOfferFindValue
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of add_services_initial_offer_find_value() when
///     testing valid and invalid parameter names
///
///     **Expected Result:**
///
///     - valid parameter names will be added and will return True
///     - parameter values with valid parameter names will match the container value
///     - repetitions_max is_set member will be set to True
///     - invalid parameter names will not be added and will return False
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkAddsServicesInitialOfferFindValue)
{
    config_storer m_config_storer(aa_config_local);
    m_config_storer.init_services_initial_offer_find();
    m_config_storer.m_delay_cfg->repetitions_max.is_set = false;

    ara::core::StringView name = "minimum";
    EXPECT_TRUE(m_config_storer.add_services_initial_offer_find_value(name, "200"));
    EXPECT_EQ(m_config_storer.m_delay_cfg->minimum_delay.value, 200000);

    name = "maximum";
    EXPECT_TRUE(m_config_storer.add_services_initial_offer_find_value(name, "300"));
    EXPECT_EQ(m_config_storer.m_delay_cfg->maximum_delay.value, 300000);

    name = "repetition_base";
    EXPECT_TRUE(m_config_storer.add_services_initial_offer_find_value(name, "400"));
    EXPECT_EQ(m_config_storer.m_delay_cfg->repetitions_base.value, 400000);

    name = "repetition_max";
    EXPECT_TRUE(m_config_storer.add_services_initial_offer_find_value(name, "9"));
    EXPECT_EQ(m_config_storer.m_delay_cfg->repetitions_max.value, 9);
    EXPECT_TRUE(m_config_storer.m_delay_cfg->repetitions_max.is_set);

    EXPECT_FALSE(m_config_storer.add_services_initial_offer_find_value(name, "300"));

    name = "repetition_min";
    EXPECT_FALSE(m_config_storer.add_services_initial_offer_find_value(name, "2"));
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkStoreServicesInitialOfferFind
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of store_services_initial_offer_find() when
///     maximum delay > minimum delay and vice versa
///
///     **Expected Result:**
///
///     - values are set as configured when maximum > minimum
///     - values are set to 0 when maximum < minimum
///     - will always return True
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkStoreServicesInitialOfferFind)
{
    config_storer m_config_storer(aa_config_local);
    m_config_storer.init_services(service_type::SERVICES);
    m_config_storer.init_services_initial_offer_find();
    m_config_storer.m_delay_cfg->minimum_delay.value = 100;
    m_config_storer.m_delay_cfg->maximum_delay.value = 1000;
    EXPECT_TRUE(m_config_storer.store_services_initial_offer_find());
    EXPECT_EQ(m_config_storer.m_srv_cfg->initial_delay.minimum_delay.value,
              m_config_storer.m_delay_cfg->minimum_delay.value);
    EXPECT_EQ(m_config_storer.m_srv_cfg->initial_delay.maximum_delay.value,
              m_config_storer.m_delay_cfg->maximum_delay.value);

    m_config_storer.m_delay_cfg->minimum_delay.value = 1000;
    m_config_storer.m_delay_cfg->maximum_delay.value = 100;
    EXPECT_TRUE(m_config_storer.store_services_initial_offer_find());
    EXPECT_EQ(m_config_storer.m_srv_cfg->initial_delay.minimum_delay.value, 0);
    EXPECT_EQ(m_config_storer.m_srv_cfg->initial_delay.maximum_delay.value, 0);
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkAddServicesRequestResponseValue
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of add_services_request_response_value() when
///     testing valid and invalid parameter names
///
///     **Expected Result:**
///
///     - valid parameter names will be added and will return True
///     - valid parameter values with valid parameter names will match the container value
///     - invalid parameter values with valid parameter names return False
///     - invalid parameter names will not be added and will return False
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkAddServicesRequestResponseValue)
{
    config_storer m_config_storer(aa_config_local);
    m_config_storer.init_services(service_type::SERVICES);

    ara::core::StringView name = "minimum";
    EXPECT_TRUE(m_config_storer.add_services_request_response_value(name, "155"));
    EXPECT_EQ(m_config_storer.m_srv_cfg->response_delay.minimum_delay.value, 155000);

    name = "maximum";
    EXPECT_TRUE(m_config_storer.add_services_request_response_value(name, "555"));
    EXPECT_EQ(m_config_storer.m_srv_cfg->response_delay.maximum_delay.value, 555000);

    EXPECT_FALSE(m_config_storer.add_services_request_response_value(name, "70000000000"));

    name = "middle";
    EXPECT_FALSE(m_config_storer.add_services_request_response_value(name, "355"));
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkAddServicesSrcAddress
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of add_services_src_address() when
///     testing unicast and multicast values
///
///     **Expected Result:**
///
///     - will return True for both unicast and multicast
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkAddServicesSrcAddress)

{
    config_storer m_config_storer(aa_config_local);
    m_config_storer.init_services_vlan();

    const char* value = "192.168.111.11";

    EXPECT_TRUE(m_config_storer.add_services_src_address(value));

    value = "255.255.255.255";

    EXPECT_TRUE(m_config_storer.add_services_src_address(value));
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkAddServicesSdValue
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of add_services_src_port_value() when
///     testing valid and invalid parameter names
///
///     **Expected Result:**
///
///     - valid parameter names will be added and will return True
///     - valid parameter values with valid parameter names will match the container value
///     - invalid parameter names will not be added and will return False
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkAddServicesSdValue)
{
    config_storer m_config_storer(aa_config_local);
    m_config_storer.init_services_vlan();

    ara::core::StringView name = "src_unreliable_port";
    EXPECT_TRUE(m_config_storer.add_services_src_port_value(name, "0x13F7"));
    EXPECT_EQ(m_config_storer.m_vlan->src_ports.udp_port, 5111);

    name = "src_reliable_port";
    EXPECT_TRUE(m_config_storer.add_services_src_port_value(name, "0x1401"));
    EXPECT_EQ(m_config_storer.m_vlan->src_ports.tcp_port, 5121);

    name = "src_port";
    EXPECT_FALSE(m_config_storer.add_services_src_port_value(name, "0x213"));
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkAddServicesKeepAliveValue
///     :status: accepted
///     :tests: TPS_MANI_03280__SOMEIP_00002
///
///     **Test Case:**
///
///     Tests the behavior of add_services_keep_alive_value() when
///     testing valid and invalid parameter names
///
///     **Expected Result:**
///
///     - valid parameter names will be added and will return True
///     - valid parameter values with valid parameter names will match the container value
///     - invalid parameter names will not be added and will return False
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkAddServicesKeepAliveValue)
{
    config_storer m_config_storer(aa_config_local);
    m_config_storer.init_services_vlan();

    ara::core::StringView name = "interval";
    EXPECT_TRUE(m_config_storer.add_services_keep_alive_value(name, "1"));
    EXPECT_EQ(m_config_storer.m_vlan->keep_alive.interval, 1);
    EXPECT_FALSE(m_config_storer.add_services_keep_alive_value(name, "0"));

    name = "probes_max";
    EXPECT_TRUE(m_config_storer.add_services_keep_alive_value(name, "1"));
    EXPECT_EQ(m_config_storer.m_vlan->keep_alive.probes_max, 1);
    EXPECT_FALSE(m_config_storer.add_services_keep_alive_value(name, "0"));

    name = "enable";
    EXPECT_TRUE(m_config_storer.add_services_keep_alive_value(name, "false"));
    EXPECT_EQ(m_config_storer.m_vlan->keep_alive.enable, false);
    EXPECT_FALSE(m_config_storer.add_services_keep_alive_value(name, "0x1234"));

    name = "time";
    EXPECT_TRUE(m_config_storer.add_services_keep_alive_value(name, "1"));
    EXPECT_EQ(m_config_storer.m_vlan->keep_alive.time, 1);
    EXPECT_FALSE(m_config_storer.add_services_keep_alive_value(name, "0"));

    name = "keep_alive";
    EXPECT_FALSE(m_config_storer.add_services_keep_alive_value(name, "false"));
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkAddServicesSrcPortValue
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of add_services_sd_value() when
///     testing valid and invalid parameter names
///
///     **Expected Result:**
///
///     - valid parameter names will be added and will return True
///     - valid parameter values with valid parameter names will match the container value
///     - invalid parameter values with valid parameter names return False
///     - invalid parameter names will not be added and will return False
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkAddServicesSrcPortValue)
{
    config_storer m_config_storer(aa_config_local);
    m_config_storer.init_services_vlan();

    ara::core::StringView name = "sd_src_ipv4_address";
    EXPECT_TRUE(m_config_storer.add_services_sd_value(name, "123.123.123.10"));
    EXPECT_EQ(m_config_storer.m_vlan->sd_config.src_ipv4_address, "123.123.123.10");

    name = "sd_dst_ipv4_multicast_address";
    EXPECT_TRUE(m_config_storer.add_services_sd_value(name, "231.231.231.01"));
    EXPECT_EQ(m_config_storer.m_vlan->sd_config.dst_ipv4_multicast_address, "231.231.231.01");

    name = "sd_port";
    EXPECT_TRUE(m_config_storer.add_services_sd_value(name, "0xC27"));
    EXPECT_EQ(m_config_storer.m_vlan->sd_config.port, 3111);

    EXPECT_FALSE(m_config_storer.add_services_sd_value(name, "60000000000"));

    name = "network_mask";
    EXPECT_TRUE(m_config_storer.add_services_sd_value(name, "255.255.255.0"));
    EXPECT_EQ(m_config_storer.m_vlan->sd_config.network_mask, "255.255.255.0");

    name = "other_port";
    EXPECT_FALSE(m_config_storer.add_services_sd_value(name, "0xC24"));
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkInitServiceSstaticSdDstList
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of init_services_static_sd_dst_list()
///
///     **Expected Result:**
///
///     - m_endpoint is initialized
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkInitServiceSstaticSdDstList)
{
    config_storer m_config_storer(aa_config_local);
    m_config_storer.init_services_static_sd_dst_list();
    EXPECT_NE(m_config_storer.m_endpoint, nullptr);
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkAddServicesStaticSdDstListValue
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of add_services_static_sd_dst_list_value() when
///     testing valid and invalid parameter names
///
///     **Expected Result:**
///
///     - valid parameter names will be added and will return True
///     - valid parameter values with valid parameter names will match the container value
///     - invalid parameter values with valid parameter names return False
///     - invalid parameter names will not be added and will return False
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkAddServicesStaticSdDstListValue)
{
    config_storer m_config_storer(aa_config_local);
    m_config_storer.init_services_static_sd_dst_list();

    ara::core::StringView name = "static_sd_dst_ipv4_address";
    EXPECT_TRUE(m_config_storer.add_services_static_sd_dst_list_value(name, "192.168.1.1"));
    EXPECT_EQ(m_config_storer.m_endpoint->ip_addr, "192.168.1.1");

    name = "static_sd_dst_unreliable_port";
    EXPECT_TRUE(m_config_storer.add_services_static_sd_dst_list_value(name, "0x4"));
    EXPECT_EQ(m_config_storer.m_endpoint->udp_port, 4);

    EXPECT_FALSE(m_config_storer.add_services_static_sd_dst_list_value(name, "900000000000"));

    name = "static_sd_dst_reliable_port";
    EXPECT_TRUE(m_config_storer.add_services_static_sd_dst_list_value(name, "0x3"));
    EXPECT_EQ(m_config_storer.m_endpoint->tcp_port, 3);

    name = "static_sd_dst_port";
    EXPECT_FALSE(m_config_storer.add_services_static_sd_dst_list_value(name, "0x5"));
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkVerifyStaticSdEnableFalse
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of verify_static_sd_enable() when
///     static_sd_enable is true and none of the static ports are set
///
///     **Expected Result:**
///
///     
///     - will return FALSE
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkVerifyStaticSdEnableFalse)
{
    config_storer m_config_storer_aa(aa_config_local);
    e_config_app m_config_type = e_config_app::AA;
    m_config_storer_aa.init_configuration(m_config_type);
    source_endpoint_s dst_ip;

    m_config_storer_aa.m_srv_cfg                    = std::make_shared<service_instance_config_s>();
    m_config_storer_aa.m_srv_cfg->static_sd_enabled = true;   
    dst_ip.ip_addr                                  = "123.456.789.0";
    dst_ip.udp_port                                 = 0;
    dst_ip.tcp_port                                 = 0;
    m_config_storer_aa.m_srv_cfg->static_sd_config.dst_addresses.emplace_back(dst_ip);
    EXPECT_FALSE(m_config_storer_aa.verify_static_sd_enable());
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkVerifyStaticSdEnableTcpPortSet
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of verify_static_sd_enable() when
///     static_sd_enable is true and at tcp port is set
///
///     **Expected Result:**
///
///     
///     - will return TRUE
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkVerifyStaticSdEnableTcpPortSet)
{
    config_storer m_config_storer_aa(aa_config_local);
    e_config_app m_config_type = e_config_app::AA;
    m_config_storer_aa.init_configuration(m_config_type);
    source_endpoint_s dst_ip;
    
    m_config_storer_aa.m_srv_cfg                    = std::make_shared<service_instance_config_s>();
    m_config_storer_aa.m_srv_cfg->static_sd_enabled = true;    
    dst_ip.ip_addr                                  = "123.456.789.0";
    dst_ip.tcp_port                                 = 5;
    m_config_storer_aa.m_srv_cfg->static_sd_config.dst_addresses.emplace_back(dst_ip);
    EXPECT_TRUE(m_config_storer_aa.verify_static_sd_enable());
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkVerifyStaticSdEnableUdpPortSet
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of verify_static_sd_enable() when
///     static_sd_enable is true and at udp port is set
///
///     **Expected Result:**
///
///     
///     - will return TRUE
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkVerifyStaticSdEnableUdpPortSet)
{
    config_storer m_config_storer_aa(aa_config_local);
    e_config_app m_config_type = e_config_app::AA;
    m_config_storer_aa.init_configuration(m_config_type);
    source_endpoint_s dst_ip;
    
    m_config_storer_aa.m_srv_cfg                    = std::make_shared<service_instance_config_s>();
    m_config_storer_aa.m_srv_cfg->static_sd_enabled = true;    
    dst_ip.ip_addr                                  = "125.477.789.0";
    dst_ip.udp_port                                 = 7;
    m_config_storer_aa.m_srv_cfg->static_sd_config.dst_addresses.emplace_back(dst_ip);
    EXPECT_TRUE(m_config_storer_aa.verify_static_sd_enable());
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkVerifyStaticSdEnableTrue
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of verify_static_sd_enable() when
///     static_sd_enable is true and both ports are set
///
///     **Expected Result:**
///
///     
///     - will return TRUE
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkVerifyStaticSdEnableTrue)
{
    config_storer m_config_storer_aa(aa_config_local);
    e_config_app m_config_type = e_config_app::AA;
    m_config_storer_aa.init_configuration(m_config_type);
    source_endpoint_s dst_ip;
    
    m_config_storer_aa.m_srv_cfg                    = std::make_shared<service_instance_config_s>();
    m_config_storer_aa.m_srv_cfg->static_sd_enabled = true;    
    dst_ip.ip_addr                                  = "127.588.740.0";
    dst_ip.udp_port                                 = 7;
    dst_ip.tcp_port                                 = 8;
    m_config_storer_aa.m_srv_cfg->static_sd_config.dst_addresses.emplace_back(dst_ip);
    EXPECT_TRUE(m_config_storer_aa.verify_static_sd_enable());
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkStoreServicesStaticSdDstList
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of store_services_static_sd_dst_list()
///
///     **Expected Result:**
///
///     - dst_addresses size is not equal to 0
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkStoreServicesStaticSdDstList)
{
    config_storer m_config_storer(aa_config_local);
    m_config_storer.init_services(service_type::SERVICES);
    m_config_storer.init_services_static_sd_dst_list();
    m_config_storer.store_services_static_sd_dst_list();
    EXPECT_NE(m_config_storer.m_srv_cfg->static_sd_config.dst_addresses.size(), 0);
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkInitServicesTlsProps
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of init_services_tls_props()
///
///     **Expected Result:**
///
///     - m_tls is initialized
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkInitServicesTlsProps)
{
    config_storer m_config_storer(aa_config_local);
    m_config_storer.init_services_tls_props();
    EXPECT_NE(m_config_storer.m_tls, nullptr);
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkAddServicesStaticTlsPropsValue
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of add_services_static_tls_props_value() when
///     testing valid and invalid parameter names
///
///     **Expected Result:**
///
///     - valid parameter names will be added and will return True
///     - valid parameter values with valid parameter names will match the container value
///     - invalid parameter names will not be added and will return False
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkAddServicesStaticTlsPropsValue)
{
    config_storer m_config_storer(aa_config_local);
    m_config_storer.init_services_tls_props();

    ara::core::StringView name = "protocol";
    EXPECT_TRUE(m_config_storer.add_services_static_tls_props_value(name, "tcp"));
    EXPECT_EQ(m_config_storer.m_tls->protocol, "tcp");

    name = "tls_version";
    EXPECT_TRUE(m_config_storer.add_services_static_tls_props_value(name, "tls12"));
    EXPECT_EQ(m_config_storer.m_tls->version, "tls12");

    name = "cipher_suite_name";
    EXPECT_TRUE(m_config_storer.add_services_static_tls_props_value(name, "ABC-123-345"));
    EXPECT_EQ(m_config_storer.m_tls->cipher_suite, "ABC-123-345");

    name = "key_exchange";
    EXPECT_TRUE(m_config_storer.add_services_static_tls_props_value(name, "SHA256"));
    EXPECT_EQ(m_config_storer.m_tls->key_exchange, "SHA256");

    name = "key_decrypt";
    EXPECT_FALSE(m_config_storer.add_services_static_tls_props_value(name, "XCV834"));
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkServicesStaticSdDstList
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of store_services_static_sd_dst_list()
///
///     **Expected Result:**
///
///     - dst_addresses size is not equal to 0
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkServicesStaticSdDstList)
{
    config_storer m_config_storer(aa_config_local);
    m_config_storer.init_services(service_type::SERVICES);
    m_config_storer.init_services_static_sd_dst_list();
    m_config_storer.store_services_static_sd_dst_list();
    EXPECT_NE(m_config_storer.m_srv_cfg->static_sd_config.dst_addresses.size(), 0);
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkAddServicesStaticSdValue
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of add_services_static_sd_value() when
///     testing valid and invalid parameter names
///
///     **Expected Result:**
///
///     - valid parameter names will be added and will return True
///     - valid parameter values with valid parameter names will match the container value
///     - invalid parameter values with valid parameter names return False
///     - invalid parameter names will not be added and will return False
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkAddServicesStaticSdValue)
{
    config_storer m_config_storer(aa_config_local);
    m_config_storer.init_services(service_type::SERVICES);

    ara::core::StringView name = "static_sd_src_ipv4_address";
    EXPECT_TRUE(m_config_storer.add_services_static_sd_value(name, "123.234.456.0"));
    EXPECT_EQ(m_config_storer.m_srv_cfg->static_sd_config.src_ip_addr.ip_addr, "123.234.456.0");

    name = "static_sd_src_unreliable_port";
    EXPECT_TRUE(m_config_storer.add_services_static_sd_value(name, "0x2"));
    EXPECT_EQ(m_config_storer.m_srv_cfg->static_sd_config.src_ip_addr.udp_port, 2);

    name = "static_sd_src_reliable_port";
    EXPECT_TRUE(m_config_storer.add_services_static_sd_value(name, "0x3"));
    EXPECT_EQ(m_config_storer.m_srv_cfg->static_sd_config.src_ip_addr.tcp_port, 3);

    EXPECT_FALSE(m_config_storer.add_services_static_sd_value(name, "9999999999999"));

    name = "static_sd_src_ipv4_multicast_address";
    EXPECT_TRUE(m_config_storer.add_services_static_sd_value(name, "345.678.901.1"));
    EXPECT_EQ(m_config_storer.m_srv_cfg->static_sd_config.src_multicast_ip_addr.first, "345.678.901.1");

    name = "static_sd_src_multicast_port";
    EXPECT_TRUE(m_config_storer.add_services_static_sd_value(name, "0x3"));
    EXPECT_EQ(m_config_storer.m_srv_cfg->static_sd_config.src_multicast_ip_addr.second, 3);

    name = "static_sd_dst_ipv4_address";
    EXPECT_TRUE(m_config_storer.add_services_static_sd_value(name, "123.234.450.0"));

    name = "static_sd_dst_unreliable_port";
    EXPECT_TRUE(m_config_storer.add_services_static_sd_value(name, "0x5"));

    name = "static_sd_dst_reliable_port";
    EXPECT_TRUE(m_config_storer.add_services_static_sd_value(name, "0x6"));

    name = "other_port";
    EXPECT_FALSE(m_config_storer.add_services_static_sd_value(name, "0x321"));
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkAddServicesSoRcvValue
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of add_services_so_rcv_value()
///     for both services and required services in valid and invalid tests
///
///     **Expected Result:**
///
///     - valid parameter names will be added and will return True
///     - valid parameter values with valid parameter names will match the container value
///     - valid parameter names with lower value than existing will return False
///     - valid parameter values with valid parameter names with existing value will use the higher value
///     - invalid parameter values with valid parameter names return False
///     - invalid parameter names will not be added and will return False
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkAddServicesSoRcvValue)
{
    ara::core::Vector<service_type> s_type{service_type::SERVICES, service_type::REQUIRED_SERVICES};

    for (auto type : s_type)
    {
        config_storer m_config_storer(aa_config_local);
        m_config_storer.init_services(type);
        m_config_storer.init_services_vlan();
        ara::core::StringView name = "so_rcv_buf_for_unreliable_port";
        so_addr_info key{false, 0, "123.456.789.0", e_socket_type::UNKNOWN};
        m_config_storer.m_srv_cfg->static_sd_enabled                    = true;
        m_config_storer.m_srv_cfg->static_sd_config.src_ip_addr.ip_addr = "123.456.789.0";

        // Test case when udp_port value is equal to 0 and static_sd_enabled is true
        EXPECT_FALSE(m_config_storer.add_services_so_rcv_value(name, "100"));
        EXPECT_EQ(m_config_storer.m_config->m_so_config[key].rcv_buffer, 0);

        m_config_storer.m_srv_cfg->static_sd_config.src_ip_addr.udp_port = 1;
        key.port                                                         = 1;

        // Test case when udp_port value is valid
        EXPECT_TRUE(m_config_storer.add_services_so_rcv_value(name, "100"));
        EXPECT_EQ(m_config_storer.m_config->m_so_config[key].rcv_buffer, 100);

        // Test case when udp key is already existing in so_config map and received value is less than existing value
        EXPECT_FALSE(m_config_storer.add_services_so_rcv_value(name, "50"));
        EXPECT_EQ(m_config_storer.m_config->m_so_config[key].rcv_buffer, 100);

        m_config_storer.m_srv_cfg->static_sd_enabled = false;
        m_config_storer.m_vlan->src_address          = "123.456.789.0";
        name                                         = "so_rcv_buf_for_reliable_port";
        key.is_reliable                              = true;
        key.port                                     = 0;

        // Test case when tcp_port value is equal to 0 and static_sd_enabled is false
        EXPECT_FALSE(m_config_storer.add_services_so_rcv_value(name, "100"));
        EXPECT_EQ(m_config_storer.m_config->m_so_config[key].rcv_buffer, 0);

        m_config_storer.m_vlan->src_ports.tcp_port = 1;
        key.port                                   = 1;

        // Test case when tcp_port value is valid
        EXPECT_TRUE(m_config_storer.add_services_so_rcv_value(name, "100"));
        EXPECT_EQ(m_config_storer.m_config->m_so_config[key].rcv_buffer, 100);

        // Test case when tcp key is already existing in so_config map and received value is less than existing value
        EXPECT_FALSE(m_config_storer.add_services_so_rcv_value(name, "50"));
        EXPECT_EQ(m_config_storer.m_config->m_so_config[key].rcv_buffer, 100);

        // Test case for invalid value parameter
        EXPECT_FALSE(m_config_storer.add_services_so_rcv_value(name, "invalid_value"));

        // Test case for invalid name parameter
        name = "bad_input";
        EXPECT_FALSE(m_config_storer.add_services_so_rcv_value(name, "29"));

        m_config_storer.m_config->m_so_config.clear();
    }
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkAddServicesIpv4TtlValue
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of add_services_ipv4_ttl_value()
///     for both AA and SD in valid and invalid tests
///
///     **Expected Result:**
///
///     - valid parameter names will be added and will return True
///     - valid parameter values with valid parameter names will match the container values (value & is_set)
///     - invalid parameter values with valid parameter names return False
///     - invalid parameter names will not be added and will return False
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkAddServicesIpv4TtlValue)
{
    config_storer m_config_storer_aa(aa_config_local);
    e_config_app m_config_type = e_config_app::AA;
    m_config_storer_aa.init_configuration(m_config_type);

    // Test case for valid parameters when config_type is AA
    ara::core::StringView name = "ipv4_ttl";
    EXPECT_TRUE(m_config_storer_aa.add_services_ipv4_ttl_value(name, "100"));
    EXPECT_EQ(m_config_storer_aa.m_socket_option->ttl.value, 100);
    EXPECT_TRUE(m_config_storer_aa.m_socket_option->ttl.is_set);

    // Reset values for m_socket_option
    m_config_storer_aa.m_socket_option.reset(new socket_options);

    // Test case for invalid value parameter when config_type is AA
    EXPECT_FALSE(m_config_storer_aa.add_services_ipv4_ttl_value(name, "invalid_value"));
    EXPECT_FALSE(m_config_storer_aa.m_socket_option->ttl.is_set);

    // Test case for invalid name parameter when config_type is AA
    name = "bad_input";
    EXPECT_FALSE(m_config_storer_aa.add_services_ipv4_ttl_value(name, "29"));
    EXPECT_FALSE(m_config_storer_aa.m_socket_option->ttl.is_set);

    config_storer m_config_storer_sd(sd_config_local);
    m_config_type = e_config_app::SD;
    m_config_storer_sd.init_configuration(m_config_type);

    // Test case for valid parameters when config_type is SD
    name = "ipv4_ttl";
    EXPECT_TRUE(m_config_storer_sd.add_services_ipv4_ttl_value(name, "100"));
    EXPECT_EQ(m_config_storer_sd.m_socket_option->ttl.value, 100);
    EXPECT_TRUE(m_config_storer_sd.m_socket_option->ttl.is_set);

    // Reset values for m_socket_option
    m_config_storer_sd.m_socket_option.reset(new socket_options);

    // Test case for invalid value parameter when config_type is AA
    EXPECT_FALSE(m_config_storer_sd.add_services_ipv4_ttl_value(name, "invalid_value"));
    EXPECT_FALSE(m_config_storer_sd.m_socket_option->ttl.is_set);

    // Test case for invalid name parameter when config_type is AA
    name = "bad_input";
    EXPECT_FALSE(m_config_storer_sd.add_services_ipv4_ttl_value(name, "29"));
    EXPECT_FALSE(m_config_storer_sd.m_socket_option->ttl.is_set);
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkSetAAIpv4Ttl
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of set_aa_ipv4_ttl()
///     for both services and required services in valid and invalid tests
///
///     **Expected Result:**
///
///     - values are not set when is_set is false
///     - values are not set when both udp & tcp ports are 0
///     - configured values matches actual retrieved values (value & is_set)
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkSetAAIpv4Ttl)
{
    ara::core::Vector<service_type> s_type{service_type::SERVICES, service_type::REQUIRED_SERVICES};

    for (auto type : s_type)
    {
        config_storer m_config_storer(aa_config_local);
        m_config_storer.init_services(type);
        m_config_storer.init_services_vlan();
        so_addr_info key{false, 0, "123.456.789.0", e_socket_type::UNKNOWN};

        // Test case when m_socket_option ttl is not set
        m_config_storer.set_aa_ipv4_ttl();
        EXPECT_TRUE(m_config_storer.m_config->m_so_config.empty());

        m_config_storer.m_config->m_so_config.clear();
        m_config_storer.m_socket_option->ttl.value                      = 100;
        m_config_storer.m_socket_option->ttl.is_set                     = true;
        m_config_storer.m_srv_cfg->static_sd_enabled                    = true;
        m_config_storer.m_srv_cfg->static_sd_config.src_ip_addr.ip_addr = "123.456.789.0";

        // Test case when static_sd_enabled is true but tcp_port and udp_port value are both 0
        m_config_storer.set_aa_ipv4_ttl();
        EXPECT_TRUE(m_config_storer.m_config->m_so_config.empty());

        m_config_storer.m_config->m_so_config.clear();
        m_config_storer.m_socket_option->ttl.value                       = 100;
        m_config_storer.m_socket_option->ttl.is_set                      = true;
        m_config_storer.m_srv_cfg->static_sd_config.src_ip_addr.udp_port = 1;
        key.port                                                         = 1;

        // Test case when static_sd_enabled is true but udp_port value is valid
        m_config_storer.set_aa_ipv4_ttl();
        EXPECT_EQ(m_config_storer.m_config->m_so_config[key].ipv4_ttl.value, 100);
        EXPECT_TRUE(m_config_storer.m_config->m_so_config[key].ipv4_ttl.is_set);

        m_config_storer.m_config->m_so_config.clear();
        m_config_storer.m_socket_option->ttl.value   = 100;
        m_config_storer.m_socket_option->ttl.is_set  = true;
        m_config_storer.m_srv_cfg->static_sd_enabled = false;
        m_config_storer.m_vlan->src_address          = "123.456.789.0";
        key.is_reliable                              = true;
        key.port                                     = 0;

        // Test case when static_sd_enabled is false but tcp_port and udp_port value are both 0
        m_config_storer.set_aa_ipv4_ttl();
        EXPECT_TRUE(m_config_storer.m_config->m_so_config.empty());

        m_config_storer.m_config->m_so_config.clear();
        m_config_storer.m_socket_option->ttl.value  = 100;
        m_config_storer.m_socket_option->ttl.is_set = true;
        m_config_storer.m_vlan->src_ports.tcp_port  = 1;
        key.port                                    = 1;

        // Test case when static_sd_enabled is false but tcp_port value is valid
        m_config_storer.set_aa_ipv4_ttl();
        EXPECT_EQ(m_config_storer.m_config->m_so_config[key].ipv4_ttl.value, 100);
        EXPECT_TRUE(m_config_storer.m_config->m_so_config[key].ipv4_ttl.is_set);

        m_config_storer.m_config->m_so_config.clear();
    }
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkSetAAKeepAlive
///     :status: accepted
///     :tags: test_interface, test_equi_class
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of set_aa_keep_alive()
///     for both services and required services
///
///     **Expected Result:**
///
///     - values are set to defaults
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkSetAAKeepAlive)
{
    ara::core::Vector<service_type> s_type{service_type::SERVICES, service_type::REQUIRED_SERVICES};

    for (auto type : s_type)
    {
        config_storer m_config_storer(aa_config_local);
        m_config_storer.init_services(type);
        m_config_storer.init_services_vlan();

        m_config_storer.set_aa_keep_alive();
        EXPECT_EQ(m_config_storer.m_vlan->keep_alive.interval, 0U);
        EXPECT_EQ(m_config_storer.m_vlan->keep_alive.probes_max, 0U);
        EXPECT_EQ(m_config_storer.m_vlan->keep_alive.enable, false);
        EXPECT_EQ(m_config_storer.m_vlan->keep_alive.time, 0U);
    }
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkSetSDIpv4Ttl
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of set_sd_ipv4_ttl()
///     for both services and required services in valid and invalid tests
///
///     **Expected Result:**
///
///     - values are not set when is_set is false
///     - configured values matches actual retrieved values (value & is_set)
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkSetSDIpv4Ttl)
{
    ara::core::Vector<service_type> s_type{service_type::SERVICES, service_type::REQUIRED_SERVICES};

    for (auto type : s_type)
    {
        config_storer m_config_storer(sd_config_local);
        m_config_storer.init_services(type);
        m_config_storer.init_services_vlan();
        const char* IP_ADDRESS = "123.456.789.0";

        // Test case when m_socket_option ttl is not set
        m_config_storer.set_sd_ipv4_ttl();
        EXPECT_TRUE(m_config_storer.m_config->m_so_config.empty());

        m_config_storer.m_config->m_so_config.clear();
        m_config_storer.m_socket_option->ttl.value  = 100;
        m_config_storer.m_socket_option->ttl.is_set = true;
        m_config_storer.m_vlan->src_address         = IP_ADDRESS;
        ara::core::StringView SV_D_CONFIG_SD_SRC_IPV4_ADDRESS{D_CONFIG_SD_SRC_IPV4_ADDRESS};
        m_config_storer.add_services_sd_value(SV_D_CONFIG_SD_SRC_IPV4_ADDRESS,
                                              m_config_storer.m_vlan->src_address.c_str());
        constexpr port_t SD_PORT               = 1;
        m_config_storer.m_vlan->sd_config.port = SD_PORT;

        so_addr_info key{false, SD_PORT, IP_ADDRESS, e_socket_type::UNKNOWN};

        // Test case when m_socket_option ttl is set
        m_config_storer.set_sd_ipv4_ttl();
        EXPECT_EQ(m_config_storer.m_config->m_so_config[key].ipv4_ttl.value, 100);
        EXPECT_TRUE(m_config_storer.m_config->m_so_config[key].ipv4_ttl.is_set);

        m_config_storer.m_config->m_so_config.clear();
    }
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkInitServicesEvent
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of init_services_event()
///
///     **Expected Result:**
///
///     - m_event is initialized
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkInitServicesEvent)
{
    config_storer m_config_storer(aa_config_local);
    m_config_storer.init_services_event();
    EXPECT_NE(m_config_storer.m_event, nullptr);
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkAddServicesEventValue
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of add_services_event_value() when
///     testing valid and invalid parameter names
///
///     **Expected Result:**
///
///     - valid parameter names will be added and will return True
///     - valid parameter values with valid parameter names will match the container value
///     - invalid parameter names will not be added and will return False
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkAddServicesEventValue)
{
    config_storer m_config_storer(aa_config_local);
    m_config_storer.init_services_event();
    ara::core::StringView name = "event_id";
    EXPECT_TRUE(m_config_storer.add_services_event_value(name, "0x8002"));
    EXPECT_EQ(m_config_storer.m_event->event_id, 32770);

    name = "is_field";
    EXPECT_TRUE(m_config_storer.add_services_event_value(name, "true"));
    EXPECT_EQ(m_config_storer.m_event->is_field, true);

    name = "is_reliable";
    EXPECT_TRUE(m_config_storer.add_services_event_value(name, "true"));
    EXPECT_EQ(m_config_storer.m_event->is_reliable, true);

    name = "event_burstSize";
    EXPECT_TRUE(m_config_storer.add_services_event_value(name, "0x5"));
    EXPECT_EQ(m_config_storer.m_event->tp_burst_size, 0x5);

    name = "event_maximum_segment_length";
    EXPECT_TRUE(m_config_storer.add_services_event_value(name, "0x56F"));
    EXPECT_EQ(m_config_storer.m_event->tp_max_segment_len, 1376);

    name = "event_separation_time";
    EXPECT_TRUE(m_config_storer.add_services_event_value(name, "429"));
    EXPECT_EQ((m_config_storer.m_event->tp_separation_time.value), 429000);

    name = "session_handling";
    EXPECT_TRUE(m_config_storer.add_services_event_value(name, "false"));
    EXPECT_EQ(m_config_storer.m_event->session_handling, false);

    name = "udp_collection_trigger";
    EXPECT_TRUE(m_config_storer.add_services_event_value(name, "0x0"));
    EXPECT_EQ(m_config_storer.m_event->accumulation_trigger, 0);

    name = "udp_collection_buffer_timeout";
    EXPECT_TRUE(m_config_storer.add_services_event_value(name, "12341"));
    EXPECT_EQ(m_config_storer.m_event->accumulation_timeout.value, 12341000);

    name = "serializer";
    EXPECT_TRUE(m_config_storer.add_services_event_value(name, "signalBased"));
    EXPECT_EQ(m_config_storer.m_event->serializer, e_serializer::E_SIGNALBASED);

    name = "bad_input";
    EXPECT_FALSE(m_config_storer.add_services_event_value(name, "123"));
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkInitServicesEventgroup
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of init_services_eventgroup()
///
///     **Expected Result:**
///
///     - m_eventgroup is initialized
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkInitServicesEventgroup)
{
    config_storer m_config_storer(aa_config_local);
    m_config_storer.init_services_eventgroup();
    EXPECT_NE(m_config_storer.m_eventgroup, nullptr);
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkAddServicesEventgroupValue
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of add_services_eventgroup_value() when
///     testing valid and invalid parameter names
///
///     **Expected Result:**
///
///     - valid parameter names will be added and will return True
///     - valid parameter values with valid parameter names will match the container value
///     - invalid parameter names will not be added and will return False
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkAddServicesEventgroupValue)
{
    config_storer m_config_storer(aa_config_local);
    m_config_storer.init_services_eventgroup();
    m_config_storer.m_eventgroup->subscribe_retry_max.is_set = false;
    m_config_storer.m_eventgroup->ttl.is_set                 = false;

    ara::core::StringView name = "eventgroup_id";
    EXPECT_TRUE(m_config_storer.add_services_eventgroup_value(name, "0xbbc"));
    EXPECT_EQ(m_config_storer.m_eventgroup->eventgroup_id, 3004);

    EXPECT_FALSE(m_config_storer.add_services_eventgroup_value(name, "0x0"));

    name = "minimum";
    EXPECT_TRUE(m_config_storer.add_services_eventgroup_value(name, "3"));
    EXPECT_EQ(m_config_storer.m_eventgroup->request_delay.minimum_delay.value, 3000);

    name = "maximum";
    EXPECT_TRUE(m_config_storer.add_services_eventgroup_value(name, "213"));
    EXPECT_EQ(m_config_storer.m_eventgroup->request_delay.maximum_delay.value, 213000);

    name = "multicast_threshold";
    EXPECT_TRUE(m_config_storer.add_services_eventgroup_value(name, "0x79"));
    EXPECT_EQ(m_config_storer.m_eventgroup->multicast_threshold, 121);

    name = "subscribe_retry_delay";
    EXPECT_TRUE(m_config_storer.add_services_eventgroup_value(name, "10"));
    EXPECT_EQ(m_config_storer.m_eventgroup->subscribe_retry_delay.value, 10000);

    name = "subscribe_retry_max";
    EXPECT_TRUE(m_config_storer.add_services_eventgroup_value(name, "254"));
    EXPECT_EQ(m_config_storer.m_eventgroup->subscribe_retry_max.value, 254);
    EXPECT_TRUE(m_config_storer.m_eventgroup->subscribe_retry_max.is_set);

    name = "dst_ipv4_address";
    EXPECT_TRUE(m_config_storer.add_services_eventgroup_value(name, "111.112.223.1"));
    EXPECT_EQ(m_config_storer.m_eventgroup->multicast_endpoint.first, "111.112.223.1");

    name = "dst_port";
    EXPECT_TRUE(m_config_storer.add_services_eventgroup_value(name, "0x10"));
    EXPECT_EQ(m_config_storer.m_eventgroup->multicast_endpoint.second, 16);

    name = "ttl";
    EXPECT_TRUE(m_config_storer.add_services_eventgroup_value(name, "0x16"));
    EXPECT_EQ(m_config_storer.m_eventgroup->ttl.value, 22);
    EXPECT_TRUE(m_config_storer.m_eventgroup->ttl.is_set);

    name = "service_id";
    EXPECT_FALSE(m_config_storer.add_services_eventgroup_value(name, "0xBCC"));
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkAddServicesEventgroupEvent
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of add_services_eventgroup_event() when
///     testing valid and invalid values
///
///     **Expected Result:**
///
///     - valid parameter values will return True
///     - out of range parameter values will return False
///     - invalid numerical values will return False
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkAddServicesEventgroupEvent)
{
    config_storer m_config_storer(aa_config_local);
    m_config_storer.init_services(service_type::SERVICES);
    const char* value = "0x8005";
    EXPECT_TRUE(m_config_storer.add_services_eventgroup_event(value));

    value = "0x10";
    EXPECT_FALSE(m_config_storer.add_services_eventgroup_event(value));

    value = "12x99";
    EXPECT_FALSE(m_config_storer.add_services_eventgroup_event(value));
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkAllEventsInEventgroups_False
///     :status: accepted
///     :tests: PRS_SOMEIP_00366, TPS_MANI_03041__SOMEIP_00001, SC_DSOMEIP_LIB, SC_DSOMEIP_CFG_MNGR_LIB
///
///     **Test Case:**
///
///     Tests the behavior of store_services() when
///     events are not included in EventGroups
///
///     **Expected Result:**
///
///     - Events that are included in EventGroups will return True
///     - Events that are NOT included in EventGroups will return False
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkAllEventsInEventgroups_False)
{
    // Create 5 events and initialize them
    config_storer m_config_storer(aa_config_local);
    m_config_storer.init_services(service_type::SERVICES);
    m_config_storer.init_services_event();
    m_config_storer.m_event->event_id = 10;
    m_config_storer.store_services_event();
    m_config_storer.m_event->event_id = 20;
    m_config_storer.store_services_event();
    m_config_storer.m_event->event_id = 30;
    m_config_storer.store_services_event();
    m_config_storer.m_event->event_id = 40;
    m_config_storer.store_services_event();
    m_config_storer.m_event->event_id = 50;
    m_config_storer.store_services_event();

    // Create 2 eventgroups and initialize them
    m_config_storer.init_services_eventgroup();
    m_config_storer.m_eventgroup->eventgroup_id = 1;
    m_config_storer.m_eventgroup->events.emplace(10);
    m_config_storer.m_eventgroup->events.emplace(20);
    m_config_storer.m_eventgroup->events.emplace(30);
    m_config_storer.store_services_eventgroup();

    m_config_storer.m_eventgroup->events.clear();
    m_config_storer.m_eventgroup->eventgroup_id = 2;
    m_config_storer.m_eventgroup->events.emplace(40);
    m_config_storer.store_services_eventgroup();

    // Returning false cause event = 50 is not present in eventgroup2
    EXPECT_FALSE(m_config_storer.store_services());
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkAllEventsInEventgroups_True
///     :status: accepted
///     :tests: PRS_SOMEIP_00366, TPS_MANI_03041__SOMEIP_00001, SC_DSOMEIP_LIB, SC_DSOMEIP_CFG_MNGR_LIB
///
///     **Test Case:**
///
///     Tests the behavior of store_services() when
///     all events are included in EventGroups
///
///     **Expected Result:**
///
///     - Events that are included in EventGroups will return True
///     - Events that are NOT included in EventGroups will return False
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkAllEventsInEventgroups_True)
{
    // Create 5 events and initialize them
    config_storer m_config_storer(aa_config_local);
    m_config_storer.init_services(service_type::SERVICES);
    m_config_storer.init_services_event();
    m_config_storer.m_event->event_id = 10;
    m_config_storer.store_services_event();
    m_config_storer.m_event->event_id = 20;
    m_config_storer.store_services_event();
    m_config_storer.m_event->event_id = 30;
    m_config_storer.store_services_event();
    m_config_storer.m_event->event_id = 40;
    m_config_storer.store_services_event();
    m_config_storer.m_event->event_id = 50;
    m_config_storer.store_services_event();

    // Create 2 eventgroups and initialize them
    m_config_storer.init_services_eventgroup();
    m_config_storer.m_eventgroup->eventgroup_id = 1;
    m_config_storer.m_eventgroup->events.emplace(10);
    m_config_storer.m_eventgroup->events.emplace(20);
    m_config_storer.m_eventgroup->events.emplace(30);
    m_config_storer.store_services_eventgroup();

    m_config_storer.init_services_eventgroup();
    m_config_storer.m_eventgroup->eventgroup_id = 2;
    m_config_storer.m_eventgroup->events.emplace(40);

    // Adding the event = 50 in the eventgroup2
    m_config_storer.m_eventgroup->events.emplace(50);
    m_config_storer.store_services_eventgroup();

    // Returning true cause event = 50 is now present in eventgroup2
    EXPECT_TRUE(m_config_storer.store_services());
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkStoreServicesEventgroup
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of store_services_event()
///
///     **Expected Result:**
///
///     - evt_id_container size is not equal to 0
///     - events size is not equal to 0
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkStoreServicesEventgroup)
{
    config_storer m_config_storer(aa_config_local);
    m_config_storer.init_services(service_type::SERVICES);
    m_config_storer.init_services_event();
    m_config_storer.m_event->event_id = 10;
    m_config_storer.store_services_event();
    EXPECT_NE(m_config_storer.m_srv_cfg->evt_id_container.size(), 0);
    EXPECT_NE(m_config_storer.m_srv_cfg->events.size(), 0);
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkStoreServicesStaticTlsProps
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of store_services_static_tls_props() when
///     testing valid and invalid values
///
///     **Expected Result:**
///
///     - values will be stored in the security_config when values provided are correct and will return True
///     - values will not be stored in the security_config when values provided are incorrect and will return False
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkStoreServicesStaticTlsProps)
{
    config_storer m_config_storer(aa_config_local);
    m_config_storer.init_services(service_type::SERVICES);
    m_config_storer.init_services_tls_props();
    m_config_storer.m_tls->protocol     = "tcp";
    m_config_storer.m_tls->version      = "tls12";
    m_config_storer.m_tls->cipher_suite = "ABC-123-345-567";
    m_config_storer.m_tls->key_exchange = "A32C";
    m_config_storer.store_services_static_tls_props();
    EXPECT_NE(m_config_storer.m_srv_cfg->security_config.size(), 0);
    m_config_storer.m_tls->protocol = "multicast";
    EXPECT_FALSE(m_config_storer.store_services_static_tls_props());
    m_config_storer.m_tls->protocol     = "tcp";
    m_config_storer.m_tls->version      = "";
    m_config_storer.m_tls->cipher_suite = "";
    m_config_storer.store_services_static_tls_props();
    m_config_storer.m_tls->protocol     = "udp";
    m_config_storer.m_tls->version      = "tls13";
    m_config_storer.m_tls->cipher_suite = "ABC-987-654";
    m_config_storer.m_tls->key_exchange = "";
    EXPECT_FALSE(m_config_storer.store_services_static_tls_props());
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkStore_Services
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of store_services()
///     when service type initialized is services and required services
///
///     **Expected Result:**
///
///     - m_services size is not equal to 0
///     - m_required_services size is not equal to 0
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkStore_Services)
{
    config_storer m_config_storer(aa_config_local);
    m_config_storer.init_services(service_type::SERVICES);
    m_config_storer.store_services();
    EXPECT_NE(m_config_storer.m_config->m_services.size(), 0);
    m_config_storer.init_services(service_type::REQUIRED_SERVICES);
    m_config_storer.store_services();
    EXPECT_NE(m_config_storer.m_config->m_required_services.size(), 0);
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_CheckAddThreadConfigValue
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of add_thread_config_value() when
///     testing valid and invalid parameter names
///
///     **Expected Result:**
///
///     - valid parameter names will be added and will return True
///     - valid parameter values with valid parameter names will match the container value
///     - invalid parameter names will not be added and will return False
///
/// @endverbatim
TEST_F(ConfigStorerTest, CheckAddThreadConfigValue)
{
    config_storer m_config_storer(aa_config_local);

    ara::core::StringView name = "max_threads";
    EXPECT_TRUE(m_config_storer.add_thread_config_value(name, "0xFD"));
    EXPECT_EQ(m_config_storer.m_config->m_thread_config.max_threads, 253);

    name = "max_timers";
    EXPECT_TRUE(m_config_storer.add_thread_config_value(name, "0xFC"));
    EXPECT_EQ(m_config_storer.m_config->m_thread_config.max_timers, 252);

    name = "max_dispatchers";
    EXPECT_TRUE(m_config_storer.add_thread_config_value(name, "0xFB"));
    EXPECT_EQ(m_config_storer.m_config->m_thread_config.max_dispatchers, 251);

    name = "dispatch_queue_limit";
    EXPECT_TRUE(m_config_storer.add_thread_config_value(name, "0xF760"));
    EXPECT_EQ(m_config_storer.m_config->m_thread_config.dispatch_queue_limit, 63328);

    EXPECT_TRUE(m_config_storer.add_thread_config_value(name, "50"));
    EXPECT_TRUE(m_config_storer.add_thread_config_value(name, "5bad123"));

    name = "min_timers";
    EXPECT_FALSE(m_config_storer.add_thread_config_value(name, "0x2"));
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_CheckAddThreadConfigValue_BoundaryValue
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of add_thread_config_value() when
///     testing with boundary values and verifying correct return results
///
///     **Expected Result:**
///
///     - valid setting the default value if the parameter value is below the defined range.
///     - valid setting the value if the parameter value is equal to the minimum value of the defined range.
///     - valid setting the value if the parameter value is equal to the maximum value of the defined range.
///     - valid setting the default value if the parameter value exceeds the defined range.
///
/// @endverbatim
TEST_F(ConfigStorerTest, CheckAddThreadConfigValue_BoundaryValue)
{
    config_storer m_config_storer(aa_config_local);

    ara::core::StringView name = "max_threads";
    EXPECT_TRUE(m_config_storer.add_thread_config_value(name, "0x3F"));
    EXPECT_EQ(m_config_storer.m_config->m_thread_config.max_threads, 255);
    EXPECT_TRUE(m_config_storer.add_thread_config_value(name, "0x40"));
    EXPECT_EQ(m_config_storer.m_config->m_thread_config.max_threads, 64);
    EXPECT_TRUE(m_config_storer.add_thread_config_value(name, "0xFF"));
    EXPECT_EQ(m_config_storer.m_config->m_thread_config.max_threads, 255);
    EXPECT_TRUE(m_config_storer.add_thread_config_value(name, "0x100"));
    EXPECT_EQ(m_config_storer.m_config->m_thread_config.max_threads, 255);

    name = "max_timers";
    EXPECT_TRUE(m_config_storer.add_thread_config_value(name, "0x0F"));
    EXPECT_EQ(m_config_storer.m_config->m_thread_config.max_timers, 255);
    EXPECT_TRUE(m_config_storer.add_thread_config_value(name, "0x10"));
    EXPECT_EQ(m_config_storer.m_config->m_thread_config.max_timers, 16);
    EXPECT_TRUE(m_config_storer.add_thread_config_value(name, "0xFF"));
    EXPECT_EQ(m_config_storer.m_config->m_thread_config.max_timers, 255);
    EXPECT_TRUE(m_config_storer.add_thread_config_value(name, "0x100"));
    EXPECT_EQ(m_config_storer.m_config->m_thread_config.max_timers, 255);

    name = "max_dispatchers";
    EXPECT_TRUE(m_config_storer.add_thread_config_value(name, "0x0F"));
    EXPECT_EQ(m_config_storer.m_config->m_thread_config.max_dispatchers, 255);
    EXPECT_TRUE(m_config_storer.add_thread_config_value(name, "0x10"));
    EXPECT_EQ(m_config_storer.m_config->m_thread_config.max_dispatchers, 16);
    EXPECT_TRUE(m_config_storer.add_thread_config_value(name, "0xFF"));
    EXPECT_EQ(m_config_storer.m_config->m_thread_config.max_dispatchers, 255);
    EXPECT_TRUE(m_config_storer.add_thread_config_value(name, "0x100"));
    EXPECT_EQ(m_config_storer.m_config->m_thread_config.max_dispatchers, 255);

    name = "dispatch_queue_limit";
    EXPECT_TRUE(m_config_storer.add_thread_config_value(name, "0x63"));
    EXPECT_EQ(m_config_storer.m_config->m_thread_config.dispatch_queue_limit, 100);
    EXPECT_TRUE(m_config_storer.add_thread_config_value(name, "0x64"));
    EXPECT_EQ(m_config_storer.m_config->m_thread_config.dispatch_queue_limit, 100);
    EXPECT_TRUE(m_config_storer.add_thread_config_value(name, "0xFFFFFFFF"));
    EXPECT_EQ(m_config_storer.m_config->m_thread_config.dispatch_queue_limit, 4294967295);
    EXPECT_TRUE(m_config_storer.add_thread_config_value(name, "0x100000000"));
    EXPECT_EQ(m_config_storer.m_config->m_thread_config.dispatch_queue_limit, 100);
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_CheckAddReceivedTpValue
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of add_received_tp_value() when
///     testing valid and invalid parameter names
///
///     **Expected Result:**
///
///     - valid parameter names will be added and will return True
///     - valid parameter values with valid parameter names will match the container value
///     - invalid parameter names will not be added and will return False
///
/// @endverbatim
TEST_F(ConfigStorerTest, CheckAddReceivedTpValue)
{
    config_storer m_config_storer(aa_config_local);

    ara::core::StringView name = "udp_maximum_receive_buffer_size";
    EXPECT_TRUE(m_config_storer.add_received_tp_value(name, "0xF765"));
    EXPECT_EQ(m_config_storer.m_config->m_udp_config.rx_max_buffer_size, 63333);

    EXPECT_TRUE(m_config_storer.add_received_tp_value(name, "0x0"));

    name = "udp_cancel_overlapped_data";
    EXPECT_TRUE(m_config_storer.add_received_tp_value(name, "true"));
    EXPECT_EQ(m_config_storer.m_config->m_udp_config.cancel_overlapped_data_flag, true);

    name = "wait_timer_for_segmented_data";
    EXPECT_TRUE(m_config_storer.add_received_tp_value(name, "0x09"));
    EXPECT_EQ(m_config_storer.m_config->m_udp_config.segmented_data_wait_timeout, 9);

    name = "tcp_maximum_recive_buffer_size";
    EXPECT_FALSE(m_config_storer.add_received_tp_value(name, "0xF766"));
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkAddMethodResponseTimeoutValue
///     :status: accepted
///     :tags: test_interface, test_equi_class, test_boundary
///     :tests: CUSTOM_PARAM_SOMEIP_00001, SC_DSOMEIP_LIB, SC_DSOMEIP_CFG_MNGR_LIB
///
///     **Test Case:**
///
///     Tests the behavior of add_method_response_timeout_value()
///
///     **Expected Result:**
///
///     - valid parameter names with valid values will be added and will return true
///     - valid parameter names with invalid values will be overridden with the default value and return true
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkAddMethodResponseTimeoutValue)
{
    config_storer m_config_storer(aa_config_local);
    m_config_storer.m_config_type = e_config_app::AA;
    ara::core::StringView name = "method_response_timeout";
    const char* in_range_value = "1234";
    EXPECT_TRUE(m_config_storer.add_method_response_timeout_value(name, in_range_value));
    EXPECT_EQ(m_config_storer.m_config->m_method_response_timeout, 1234);
    const char* min_value = "1";
    EXPECT_TRUE(m_config_storer.add_method_response_timeout_value(name, min_value));
    EXPECT_EQ(m_config_storer.m_config->m_method_response_timeout, 1);
    const char* below_min_value = "0";
    EXPECT_TRUE(m_config_storer.add_method_response_timeout_value(name, below_min_value));
    EXPECT_EQ(m_config_storer.m_config->m_method_response_timeout, D_CONFIG_METHOD_RESPONSE_TIMEOUT_DEF);
    const char* max_value = "4294967295";
    EXPECT_TRUE(m_config_storer.add_method_response_timeout_value(name, max_value));
    EXPECT_EQ(m_config_storer.m_config->m_method_response_timeout, 4294967295);
    const char* above_max_value = "4294967296";
    EXPECT_TRUE(m_config_storer.add_method_response_timeout_value(name, above_max_value));
    EXPECT_EQ(m_config_storer.m_config->m_method_response_timeout, D_CONFIG_METHOD_RESPONSE_TIMEOUT_DEF);

    // No value for SD
    config_storer m_config_storer1(sd_config_local);
    m_config_storer1.m_config_type = e_config_app::SD;
    EXPECT_TRUE(m_config_storer1.add_method_response_timeout_value(name, in_range_value));
    EXPECT_EQ(m_config_storer1.m_config->m_method_response_timeout, 0);
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkAddMulticastLoopValueSD
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of add_multicast_loop_value() on SD
///
///     **Expected Result:**
///
///     - valid parameter names with valid values will be added and will return true
///     - valid parameter names with invalid values will be overridden with the default value and return true
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkAddMulticastLoopValueSD)
{
    config_storer m_config_storer(sd_config_local);
    m_config_storer.m_config_type = e_config_app::SD;
    ara::core::StringView name = "multicast_loop";
    const char* str_value = "true";
    EXPECT_TRUE(m_config_storer.add_multicast_loop_value(name, str_value));
    EXPECT_EQ(m_config_storer.m_config->m_multicast_loop, true);
    str_value = "false";
    EXPECT_TRUE(m_config_storer.add_multicast_loop_value(name, str_value));
    EXPECT_EQ(m_config_storer.m_config->m_multicast_loop, false);
    str_value = "";
    EXPECT_TRUE(m_config_storer.add_multicast_loop_value(name, str_value));
    EXPECT_EQ(m_config_storer.m_config->m_multicast_loop, false);
    str_value = "non empty";
    EXPECT_TRUE(m_config_storer.add_multicast_loop_value(name, str_value));
    EXPECT_EQ(m_config_storer.m_config->m_multicast_loop, false);
    
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkAddMulticastLoopValueAA
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of add_multicast_loop_value() on AA
///
///     **Expected Result:**
///
///     - valid parameter names with valid values will be added and will return true
///     - valid parameter names with invalid values will be overridden with the default value and return true
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkAddMulticastLoopValueAA)
{
    config_storer m_config_storer(aa_config_local);
    m_config_storer.m_config_type = e_config_app::AA;
    ara::core::StringView name = "multicast_loop";
    const char* str_value = "true";
    EXPECT_TRUE(m_config_storer.add_multicast_loop_value(name, str_value));
    EXPECT_EQ(m_config_storer.m_config->m_multicast_loop, true);
    str_value = "false";
    EXPECT_TRUE(m_config_storer.add_multicast_loop_value(name, str_value));
    EXPECT_EQ(m_config_storer.m_config->m_multicast_loop, false);
    str_value = "";
    EXPECT_TRUE(m_config_storer.add_multicast_loop_value(name, str_value));
    EXPECT_EQ(m_config_storer.m_config->m_multicast_loop, false);
    str_value = "non empty";
    EXPECT_TRUE(m_config_storer.add_multicast_loop_value(name, str_value));
    EXPECT_EQ(m_config_storer.m_config->m_multicast_loop, false);
    
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkAddSocketPollingTimeoutValueAA
///     :status: accepted
///     :tags: test_interface, test_equi_class, test_boundary
///
///     **Test Case:**
///
///     Tests the behavior of add_socket_polling_timeout_value()
///
///     **Expected Result:**
///
///     - valid parameter names with valid values will be added and will return true
///     - valid parameter names with invalid values will be overridden with the default value and return true
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkAddSocketPollingTimeoutValueAA)
{
    config_storer m_config_storer(aa_config_local);
    m_config_storer.m_config_type = e_config_app::AA;
    ara::core::StringView name = "socket_polling_timeout";
    const char* in_range_value = "123";
    EXPECT_TRUE(m_config_storer.add_socket_polling_timeout_value(name, in_range_value));
    EXPECT_EQ(m_config_storer.m_config->m_sock_polling_timeout.timeout, std::chrono::milliseconds(123));
    const char* min_value = "0";
    EXPECT_TRUE(m_config_storer.add_socket_polling_timeout_value(name, min_value));
    EXPECT_EQ(m_config_storer.m_config->m_sock_polling_timeout.timeout, std::chrono::milliseconds(0));
    const char* below_min_value = "-1";
    EXPECT_TRUE(m_config_storer.add_socket_polling_timeout_value(name, below_min_value));
    EXPECT_EQ(m_config_storer.m_config->m_sock_polling_timeout.timeout, std::chrono::milliseconds(D_CONFIG_SOCKET_POLLING_TIMEOUT_DEF));
    const char* max_value = "4294967295";
    EXPECT_TRUE(m_config_storer.add_socket_polling_timeout_value(name, max_value));
    EXPECT_EQ(m_config_storer.m_config->m_sock_polling_timeout.timeout, std::chrono::milliseconds(4294967295));
    const char* above_max_value = "4294967297";
    EXPECT_TRUE(m_config_storer.add_socket_polling_timeout_value(name, above_max_value));
    EXPECT_EQ(m_config_storer.m_config->m_sock_polling_timeout.timeout, std::chrono::milliseconds(D_CONFIG_SOCKET_POLLING_TIMEOUT_DEF));

    name = "socket_polling_period";
    EXPECT_TRUE(m_config_storer.add_socket_polling_timeout_value(name, in_range_value));
    EXPECT_EQ(m_config_storer.m_config->m_sock_polling_timeout.poll_period, std::chrono::milliseconds(123));
    min_value = "0";
    EXPECT_TRUE(m_config_storer.add_socket_polling_timeout_value(name, min_value));
    EXPECT_EQ(m_config_storer.m_config->m_sock_polling_timeout.poll_period, std::chrono::milliseconds(0));
    below_min_value = "-1";
    EXPECT_TRUE(m_config_storer.add_socket_polling_timeout_value(name, below_min_value));
    EXPECT_EQ(m_config_storer.m_config->m_sock_polling_timeout.poll_period, std::chrono::milliseconds(D_CONFIG_SOCKET_POLLING_PERIOD_DEF));
    EXPECT_TRUE(m_config_storer.add_socket_polling_timeout_value(name, max_value));
    EXPECT_EQ(m_config_storer.m_config->m_sock_polling_timeout.poll_period, std::chrono::milliseconds(4294967295));
    EXPECT_TRUE(m_config_storer.add_socket_polling_timeout_value(name, above_max_value));
    EXPECT_EQ(m_config_storer.m_config->m_sock_polling_timeout.poll_period, std::chrono::milliseconds(D_CONFIG_SOCKET_POLLING_PERIOD_DEF));

    name = "wrong_name";
    EXPECT_FALSE(m_config_storer.add_socket_polling_timeout_value(name, in_range_value));
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkAddSocketPollingTimeoutValueSD
///     :status: accepted
///     :tags: test_interface, test_equi_class, test_boundary
///     :tests: CUSTOM_PARAM_SOMEIP_00001, SC_DSOMEIP_LIB, SC_DSOMEIP_CFG_MNGR_LIB
///
///     **Test Case:**
///
///     Tests the behavior of add_socket_polling_timeout_value()
///
///     **Expected Result:**
///
///     - valid parameter names with valid values will be added and will return true
///     - valid parameter names with invalid values will be overridden with the default value and return true
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkAddSocketPollingTimeoutValueSD)
{
    config_storer m_config_storer(sd_config_local);
    m_config_storer.m_config_type = e_config_app::SD;
    ara::core::StringView name = "socket_polling_timeout";
    const char* in_range_value = "123";
    EXPECT_TRUE(m_config_storer.add_socket_polling_timeout_value(name, in_range_value));
    EXPECT_EQ(m_config_storer.m_config->m_sock_polling_timeout.timeout, std::chrono::milliseconds(123));
    const char* min_value = "0";
    EXPECT_TRUE(m_config_storer.add_socket_polling_timeout_value(name, min_value));
    EXPECT_EQ(m_config_storer.m_config->m_sock_polling_timeout.timeout, std::chrono::milliseconds(0));
    const char* below_min_value = "-1";
    EXPECT_TRUE(m_config_storer.add_socket_polling_timeout_value(name, below_min_value));
    EXPECT_EQ(m_config_storer.m_config->m_sock_polling_timeout.timeout, std::chrono::milliseconds(D_CONFIG_SOCKET_POLLING_TIMEOUT_DEF));
    const char* max_value = "4294967295";
    EXPECT_TRUE(m_config_storer.add_socket_polling_timeout_value(name, max_value));
    EXPECT_EQ(m_config_storer.m_config->m_sock_polling_timeout.timeout, std::chrono::milliseconds(4294967295));
    const char* above_max_value = "4294967297";
    EXPECT_TRUE(m_config_storer.add_socket_polling_timeout_value(name, above_max_value));
    EXPECT_EQ(m_config_storer.m_config->m_sock_polling_timeout.timeout, std::chrono::milliseconds(D_CONFIG_SOCKET_POLLING_TIMEOUT_DEF));

    name = "socket_polling_period";
    EXPECT_TRUE(m_config_storer.add_socket_polling_timeout_value(name, in_range_value));
    EXPECT_EQ(m_config_storer.m_config->m_sock_polling_timeout.poll_period, std::chrono::milliseconds(123));
    min_value = "0";
    EXPECT_TRUE(m_config_storer.add_socket_polling_timeout_value(name, min_value));
    EXPECT_EQ(m_config_storer.m_config->m_sock_polling_timeout.poll_period, std::chrono::milliseconds(0));
    below_min_value = "-1";
    EXPECT_TRUE(m_config_storer.add_socket_polling_timeout_value(name, below_min_value));
    EXPECT_EQ(m_config_storer.m_config->m_sock_polling_timeout.poll_period, std::chrono::milliseconds(D_CONFIG_SOCKET_POLLING_PERIOD_DEF));
    EXPECT_TRUE(m_config_storer.add_socket_polling_timeout_value(name, max_value));
    EXPECT_EQ(m_config_storer.m_config->m_sock_polling_timeout.poll_period, std::chrono::milliseconds(4294967295));
    EXPECT_TRUE(m_config_storer.add_socket_polling_timeout_value(name, above_max_value));
    EXPECT_EQ(m_config_storer.m_config->m_sock_polling_timeout.poll_period, std::chrono::milliseconds(D_CONFIG_SOCKET_POLLING_PERIOD_DEF));

    name = "wrong_name";
    EXPECT_FALSE(m_config_storer.add_socket_polling_timeout_value(name, in_range_value));
  
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkMonitorLinkStatePeriodValue
///     :status: accepted
///     :tags: test_interface, test_equi_class, test_boundary
///     :tests: CUSTOM_PARAM_SOMEIP_00001, SC_DSOMEIP_LIB, SC_DSOMEIP_CFG_MNGR_LIB
///
///     **Test Case:**
///
///     Tests the behavior of add_monitor_link_state_period_value()
///
///     **Expected Result:**
///
///     - valid parameter names with valid values will be added and will return true
///     - valid parameter names with invalid values will be overridden with the default value and return true
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkMonitorLinkStatePeriodValue)
{
    config_storer m_config_storer(sd_config_local);
    m_config_storer.m_config_type = e_config_app::SD;
    ara::core::StringView name = "monitor_link_state_period";
    const char* in_range_value = "1234";
    EXPECT_TRUE(m_config_storer.add_monitor_link_state_period_value(name, in_range_value));
    EXPECT_EQ(m_config_storer.m_config->m_monitor_link_state_period, 1234);
    const char* min_value = "1";
    EXPECT_TRUE(m_config_storer.add_monitor_link_state_period_value(name, min_value));
    EXPECT_EQ(m_config_storer.m_config->m_monitor_link_state_period, 1);
    const char* below_min_value = "0";
    EXPECT_TRUE(m_config_storer.add_monitor_link_state_period_value(name, below_min_value));
    EXPECT_EQ(m_config_storer.m_config->m_monitor_link_state_period, D_CONFIG_MONITOR_LINK_STATE_PERIOD_DEF);
    const char* max_value = "4294967295";
    EXPECT_TRUE(m_config_storer.add_monitor_link_state_period_value(name, max_value));
    EXPECT_EQ(m_config_storer.m_config->m_monitor_link_state_period, 4294967295);
    const char* above_max_value = "4294967297";
    EXPECT_TRUE(m_config_storer.add_monitor_link_state_period_value(name, above_max_value));
    EXPECT_EQ(m_config_storer.m_config->m_monitor_link_state_period, D_CONFIG_MONITOR_LINK_STATE_PERIOD_DEF);
    const char* empty_value = "";
    EXPECT_TRUE(m_config_storer.add_monitor_link_state_period_value(name, empty_value));
    EXPECT_EQ(m_config_storer.m_config->m_monitor_link_state_period, D_CONFIG_MONITOR_LINK_STATE_PERIOD_DEF);

    name = "wrong_name";
    EXPECT_FALSE(m_config_storer.add_monitor_link_state_period_value(name, in_range_value));

}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkAddMaxMsgBufferSizeValue
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of add_max_msg_buffer_size_value()
///
///     **Expected Result:**
///
///     - valid parameter names with valid values will be added and will return True
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkAddMaxMsgBufferSizeValue)
{
    config_storer m_config_storer(aa_config_local);
    ara::core::StringView name = "max_tx_buffer_size_for_someip_msg";
    const char* value          = "1234";
    EXPECT_TRUE(m_config_storer.add_max_msg_buffer_size_value(name, value));

    EXPECT_TRUE(m_config_storer.add_max_msg_buffer_size_value(name, "0"));
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkAddSdCollectionTimeoutValue
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of add_sd_collection_timeout_value()
///
///     **Expected Result:**
///
///     - valid parameter names with valid values will be added and will return True
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkAddSdCollectionTimeoutValue)
{
    config_storer m_config_storer(sd_config_local);
    ara::core::StringView name = "sd_collection_timeout";
    const char* value          = "10";
    EXPECT_TRUE(m_config_storer.add_sd_collection_timeout_value(name, value));

    EXPECT_TRUE(m_config_storer.add_sd_collection_timeout_value(name, "9999999999999"));
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkLoadProtocol
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of load_protocol() when
///     testing valid and invalid parameters
///
///     **Expected Result:**
///
///     - valid parameter values will return E_OK
///     - invalid parameter values will set the protocol_type to unknown
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkLoadProtocol)
{
    config_storer m_config_storer(aa_config_local);
    const char* value_string = "tcp";
    protocol_type value      = protocol_type::INIT;
    EXPECT_EQ(m_config_storer.load_protocol(value_string, value), E_Error_Code::E_OK);

    value_string = "non_tcp";
    m_config_storer.load_protocol(value_string, value);
    EXPECT_EQ(value, protocol_type::UNKNOWN);
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkLoadSegmentLength
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of load_segment_length()
///
///     **Expected Result:**
///
///     - invalid parameter values will not return E_OK
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkLoadSegmentLength)
{
    config_storer m_config_storer(aa_config_local);
    const char* value_string = "234";
    uint16_t value           = 10;
    E_Error_Code err_code    = E_Error_Code::E_OK;
    EXPECT_NE(m_config_storer.load_segment_length(value_string, value), err_code);
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_CheckLoadSessionHandling
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of load_session_handling() when
///     testing valid and invalid parameters
///
///     **Expected Result:**
///
///     - value parameter will be modified to True when passing SESSION-HANDLING-ACTIVE
///     - value parameter will be modified to False when passing SESSION-HANDLING-INACTIVE
///     - will not return E_OK when passing an invalid parameter
///
/// @endverbatim
TEST_F(ConfigStorerTest, CheckLoadSessionHandling)
{
    config_storer m_config_storer(aa_config_local);
    E_Error_Code err_code = E_Error_Code::E_OK;
    bool value            = false;
    const char* str_value = "SESSION-HANDLING-ACTIVE";
    m_config_storer.load_session_handling(str_value, value);
    EXPECT_TRUE(value);
    value     = true;
    str_value = "SESSION-HANDLING-INACTIVE";
    m_config_storer.load_session_handling(str_value, value);
    EXPECT_FALSE(value);
    str_value = "NONSESSION-HANDLING-ACTIVE";
    EXPECT_NE(m_config_storer.load_session_handling(str_value, value), err_code);
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_CheckLoadSerializer
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of load_serializer() when
///     testing valid and invalid parameters
///
///     **Expected Result:**
///
///     - value parameter will be modified to E_SIGNALBASED when passing signalBased
///     - value parameter will be modified to E_SOMEIP when passing someip
///     - will return E_INVALID_VALUE when passing an invalid parameter
///
/// @endverbatim
TEST_F(ConfigStorerTest, CheckLoadSerializer)
{
    config_storer m_config_storer(aa_config_local);
    e_serializer value    = e_serializer::E_SOMEIP;
    const char* str_value = "signalBased";
    m_config_storer.load_serializer(str_value, value);
    EXPECT_EQ(value, e_serializer::E_SIGNALBASED);

    str_value = "someip";
    m_config_storer.load_serializer(str_value, value);
    EXPECT_EQ(value, e_serializer::E_SOMEIP);

    str_value = "invalid";
    EXPECT_EQ(m_config_storer.load_serializer(str_value, value), E_Error_Code::E_INVALID_VALUE);
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_CheckGetStringValue
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of get_string_value() when
///     testing valid and invalid parameters
///
///     **Expected Result:**
///
///     - passed str_value parameter will be stored to value parameter when not empty
///     - will return E_NOT_SET when parameter passed to str_value is empty
///
/// @endverbatim
TEST_F(ConfigStorerTest, CheckGetStringValue)
{
    config_storer m_config_storer(aa_config_local);
    E_Error_Code err_code   = E_Error_Code::E_NOT_SET;
    const char* str_value   = "non_empty";
    ara::core::String value = "";
    m_config_storer.get_string_value(str_value, value);
    EXPECT_EQ(value, "non_empty");

    str_value = "";
    EXPECT_EQ(m_config_storer.get_string_value(str_value, value), err_code);
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkGetBoolValue
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of get_bool_value() when
///     testing valid and invalid parameters
///
///     **Expected Result:**
///
///     - will return E_OK when parameter passed is a valid value
///     - will not return E_OK when parameter passed is an invalid value
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkGetBoolValue)
{
    config_storer m_config_storer(aa_config_local);
    const char* str_value = "false";
    bool value            = true;
    EXPECT_EQ(m_config_storer.get_bool_value(str_value, value), E_Error_Code::E_OK);
    str_value = "non_bool";
    EXPECT_NE(m_config_storer.get_bool_value(str_value, value), E_Error_Code::E_OK);
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkGetAddrValue
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of get_addr_value() when
///     testing valid parameters
///
///     **Expected Result:**
///
///     - will return E_OK when parameter passed is a valid value
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkGetAddrValue)
{
    config_storer m_config_storer(aa_config_local);
    const char* str_value   = "123.123.123.10";
    ara::core::String value = "";
    e_config_ipv4 ipv4_type = e_config_ipv4::E_UNICAST;
    EXPECT_EQ(m_config_storer.get_addr_value(str_value, value, ipv4_type), E_Error_Code::E_OK);
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkGetErrorString
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of get_error_string() when
///     testing valid and invalid parameters
///
///     **Expected Result:**
///
///     - will return "" when value passed is E_OK
///     - will return the corresponding error code when value passed is not E_OK
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkGetErrorString)
{
    config_storer m_config_storer(aa_config_local);
    E_Error_Code error_code = E_Error_Code::E_NOT_DEFINED;
    EXPECT_EQ(m_config_storer.get_error_string(error_code), "parameter is not defined");

    error_code = E_Error_Code::E_NOT_SET;
    EXPECT_EQ(m_config_storer.get_error_string(error_code), "value is not set");

    error_code = E_Error_Code::E_IS_ZERO;
    EXPECT_EQ(m_config_storer.get_error_string(error_code), "value is zero");

    error_code = E_Error_Code::E_EMPTY;
    EXPECT_EQ(m_config_storer.get_error_string(error_code), "array is empty (size is 0)");

    error_code = E_Error_Code::E_INVALID_VALUE;
    EXPECT_EQ(m_config_storer.get_error_string(error_code), "value is invalid");

    error_code = E_Error_Code::E_OUT_OF_RANGE;
    EXPECT_EQ(m_config_storer.get_error_string(error_code), "value is out of range");

    error_code = E_Error_Code::E_CANNOT_OPEN;
    EXPECT_EQ(m_config_storer.get_error_string(error_code), "cannot be opened");

    error_code = E_Error_Code::E_INVALID_FORMAT;
    EXPECT_EQ(m_config_storer.get_error_string(error_code), "is an invalid format");

    error_code = E_Error_Code::E_INVALID_IPV4_TX;
    EXPECT_EQ(m_config_storer.get_error_string(error_code), "IPv4 transmission type is invalid");

    error_code = E_Error_Code::E_OK;
    EXPECT_EQ(m_config_storer.get_error_string(error_code), "");
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkAddServicesVlanPriority
///     :status: accepted
///     :tests: TPS_MANI_03280__SOMEIP_00001
///
///     **Test Case:**
///
///     Tests the behavior of add_services_vlan_priority()
///
///     **Expected Result:**
///
///     - returns true when m_socket_option vlan priority value is properly set
///     - the value in the test parameter is set as m_socket_option vlan priority
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkAddServicesVlanPriority)
{
    config_storer m_config_storer_aa(aa_config_local);
    e_config_app m_config_type = e_config_app::AA;
    m_config_storer_aa.init_configuration(m_config_type);

    // Disable static sd
    m_config_storer_aa.m_srv_cfg                    = std::make_shared<service_instance_config_s>();
    m_config_storer_aa.m_vlan                       = std::make_shared<vlans_element_s>();
    m_config_storer_aa.m_srv_cfg->static_sd_enabled = false;

    // Test cases for AA config_type
    // Test case for valid parameters for service instance priority
    ara::core::StringView name = "service_instance_priority";
    EXPECT_TRUE(m_config_storer_aa.add_services_vlan_priority(name, "1"));
    EXPECT_EQ(m_config_storer_aa.m_socket_option->service_instance_priority.value, 1);
    EXPECT_TRUE(m_config_storer_aa.m_socket_option->service_instance_priority.is_set);

    // Test case for valid parameters for sd priority
    // Reset values for m_socket_option
    m_config_storer_aa.m_socket_option.reset(new socket_options);

    name = "sd_priority";
    EXPECT_TRUE(m_config_storer_aa.add_services_vlan_priority(name, "2"));
    EXPECT_EQ(m_config_storer_aa.m_vlan->sd_priority.value, 2);
    EXPECT_TRUE(m_config_storer_aa.m_vlan->sd_priority.is_set);

    // Test case for valid parameters for non-static sd ipv4 address priority
    // Reset values for m_socket_option
    m_config_storer_aa.m_socket_option.reset(new socket_options);

    name = "src_ipv4_address_priority";
    EXPECT_TRUE(m_config_storer_aa.add_services_vlan_priority(name, "3"));
    EXPECT_EQ(m_config_storer_aa.m_vlan->src_ipv4_address_priority.value, 3);
    EXPECT_TRUE(m_config_storer_aa.m_vlan->src_ipv4_address_priority.is_set);

    // Test case for valid parameters for non-static sd unreliable port priority
    // Reset values for m_socket_option
    m_config_storer_aa.m_socket_option.reset(new socket_options);

    name = "src_unreliable_port_priority";
    EXPECT_TRUE(m_config_storer_aa.add_services_vlan_priority(name, "4"));
    EXPECT_EQ(m_config_storer_aa.m_vlan->src_unreliable_port_priority.value, 4);
    EXPECT_TRUE(m_config_storer_aa.m_vlan->src_unreliable_port_priority.is_set);

    // Test case for valid parameters for non-static sd reliable port priority
    // Reset values for m_socket_option
    m_config_storer_aa.m_socket_option.reset(new socket_options);

    name = "src_reliable_port_priority";
    EXPECT_TRUE(m_config_storer_aa.add_services_vlan_priority(name, "5"));
    EXPECT_EQ(m_config_storer_aa.m_vlan->src_reliable_port_priority.value, 5);
    EXPECT_TRUE(m_config_storer_aa.m_vlan->src_reliable_port_priority.is_set);

    // Test case for valid parameters for non-static sd static ipv4 address priority
    // Reset values for m_socket_option
    m_config_storer_aa.m_socket_option.reset(new socket_options);

    name = "static_sd_src_ipv4_address_priority";
    EXPECT_FALSE(m_config_storer_aa.add_services_vlan_priority(name, "5"));

    // Test case for valid parameters for non-static sd static src reliable port priority
    // Reset values for m_socket_option
    m_config_storer_aa.m_socket_option.reset(new socket_options);

    name = "static_sd_src_reliable_port_priority";
    EXPECT_FALSE(m_config_storer_aa.add_services_vlan_priority(name, "4"));

    // Test case for valid parameters for non-static sd static src unreliable port priority
    // Reset values for m_socket_option
    m_config_storer_aa.m_socket_option.reset(new socket_options);

    name = "static_sd_src_unreliable_port_priority";
    EXPECT_FALSE(m_config_storer_aa.add_services_vlan_priority(name, "3"));

    // Test case for out-of-range value parameter
    // Reset values for m_socket_option
    m_config_storer_aa.m_socket_option.reset(new socket_options);

    name = "service_instance_priority";
    EXPECT_FALSE(m_config_storer_aa.add_services_vlan_priority(name, "8"));

    // Test case for invalid value parameter
    // Reset values for m_socket_option
    m_config_storer_aa.m_socket_option.reset(new socket_options);

    EXPECT_FALSE(m_config_storer_aa.add_services_vlan_priority(name, "invalid_value"));

    // Enable static_sd
    m_config_storer_aa.m_srv_cfg->static_sd_enabled = true;

    // Test case for valid parameters for static sd ipv4 address priority
    // Reset values for m_socket_option
    m_config_storer_aa.m_socket_option.reset(new socket_options);

    name = "static_sd_src_ipv4_address_priority";
    EXPECT_TRUE(m_config_storer_aa.add_services_vlan_priority(name, "3"));
    EXPECT_EQ(m_config_storer_aa.m_vlan->src_ipv4_address_priority.value, 3);
    EXPECT_TRUE(m_config_storer_aa.m_vlan->src_ipv4_address_priority.is_set);

    // Test case for valid parameters for static sd unreliable port priority
    // Reset values for m_socket_option
    m_config_storer_aa.m_socket_option.reset(new socket_options);

    name = "static_sd_src_unreliable_port_priority";
    EXPECT_TRUE(m_config_storer_aa.add_services_vlan_priority(name, "4"));
    EXPECT_EQ(m_config_storer_aa.m_vlan->src_unreliable_port_priority.value, 4);
    EXPECT_TRUE(m_config_storer_aa.m_vlan->src_unreliable_port_priority.is_set);

    // Test case for valid parameters for static sd reliable port priority
    // Reset values for m_socket_option
    m_config_storer_aa.m_socket_option.reset(new socket_options);

    name = "static_sd_src_reliable_port_priority";
    EXPECT_TRUE(m_config_storer_aa.add_services_vlan_priority(name, "5"));
    EXPECT_EQ(m_config_storer_aa.m_vlan->src_reliable_port_priority.value, 5);
    EXPECT_TRUE(m_config_storer_aa.m_vlan->src_reliable_port_priority.is_set);

    // Test case for valid parameters for static sd ipv4 address priority
    // Reset values for m_socket_option
    m_config_storer_aa.m_socket_option.reset(new socket_options);

    name = "src_ipv4_address_priority";
    EXPECT_FALSE(m_config_storer_aa.add_services_vlan_priority(name, "5"));

    // Test case for valid parameters for static sd src reliable port priority
    // Reset values for m_socket_option
    m_config_storer_aa.m_socket_option.reset(new socket_options);

    name = "src_reliable_port_priority";
    EXPECT_FALSE(m_config_storer_aa.add_services_vlan_priority(name, "4"));

    // Test case for valid parameters for static sd src unreliable port priority
    // Reset values for m_socket_option
    m_config_storer_aa.m_socket_option.reset(new socket_options);

    name = "src_unreliable_port_priority";
    EXPECT_FALSE(m_config_storer_aa.add_services_vlan_priority(name, "3"));

    // Test case for empty parameter name
    // Reset values for m_socket_option
    m_config_storer_aa.m_socket_option.reset(new socket_options);

    name = "";
    EXPECT_FALSE(m_config_storer_aa.add_services_vlan_priority(name, "5"));

    // Test case for invalid parameter name
    // Reset values for m_socket_option
    m_config_storer_aa.m_socket_option.reset(new socket_options);

    name = "invalid";
    EXPECT_FALSE(m_config_storer_aa.add_services_vlan_priority(name, "1"));

    // Test case for empty value parameter
    // Reset values for m_socket_option
    m_config_storer_aa.m_socket_option.reset(new socket_options);

    name = "static_sd_src_ipv4_address_priority";
    EXPECT_FALSE(m_config_storer_aa.add_services_vlan_priority(name, ""));

    // Test cases for SD config_type
    config_storer m_config_storer_sd(sd_config_local);
    m_config_type = e_config_app::SD;
    m_config_storer_sd.init_configuration(m_config_type);

    // Disable static sd
    m_config_storer_sd.m_srv_cfg                    = std::make_shared<service_instance_config_s>();
    m_config_storer_sd.m_vlan                       = std::make_shared<vlans_element_s>();
    m_config_storer_sd.m_srv_cfg->static_sd_enabled = false;

    // Test case for valid parameters for service instance priority
    name = "service_instance_priority";
    EXPECT_TRUE(m_config_storer_sd.add_services_vlan_priority(name, "1"));
    EXPECT_EQ(m_config_storer_sd.m_socket_option->service_instance_priority.value, 1);
    EXPECT_TRUE(m_config_storer_sd.m_socket_option->service_instance_priority.is_set);

    // Test case for valid parameters for sd priority
    // Reset values for m_socket_option
    m_config_storer_sd.m_socket_option.reset(new socket_options);

    name = "sd_priority";
    EXPECT_TRUE(m_config_storer_sd.add_services_vlan_priority(name, "2"));
    EXPECT_EQ(m_config_storer_sd.m_vlan->sd_priority.value, 2);
    EXPECT_TRUE(m_config_storer_sd.m_vlan->sd_priority.is_set);

    // Test case for valid parameters for non-static sd ipv4 address priority
    // Reset values for m_socket_option
    m_config_storer_sd.m_socket_option.reset(new socket_options);

    name = "src_ipv4_address_priority";
    EXPECT_TRUE(m_config_storer_sd.add_services_vlan_priority(name, "3"));
    EXPECT_EQ(m_config_storer_sd.m_vlan->src_ipv4_address_priority.value, 3);
    EXPECT_TRUE(m_config_storer_sd.m_vlan->src_ipv4_address_priority.is_set);

    // Test case for valid parameters for non-static sd unreliable port priority
    // Reset values for m_socket_option
    m_config_storer_sd.m_socket_option.reset(new socket_options);

    name = "src_unreliable_port_priority";
    EXPECT_TRUE(m_config_storer_sd.add_services_vlan_priority(name, "4"));
    EXPECT_EQ(m_config_storer_sd.m_vlan->src_unreliable_port_priority.value, 4);
    EXPECT_TRUE(m_config_storer_sd.m_vlan->src_unreliable_port_priority.is_set);

    // Test case for valid parameters for non-static sd reliable port priority
    // Reset values for m_socket_option
    m_config_storer_sd.m_socket_option.reset(new socket_options);

    name = "src_reliable_port_priority";
    EXPECT_TRUE(m_config_storer_sd.add_services_vlan_priority(name, "5"));
    EXPECT_EQ(m_config_storer_sd.m_vlan->src_reliable_port_priority.value, 5);
    EXPECT_TRUE(m_config_storer_sd.m_vlan->src_reliable_port_priority.is_set);

    // Test case for valid parameters for non-static sd static ipv4 address priority
    // Reset values for m_socket_option
    m_config_storer_sd.m_socket_option.reset(new socket_options);

    name = "static_sd_src_ipv4_address_priority";
    EXPECT_FALSE(m_config_storer_sd.add_services_vlan_priority(name, "5"));

    // Test case for valid parameters for non-static sd static src reliable port priority
    // Reset values for m_socket_option
    m_config_storer_sd.m_socket_option.reset(new socket_options);

    name = "static_sd_src_reliable_port_priority";
    EXPECT_FALSE(m_config_storer_sd.add_services_vlan_priority(name, "4"));

    // Test case for valid parameters for non-static sd static src unreliable port priority
    // Reset values for m_socket_option
    m_config_storer_sd.m_socket_option.reset(new socket_options);

    name = "static_sd_src_unreliable_port_priority";
    EXPECT_FALSE(m_config_storer_sd.add_services_vlan_priority(name, "3"));

    // Test case for out-of-range value parameter
    // Reset values for m_socket_option
    m_config_storer_sd.m_socket_option.reset(new socket_options);

    name = "service_instance_priority";
    EXPECT_FALSE(m_config_storer_sd.add_services_vlan_priority(name, "9"));

    // Test case for invalid value parameter
    // Reset values for m_socket_option
    m_config_storer_sd.m_socket_option.reset(new socket_options);

    EXPECT_FALSE(m_config_storer_sd.add_services_vlan_priority(name, "invalid_value"));

    // Enable static_sd
    m_config_storer_sd.m_srv_cfg->static_sd_enabled = true;

    // Test case for valid parameters for static sd ipv4 address priority
    // Reset values for m_socket_option
    m_config_storer_sd.m_socket_option.reset(new socket_options);

    name = "static_sd_src_ipv4_address_priority";
    EXPECT_TRUE(m_config_storer_sd.add_services_vlan_priority(name, "3"));
    EXPECT_EQ(m_config_storer_sd.m_vlan->src_ipv4_address_priority.value, 3);
    EXPECT_TRUE(m_config_storer_sd.m_vlan->src_ipv4_address_priority.is_set);

    // Test case for valid parameters for static sd unreliable port priority
    // Reset values for m_socket_option
    m_config_storer_sd.m_socket_option.reset(new socket_options);

    name = "static_sd_src_unreliable_port_priority";
    EXPECT_TRUE(m_config_storer_sd.add_services_vlan_priority(name, "4"));
    EXPECT_EQ(m_config_storer_sd.m_vlan->src_unreliable_port_priority.value, 4);
    EXPECT_TRUE(m_config_storer_sd.m_vlan->src_unreliable_port_priority.is_set);

    // Test case for valid parameters for static sd reliable port priority
    // Reset values for m_socket_option
    m_config_storer_sd.m_socket_option.reset(new socket_options);

    name = "static_sd_src_reliable_port_priority";
    EXPECT_TRUE(m_config_storer_sd.add_services_vlan_priority(name, "5"));
    EXPECT_EQ(m_config_storer_sd.m_vlan->src_reliable_port_priority.value, 5);
    EXPECT_TRUE(m_config_storer_sd.m_vlan->src_reliable_port_priority.is_set);

    // Test case for valid parameters for static sd ipv4 address priority
    // Reset values for m_socket_option
    m_config_storer_sd.m_socket_option.reset(new socket_options);

    name = "src_ipv4_address_priority";
    EXPECT_FALSE(m_config_storer_sd.add_services_vlan_priority(name, "5"));

    // Test case for valid parameters for static sd src reliable port priority
    // Reset values for m_socket_option
    m_config_storer_sd.m_socket_option.reset(new socket_options);

    name = "src_reliable_port_priority";
    EXPECT_FALSE(m_config_storer_sd.add_services_vlan_priority(name, "4"));

    // Test case for valid parameters for static sd src unreliable port priority
    // Reset values for m_socket_option
    m_config_storer_sd.m_socket_option.reset(new socket_options);

    name = "src_unreliable_port_priority";
    EXPECT_FALSE(m_config_storer_sd.add_services_vlan_priority(name, "3"));

    // Test case for empty parameter name
    // Reset values for m_socket_option
    m_config_storer_sd.m_socket_option.reset(new socket_options);

    name = "";
    EXPECT_FALSE(m_config_storer_sd.add_services_vlan_priority(name, "5"));

    // Test case for invalid parameter name
    // Reset values for m_socket_option
    m_config_storer_sd.m_socket_option.reset(new socket_options);

    name = "invalid";
    EXPECT_FALSE(m_config_storer_sd.add_services_vlan_priority(name, "1"));

    // Test case for empty value parameter
    // Reset values for m_socket_option
    m_config_storer_sd.m_socket_option.reset(new socket_options);

    name = "static_sd_src_ipv4_address_priority";
    EXPECT_FALSE(m_config_storer_sd.add_services_vlan_priority(name, ""));
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkSetSDVlanPriority
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of set_sd_vlan_priority()
///
///     **Expected Result:**
///
///     - m_so_config will be empty if sd_priority is not set
///     - m_so_config will be set to the priority set in sd_priority
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkSetSDVlanPriority)
{
    ara::core::Vector<service_type> s_type{service_type::SERVICES, service_type::REQUIRED_SERVICES};
    so_addr_info key{false, 1, "123.456.789.0", e_socket_type::UNKNOWN};

    for (auto type : s_type)
    {
        config_storer m_config_storer(sd_config_local);
        m_config_storer.init_services(type);
        m_config_storer.init_services_vlan();

        // Test case when m_socket_option sd_priority is not set
        m_config_storer.m_config->m_so_config.clear();
        m_config_storer.set_sd_vlan_priority();
        EXPECT_TRUE(m_config_storer.m_config->m_so_config.empty());

        // Test case when m_socket_option sd_priority is set
        m_config_storer.m_config->m_so_config.clear();
        m_config_storer.m_vlan->sd_priority.value          = 6;
        m_config_storer.m_vlan->sd_priority.is_set         = true;
        m_config_storer.m_vlan->sd_config.src_ipv4_address = "123.456.789.0";
        m_config_storer.m_vlan->sd_config.port             = 1;

        m_config_storer.set_sd_vlan_priority();
        EXPECT_EQ(m_config_storer.m_config->m_so_config[key].priority.value, 6);
        EXPECT_TRUE(m_config_storer.m_config->m_so_config[key].priority.is_set);
    }
}

/// @addtogroup ConfigStorer_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigStorerTest
///     :id: TS_UT_ConfigStorer_checkSetAAVlanPriority
///     :status: accepted
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of set_aa_vlan_priority()
///
///     **Expected Result:**
///
///     - m_so_config will be empty when both tcp_port and udp_port in static_sd_config is 0
///     - m_so_config priority for sd will be set to the configured value in static_sd_config when tcp_port is not equal
///       to 0
///     - m_so_config priority for sd will be set to the configured value in static_sd_config when udp_port is not equal
///       to 0
///     - m_so_config will be empty when both tcp_port and udp_port in m_srv_cfg is 0
///     - m_so_config priority for sd will be set to the configured value in m_srv_cfg when tcp_port is not equal to 0
///     - m_so_config priority for sd will be set to the configured value in m_srv_cfg when udp_port is not equal to 0
///
/// @endverbatim
TEST_F(ConfigStorerTest, checkSetAAVlanPriority)
{
    ara::core::Vector<service_type> s_type{service_type::SERVICES, service_type::REQUIRED_SERVICES};

    for (auto type : s_type)
    {
        config_storer m_config_storer(aa_config_local);
        m_config_storer.init_services(type);
        m_config_storer.init_services_vlan();
        so_addr_info key{true, 17, "192.168.0.1", e_socket_type::UNKNOWN};

        // Test case for static sd when udp_port == 0 and tcp_port == 0
        m_config_storer.m_config->m_so_config.clear();
        m_config_storer.m_srv_cfg->static_sd_enabled                     = true;
        m_config_storer.m_vlan->src_address                              = "192.168.0.1";
        m_config_storer.m_vlan->src_ports.tcp_port                       = 0;
        m_config_storer.m_vlan->src_ports.udp_port                       = 0;
        m_config_storer.m_srv_cfg->static_sd_config.src_ip_addr.ip_addr  = "192.168.0.1";
        m_config_storer.m_srv_cfg->static_sd_config.src_ip_addr.tcp_port = 0;
        m_config_storer.m_srv_cfg->static_sd_config.src_ip_addr.udp_port = 0;

        m_config_storer.set_aa_vlan_priority();
        EXPECT_TRUE(m_config_storer.m_config->m_so_config.empty());

        // Test case for static sd when tcp_port != 0 and udp_port == 0
        m_config_storer.m_config->m_so_config.clear();
        m_config_storer.m_srv_cfg->static_sd_config.src_ip_addr.tcp_port = 17;
        m_config_storer.m_srv_cfg->static_sd_config.src_ip_addr.udp_port = 0;

        m_config_storer.set_aa_vlan_priority();
        EXPECT_FALSE(m_config_storer.m_config->m_so_config.empty());
        ASSERT_NE(m_config_storer.m_config->m_so_config.find(key), m_config_storer.m_config->m_so_config.end());
        EXPECT_TRUE(m_config_storer.m_config->m_so_config[key].priority.is_set);
        EXPECT_EQ(m_config_storer.m_config->m_so_config[key].priority.value, 3);

        // Test case for static sd when tcp_port == 0 and udp_port != 0
        m_config_storer.m_config->m_so_config.clear();
        m_config_storer.m_srv_cfg->static_sd_config.src_ip_addr.tcp_port = 0;
        m_config_storer.m_srv_cfg->static_sd_config.src_ip_addr.udp_port = 61;
        key.is_reliable                                                  = false;
        key.port                                                         = 61;

        m_config_storer.set_aa_vlan_priority();
        EXPECT_FALSE(m_config_storer.m_config->m_so_config.empty());
        ASSERT_NE(m_config_storer.m_config->m_so_config.find(key), m_config_storer.m_config->m_so_config.end());
        EXPECT_TRUE(m_config_storer.m_config->m_so_config[key].priority.is_set);
        EXPECT_EQ(m_config_storer.m_config->m_so_config[key].priority.value, 3);

        // Test case for non-static sd when udp_port == 0 and tcp_port == 0
        m_config_storer.m_config->m_so_config.clear();
        m_config_storer.m_srv_cfg->static_sd_enabled = false;

        m_config_storer.set_aa_vlan_priority();
        EXPECT_TRUE(m_config_storer.m_config->m_so_config.empty());

        // Test case for non-static sd when tcp_port != 0 and udp_port == 0
        m_config_storer.m_config->m_so_config.clear();
        m_config_storer.m_vlan->src_ports.tcp_port = 17;
        m_config_storer.m_vlan->src_ports.udp_port = 0;
        key.is_reliable                            = true;
        key.port                                   = 17;

        m_config_storer.set_aa_vlan_priority();
        EXPECT_FALSE(m_config_storer.m_config->m_so_config.empty());
        ASSERT_NE(m_config_storer.m_config->m_so_config.find(key), m_config_storer.m_config->m_so_config.end());
        EXPECT_TRUE(m_config_storer.m_config->m_so_config[key].priority.is_set);
        EXPECT_EQ(m_config_storer.m_config->m_so_config[key].priority.value, 3);

        // Test case for non-static sd when tcp_port == 0 and udp_port != 0
        m_config_storer.m_config->m_so_config.clear();
        m_config_storer.m_vlan->src_ports.tcp_port = 0;
        m_config_storer.m_vlan->src_ports.udp_port = 61;
        key.is_reliable                            = false;
        key.port                                   = 61;

        m_config_storer.set_aa_vlan_priority();
        EXPECT_FALSE(m_config_storer.m_config->m_so_config.empty());
        ASSERT_NE(m_config_storer.m_config->m_so_config.find(key), m_config_storer.m_config->m_so_config.end());
        EXPECT_TRUE(m_config_storer.m_config->m_so_config[key].priority.is_set);
        EXPECT_EQ(m_config_storer.m_config->m_so_config[key].priority.value, 3);
    }
}
} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
