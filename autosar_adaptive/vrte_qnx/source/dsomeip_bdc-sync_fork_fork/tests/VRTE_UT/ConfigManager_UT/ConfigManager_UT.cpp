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

#include "config_manager.h"

#include "gtest/gtest.h"
#include <cstdlib>
#include <ctime>

#ifdef _QNX_
#    include <dlfcn.h>
#endif

namespace ara
{
namespace com
{
namespace someip
{
namespace testing
{
// Configuration File Data
const ara::core::String g_app_name{"sample_appl_name"};
const ara::com::someip::service_id_t g_service_id{0x63};
const ara::com::someip::instance_id_t g_instance_id{0x13};
const ara::com::someip::instance_id_t g_instance_id_b{0x14};
const ara::com::someip::major_version_t g_major{0x1};
const ara::com::someip::client_id_t g_client_id{0x30e5};

const ara::com::someip::eventgroup_id_t g_evtgrp_a{0x0001};
const ara::com::someip::eventgroup_id_t g_evtgrp_b{0x0002};
const ara::com::someip::eventgroup_id_t g_evtgrp_c{0x0003};
ara::com::someip::vlans_element_s vlan_element;

void initialize_someip_appl(ara::com::someip::config_manager& config_manager)
{
    const ara::com::someip::method_id_t method_id{0xfa0};

    std::tuple<ara::com::someip::service_id_t, ara::com::someip::instance_id_t, ara::com::someip::major_version_t>
        svc_key = std::make_tuple(g_service_id, g_instance_id, g_major);
    ara::core::Map<ara::com::someip::method_id_t, ara::com::someip::client_id_t> client_val;
    client_val[method_id]                                  = g_client_id;
    std::shared_ptr<ara::com::someip::application_s> appl  = std::make_shared<ara::com::someip::application_s>();
    appl->name                                             = g_app_name;
    appl->client_ids[svc_key]                              = client_val;
    config_manager.m_aa_config->m_applications[g_app_name] = appl;
    config_manager.m_sd_config->m_applications[g_app_name] = appl;
}

void initialize_someip_configs(ara::com::someip::config_manager& config_manager,
                               ara::com::someip::e_config_app config_type)
{
    const ara::com::someip::service_instance_t service_instance{
        service_instance_t{g_service_id, g_instance_id, g_major}};

    // test: CNF_MNG19
    const ara::com::someip::service_instance_t service_instance_x{service_instance_t{0x60, g_instance_id, g_major}};
    const ara::com::someip::service_instance_t service_instance_y{service_instance_t{0x61, g_instance_id, g_major}};
    const ara::com::someip::service_instance_t service_instance_z{service_instance_t{0x62, g_instance_id, g_major}};
    const ara::com::someip::service_instance_t service_instance_w{service_instance_t{0x61, g_instance_id, g_major}};

    std::shared_ptr<ara::com::someip::service_instance_config_s> service_instance_inst_0
        = std::make_shared<ara::com::someip::service_instance_config_s>();
    service_instance_inst_0->vlans.push_back(vlan_element);
    // blank instance

    std::shared_ptr<ara::com::someip::service_instance_config_s> service_instance_inst_2
        = std::make_shared<ara::com::someip::service_instance_config_s>();
    service_instance_inst_2->vlans.push_back(vlan_element);
    service_instance_inst_2->vlans[0].sd_config.port                       = 0x1771;
    service_instance_inst_2->vlans[0].sd_config.src_ipv4_address           = "192.168.1.20";
    service_instance_inst_2->vlans[0].sd_config.dst_ipv4_multicast_address = "192.168.1.10";

    std::shared_ptr<ara::com::someip::service_instance_config_s> service_instance_inst_1
        = std::make_shared<ara::com::someip::service_instance_config_s>();
    service_instance_inst_1->vlans.push_back(vlan_element);
    service_instance_inst_1->vlans[0].sd_config.port                       = 0x1772;
    service_instance_inst_1->vlans[0].sd_config.src_ipv4_address           = "192.168.1.30";
    service_instance_inst_1->vlans[0].sd_config.dst_ipv4_multicast_address = "192.168.1.30";

    // test: CNF_MNG19

    std::shared_ptr<ara::com::someip::service_instance_config_s> service_instance_inst
        = std::make_shared<ara::com::someip::service_instance_config_s>();
    service_instance_inst->vlans.push_back(vlan_element);
    service_instance_inst->service_id  = g_service_id;
    service_instance_inst->instance_id = g_instance_id;

    std::shared_ptr<ara::com::someip::service_instance_config_s> service_instance_inst_b
        = std::make_shared<ara::com::someip::service_instance_config_s>();
    service_instance_inst_b->vlans.push_back(vlan_element);
    service_instance_inst_b->service_id  = g_service_id;
    service_instance_inst_b->instance_id = g_instance_id_b;

    service_instance_inst->static_sd_enabled                     = true;
    service_instance_inst->static_sd_config.src_ip_addr.ip_addr  = "192.168.1.10";
    service_instance_inst->static_sd_config.src_ip_addr.tcp_port = 0x1770;
    service_instance_inst->static_sd_config.src_ip_addr.udp_port = 0x1388;

    service_instance_inst->vlans[0].sd_config.port                       = 0x1770;
    service_instance_inst->vlans[0].sd_config.src_ipv4_address           = "192.168.1.10";
    service_instance_inst->vlans[0].sd_config.dst_ipv4_multicast_address = "192.168.1.20";

    service_instance_inst->vlans[0].src_address        = "192.168.1.10";
    service_instance_inst->vlans[0].src_ports.tcp_port = 0x1770;
    service_instance_inst->vlans[0].src_ports.udp_port = 0x1388;

    service_instance_inst->methods[0xc12]            = std::make_shared<ara::com::someip::method_config_s>();
    service_instance_inst->methods[0xc12]->method_id = 0xc12;

    service_instance_inst->initial_delay.minimum_delay.is_set = true;
    service_instance_inst->initial_delay.minimum_delay.value  = 1000;

    service_instance_inst->initial_delay.maximum_delay.is_set = true;
    service_instance_inst->initial_delay.maximum_delay.value  = 10000;

    service_instance_inst->initial_delay.repetitions_max.is_set = true;
    service_instance_inst->initial_delay.repetitions_max.value  = 100;

    service_instance_inst->initial_delay.repetitions_base.is_set = true;
    service_instance_inst->initial_delay.repetitions_base.value  = 1000;

    std::shared_ptr<ara::com::someip::eventgroup_config_s> eventgroup_a
        = std::make_shared<ara::com::someip::eventgroup_config_s>();
    eventgroup_a->eventgroup_id = g_evtgrp_a;
    std::shared_ptr<ara::com::someip::eventgroup_config_s> eventgroup_b
        = std::make_shared<ara::com::someip::eventgroup_config_s>();
    eventgroup_b->eventgroup_id = g_evtgrp_b;
    std::shared_ptr<ara::com::someip::eventgroup_config_s> eventgroup_c
        = std::make_shared<ara::com::someip::eventgroup_config_s>();
    eventgroup_c->eventgroup_id = g_evtgrp_c;

    service_instance_inst->eventgroups[g_evtgrp_a] = eventgroup_a;
    service_instance_inst->eventgroups[g_evtgrp_b] = eventgroup_b;
    service_instance_inst->eventgroups[g_evtgrp_c] = eventgroup_c;

    config_manager.m_sd_config->m_services.clear();
    config_manager.m_sd_config->m_required_services.clear();

    if (config_type == ara::com::someip::e_config_app::AA)
    {
        config_manager.m_aa_config->m_services[service_instance] = service_instance_inst;

        config_manager.m_aa_config->m_required_services[service_instance] = service_instance_inst;
    }
    else
    {
        config_manager.m_sd_config->m_services[service_instance] = service_instance_inst;

        config_manager.m_sd_config->m_services[service_instance_x] = service_instance_inst_0;
        config_manager.m_sd_config->m_services[service_instance_w] = service_instance_inst_1;

        config_manager.m_sd_config->m_required_services[service_instance] = service_instance_inst;

        config_manager.m_sd_config->m_required_services[service_instance_x] = service_instance_inst_0;
        config_manager.m_sd_config->m_required_services[service_instance_y] = service_instance_inst;
        config_manager.m_sd_config->m_required_services[service_instance_z] = service_instance_inst_2;
    }
}
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigManagerTest
///     :id: TS_UT_ConfigManager
///     :tags: test_interface
///         .. doxygengroup:: ConfigManager_Test_Cases
///             :project: VRTE
///
/// @endverbatim
class ConfigManagerTest : public ::testing::Test
{
protected:
    ara::com::someip::config_manager& config_manager = ara::com::someip::config_manager::get_instance();
    virtual void SetUp() override
    {
        initialize_someip_appl(config_manager);
        initialize_someip_configs(config_manager, ara::com::someip::e_config_app::AA);
        initialize_someip_configs(config_manager, ara::com::someip::e_config_app::SD);
    }

    virtual void TearDown() override
    {
    }
};

//#if 1 // OK
///
/// @brief Tests that the return value is correct if all values within the file are valid
///
/// Expected:
/// - 0x30e5 is returned to the client id
/// - true is returned if values are valid
///
TEST_F(ConfigManagerTest, GetClientIdValidValues)
{
    // Initialize Test Data and Parameters
    const ara::core::String g_app_name{"sample_appl_name"};
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};
    const ara::com::someip::method_id_t method_id{0xfa0};
    const ara::com::someip::client_id_t g_client_id{0x30e5};

    std::tuple<ara::com::someip::service_id_t, ara::com::someip::instance_id_t, ara::com::someip::major_version_t>
        svc_key = std::make_tuple(g_service_id, g_instance_id, g_major);
    ara::core::Map<ara::com::someip::method_id_t, ara::com::someip::client_id_t> client_val;
    client_val[method_id]                                  = g_client_id;
    std::shared_ptr<ara::com::someip::application_s> appl  = std::make_shared<ara::com::someip::application_s>();
    appl->name                                             = g_app_name;
    appl->client_ids[svc_key]                              = client_val;
    config_manager.m_aa_config->m_applications[g_app_name] = appl;

    const ara::com::someip::service_instance_t service_instance{
        service_instance_t{g_service_id, g_instance_id, g_major}};

    std::shared_ptr<ara::com::someip::service_instance_config_s> service_instance_inst
        = std::make_shared<ara::com::someip::service_instance_config_s>();
    service_instance_inst->service_id  = g_service_id;
    service_instance_inst->instance_id = g_instance_id;

    config_manager.m_aa_config->m_services[service_instance] = service_instance_inst;

    ara::com::someip::client_id_t ret_client_id{0};
    bool out_method_exists{false};

    ret_client_id = config_manager
                        .get_client_id(g_service_id, g_instance_id, g_major, method_id, g_app_name, out_method_exists);

    EXPECT_EQ(ret_client_id, g_client_id);
    EXPECT_TRUE(out_method_exists);
}

///
/// @brief Tests that checks whether a valid service ID is not found in client_definitions
///
/// Expected:
/// - 0 is returned to the client id
/// - false is returned if an out method exists
///
TEST_F(ConfigManagerTest, GetClientIdServiceIdNotFound)
{
    // Test Parameters
    const ara::core::String g_app_name{"sample_appl_name"};
    const ara::com::someip::service_id_t g_service_id{0x73};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};
    const ara::com::someip::method_id_t method_id{0xfa0};

    ara::com::someip::client_id_t ret_client_id{0};
    bool out_method_exists{false};
    ara::com::someip::client_id_t expected_client_id{0};

    ret_client_id = config_manager
                        .get_client_id(g_service_id, g_instance_id, g_major, method_id, g_app_name, out_method_exists);

    EXPECT_EQ(ret_client_id, expected_client_id);
    EXPECT_FALSE(out_method_exists);
}

///
/// @brief Tests that checks whether a valid instance ID is not found in client_server_operations
///
/// Expected:
/// - 0 is returned to the client id
/// - false is returned if an out method exists
///
TEST_F(ConfigManagerTest, GetClientIdInstanceIdNotFound)
{
    // Test Parameters
    const ara::core::String g_app_name{"sample_appl_name"};
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x23};
    const ara::com::someip::major_version_t g_major{0x1};
    const ara::com::someip::method_id_t method_id{0xfa0};

    ara::com::someip::client_id_t ret_client_id{0};
    bool out_method_exists{false};
    ara::com::someip::client_id_t expected_client_id{0};

    ret_client_id = config_manager
                        .get_client_id(g_service_id, g_instance_id, g_major, method_id, g_app_name, out_method_exists);

    EXPECT_EQ(ret_client_id, expected_client_id);
    EXPECT_FALSE(out_method_exists);
}

///
/// @brief Tests that checks whether a valid method ID is not found in client_definitions
///
/// Expected:
/// - 0 is returned to the client id
/// - false is returned if an out method exists
///
TEST_F(ConfigManagerTest, GetClientIdMethodIdNotFound)
{
    // Test Parameters
    const ara::core::String g_app_name{"sample_appl_name"};
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};
    const ara::com::someip::method_id_t method_id{0xea0};

    ara::com::someip::client_id_t ret_client_id{0};
    bool out_method_exists{false};
    ara::com::someip::client_id_t expected_client_id{0};

    ret_client_id = config_manager
                        .get_client_id(g_service_id, g_instance_id, g_major, method_id, g_app_name, out_method_exists);

    EXPECT_EQ(ret_client_id, expected_client_id);
    EXPECT_FALSE(out_method_exists);
}

///
/// @brief Tests that checks whether an application name is not defined in the JSON
///
/// Expected:
/// - 0 is returned to the client id
/// - false is returned if an out method exists
///
TEST_F(ConfigManagerTest, GetClientIdAppNameNotDefined)
{
    // Test Parameters
    const ara::core::String appl_name{"sample_aa_com_fusion_z"};
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};
    const ara::com::someip::method_id_t method_id{0xfa0};
    const ara::com::someip::client_id_t g_client_id{0x30e5};

    ara::com::someip::client_id_t ret_client_id{0};
    bool out_method_exists{false};
    ara::com::someip::client_id_t expected_client_id{0};

    ret_client_id = config_manager
                        .get_client_id(g_service_id, g_instance_id, g_major, method_id, appl_name, out_method_exists);

    EXPECT_EQ(ret_client_id, expected_client_id);
    EXPECT_FALSE(out_method_exists);
}

///
/// @brief Tests that gets the event list with 3 eventgroups in AA Config
///
/// Expected:
/// - json eventgroup list is correctly matched with the expected eventgroup list
///
TEST_F(ConfigManagerTest, GetEventListThreeEventgroupsAAConfig)
{
    // Initialize Test Data and Parameters
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};

    const ara::com::someip::eventgroup_id_t g_evtgrp_a{0x0001};
    const ara::com::someip::eventgroup_id_t g_evtgrp_b{0x0002};
    const ara::com::someip::eventgroup_id_t g_evtgrp_c{0x0003};

    const ara::com::someip::service_instance_t service_instance{
        service_instance_t{g_service_id, g_instance_id, g_major}};

    std::shared_ptr<ara::com::someip::service_instance_config_s> service_instance_inst
        = std::make_shared<ara::com::someip::service_instance_config_s>();
    service_instance_inst->service_id  = g_service_id;
    service_instance_inst->instance_id = g_instance_id;

    std::shared_ptr<ara::com::someip::eventgroup_config_s> eventgroup_a
        = std::make_shared<ara::com::someip::eventgroup_config_s>();
    eventgroup_a->eventgroup_id = g_evtgrp_a;
    std::shared_ptr<ara::com::someip::eventgroup_config_s> eventgroup_b
        = std::make_shared<ara::com::someip::eventgroup_config_s>();
    eventgroup_b->eventgroup_id = g_evtgrp_b;
    std::shared_ptr<ara::com::someip::eventgroup_config_s> eventgroup_c
        = std::make_shared<ara::com::someip::eventgroup_config_s>();
    eventgroup_c->eventgroup_id = g_evtgrp_c;

    service_instance_inst->eventgroups[g_evtgrp_a] = eventgroup_a;
    service_instance_inst->eventgroups[g_evtgrp_b] = eventgroup_b;
    service_instance_inst->eventgroups[g_evtgrp_c] = eventgroup_c;

    config_manager.m_aa_config->m_services[service_instance] = service_instance_inst;

    ara::com::someip::e_config_app config_type{ara::com::someip::e_config_app::AA};

    const ara::core::Vector<ara::com::someip::eventgroup_id_t> eventgroup_ids{g_evtgrp_a, g_evtgrp_b, g_evtgrp_c};
    ara::core::Vector<ara::com::someip::eventgroup_id_t> ret_eventgroup_ids;

    ret_eventgroup_ids = config_manager.get_service_eventgroup_id(config_type, g_service_id, g_instance_id, g_major);

    EXPECT_EQ(ret_eventgroup_ids, eventgroup_ids);
}

///
/// @brief Tests that gets the event list with no eventgroups in AA Config
///
/// Expected:
/// - json eventgroup list is correctly matched with an expected empty eventgroup list
///
TEST_F(ConfigManagerTest, GetEventListNoEventgroupsAAConfig)
{
    ara::com::someip::e_config_app config_type{ara::com::someip::e_config_app::AA};

    // Test Parameters
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x14};
    const ara::com::someip::major_version_t g_major{0x1};

    const ara::core::Vector<ara::com::someip::eventgroup_id_t> eventgroup_ids{};
    ara::core::Vector<ara::com::someip::eventgroup_id_t> ret_eventgroup_ids;

    ret_eventgroup_ids = config_manager.get_service_eventgroup_id(config_type, g_service_id, g_instance_id, g_major);

    EXPECT_EQ(ret_eventgroup_ids, eventgroup_ids);
}

///
/// @brief Tests that gets the event list of non defined service ID in AA Config
///
/// Expected:
/// - json eventgroup list is correctly matched with an expected empty eventgroup list
///
TEST_F(ConfigManagerTest, GetEventListServiceNotFoundAAConfig)
{
    ara::com::someip::e_config_app config_type{ara::com::someip::e_config_app::AA};

    // Test Parameters
    const ara::com::someip::service_id_t g_service_id{0x73};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};

    const ara::core::Vector<ara::com::someip::eventgroup_id_t> eventgroup_ids{};
    ara::core::Vector<ara::com::someip::eventgroup_id_t> ret_eventgroup_ids;

    ret_eventgroup_ids = config_manager.get_service_eventgroup_id(config_type, g_service_id, g_instance_id, g_major);

    EXPECT_EQ(ret_eventgroup_ids, eventgroup_ids);
}

///
/// @brief Tests that gets the event list of non defined instance ID in AA Config
///
/// Expected:
/// - json eventgroup list is correctly matched with an expected empty eventgroup list
///
TEST_F(ConfigManagerTest, GetEventListInstanceNotFoundAAConfig)
{
    ara::com::someip::e_config_app config_type{ara::com::someip::e_config_app::AA};

    // Test Parameters
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x23};
    const ara::com::someip::major_version_t g_major{0x1};

    const ara::core::Vector<ara::com::someip::eventgroup_id_t> eventgroup_ids{};
    ara::core::Vector<ara::com::someip::eventgroup_id_t> ret_eventgroup_ids;

    ret_eventgroup_ids = config_manager.get_service_eventgroup_id(config_type, g_service_id, g_instance_id, g_major);

    EXPECT_EQ(ret_eventgroup_ids, eventgroup_ids);
}

///
/// @brief Tests that gets the event list with 3 eventgroups in SD Config
///
/// Expected:
/// - json eventgroup list is correctly matched with the expected eventgroup list
///
TEST_F(ConfigManagerTest, GetEventListThreeEventgroupsSDConfig)
{
    // Initialize Test Data and Parameters
    const ara::core::String g_app_name{"sample_appl_name"};
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::method_id_t method_id{0xfa0};
    const ara::com::someip::client_id_t g_client_id{0x30e5};
    const ara::com::someip::major_version_t g_major{0x1};

    const ara::com::someip::eventgroup_id_t g_evtgrp_a{0x0001};
    const ara::com::someip::eventgroup_id_t g_evtgrp_b{0x0002};
    const ara::com::someip::eventgroup_id_t g_evtgrp_c{0x0003};

    std::tuple<ara::com::someip::service_id_t, ara::com::someip::instance_id_t, ara::com::someip::major_version_t>
        svc_key = std::make_tuple(g_service_id, g_instance_id, g_major);
    ara::core::Map<ara::com::someip::method_id_t, ara::com::someip::client_id_t> client_val;
    client_val[method_id]                                  = g_client_id;
    std::shared_ptr<ara::com::someip::application_s> appl  = std::make_shared<ara::com::someip::application_s>();
    appl->name                                             = g_app_name;
    appl->client_ids[svc_key]                              = client_val;
    config_manager.m_sd_config->m_applications[g_app_name] = appl;

    const ara::com::someip::service_instance_t service_instance{
        service_instance_t{g_service_id, g_instance_id, g_major}};

    std::shared_ptr<ara::com::someip::service_instance_config_s> service_instance_inst
        = std::make_shared<ara::com::someip::service_instance_config_s>();
    service_instance_inst->service_id  = g_service_id;
    service_instance_inst->instance_id = g_instance_id;

    std::shared_ptr<ara::com::someip::eventgroup_config_s> eventgroup_a
        = std::make_shared<ara::com::someip::eventgroup_config_s>();
    eventgroup_a->eventgroup_id = g_evtgrp_a;
    std::shared_ptr<ara::com::someip::eventgroup_config_s> eventgroup_b
        = std::make_shared<ara::com::someip::eventgroup_config_s>();
    eventgroup_b->eventgroup_id = g_evtgrp_b;
    std::shared_ptr<ara::com::someip::eventgroup_config_s> eventgroup_c
        = std::make_shared<ara::com::someip::eventgroup_config_s>();
    eventgroup_c->eventgroup_id = g_evtgrp_c;

    service_instance_inst->eventgroups[g_evtgrp_a] = eventgroup_a;
    service_instance_inst->eventgroups[g_evtgrp_b] = eventgroup_b;
    service_instance_inst->eventgroups[g_evtgrp_c] = eventgroup_c;

    config_manager.m_sd_config->m_services[service_instance] = service_instance_inst;

    ara::com::someip::e_config_app config_type{ara::com::someip::e_config_app::SD};

    const ara::core::Vector<ara::com::someip::eventgroup_id_t> eventgroup_ids{g_evtgrp_a, g_evtgrp_b, g_evtgrp_c};
    ara::core::Vector<ara::com::someip::eventgroup_id_t> ret_eventgroup_ids;

    ret_eventgroup_ids = config_manager.get_service_eventgroup_id(config_type, g_service_id, g_instance_id, g_major);

    EXPECT_EQ(ret_eventgroup_ids, eventgroup_ids);
}

///
/// @brief Tests that gets the event list with no eventgroups in SD Config
///
/// Expected:
/// - json eventgroup list is correctly matched with an expected empty eventgroup list
///
TEST_F(ConfigManagerTest, GetEventListNoEventgroupsSDConfig)
{
    ara::com::someip::e_config_app config_type{ara::com::someip::e_config_app::SD};

    // Test Parameters
    const ara::com::someip::eventgroup_id_t g_evtgrp_a{0x0001};
    const ara::com::someip::eventgroup_id_t g_evtgrp_b{0x0002};
    const ara::com::someip::eventgroup_id_t g_evtgrp_c{0x0003};
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x14};
    const ara::com::someip::major_version_t g_major{0x1};

    const ara::core::Vector<ara::com::someip::eventgroup_id_t> eventgroup_ids{};
    ara::core::Vector<ara::com::someip::eventgroup_id_t> ret_eventgroup_ids;

    ret_eventgroup_ids = config_manager.get_service_eventgroup_id(config_type, g_service_id, g_instance_id, g_major);

    EXPECT_EQ(ret_eventgroup_ids, eventgroup_ids);
}

///
/// @brief Tests that gets the event list of non defined service ID in SD Config
///
/// Expected:
/// - json eventgroup list is correctly matched with an expected empty eventgroup list
///
TEST_F(ConfigManagerTest, GetEventListServiceNotFoundSDConfig)
{
    ara::com::someip::e_config_app config_type{ara::com::someip::e_config_app::SD};

    // Test Parameters
    const ara::com::someip::service_id_t g_service_id{0x73};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};

    const ara::core::Vector<ara::com::someip::eventgroup_id_t> eventgroup_ids{};
    ara::core::Vector<ara::com::someip::eventgroup_id_t> ret_eventgroup_ids;

    ret_eventgroup_ids = config_manager.get_service_eventgroup_id(config_type, g_service_id, g_instance_id, g_major);

    EXPECT_EQ(ret_eventgroup_ids, eventgroup_ids);
}

///
/// @brief Tests that gets the event list of non defined instance ID in SD Config
///
/// Expected:
/// - json eventgroup list is correctly matched with an expected empty eventgroup list
///
TEST_F(ConfigManagerTest, GetEventListInstanceNotFoundSDConfig)
{
    ara::com::someip::e_config_app config_type{ara::com::someip::e_config_app::SD};

    // Test Parameters
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x23};
    const ara::com::someip::major_version_t g_major{0x1};

    const ara::core::Vector<ara::com::someip::eventgroup_id_t> eventgroup_ids{};
    ara::core::Vector<ara::com::someip::eventgroup_id_t> ret_eventgroup_ids;

    ret_eventgroup_ids = config_manager.get_service_eventgroup_id(config_type, g_service_id, g_instance_id, g_major);

    EXPECT_EQ(ret_eventgroup_ids, eventgroup_ids);
}

#ifdef _QNX_
///
/// @brief Tests the behavior of get_service_eventgroup_id() when reserve() function fails
///
/// Expected:
/// - std::bad_alloc exception is thrown if eventgroups.size() is greater than allocation limit
///
TEST_F(ConfigManagerTest, GetEventgroupsAAConfigBadAlloc)
{
    // Initialize Test Data and Parameters
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};

    const ara::com::someip::service_instance_t service_instance{
        service_instance_t{g_service_id, g_instance_id, g_major}};

    ara::com::someip::e_config_app config_type{ara::com::someip::e_config_app::AA};

    std::shared_ptr<ara::com::someip::service_instance_config_s> service_instance_inst
        = std::make_shared<ara::com::someip::service_instance_config_s>();
    service_instance_inst->service_id  = g_service_id;
    service_instance_inst->instance_id = g_instance_id;
    
    const uint16_t startValue = 0x0001;
    const uint16_t endValue = 0x03E8;
    //add elements to the eventgroups map until eventgroups.size() is greater than allocation limit
    for (uint16_t i = startValue; i <= endValue; ++i) {
        const ara::com::someip::eventgroup_id_t g_evtgrp{i};
        std::shared_ptr<ara::com::someip::eventgroup_config_s> eventgroup
         = std::make_shared<ara::com::someip::eventgroup_config_s>();
        eventgroup->eventgroup_id = g_evtgrp;
        service_instance_inst->eventgroups[g_evtgrp] = eventgroup;
    }
       
    config_manager.m_aa_config->m_services[service_instance] = service_instance_inst;

    auto MAX_ALLOC_PTR = static_cast<size_t*>(dlsym(RTLD_NEXT, "MAX_ALLOC"));
    // Set an allocation limit
    if (MAX_ALLOC_PTR != nullptr)
    {
        *MAX_ALLOC_PTR = 900;
    }
    EXPECT_THROW(config_manager.get_service_eventgroup_id(config_type, g_service_id, g_instance_id, g_major), std::bad_alloc);
    // If MAX_ALLOC_PTR is set to 0, the allocation limit is not verified
    if (MAX_ALLOC_PTR != nullptr)
    {
        *MAX_ALLOC_PTR = 0;
    }
    EXPECT_NO_THROW(config_manager.get_service_eventgroup_id(config_type, g_service_id, g_instance_id, g_major));
}
#endif // _QNX_


///
/// @brief Tests that gets the TTL value using an empty service map
///
/// Expected:
/// - 0 is returned from TTL value
/// - false is returned from the TTL set value
///
TEST_F(ConfigManagerTest, GetTTLValueEmptyRequiredServiceMap)
{
    // Test Parameters
    const ara::com::someip::service_id_t g_service_id{0x1010};
    const ara::com::someip::instance_id_t g_instance_id{0xffff};
    const ara::com::someip::major_version_t g_major{0x1};

    config_manager.m_sd_config->m_required_services = {};
    uint32_t expected_ret{0};

    auto ret = config_manager.get_sd_find_ttl(g_service_id, g_instance_id, g_major);
    EXPECT_EQ(ret.value, expected_ret);
    EXPECT_FALSE(ret.is_set);
}

///
/// @brief Tests that gets the TTL value (normal flow)
///
/// Expected:
/// - 100 is returned from TTL value
/// - true is returned from the TTL set value
///
TEST_F(ConfigManagerTest, GetTTLValueNormalFlow)
{
    std::shared_ptr<ara::com::someip::service_instance_config_s> req_service_val
        = std::make_shared<ara::com::someip::service_instance_config_s>();
    req_service_val->ttl.is_set = true;
    req_service_val->ttl.value  = 100;

    ara::com::someip::service_id_t service_id{0x1010};
    ara::com::someip::instance_id_t instance_id{0xFFFF};
    ara::com::someip::major_version_t g_major{0x1};
    ara::com::someip::service_instance_t service_instance_pair = service_instance_t{service_id, instance_id, g_major};

    config_manager.m_sd_config->m_required_services[service_instance_pair] = req_service_val;

    auto ret = config_manager.get_sd_find_ttl(service_id, instance_id, g_major);
    uint32_t expected_ret{100};
    EXPECT_EQ(ret.value, expected_ret);
    EXPECT_TRUE(ret.is_set);
    config_manager.m_sd_config->m_required_services = {};
}

///
/// @brief Tests that gets the TTL value when set value is false
///
/// Expected:
/// - 0 is returned from TTL value
/// - false is returned from the TTL set value
///
TEST_F(ConfigManagerTest, GetTTLValueSetFieldRequiredServiceFalse)
{
    std::shared_ptr<ara::com::someip::service_instance_config_s> req_service_val
        = std::make_shared<ara::com::someip::service_instance_config_s>();
    req_service_val->ttl.is_set = false;
    req_service_val->ttl.value  = 100;

    ara::com::someip::service_id_t service_id{0x1010};
    ara::com::someip::instance_id_t instance_id{0xFFFF};
    ara::com::someip::major_version_t g_major{0x1};
    ara::com::someip::service_instance_t service_instance_pair = service_instance_t{service_id, instance_id, g_major};

    config_manager.m_sd_config->m_required_services[service_instance_pair] = req_service_val;

    auto ret = config_manager.get_sd_find_ttl(service_id, instance_id, g_major);
    uint32_t expected_ret{req_service_val->ttl.value};
    EXPECT_EQ(ret.value, expected_ret);
    EXPECT_FALSE(ret.is_set);
}

///
/// @brief Tests that gets the TTL value when service ID is not matched
///
/// Expected:
/// - 0 is returned from TTL value
/// - false is returned from the TTL set value
///
TEST_F(ConfigManagerTest, GetTTLValueServiceIdNotFound)
{
    std::shared_ptr<ara::com::someip::service_instance_config_s> req_service_val
        = std::make_shared<ara::com::someip::service_instance_config_s>();
    req_service_val->ttl.is_set = true;
    req_service_val->ttl.value  = 100;

    ara::com::someip::service_id_t service_id{0x1010};
    ara::com::someip::service_id_t set_service_id{0x1000};
    ara::com::someip::instance_id_t instance_id{0xFFFF};
    ara::com::someip::major_version_t g_major{0x1};
    ara::com::someip::service_instance_t service_instance_pair = service_instance_t{service_id, instance_id, g_major};

    config_manager.m_sd_config->m_required_services[service_instance_pair] = req_service_val;

    auto ret = config_manager.get_sd_find_ttl(set_service_id, instance_id, g_major);
    uint32_t expected_ret{0};
    EXPECT_EQ(ret.value, expected_ret);
    EXPECT_FALSE(ret.is_set);
}

///
/// @brief Tests that gets the TTL value when service ID is not 0xFFFF
///
/// Expected:
/// - 100 is returned from TTL value
/// - true is returned from the TTL set value
///
TEST_F(ConfigManagerTest, GetTTLValueInstanceIDNot0xFFFF)
{
    std::shared_ptr<ara::com::someip::service_instance_config_s> req_service_val
        = std::make_shared<ara::com::someip::service_instance_config_s>();
    req_service_val->ttl.is_set = true;
    req_service_val->ttl.value  = 100;

    ara::com::someip::service_id_t service_id{0x1010};
    ara::com::someip::instance_id_t instance_id{0x1010};
    ara::com::someip::major_version_t g_major{0x1};
    ara::com::someip::service_instance_t service_instance_pair = service_instance_t{service_id, instance_id, g_major};

    config_manager.m_sd_config->m_required_services[service_instance_pair] = req_service_val;

    auto ret = config_manager.get_sd_find_ttl(service_id, instance_id, g_major);
    uint32_t expected_ret{100};
    EXPECT_EQ(ret.value, expected_ret);
    EXPECT_TRUE(ret.is_set);
}

///
/// @brief Tests that gets the TTL value when instance ID is not matched
///
/// Expected:
/// - 0 is returned from TTL value
/// - false is returned from the TTL set value
///
TEST_F(ConfigManagerTest, GetTTLValueServiceInstanceNotFound)
{
    std::shared_ptr<ara::com::someip::service_instance_config_s> req_service_val
        = std::make_shared<ara::com::someip::service_instance_config_s>();
    req_service_val->ttl.is_set = true;
    req_service_val->ttl.value  = 100;

    ara::com::someip::service_id_t service_id{0x1010};
    ara::com::someip::service_id_t set_service_id{0x1000};
    ara::com::someip::instance_id_t instance_id{0x1010};
    ara::com::someip::major_version_t g_major{0x1};
    ara::com::someip::service_instance_t service_instance_pair = service_instance_t{service_id, instance_id, g_major};

    config_manager.m_sd_config->m_required_services[service_instance_pair] = req_service_val;

    auto ret = config_manager.get_sd_find_ttl(set_service_id, instance_id, g_major);
    uint32_t expected_ret{0};
    EXPECT_EQ(ret.value, expected_ret);
    EXPECT_FALSE(ret.is_set);
}

///
/// @brief Tests that gets the eventgroups that the event belongs to (2 eventgroups, 1 event)
///
/// Expected:
/// - 2 eventgroup ids is returned and are correct
///
TEST_F(ConfigManagerTest, GetEventgroupOneEventTwoEventgroups)
{
    // Tests Parameters
    const ara::com::someip::eventgroup_id_t g_evtgrp_a{0x0001};
    const ara::com::someip::eventgroup_id_t g_evtgrp_b{0x0002};
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::event_id_t g_event_id{0x8001};
    const ara::com::someip::major_version_t g_major{0x1};

    ara::com::someip::service_instance_t service_instance = service_instance_t{g_service_id, g_instance_id, g_major};
    config_manager.m_aa_config->m_services[service_instance]->eventgroups[g_evtgrp_a]->events.insert(g_event_id);
    config_manager.m_aa_config->m_services[service_instance]->eventgroups[g_evtgrp_b]->events.insert(g_event_id);
    const ara::core::Vector<ara::com::someip::eventgroup_id_t> eventgroup_ids{g_evtgrp_a, g_evtgrp_b};
    auto ret = config_manager.get_services_eventgroup_id_list(g_service_id, g_instance_id, g_major, g_event_id);

    EXPECT_EQ(eventgroup_ids, ret);
}

///
/// @brief Tests the behavior of get_req_services_eventgroup_id_list()
///
/// Expected:
/// - 2 eventgroup ids is returned and are correct
///
TEST_F(ConfigManagerTest, GetReqServicesEventgroupIdList)
{
    // Tests Parameters
    const ara::com::someip::eventgroup_id_t g_evtgrp_a{0x0001};
    const ara::com::someip::eventgroup_id_t g_evtgrp_b{0x0002};
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::event_id_t g_event_id{0x8001};
    const ara::com::someip::major_version_t g_major{0x1};

    ara::com::someip::service_instance_t service_instance = service_instance_t{g_service_id, g_instance_id, g_major};
    config_manager.m_aa_config->m_services[service_instance]->eventgroups[g_evtgrp_a]->events.insert(g_event_id);
    config_manager.m_aa_config->m_services[service_instance]->eventgroups[g_evtgrp_b]->events.insert(g_event_id);
    const ara::core::Vector<ara::com::someip::eventgroup_id_t> eventgroup_ids{g_evtgrp_a, g_evtgrp_b};
    auto ret = config_manager.get_req_services_eventgroup_id_list(g_service_id, g_instance_id, g_major, g_event_id);

    EXPECT_EQ(eventgroup_ids, ret);
}

///
/// @brief Tests that gets the eventgroups that the event belongs to (1 eventgroup, 1 event)
///
/// Expected:
/// - 1 eventgroup ids is returned and is correct
///
TEST_F(ConfigManagerTest, GetEventgroupOneEventOneEventgroups)
{
    // Tests Parameters
    const ara::com::someip::eventgroup_id_t g_evtgrp_b{0x0002};
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};
    const ara::com::someip::event_id_t g_event_id{0x8002};

    ara::com::someip::service_instance_t service_instance = service_instance_t{g_service_id, g_instance_id, g_major};
    config_manager.m_aa_config->m_services[service_instance]->eventgroups[g_evtgrp_b]->events.insert(g_event_id);
    ara::core::Vector<ara::com::someip::eventgroup_id_t> eventgroup_ids{g_evtgrp_b};
    auto ret = config_manager.get_services_eventgroup_id_list(g_service_id, g_instance_id, g_major, g_event_id);

    EXPECT_EQ(eventgroup_ids, ret);
}

///
/// @brief Tests that gets the eventgroups that the event belongs when service ID is not matched
///
/// Expected:
/// - empty eventgroup ids is returned
///
TEST_F(ConfigManagerTest, GetEventgroupServiceIdNotFound)
{
    // Tests Parameters
    const ara::com::someip::service_id_t g_service_id{0x73};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};
    const ara::com::someip::event_id_t g_event_id{0x8001};

    ara::core::Vector<ara::com::someip::eventgroup_id_t> eventgroup_ids{};
    auto ret = config_manager.get_services_eventgroup_id_list(g_service_id, g_instance_id, g_major, g_event_id);

    EXPECT_EQ(eventgroup_ids, ret);
}

///
/// @brief Tests that gets the eventgroups that the event belongs when instance ID is not matched
///
/// Expected:
/// - empty eventgroup ids is returned
///
TEST_F(ConfigManagerTest, GetEventgroupInstanceIdNotFound)
{
    // Tests Parameters
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x23};
    const ara::com::someip::major_version_t g_major{0x1};
    const ara::com::someip::event_id_t g_event_id{0x8001};

    ara::core::Vector<ara::com::someip::eventgroup_id_t> eventgroup_ids{};
    auto ret = config_manager.get_services_eventgroup_id_list(g_service_id, g_instance_id, g_major, g_event_id);

    EXPECT_EQ(eventgroup_ids, ret);
}

///
/// @brief Tests that gets the eventgroups when an event does not exist
///
/// Expected:
/// - empty eventgroup ids is returned
///
TEST_F(ConfigManagerTest, GetEventgroupEventNotFound)
{
    // Tests Parameters
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};
    const ara::com::someip::event_id_t g_event_id{0x8003};

    ara::core::Vector<ara::com::someip::eventgroup_id_t> eventgroup_ids{};
    auto ret = config_manager.get_services_eventgroup_id_list(g_service_id, g_instance_id, g_major, g_event_id);

    EXPECT_EQ(eventgroup_ids, ret);
}

///
/// @brief Tests that gets maximum threads in the thread_config of AA
///
/// Expected:
/// - a set value of 120 is returned as the max threads
///
TEST_F(ConfigManagerTest, GetMaxThreadsAAConfig)
{
    config_manager.m_aa_config->m_thread_config.max_threads = 120;
    ara::com::someip::e_config_app config_type{ara::com::someip::e_config_app::AA};
    uint8_t expected_ret{120};

    EXPECT_EQ(expected_ret, config_manager.get_maximum_threads(config_type));
}

///
/// @brief Tests that gets maximum threads in the thread_config of SD
///
/// Expected:
/// - a set value of 60 is returned as the max threads
///
TEST_F(ConfigManagerTest, GetMaxThreadsSDConfig)
{
    config_manager.m_sd_config->m_thread_config.max_threads = 60;
    ara::com::someip::e_config_app config_type{ara::com::someip::e_config_app::SD};
    uint8_t expected_ret{60};

    EXPECT_EQ(expected_ret, config_manager.get_maximum_threads(config_type));
}

///
/// @brief Tests that gets maximum timers in the thread_config of AA
///
/// Expected:
/// - a set value of 50 is returned as the max timers
///
TEST_F(ConfigManagerTest, GetMaxTimersAAConfig)
{
    config_manager.m_aa_config->m_thread_config.max_timers = 50;
    ara::com::someip::e_config_app config_type{ara::com::someip::e_config_app::AA};
    uint8_t expected_ret{50};

    EXPECT_EQ(expected_ret, config_manager.get_maximum_timers(config_type));
}

///
/// @brief Tests that gets maximum threads in the thread_config of SD
///
/// Expected:
/// - a set value of 25 is returned as the max threads
///
TEST_F(ConfigManagerTest, GetMaxTimersSDConfig)
{
    config_manager.m_sd_config->m_thread_config.max_timers = 25;
    ara::com::someip::e_config_app config_type{ara::com::someip::e_config_app::SD};
    uint8_t expected_ret{25};

    EXPECT_EQ(expected_ret, config_manager.get_maximum_timers(config_type));
}

///
/// @brief Tests that gets maximum dispatched thread from thread_config of AA
///
/// Expected:
/// - a set value of 40 is returned as the max dispatched threads
///
TEST_F(ConfigManagerTest, GetMaxDispatchThreadsAAConfig)
{
    config_manager.m_aa_config->m_thread_config.max_dispatchers = 40;
    uint8_t expected_ret{40};

    EXPECT_EQ(expected_ret, config_manager.get_maximum_dispatch_threads());
}

///
/// @brief Tests that gets information on applications available in AA Config
///
/// Expected:
/// - a return size greater than 0 is returned
/// - correct application name set in AA config is returned
///
TEST_F(ConfigManagerTest, GetApplicationsAAConfig)
{
    const ara::core::String g_app_name{"sample_appl_name"};
    ara::com::someip::e_config_app config_type{ara::com::someip::e_config_app::AA};
    auto ret = config_manager.get_applications(config_type);

    EXPECT_TRUE(ret.size() > 0);
    EXPECT_EQ(ret[g_app_name]->name, g_app_name);
}

///
/// @brief Tests that gets information on applications available in SD Config
///
/// Expected:
/// - a return size greater than 0 is returned
/// - correct application name set in SD config is returned
///
TEST_F(ConfigManagerTest, GetApplicationsSDConfig)
{
    const ara::core::String g_app_name{"sample_appl_name"};
    ara::com::someip::e_config_app config_type{ara::com::someip::e_config_app::SD};
    auto ret = config_manager.get_applications(config_type);

    EXPECT_TRUE(ret.size() > 0);
    EXPECT_EQ(ret[g_app_name]->name, g_app_name);
}

///
/// @brief Tests that gets event config values
///
/// Expected:
/// - correct event id is returned
///
TEST_F(ConfigManagerTest, GetEventConfigExists)
{
    const ara::com::someip::event_id_t g_event_id{0x000a};
    std::shared_ptr<ara::com::someip::service_instance_config_s> service
        = std::make_shared<ara::com::someip::service_instance_config_s>();
    service->events[0x000a]           = std::make_shared<ara::com::someip::event_config_s>();
    service->events[0x000a]->event_id = 0x000a;

    auto ret = config_manager.get_event(service, g_event_id);
    uint16_t expected_ret{0x000a};
    EXPECT_EQ(expected_ret, ret->event_id);
}

///
/// @brief Tests that gets event config values when the event does not exist in service-instance
///
/// Expected:
/// - nullptr is returned
///
TEST_F(ConfigManagerTest, GetEventConfigNotExists)
{
    const ara::com::someip::event_id_t g_event_id{0x000b};
    std::shared_ptr<ara::com::someip::service_instance_config_s> service
        = std::make_shared<ara::com::someip::service_instance_config_s>();
    service->events[0x000a]           = std::make_shared<ara::com::someip::event_config_s>();
    service->events[0x000a]->event_id = 0x000a;

    auto ret = config_manager.get_event(service, g_event_id);
    EXPECT_EQ(nullptr, ret);
}

///
/// @brief Tests that gets event config values when null service-instance
///
/// Expected:
/// - correct event id is returned
///
TEST_F(ConfigManagerTest, GetEventConfigNullServiceInstance)
{
    const ara::com::someip::event_id_t g_event_id{0x000a};
    std::shared_ptr<ara::com::someip::service_instance_config_s> service
        = std::make_shared<ara::com::someip::service_instance_config_s>();
    service->events[0x000a]           = std::make_shared<ara::com::someip::event_config_s>();
    service->events[0x000a]->event_id = 0x000a;

    auto ret = config_manager.get_event(nullptr, g_event_id);
    EXPECT_EQ(nullptr, ret);
}

///
/// @brief Tests that gets information on services available in SD config
///
/// Expected:
/// - correct service ID is returned first
/// - correct instance ID is returned second
///
TEST_F(ConfigManagerTest, GetServiceSDConfig)
{
    ara::com::someip::e_config_app config_type{ara::com::someip::e_config_app::SD};

    // Tests Parameters
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};

    auto service_instance = service_instance_t{g_service_id, g_instance_id, g_major};
    config_manager.m_sd_config->m_services.clear();
    config_manager.m_sd_config->m_services[service_instance]
        = std::make_shared<ara::com::someip::service_instance_config_s>();
    config_manager.m_sd_config->m_services[service_instance]->service_id  = g_service_id;
    config_manager.m_sd_config->m_services[service_instance]->instance_id = g_instance_id;

    auto ret = config_manager.get_services(config_type);
    EXPECT_EQ(g_service_id, ret.begin()->first.service_id);
    EXPECT_EQ(g_service_id, ret.begin()->second->service_id);

    EXPECT_EQ(g_instance_id, ret.begin()->first.instance_id);
    EXPECT_EQ(g_instance_id, ret.begin()->second->instance_id);
}

///
/// @brief Tests that gets information on services available in AA config
///
/// Expected:
/// - correct service ID is returned first
/// - correct instance ID is returned second
///
TEST_F(ConfigManagerTest, GetServiceAAConfig)
{
    ara::com::someip::e_config_app config_type{ara::com::someip::e_config_app::AA};

    // Tests Parameters
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};

    auto service_instance = service_instance_t{g_service_id, g_instance_id, g_major};
    config_manager.m_aa_config->m_services.clear();
    config_manager.m_aa_config->m_services[service_instance]
        = std::make_shared<ara::com::someip::service_instance_config_s>();
    config_manager.m_aa_config->m_services[service_instance]->service_id  = g_service_id;
    config_manager.m_aa_config->m_services[service_instance]->instance_id = g_instance_id;

    auto ret = config_manager.get_services(config_type);
    EXPECT_EQ(g_service_id, ret.begin()->first.service_id);
    EXPECT_EQ(g_service_id, ret.begin()->second->service_id);

    EXPECT_EQ(g_instance_id, ret.begin()->first.instance_id);
    EXPECT_EQ(g_instance_id, ret.begin()->second->instance_id);
}

///
/// @brief Tests that gets information on a specific required service in AA config
///
/// Expected:
/// - correct service ID and instance ID is returned
///
TEST_F(ConfigManagerTest, GetRequiredServiceAAConfig)
{
    // Initialize Test Data and Parameters
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};

    const ara::com::someip::service_instance_t service_instance{
        service_instance_t{g_service_id, g_instance_id, g_major}};

    std::shared_ptr<ara::com::someip::service_instance_config_s> service_instance_inst
        = std::make_shared<ara::com::someip::service_instance_config_s>();
    service_instance_inst->service_id  = g_service_id;
    service_instance_inst->instance_id = g_instance_id;
    service_instance_inst->vlans.push_back(vlan_element);

    service_instance_inst->static_sd_enabled                     = true;
    service_instance_inst->static_sd_config.src_ip_addr.ip_addr  = "192.168.1.10";
    service_instance_inst->static_sd_config.src_ip_addr.tcp_port = 0x1770;
    service_instance_inst->static_sd_config.src_ip_addr.udp_port = 0x1388;

    service_instance_inst->vlans[0].sd_config.port                       = 0x1770;
    service_instance_inst->vlans[0].sd_config.src_ipv4_address           = "192.168.1.10";
    service_instance_inst->vlans[0].sd_config.dst_ipv4_multicast_address = "192.168.1.20";

    service_instance_inst->vlans[0].src_address        = "192.168.1.10";
    service_instance_inst->vlans[0].src_ports.tcp_port = 0x1770;
    service_instance_inst->vlans[0].src_ports.udp_port = 0x1388;

    service_instance_inst->methods[0xc12]            = std::make_shared<ara::com::someip::method_config_s>();
    service_instance_inst->methods[0xc12]->method_id = 0xc12;

    service_instance_inst->vlans[0].accumulation_buffer_size = 0x3E8;

    service_instance_inst->initial_delay.minimum_delay.is_set = true;
    service_instance_inst->initial_delay.minimum_delay.value  = 1000;

    service_instance_inst->initial_delay.repetitions_max.is_set = true;
    service_instance_inst->initial_delay.repetitions_max.value  = 100;

    service_instance_inst->initial_delay.repetitions_base.is_set = true;
    service_instance_inst->initial_delay.repetitions_base.value  = 1000;

    config_manager.m_aa_config->m_services[service_instance]          = service_instance_inst;
    config_manager.m_aa_config->m_required_services[service_instance] = service_instance_inst;

    ara::com::someip::e_config_app config_type{ara::com::someip::e_config_app::AA};

    auto ret = config_manager.get_required_service(config_type, g_service_id, g_instance_id, g_major);
    EXPECT_EQ(g_service_id, ret->service_id);
    EXPECT_EQ(g_instance_id, ret->instance_id);
}

///
/// @brief Tests that gets information on a specific required service in AA config when service ID is not found
///
/// Expected:
/// - nullptr is returned
///
TEST_F(ConfigManagerTest, GetRequiredServiceNotFoundAAConfig)
{
    ara::com::someip::e_config_app config_type{ara::com::someip::e_config_app::AA};

    // Tests Parameters
    const ara::com::someip::service_id_t g_service_id{0x64};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};

    auto ret = config_manager.get_required_service(config_type, g_service_id, g_instance_id, g_major);
    EXPECT_EQ(nullptr, ret);
}

///
/// @brief Tests that gets information on a specific required service in SD config
///
/// Expected:
/// - correct service ID and instance ID is returned
///
TEST_F(ConfigManagerTest, GetRequiredServiceSDConfig)
{
    // Initialize Test Data and Parameters
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};

    const ara::com::someip::service_instance_t service_instance{
        service_instance_t{g_service_id, g_instance_id, g_major}};

    std::shared_ptr<ara::com::someip::service_instance_config_s> service_instance_inst
        = std::make_shared<ara::com::someip::service_instance_config_s>();
    service_instance_inst->service_id  = g_service_id;
    service_instance_inst->instance_id = g_instance_id;
    service_instance_inst->vlans.push_back(vlan_element);

    service_instance_inst->static_sd_enabled                     = true;
    service_instance_inst->static_sd_config.src_ip_addr.ip_addr  = "192.168.1.10";
    service_instance_inst->static_sd_config.src_ip_addr.tcp_port = 0x1770;
    service_instance_inst->static_sd_config.src_ip_addr.udp_port = 0x1388;

    service_instance_inst->vlans[0].sd_config.port                       = 0x1770;
    service_instance_inst->vlans[0].sd_config.src_ipv4_address           = "192.168.1.10";
    service_instance_inst->vlans[0].sd_config.dst_ipv4_multicast_address = "192.168.1.20";

    service_instance_inst->vlans[0].src_address        = "192.168.1.10";
    service_instance_inst->vlans[0].src_ports.tcp_port = 0x1770;
    service_instance_inst->vlans[0].src_ports.udp_port = 0x1388;

    service_instance_inst->methods[0xc12]            = std::make_shared<ara::com::someip::method_config_s>();
    service_instance_inst->methods[0xc12]->method_id = 0xc12;

    service_instance_inst->vlans[0].accumulation_buffer_size = 0x3E8;

    service_instance_inst->initial_delay.minimum_delay.is_set = true;
    service_instance_inst->initial_delay.minimum_delay.value  = 1000;

    service_instance_inst->initial_delay.maximum_delay.is_set = true;
    service_instance_inst->initial_delay.maximum_delay.value  = 10000;

    service_instance_inst->initial_delay.repetitions_max.is_set = true;
    service_instance_inst->initial_delay.repetitions_max.value  = 100;

    service_instance_inst->initial_delay.repetitions_base.is_set = true;
    service_instance_inst->initial_delay.repetitions_base.value  = 1000;

    config_manager.m_sd_config->m_required_services[service_instance] = service_instance_inst;

    ara::com::someip::e_config_app config_type{ara::com::someip::e_config_app::SD};

    auto ret = config_manager.get_required_service(config_type, g_service_id, g_instance_id, g_major);
    EXPECT_EQ(g_service_id, ret->service_id);
    EXPECT_EQ(g_instance_id, ret->instance_id);
}

///
/// @brief Tests that gets information on a specific required service in SD config when service ID is not found
///
/// Expected:
/// - nullptr is returned
///
TEST_F(ConfigManagerTest, GetRequiredServiceNotFoundSDConfig)
{
    ara::com::someip::e_config_app config_type{ara::com::someip::e_config_app::SD};

    // Tests Parameters
    const ara::com::someip::service_id_t g_service_id{0x64};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};

    auto ret = config_manager.get_required_service(config_type, g_service_id, g_instance_id, g_major);
    EXPECT_EQ(nullptr, ret);
}

///
/// @brief Tests that gets information of instance ID using valid service ID and destination endpoint
///
/// Expected:
/// - correct service ID is returned
/// - static sd is enabled
/// - returns correct set of src ip address and ports
///
TEST_F(ConfigManagerTest, GetRequiredServiceSDEnabled)
{
    // Tests Parameters
    const ara::com::someip::service_id_t g_service_id{0x63};
    uint16_t g_tcp_port{0x1770};
    uint16_t expected_ret_tcp_port{0x1770};
    const ara::core::String g_ip_address{"192.168.1.10"};
    const ara::core::String expected_ip_address{"192.168.1.10"};

    auto ret = config_manager.get_required_service(g_service_id, std::make_pair(g_ip_address, g_tcp_port));
    EXPECT_EQ(g_service_id, ret->service_id);
    EXPECT_TRUE(ret->static_sd_enabled);
    EXPECT_EQ(expected_ip_address, ret->static_sd_config.src_ip_addr.ip_addr.c_str());
    EXPECT_EQ(expected_ret_tcp_port, ret->static_sd_config.src_ip_addr.tcp_port);
}

///
/// @brief Tests that gets information of required service when an ip endpoint is not found
///
/// Expected:
/// - nullptr is returned
///
TEST_F(ConfigManagerTest, GetRequiredServiceIpEndpointNotFound)
{
    // Tests Parameters
    const ara::com::someip::service_id_t g_service_id{0x63};
    uint16_t g_tcp_port{0x1771};
    const ara::core::String g_ip_address{"192.168.1.10"};

    auto ret = config_manager.get_required_service(g_service_id, std::make_pair(g_ip_address, g_tcp_port));
    EXPECT_EQ(nullptr, ret);
}

///
/// @brief Tests that gets information of required service when static sd is disabled
///
/// Expected:
/// - correct service ID is returned
/// - static sd is disabled
/// - returns correct set of src ip address and ports
///
TEST_F(ConfigManagerTest, GetRequiredServiceSDDisabled)
{
    // Tests Parameters
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};
    uint16_t g_tcp_port{0x1770};
    uint16_t expected_ret_tcp_port{0x1770};
    const ara::core::String g_ip_address{"192.168.1.10"};
    const ara::core::String expected_ip_address{"192.168.1.10"};

    config_manager.m_aa_config->m_required_services[service_instance_t{g_service_id, g_instance_id, g_major}]
        ->static_sd_enabled
        = false;

    auto ret = config_manager.get_required_service(g_service_id, std::make_pair(g_ip_address, g_tcp_port));
    EXPECT_EQ(g_service_id, ret->service_id);
    EXPECT_FALSE(ret->static_sd_enabled);
    EXPECT_EQ(expected_ip_address, ret->vlans[0].src_address);
    EXPECT_EQ(expected_ret_tcp_port, ret->vlans[0].src_ports.tcp_port);
}

///
/// @brief Tests that gets information of required service when port is not matched
///
/// Expected:
/// - nullptr is returned
///
TEST_F(ConfigManagerTest, GetRequiredServiceNoPortMatch)
{
    // Tests Parameters
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};
    uint16_t g_tcp_port{0x1771};
    const ara::core::String g_ip_address{"192.168.1.10"};

    config_manager.m_aa_config->m_required_services[service_instance_t{g_service_id, g_instance_id, g_major}]
        ->static_sd_enabled
        = false;

    auto ret = config_manager.get_required_service(g_service_id, std::make_pair(g_ip_address, g_tcp_port));
    EXPECT_EQ(nullptr, ret);
}

///
/// @brief Tests that gets information of required service when ip address is not matched
///
/// Expected:
/// - nullptr is returned
///
TEST_F(ConfigManagerTest, GetRequiredServiceIpNotMatch)
{
    // Tests Parameters
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};
    uint16_t g_tcp_port{0x1770};
    const ara::core::String g_ip_address{"192.168.1.20"};

    config_manager.m_aa_config->m_required_services[service_instance_t{g_service_id, g_instance_id, g_major}]
        ->static_sd_enabled
        = false;

    auto ret = config_manager.get_required_service(g_service_id, std::make_pair(g_ip_address, g_tcp_port));
    EXPECT_EQ(nullptr, ret);
}

///
/// @brief Tests that gets information of required service when service ID is not found
///
/// Expected:
/// - nullptr is returned
///
TEST_F(ConfigManagerTest, GetRequiredServiceServiceIdNotFound)
{
    // Tests Parameters
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};
    uint16_t g_tcp_port{0x1770};
    const ara::core::String g_ip_address{"192.168.1.10"};

    config_manager.m_aa_config->m_required_services[service_instance_t{g_service_id, g_instance_id, g_major}]
        ->static_sd_enabled
        = false;

    auto ret = config_manager.get_required_service(0x64, std::make_pair(g_ip_address, g_tcp_port));
    EXPECT_EQ(nullptr, ret);
}

///
/// @brief Tests that gets config values of of specific services
///
/// Expected:
/// - 0xc12 method ID is returned
///
TEST_F(ConfigManagerTest, GetMethodConfigResponseValidInputs)
{
    // Tests Parameters
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};
    const ara::com::someip::method_id_t g_method_id{0xc12};
    uint16_t expected_ret{0xc12};

    auto ret = config_manager.get_method_cfg_response(g_service_id, g_instance_id, g_major, g_method_id);
    EXPECT_EQ(expected_ret, ret->method_id);
}

///
/// @brief Tests that gets config values of of specific services when service ID is not found
///
/// Expected:
/// - nullptr is returned
///
TEST_F(ConfigManagerTest, GetMethodConfigResponseServiceIdNotFound)
{
    // Tests Parameters
    const ara::com::someip::service_id_t g_service_id{0x64};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};
    const ara::com::someip::method_id_t g_method_id{0xc12};

    auto ret = config_manager.get_method_cfg_response(g_service_id, g_instance_id, g_major, g_method_id);
    EXPECT_EQ(nullptr, ret);
}

///
/// @brief Tests that gets config values of of specific services when instance ID is not found
///
/// Expected:
/// - nullptr is returned
///
TEST_F(ConfigManagerTest, GetMethodConfigResponseInstanceIdNotFound)
{
    // Tests Parameters
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x14};
    const ara::com::someip::major_version_t g_major{0x1};
    const ara::com::someip::method_id_t g_method_id{0xc12};

    auto ret = config_manager.get_method_cfg_response(g_service_id, g_instance_id, g_major, g_method_id);
    EXPECT_EQ(nullptr, ret);
}

///
/// @brief Tests that gets config values of of specific services when method ID is not found
///
/// Expected:
/// - nullptr is returned
///
TEST_F(ConfigManagerTest, GetMethodConfigResponseMethodNotFound)
{
    // Tests Parameters
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};
    const ara::com::someip::method_id_t g_method_id{0xc13};

    auto ret = config_manager.get_method_cfg_response(g_service_id, g_instance_id, g_major, g_method_id);
    EXPECT_EQ(nullptr, ret);
}

///
/// @brief Tests that gets config values of of specific required services
///
/// Expected:
/// - 0xc12 method ID is returned
///
TEST_F(ConfigManagerTest, GetMethodConfigRequestValidInputs)
{
    // Tests Parameters
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};
    const ara::com::someip::method_id_t g_method_id{0xc12};
    uint16_t expected_ret{0xc12};

    auto ret = config_manager.get_method_cfg_request(g_service_id, g_instance_id, g_major, g_method_id);
    EXPECT_EQ(expected_ret, ret->method_id);
}

///
/// @brief Tests that gets config values of of specific required services when service ID is not found
///
/// Expected:
/// - nullptr is returned
///
TEST_F(ConfigManagerTest, GetMethodConfigRequestServiceIdNotFound)
{
    // Tests Parameters
    const ara::com::someip::service_id_t g_service_id{0x64};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};
    const ara::com::someip::method_id_t g_method_id{0xc12};

    auto ret = config_manager.get_method_cfg_request(g_service_id, g_instance_id, g_major, g_method_id);
    EXPECT_EQ(nullptr, ret);
}

///
/// @brief Tests that gets config values of of specific services when instance ID is not found
///
/// Expected:
/// - nullptr is returned
///
TEST_F(ConfigManagerTest, GetMethodConfigRequestInstanceIdNotFound)
{
    // Tests Parameters
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x14};
    const ara::com::someip::major_version_t g_major{0x1};
    const ara::com::someip::method_id_t g_method_id{0xc12};

    auto ret = config_manager.get_method_cfg_request(g_service_id, g_instance_id, g_major, g_method_id);
    EXPECT_EQ(nullptr, ret);
}

///
/// @brief Tests that gets config values of of specific required services when method ID is not found
///
/// Expected:
/// - nullptr is returned
///
TEST_F(ConfigManagerTest, GetMethodConfigRequestMethodNotFound)
{
    // Tests Parameters
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};
    const ara::com::someip::method_id_t g_method_id{0xc13};

    auto ret = config_manager.get_method_cfg_request(g_service_id, g_instance_id, g_major, g_method_id);
    EXPECT_EQ(nullptr, ret);
}

///
/// @brief Tests that gets minimum delay of a service
///
/// Expected:
/// - 1000 is returned
/// - is_set field is true
///
TEST_F(ConfigManagerTest, GetInitialWaitMinValid)
{
    // Tests Parameters
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};

    auto ret = config_manager.get_sd_required_init_min(g_service_id, g_instance_id, g_major);
    uint32_t expected_ret{1000};
    EXPECT_TRUE(ret.is_set);
    EXPECT_EQ(expected_ret, ret.value);
}

///
/// @brief Tests that gets minimum delay when service ID is not found
///
/// Expected:
/// - 0 is returned
/// - is_set field is false
///
TEST_F(ConfigManagerTest, GetInitialWaitMinServiceIdNotFound)
{
    // Tests Parameters
    const ara::com::someip::service_id_t g_service_id{0x64};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};

    auto ret = config_manager.get_sd_required_init_min(g_service_id, g_instance_id, g_major);
    uint32_t expected_ret{0};
    EXPECT_FALSE(ret.is_set);
    EXPECT_EQ(expected_ret, ret.value);
}

///
/// @brief Tests that gets minimum delay when is_set is false
///
/// Expected:
/// - 0 is returned
/// - is_set field is false
///
TEST_F(ConfigManagerTest, GetInitialWaitMinSetFieldFalse)
{
    // Tests Parameters
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};

    config_manager.m_sd_config->m_required_services[service_instance_t{g_service_id, g_instance_id, g_major}]
        ->initial_delay.minimum_delay.is_set
        = false;
    config_manager.m_sd_config->m_required_services[service_instance_t{g_service_id, g_instance_id, g_major}]
        ->initial_delay.minimum_delay.value
        = 0;
    auto ret = config_manager.get_sd_required_init_min(g_service_id, g_instance_id, g_major);
    uint32_t expected_ret{0};
    EXPECT_FALSE(ret.is_set);
    EXPECT_EQ(expected_ret, ret.value);
}

///
/// @brief Tests that gets maximum delay of a service
///
/// Expected:
/// - 10000 is returned
/// - is_set field is true
///
TEST_F(ConfigManagerTest, GetInitialWaitMaxValid)
{
    // Tests Parameters
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};

    auto ret = config_manager.get_sd_required_init_max(g_service_id, g_instance_id, g_major);
    uint32_t expected_ret{10000};
    EXPECT_TRUE(ret.is_set);
    EXPECT_EQ(expected_ret, ret.value);
}

///
/// @brief Tests that gets maximum delay when service ID is not found
///
/// Expected:
/// - 0 is returned
/// - is_set field is false
///
TEST_F(ConfigManagerTest, GetInitialWaitMaxServiceIdNotFound)
{
    // Tests Parameters
    const ara::com::someip::service_id_t g_service_id{0x64};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};

    auto ret = config_manager.get_sd_required_init_max(g_service_id, g_instance_id, g_major);
    uint32_t expected_ret{0};
    EXPECT_FALSE(ret.is_set);
    EXPECT_EQ(expected_ret, ret.value);
}

///
/// @brief Tests that gets maximum delay when is_set is false
///
/// Expected:
/// - 0 is returned
/// - is_set field is false
///
TEST_F(ConfigManagerTest, GetInitialWaitMaxSetFieldFalse)
{
    // Tests Parameters
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};

    config_manager.m_sd_config->m_required_services[service_instance_t{g_service_id, g_instance_id, g_major}]
        ->initial_delay.maximum_delay.is_set
        = false;
    config_manager.m_sd_config->m_required_services[service_instance_t{g_service_id, g_instance_id, g_major}]
        ->initial_delay.maximum_delay.value
        = 0;
    auto ret = config_manager.get_sd_required_init_max(g_service_id, g_instance_id, g_major);
    uint32_t expected_ret{0};
    EXPECT_FALSE(ret.is_set);
    EXPECT_EQ(expected_ret, ret.value);
}

///
/// @brief Tests that gets info on repitition max delay
///
/// Expected:
/// - 100 is returned
/// - is_set field is true
///
TEST_F(ConfigManagerTest, GetRepetitionMaxValid)
{
    // Tests Parameters
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};

    auto ret = config_manager.get_sd_required_rep_max(g_service_id, g_instance_id, g_major);
    uint32_t expected_ret{100};
    EXPECT_TRUE(ret.is_set);
    EXPECT_EQ(expected_ret, ret.value);
}

///
/// @brief Tests that gets info on repitition max delay when service ID is not found
///
/// Expected:
/// - 0 is returned
/// - is_set field is false
///
TEST_F(ConfigManagerTest, GetRepetitionMaxServiceIdNotFound)
{
    // Tests Parameters
    const ara::com::someip::service_id_t g_service_id{0x64};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};

    auto ret = config_manager.get_sd_required_rep_max(g_service_id, g_instance_id, g_major);
    uint32_t expected_ret{0};
    EXPECT_FALSE(ret.is_set);
    EXPECT_EQ(expected_ret, ret.value);
}

///
/// @brief Tests that gets info on repitition max delay when is_set field is false
///
/// Expected:
/// - 100 is returned
/// - is_set field is false
///
TEST_F(ConfigManagerTest, GetRepetitionMaxSetFieldFalse)
{
    // Tests Parameters
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};

    config_manager.m_sd_config->m_required_services[service_instance_t{g_service_id, g_instance_id, g_major}]
        ->initial_delay.repetitions_max.is_set
        = false;
    config_manager.m_sd_config->m_required_services[service_instance_t{g_service_id, g_instance_id, g_major}]
        ->initial_delay.repetitions_max.value
        = 0;
    auto ret = config_manager.get_sd_required_rep_max(g_service_id, g_instance_id, g_major);
    uint32_t expected_ret{0};
    EXPECT_FALSE(ret.is_set);
    EXPECT_EQ(expected_ret, ret.value);
}

///
/// @brief Tests that gets info on repitition base delay
///
/// Expected:
/// - 1000 is returned
/// - is_set field is true
///
TEST_F(ConfigManagerTest, GetRepetitionBaseValid)
{
    // Tests Parameters
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};

    auto ret = config_manager.get_sd_required_rep_base(g_service_id, g_instance_id, g_major);
    uint32_t expected_ret{1000};
    EXPECT_TRUE(ret.is_set);
    EXPECT_EQ(expected_ret, ret.value);
}

///
/// @brief Tests that gets info on repitition base delay when service ID is not found
///
/// Expected:
/// - 0 is returned
/// - is_set field is false
///
TEST_F(ConfigManagerTest, GetRepetitionBaseServiceIdNotFound)
{
    // Tests Parameters
    const ara::com::someip::service_id_t g_service_id{0x64};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};

    auto ret = config_manager.get_sd_required_rep_base(g_service_id, g_instance_id, g_major);
    uint32_t expected_ret{0};
    EXPECT_FALSE(ret.is_set);
    EXPECT_EQ(expected_ret, ret.value);
}

///
/// @brief Tests that gets info on repitition base delay when is_set is false
///
/// Expected:
/// - 0 is returned
/// - is_set field is false
///
TEST_F(ConfigManagerTest, GetRepetitionBaseSetFieldFalse)
{
    // Tests Parameters
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};

    config_manager.m_sd_config->m_required_services[service_instance_t{g_service_id, g_instance_id, g_major}]
        ->initial_delay.repetitions_base.is_set
        = false;
    config_manager.m_sd_config->m_required_services[service_instance_t{g_service_id, g_instance_id, g_major}]
        ->initial_delay.repetitions_base.value
        = 0;
    auto ret = config_manager.get_sd_required_rep_base(g_service_id, g_instance_id, g_major);
    uint32_t expected_ret{0};
    EXPECT_FALSE(ret.is_set);
    EXPECT_EQ(expected_ret, ret.value);
}

///
/// @brief Tests that gets SD info on required services
///
/// Expected:
/// - 0x1770 port is returned
///
TEST_F(ConfigManagerTest, GetSDRequiredServiceOneInstance)
{
    // Tests Parameters
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::major_version_t g_major{0x1};

    auto ret = config_manager.get_all_required_sd_cfg(g_service_id, g_major);
    uint16_t expected_ret{0x1770};

    EXPECT_EQ(expected_ret, ret.front().port);
}

#ifdef _QNX_
///
/// @brief Tests the behavior of get_all_required_sd_cfg() when reserve() function fails
///
/// Expected:
/// - std::bad_alloc exception is thrown if m_required_services.size() is greater than MAX_ALLOC_PTR
///
TEST_F(ConfigManagerTest, GetSDRequiredServiceBadAlloc)
{
    // Tests Parameters
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::major_version_t g_major{0x1};
   
    std::shared_ptr<ara::com::someip::someip_config_s> m_sd_config
        = std::make_shared<ara::com::someip::someip_config_s>();

    const uint16_t startValue = 0x0001;
    const uint16_t endValue = 0x03E8;
    for (uint16_t id = startValue; id <= endValue; ++id) {        
        const ara::com::someip::service_id_t g_service_id{id};
        const ara::com::someip::instance_id_t g_instance_id{0x2};
        const ara::com::someip::major_version_t g_major{0x1};

        const ara::com::someip::service_instance_t service_instance{
            service_instance_t{g_service_id, g_instance_id, g_major}};

        std::shared_ptr<ara::com::someip::service_instance_config_s> service_instance_inst
           = std::make_shared<ara::com::someip::service_instance_config_s>();
        service_instance_inst->vlans.push_back(vlan_element);
        service_instance_inst->service_id  = g_service_id;
        service_instance_inst->instance_id = g_instance_id;

        config_manager.m_sd_config->m_required_services[service_instance] = service_instance_inst;
    }
    auto MAX_ALLOC_PTR = static_cast<size_t*>(dlsym(RTLD_NEXT, "MAX_ALLOC"));
    // Set an allocation limit
    if (MAX_ALLOC_PTR != nullptr)
    {
        *MAX_ALLOC_PTR = 900;
    }
    EXPECT_THROW(config_manager.get_all_required_sd_cfg(g_service_id, g_major), std::bad_alloc);
    // If MAX_ALLOC_PTR is set to 0, the allocation limit is not verified
    if (MAX_ALLOC_PTR != nullptr)
    {
        *MAX_ALLOC_PTR = 0;
    }
    EXPECT_NO_THROW(config_manager.get_all_required_sd_cfg(g_service_id, g_major));
}
#endif // _QNX_

///
/// @brief Tests that gets SD info on required services when service ID is not found
///
/// Expected:
/// - returns empty
///
TEST_F(ConfigManagerTest, GetSDRequiredServiceServiceIdNotFound)
{
    // Tests Parameters
    const ara::com::someip::service_id_t g_service_id{0x64};
    const ara::com::someip::major_version_t g_major{0x1};

    auto ret = config_manager.get_all_required_sd_cfg(g_service_id, g_major);

    EXPECT_TRUE(ret.empty());
}

///
/// @brief Tests that gets gets multicast information for SD in JSON
///
/// Expected:
/// - correct set of multicast info is returned
/// - excludes blank services
///
TEST_F(ConfigManagerTest, GetMulticastInfo)
{
    // Initialize Test Data and Parameters
    const ara::core::String g_app_name{"sample_appl_name"};
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};
    const ara::com::someip::method_id_t method_id{0xfa0};
    const ara::com::someip::client_id_t g_client_id{0x30e5};

    std::tuple<ara::com::someip::service_id_t, ara::com::someip::instance_id_t, ara::com::someip::major_version_t>
        svc_key = std::make_tuple(g_service_id, g_instance_id, g_major);
    ara::core::Map<ara::com::someip::method_id_t, ara::com::someip::client_id_t> client_val;
    client_val[method_id]                                  = g_client_id;
    std::shared_ptr<ara::com::someip::application_s> appl  = std::make_shared<ara::com::someip::application_s>();
    appl->name                                             = g_app_name;
    appl->client_ids[svc_key]                              = client_val;
    config_manager.m_sd_config->m_applications[g_app_name] = appl;

    const ara::com::someip::service_instance_t service_instance{
        service_instance_t{g_service_id, g_instance_id, g_major}};

    const ara::com::someip::service_instance_t service_instance_x{service_instance_t{0x60, g_instance_id, g_major}};
    const ara::com::someip::service_instance_t service_instance_y{service_instance_t{0x61, g_instance_id, g_major}};
    const ara::com::someip::service_instance_t service_instance_z{service_instance_t{0x62, g_instance_id, g_major}};
    const ara::com::someip::service_instance_t service_instance_w{service_instance_t{0x61, g_instance_id, g_major}};

    // blank instance
    std::shared_ptr<ara::com::someip::service_instance_config_s> service_instance_inst_0
        = std::make_shared<ara::com::someip::service_instance_config_s>();
    service_instance_inst_0->vlans.push_back(vlan_element);

    std::shared_ptr<ara::com::someip::service_instance_config_s> service_instance_inst_1
        = std::make_shared<ara::com::someip::service_instance_config_s>();
    service_instance_inst_1->vlans.push_back(vlan_element);
    service_instance_inst_1->vlans[0].sd_config.port                       = 0x1772;
    service_instance_inst_1->vlans[0].sd_config.src_ipv4_address           = "192.168.1.30";
    service_instance_inst_1->vlans[0].sd_config.dst_ipv4_multicast_address = "192.168.1.30";

    std::shared_ptr<ara::com::someip::service_instance_config_s> service_instance_inst_2
        = std::make_shared<ara::com::someip::service_instance_config_s>();
    service_instance_inst_2->vlans.push_back(vlan_element);
    service_instance_inst_2->vlans[0].sd_config.port                       = 0x1771;
    service_instance_inst_2->vlans[0].sd_config.src_ipv4_address           = "192.168.1.20";
    service_instance_inst_2->vlans[0].sd_config.dst_ipv4_multicast_address = "192.168.1.10";

    std::shared_ptr<ara::com::someip::service_instance_config_s> service_instance_inst
        = std::make_shared<ara::com::someip::service_instance_config_s>();
    service_instance_inst->vlans.push_back(vlan_element);
    service_instance_inst->service_id  = g_service_id;
    service_instance_inst->instance_id = g_instance_id;

    service_instance_inst->static_sd_enabled                     = true;
    service_instance_inst->static_sd_config.src_ip_addr.ip_addr  = "192.168.1.10";
    service_instance_inst->static_sd_config.src_ip_addr.tcp_port = 0x1770;
    service_instance_inst->static_sd_config.src_ip_addr.udp_port = 0x1388;

    service_instance_inst->vlans[0].sd_config.port                       = 0x1770;
    service_instance_inst->vlans[0].sd_config.src_ipv4_address           = "192.168.1.10";
    service_instance_inst->vlans[0].sd_config.dst_ipv4_multicast_address = "192.168.1.20";

    service_instance_inst->vlans[0].src_address        = "192.168.1.10";
    service_instance_inst->vlans[0].src_ports.tcp_port = 0x1770;
    service_instance_inst->vlans[0].src_ports.udp_port = 0x1388;

    service_instance_inst->methods[0xc12]            = std::make_shared<ara::com::someip::method_config_s>();
    service_instance_inst->methods[0xc12]->method_id = 0xc12;

    service_instance_inst->initial_delay.minimum_delay.is_set = true;
    service_instance_inst->initial_delay.minimum_delay.value  = 1000;

    service_instance_inst->initial_delay.repetitions_max.is_set = true;
    service_instance_inst->initial_delay.repetitions_max.value  = 100;

    service_instance_inst->initial_delay.repetitions_base.is_set = true;
    service_instance_inst->initial_delay.repetitions_base.value  = 1000;

    config_manager.m_sd_config->m_services[service_instance]   = service_instance_inst;
    config_manager.m_sd_config->m_services[service_instance_x] = service_instance_inst_0;
    config_manager.m_sd_config->m_services[service_instance_w] = service_instance_inst_1;

    config_manager.m_sd_config->m_required_services[service_instance]   = service_instance_inst;
    config_manager.m_sd_config->m_required_services[service_instance_x] = service_instance_inst_0;
    config_manager.m_sd_config->m_required_services[service_instance_y] = service_instance_inst;
    config_manager.m_sd_config->m_required_services[service_instance_z] = service_instance_inst_2;

    std::vector<std::pair<ara::com::someip::ip_endpoint_t, ara::core::String>> multicast_info_list;
    multicast_info_list.reserve(config_manager.m_sd_config->m_services.size()
                                + config_manager.m_sd_config->m_required_services.size());

    multicast_info_list.emplace_back(std::make_pair("192.168.1.30", 0x1772), "192.168.1.30");
    multicast_info_list.emplace_back(std::make_pair("192.168.1.20", 0x1770), "192.168.1.10");
    multicast_info_list.emplace_back(std::make_pair("192.168.1.10", 0x1771), "192.168.1.20");

    auto ret = config_manager.get_all_sd_multicast_info();

    EXPECT_EQ(multicast_info_list, ret);
}

#ifdef _QNX_
///
/// @brief Tests the behavior of get_all_sd_multicast_info() when reserve() function fails
///
/// Expected:
/// - std::bad_alloc exception is thrown if m_required_services.size() is greater than MAX_ALLOC_PTR
///
TEST_F(ConfigManagerTest, GetMulticastInfoBadAlloc)
{
    // Tests Parameters
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::major_version_t g_major{0x1};
   
    std::shared_ptr<ara::com::someip::someip_config_s> m_sd_config
        = std::make_shared<ara::com::someip::someip_config_s>();

    const uint16_t startValue = 0x0001;
    const uint16_t endValue = 0x03E8;
    for (uint16_t id = startValue; id <= endValue; ++id) {        
        const ara::com::someip::service_id_t g_service_id{id};
        const ara::com::someip::instance_id_t g_instance_id{0x2};
        const ara::com::someip::major_version_t g_major{0x1};

        const ara::com::someip::service_instance_t service_instance{
            service_instance_t{g_service_id, g_instance_id, g_major}};

        std::shared_ptr<ara::com::someip::service_instance_config_s> service_instance_inst
           = std::make_shared<ara::com::someip::service_instance_config_s>();
        service_instance_inst->vlans.push_back(vlan_element);
        service_instance_inst->service_id  = g_service_id;
        service_instance_inst->instance_id = g_instance_id;

        config_manager.m_sd_config->m_required_services[service_instance] = service_instance_inst;
    }
    auto MAX_ALLOC_PTR = static_cast<size_t*>(dlsym(RTLD_NEXT, "MAX_ALLOC"));
    // Set an allocation limit
    if (MAX_ALLOC_PTR != nullptr)
    {
        *MAX_ALLOC_PTR = 900;
    }
    EXPECT_THROW(config_manager.get_all_sd_multicast_info(), std::bad_alloc);
    if (MAX_ALLOC_PTR != nullptr)
    {
        *MAX_ALLOC_PTR = 0;
    }
    EXPECT_NO_THROW(config_manager.get_all_sd_multicast_info());
}
#endif // _QNX_


///
/// @brief Tests that gets protocol type in an input with multiple events of mixed ports using an event with valid
/// reliable port
///
/// Expected:
/// - UDP_TCP protocol type is returned
///
TEST_F(ConfigManagerTest, GetEventgroupProtocolValidReliablePort)
{
    // Tests Parameters
    const ara::com::someip::eventgroup_id_t g_eventgroup_id{0x100a};
    const ara::com::someip::event_id_t g_event_id{0x000a};

    std::shared_ptr<ara::com::someip::service_instance_config_s> service
        = std::make_shared<ara::com::someip::service_instance_config_s>();
    service->vlans.push_back(vlan_element);
    service->static_sd_enabled                     = true;
    service->static_sd_config.src_ip_addr.ip_addr  = "192.168.1.10";
    service->static_sd_config.src_ip_addr.tcp_port = 0x1770;
    service->static_sd_config.src_ip_addr.udp_port = 0x1388;

    service->vlans[0].src_address        = "192.168.1.10";
    service->vlans[0].src_ports.tcp_port = 0x1770;
    service->vlans[0].src_ports.udp_port = 0x1388;

    service->events[0x000a]              = std::make_shared<ara::com::someip::event_config_s>();
    service->events[0x000a]->is_reliable = true;

    service->events[0x000b]              = std::make_shared<ara::com::someip::event_config_s>();
    service->events[0x000b]->is_reliable = false;

    service->eventgroups[0x100a]                = std::make_shared<ara::com::someip::eventgroup_config_s>();
    service->eventgroups[0x100a]->eventgroup_id = 0x100a;
    service->eventgroups[0x100a]->events.emplace(0x000a);
    service->eventgroups[0x100a]->events.emplace(0x000b);

    service->eventgroups[0x100b]                = std::make_shared<ara::com::someip::eventgroup_config_s>();
    service->eventgroups[0x100b]->eventgroup_id = 0x100b;
    service->eventgroups[0x100b]->events.emplace(0x000b);

    auto ret = config_manager.get_eventgroup_protocol(service, g_eventgroup_id, g_event_id);

    EXPECT_EQ(ara::com::someip::protocol_type::UDP_TCP, ret);
}

///
/// @brief Tests that gets protocol type in an input with multiple events of mixed ports using an event with valid
/// unreliable port
///
/// Expected:
/// - UDP_TCP protocol type is returned
///
TEST_F(ConfigManagerTest, GetEventgroupProtocolValidUnreliablePort)
{
    // Tests Parameters
    const ara::com::someip::eventgroup_id_t g_eventgroup_id{0x100a};
    const ara::com::someip::event_id_t g_event_id{0x000b};

    std::shared_ptr<ara::com::someip::service_instance_config_s> service
        = std::make_shared<ara::com::someip::service_instance_config_s>();
    service->vlans.push_back(vlan_element);
    service->static_sd_enabled                     = true;
    service->static_sd_config.src_ip_addr.ip_addr  = "192.168.1.10";
    service->static_sd_config.src_ip_addr.tcp_port = 0x1770;
    service->static_sd_config.src_ip_addr.udp_port = 0x1388;

    service->vlans[0].src_address        = "192.168.1.10";
    service->vlans[0].src_ports.tcp_port = 0x1770;
    service->vlans[0].src_ports.udp_port = 0x1388;

    service->events[0x000a]              = std::make_shared<ara::com::someip::event_config_s>();
    service->events[0x000a]->is_reliable = true;

    service->events[0x000b]              = std::make_shared<ara::com::someip::event_config_s>();
    service->events[0x000b]->is_reliable = false;

    service->eventgroups[0x100a]                = std::make_shared<ara::com::someip::eventgroup_config_s>();
    service->eventgroups[0x100a]->eventgroup_id = 0x100a;
    service->eventgroups[0x100a]->events.emplace(0x000a);
    service->eventgroups[0x100a]->events.emplace(0x000b);

    service->eventgroups[0x100b]                = std::make_shared<ara::com::someip::eventgroup_config_s>();
    service->eventgroups[0x100b]->eventgroup_id = 0x100b;
    service->eventgroups[0x100b]->events.emplace(0x000b);

    auto ret = config_manager.get_eventgroup_protocol(service, g_eventgroup_id, g_event_id);

    EXPECT_EQ(ara::com::someip::protocol_type::UDP_TCP, ret);
}

///
/// @brief Tests that gets protocol type in an input using an event with valid UDP protocol type
///
/// Expected:
/// - UDP protocol type is returned
///
TEST_F(ConfigManagerTest, GetEventgroupProtocolValidUDPProtocolType)
{
    // Tests Parameters
    const ara::com::someip::eventgroup_id_t g_eventgroup_id{0x100b};
    const ara::com::someip::event_id_t g_event_id{0x000b};

    std::shared_ptr<ara::com::someip::service_instance_config_s> service
        = std::make_shared<ara::com::someip::service_instance_config_s>();
    service->vlans.push_back(vlan_element);
    service->static_sd_enabled                     = true;
    service->static_sd_config.src_ip_addr.ip_addr  = "192.168.1.10";
    service->static_sd_config.src_ip_addr.tcp_port = 0x1770;
    service->static_sd_config.src_ip_addr.udp_port = 0x1388;

    service->vlans[0].src_address        = "192.168.1.10";
    service->vlans[0].src_ports.tcp_port = 0x1770;
    service->vlans[0].src_ports.udp_port = 0x1388;

    service->events[0x000a]              = std::make_shared<ara::com::someip::event_config_s>();
    service->events[0x000a]->is_reliable = true;

    service->events[0x000b]              = std::make_shared<ara::com::someip::event_config_s>();
    service->events[0x000b]->is_reliable = false;

    service->eventgroups[0x100a]                = std::make_shared<ara::com::someip::eventgroup_config_s>();
    service->eventgroups[0x100a]->eventgroup_id = 0x100a;
    service->eventgroups[0x100a]->events.emplace(0x000a);
    service->eventgroups[0x100a]->events.emplace(0x000b);

    service->eventgroups[0x100b]                = std::make_shared<ara::com::someip::eventgroup_config_s>();
    service->eventgroups[0x100b]->eventgroup_id = 0x100b;
    service->eventgroups[0x100b]->events.emplace(0x000b);

    auto ret = config_manager.get_eventgroup_protocol(service, g_eventgroup_id, g_event_id);

    EXPECT_EQ(ara::com::someip::protocol_type::UDP, ret);
}

///
/// @brief Tests that gets protocol type in an input using an event with valid TCP protocol type
///
/// Expected:
/// - TCP protocol type is returned
///
TEST_F(ConfigManagerTest, GetEventgroupProtocolValidTCPProtocolType)
{
    // Tests Parameters
    const ara::com::someip::eventgroup_id_t g_eventgroup_id{0x100a};
    const ara::com::someip::event_id_t g_event_id{0x000a};

    std::shared_ptr<ara::com::someip::service_instance_config_s> service
        = std::make_shared<ara::com::someip::service_instance_config_s>();
    service->vlans.push_back(vlan_element);
    service->static_sd_enabled                     = false;
    service->static_sd_config.src_ip_addr.ip_addr  = "192.168.1.10";
    service->static_sd_config.src_ip_addr.tcp_port = 0x1770;
    service->static_sd_config.src_ip_addr.udp_port = 0x1388;

    service->vlans[0].src_address        = "192.168.1.10";
    service->vlans[0].src_ports.tcp_port = 0x1770;
    service->vlans[0].src_ports.udp_port = 0x0;

    service->events[0x000a]              = std::make_shared<ara::com::someip::event_config_s>();
    service->events[0x000a]->is_reliable = true;

    service->events[0x000b]              = std::make_shared<ara::com::someip::event_config_s>();
    service->events[0x000b]->is_reliable = false;

    service->eventgroups[0x100a]                = std::make_shared<ara::com::someip::eventgroup_config_s>();
    service->eventgroups[0x100a]->eventgroup_id = 0x100a;
    service->eventgroups[0x100a]->events.emplace(0x000a);
    service->eventgroups[0x100a]->events.emplace(0x000b);
    service->eventgroups[0x100a]->events.emplace(0x000c);

    service->eventgroups[0x100b]                = std::make_shared<ara::com::someip::eventgroup_config_s>();
    service->eventgroups[0x100b]->eventgroup_id = 0x100b;
    service->eventgroups[0x100b]->events.emplace(0x000b);

    auto ret = config_manager.get_eventgroup_protocol(service, g_eventgroup_id, g_event_id);

    EXPECT_EQ(ara::com::someip::protocol_type::TCP, ret);
}

///
/// @brief Tests that gets protocol type in an input using an invalid event ID
///
/// Expected:
/// - UNKNOWN protocol type is returned
///
TEST_F(ConfigManagerTest, GetEventgroupProtocolInvalidEventId)
{
    // Tests Parameters
    const ara::com::someip::eventgroup_id_t g_eventgroup_id{0x100a};
    const ara::com::someip::event_id_t g_event_id{0xffff};

    std::shared_ptr<ara::com::someip::service_instance_config_s> service
        = std::make_shared<ara::com::someip::service_instance_config_s>();
    service->vlans.push_back(vlan_element);
    service->static_sd_enabled                     = false;
    service->static_sd_config.src_ip_addr.ip_addr  = "192.168.1.10";
    service->static_sd_config.src_ip_addr.tcp_port = 0x1770;
    service->static_sd_config.src_ip_addr.udp_port = 0x1388;

    service->vlans[0].src_address        = "192.168.1.10";
    service->vlans[0].src_ports.tcp_port = 0x1770;
    service->vlans[0].src_ports.udp_port = 0x0;

    service->events[0x000a]              = std::make_shared<ara::com::someip::event_config_s>();
    service->events[0x000a]->is_reliable = true;

    service->events[0x000b]              = std::make_shared<ara::com::someip::event_config_s>();
    service->events[0x000b]->is_reliable = false;

    service->eventgroups[0x100a]                = std::make_shared<ara::com::someip::eventgroup_config_s>();
    service->eventgroups[0x100a]->eventgroup_id = 0x100a;
    service->eventgroups[0x100a]->events.emplace(0x000a);
    service->eventgroups[0x100a]->events.emplace(0x000b);
    service->eventgroups[0x100a]->events.emplace(0x000c);

    service->eventgroups[0x100b]                = std::make_shared<ara::com::someip::eventgroup_config_s>();
    service->eventgroups[0x100b]->eventgroup_id = 0x100b;
    service->eventgroups[0x100b]->events.emplace(0x000b);

    auto ret = config_manager.get_eventgroup_protocol(service, g_eventgroup_id, g_event_id);

    EXPECT_EQ(ara::com::someip::protocol_type::UNKNOWN, ret);
}

///
/// @brief Tests that gets protocol type in an input using an invalid eventgroup ID
///
/// Expected:
/// - UNKNOWN protocol type is returned
///
TEST_F(ConfigManagerTest, GetEventgroupProtocolInvalidEventgroupId)
{
    // Tests Parameters
    const ara::com::someip::eventgroup_id_t g_eventgroup_id{0xffff};
    const ara::com::someip::event_id_t g_event_id{0x000a};

    std::shared_ptr<ara::com::someip::service_instance_config_s> service
        = std::make_shared<ara::com::someip::service_instance_config_s>();
    service->vlans.push_back(vlan_element);
    service->static_sd_enabled                     = false;
    service->static_sd_config.src_ip_addr.ip_addr  = "192.168.1.10";
    service->static_sd_config.src_ip_addr.tcp_port = 0x1770;
    service->static_sd_config.src_ip_addr.udp_port = 0x1388;

    service->vlans[0].src_address        = "192.168.1.10";
    service->vlans[0].src_ports.tcp_port = 0x1770;
    service->vlans[0].src_ports.udp_port = 0x0;

    service->events[0x000a]              = std::make_shared<ara::com::someip::event_config_s>();
    service->events[0x000a]->is_reliable = true;

    service->events[0x000b]              = std::make_shared<ara::com::someip::event_config_s>();
    service->events[0x000b]->is_reliable = false;

    service->eventgroups[0x100a]                = std::make_shared<ara::com::someip::eventgroup_config_s>();
    service->eventgroups[0x100a]->eventgroup_id = 0x100a;
    service->eventgroups[0x100a]->events.emplace(0x000a);
    service->eventgroups[0x100a]->events.emplace(0x000b);
    service->eventgroups[0x100a]->events.emplace(0x000c);

    service->eventgroups[0x100b]                = std::make_shared<ara::com::someip::eventgroup_config_s>();
    service->eventgroups[0x100b]->eventgroup_id = 0x100b;
    service->eventgroups[0x100b]->events.emplace(0x000b);

    auto ret = config_manager.get_eventgroup_protocol(service, g_eventgroup_id, g_event_id);

    EXPECT_EQ(ara::com::someip::protocol_type::UNKNOWN, ret);
}

///
/// @brief Tests that gets protocol type in an input using an event with invalid UDP port
///
/// Expected:
/// - UNKNOWN protocol type is returned
///
TEST_F(ConfigManagerTest, GetEventgroupProtocolInvalidUDPPort)
{
    // Tests Parameters
    const ara::com::someip::eventgroup_id_t g_eventgroup_id{0x100b};
    const ara::com::someip::event_id_t g_event_id{0x000a};

    std::shared_ptr<ara::com::someip::service_instance_config_s> service
        = std::make_shared<ara::com::someip::service_instance_config_s>();
    service->vlans.push_back(vlan_element);
    service->static_sd_enabled                     = false;
    service->static_sd_config.src_ip_addr.ip_addr  = "192.168.1.10";
    service->static_sd_config.src_ip_addr.tcp_port = 0x1770;
    service->static_sd_config.src_ip_addr.udp_port = 0x1388;

    service->vlans[0].src_address        = "192.168.1.10";
    service->vlans[0].src_ports.tcp_port = 0x1770;
    service->vlans[0].src_ports.udp_port = 0x0;

    service->events[0x000a]              = std::make_shared<ara::com::someip::event_config_s>();
    service->events[0x000a]->is_reliable = true;

    service->events[0x000b]              = std::make_shared<ara::com::someip::event_config_s>();
    service->events[0x000b]->is_reliable = false;

    service->eventgroups[0x100a]                = std::make_shared<ara::com::someip::eventgroup_config_s>();
    service->eventgroups[0x100a]->eventgroup_id = 0x100a;
    service->eventgroups[0x100a]->events.emplace(0x000a);
    service->eventgroups[0x100a]->events.emplace(0x000b);
    service->eventgroups[0x100a]->events.emplace(0x000c);

    service->eventgroups[0x100b]                = std::make_shared<ara::com::someip::eventgroup_config_s>();
    service->eventgroups[0x100b]->eventgroup_id = 0x100b;
    service->eventgroups[0x100b]->events.emplace(0x000b);

    auto ret = config_manager.get_eventgroup_protocol(service, g_eventgroup_id, g_event_id);

    EXPECT_EQ(ara::com::someip::protocol_type::UNKNOWN, ret);
}

///
/// @brief Tests that gets an eventgroup Id list in an existing Service-Instance with 3 eventgroups in AA Config
///
/// Expected:
/// - json eventgroup ID list is correctly matched with the expected eventgroup ID list
///
TEST_F(ConfigManagerTest, GetRequiredEventgroupIdThreeEventgroupsAAConfig)
{
    // Configuration File Data
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};

    const ara::com::someip::eventgroup_id_t g_evtgrp_a{0x0001};
    const ara::com::someip::eventgroup_id_t g_evtgrp_b{0x0002};
    const ara::com::someip::eventgroup_id_t g_evtgrp_c{0x0003};

    const ara::com::someip::service_instance_t service_instance{
        service_instance_t{g_service_id, g_instance_id, g_major}};

    std::shared_ptr<ara::com::someip::service_instance_config_s> service_instance_inst
        = std::make_shared<ara::com::someip::service_instance_config_s>();
    service_instance_inst->vlans.push_back(vlan_element);
    service_instance_inst->service_id  = g_service_id;
    service_instance_inst->instance_id = g_instance_id;

    service_instance_inst->static_sd_enabled                     = true;
    service_instance_inst->static_sd_config.src_ip_addr.ip_addr  = "192.168.1.10";
    service_instance_inst->static_sd_config.src_ip_addr.tcp_port = 0x1770;
    service_instance_inst->static_sd_config.src_ip_addr.udp_port = 0x1388;

    service_instance_inst->vlans[0].sd_config.port                       = 0x1770;
    service_instance_inst->vlans[0].sd_config.src_ipv4_address           = "192.168.1.10";
    service_instance_inst->vlans[0].sd_config.dst_ipv4_multicast_address = "192.168.1.20";

    service_instance_inst->vlans[0].src_address        = "192.168.1.10";
    service_instance_inst->vlans[0].src_ports.tcp_port = 0x1770;
    service_instance_inst->vlans[0].src_ports.udp_port = 0x1388;

    std::shared_ptr<ara::com::someip::eventgroup_config_s> eventgroup_a
        = std::make_shared<ara::com::someip::eventgroup_config_s>();
    eventgroup_a->eventgroup_id = g_evtgrp_a;
    std::shared_ptr<ara::com::someip::eventgroup_config_s> eventgroup_b
        = std::make_shared<ara::com::someip::eventgroup_config_s>();
    eventgroup_b->eventgroup_id = g_evtgrp_b;
    std::shared_ptr<ara::com::someip::eventgroup_config_s> eventgroup_c
        = std::make_shared<ara::com::someip::eventgroup_config_s>();
    eventgroup_c->eventgroup_id = g_evtgrp_c;

    service_instance_inst->eventgroups[g_evtgrp_a] = eventgroup_a;
    service_instance_inst->eventgroups[g_evtgrp_b] = eventgroup_b;
    service_instance_inst->eventgroups[g_evtgrp_c] = eventgroup_c;

    config_manager.m_aa_config->m_required_services[service_instance] = service_instance_inst;
    config_manager.m_aa_config->m_services[service_instance]          = service_instance_inst;

    const ara::com::someip::e_config_app config_type{ara::com::someip::e_config_app::AA};

    const ara::core::Vector<ara::com::someip::eventgroup_id_t> eventgroup_ids{g_evtgrp_a, g_evtgrp_b, g_evtgrp_c};
    ara::core::Vector<ara::com::someip::eventgroup_id_t> ret_eventgroup_ids;

    ret_eventgroup_ids = config_manager.get_required_eventgroup_id(config_type, g_service_id, g_instance_id, g_major);

    EXPECT_EQ(ret_eventgroup_ids, eventgroup_ids);
}

///
/// @brief Tests that gets an eventgroup Id list in an existing Service-Instance with no eventgroups in AA Config
///
/// Expected:
/// - json eventgroup ID list is correctly matched with an expected empty eventgroup ID list
///
TEST_F(ConfigManagerTest, GetRequiredEventgroupIdNoEventgroupsAAConfig)
{
    // Configuration File Data
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id_b{0x14};
    const ara::com::someip::major_version_t g_major{0x1};

    // Test Parameters
    const ara::com::someip::e_config_app config_type{ara::com::someip::e_config_app::AA};

    const ara::core::Vector<ara::com::someip::eventgroup_id_t> eventgroup_ids{};
    ara::core::Vector<ara::com::someip::eventgroup_id_t> ret_eventgroup_ids;

    ret_eventgroup_ids = config_manager.get_required_eventgroup_id(config_type, g_service_id, g_instance_id_b, g_major);

    EXPECT_EQ(ret_eventgroup_ids, eventgroup_ids);
}

///
/// @brief Tests that gets an eventgroup Id list in a non-existing Service in AA Config
///
/// Expected:
/// - json eventgroup ID list is correctly matched with an expected empty eventgroup ID list
///
TEST_F(ConfigManagerTest, GetRequiredEventgroupIdServiceNotFoundAAConfig)
{
    // Configuration File Data
    const ara::com::someip::service_id_t g_service_id{0x73};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};

    // Test Parameters
    const ara::com::someip::e_config_app config_type{ara::com::someip::e_config_app::AA};

    const ara::core::Vector<ara::com::someip::eventgroup_id_t> eventgroup_ids{};
    ara::core::Vector<ara::com::someip::eventgroup_id_t> ret_eventgroup_ids;

    ret_eventgroup_ids = config_manager.get_required_eventgroup_id(config_type, g_service_id, g_instance_id, g_major);

    EXPECT_EQ(ret_eventgroup_ids, eventgroup_ids);
}

///
/// @brief Tests that gets an eventgroup Id list in a non-existing Instance in AA Config
///
/// Expected:
/// - json eventgroup ID list is correctly matched with an expected empty eventgroup ID list
///
TEST_F(ConfigManagerTest, GetRequiredEventgroupIdInstanceNotFoundAAConfig)
{
    // Configuration File Data
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x23};
    const ara::com::someip::major_version_t g_major{0x1};

    // Test Parameters
    const ara::com::someip::e_config_app config_type{ara::com::someip::e_config_app::AA};

    const ara::core::Vector<ara::com::someip::eventgroup_id_t> eventgroup_ids{};
    ara::core::Vector<ara::com::someip::eventgroup_id_t> ret_eventgroup_ids;

    ret_eventgroup_ids = config_manager.get_required_eventgroup_id(config_type, g_service_id, g_instance_id, g_major);

    EXPECT_EQ(ret_eventgroup_ids, eventgroup_ids);
}

///
/// @brief Tests that gets an eventgroup Id list in an existing Service-Instance with 3 eventgroups in SD Config
///
/// Expected:
/// - json eventgroup ID list is correctly matched with the expected eventgroup ID list
///
TEST_F(ConfigManagerTest, GetRequiredEventgroupIdThreeEventgroupsSDConfig)
{
    // Configuration File Data
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};

    const ara::com::someip::eventgroup_id_t g_evtgrp_a{0x0001};
    const ara::com::someip::eventgroup_id_t g_evtgrp_b{0x0002};
    const ara::com::someip::eventgroup_id_t g_evtgrp_c{0x0003};

    const ara::com::someip::service_instance_t service_instance{
        service_instance_t{g_service_id, g_instance_id, g_major}};

    std::shared_ptr<ara::com::someip::service_instance_config_s> service_instance_inst
        = std::make_shared<ara::com::someip::service_instance_config_s>();
    service_instance_inst->vlans.push_back(vlan_element);
    service_instance_inst->service_id  = g_service_id;
    service_instance_inst->instance_id = g_instance_id;

    service_instance_inst->static_sd_enabled                     = true;
    service_instance_inst->static_sd_config.src_ip_addr.ip_addr  = "192.168.1.10";
    service_instance_inst->static_sd_config.src_ip_addr.tcp_port = 0x1770;
    service_instance_inst->static_sd_config.src_ip_addr.udp_port = 0x1388;

    service_instance_inst->vlans[0].sd_config.port                       = 0x1770;
    service_instance_inst->vlans[0].sd_config.src_ipv4_address           = "192.168.1.10";
    service_instance_inst->vlans[0].sd_config.dst_ipv4_multicast_address = "192.168.1.20";

    service_instance_inst->vlans[0].src_address        = "192.168.1.10";
    service_instance_inst->vlans[0].src_ports.tcp_port = 0x1770;
    service_instance_inst->vlans[0].src_ports.udp_port = 0x1388;

    std::shared_ptr<ara::com::someip::eventgroup_config_s> eventgroup_a
        = std::make_shared<ara::com::someip::eventgroup_config_s>();
    eventgroup_a->eventgroup_id = g_evtgrp_a;
    std::shared_ptr<ara::com::someip::eventgroup_config_s> eventgroup_b
        = std::make_shared<ara::com::someip::eventgroup_config_s>();
    eventgroup_b->eventgroup_id = g_evtgrp_b;
    std::shared_ptr<ara::com::someip::eventgroup_config_s> eventgroup_c
        = std::make_shared<ara::com::someip::eventgroup_config_s>();
    eventgroup_c->eventgroup_id = g_evtgrp_c;

    service_instance_inst->eventgroups[g_evtgrp_a] = eventgroup_a;
    service_instance_inst->eventgroups[g_evtgrp_b] = eventgroup_b;
    service_instance_inst->eventgroups[g_evtgrp_c] = eventgroup_c;

    config_manager.m_sd_config->m_required_services[service_instance] = service_instance_inst;
    config_manager.m_sd_config->m_services[service_instance]          = service_instance_inst;
    const ara::com::someip::e_config_app config_type{ara::com::someip::e_config_app::SD};

    const ara::core::Vector<ara::com::someip::eventgroup_id_t> eventgroup_ids{g_evtgrp_a, g_evtgrp_b, g_evtgrp_c};
    ara::core::Vector<ara::com::someip::eventgroup_id_t> ret_eventgroup_ids;

    ret_eventgroup_ids = config_manager.get_required_eventgroup_id(config_type, g_service_id, g_instance_id, g_major);

    EXPECT_EQ(ret_eventgroup_ids, eventgroup_ids);
}

#ifdef _QNX_
///
/// @brief Tests the behavior of get_required_eventgroup_id when reserve() function fail
///
/// Expected:
/// - std::bad_alloc exception is thrown if eventgroups.size() is greater than MAX_ALLOC_PTR
///
TEST_F(ConfigManagerTest, GetRequiredEventgroupIdBadAlloc)
{
    // Initialize Test Data and Parameters
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};

    const ara::com::someip::service_instance_t service_instance{
        service_instance_t{g_service_id, g_instance_id, g_major}};

    ara::com::someip::e_config_app config_type{ara::com::someip::e_config_app::AA};

    std::shared_ptr<ara::com::someip::service_instance_config_s> service_instance_inst
        = std::make_shared<ara::com::someip::service_instance_config_s>();
    service_instance_inst->service_id  = g_service_id;
    service_instance_inst->instance_id = g_instance_id;
    
    const uint16_t startValue = 0x0001;
    const uint16_t endValue = 0x03E8;
    //add elements to the eventgroups map until eventgroups.size() is greater than MAX_ALLOC_PTR
    for (uint16_t i = startValue; i <= endValue; ++i) {
        const ara::com::someip::eventgroup_id_t g_evtgrp{i};
        std::shared_ptr<ara::com::someip::eventgroup_config_s> eventgroup
         = std::make_shared<ara::com::someip::eventgroup_config_s>();
        eventgroup->eventgroup_id = g_evtgrp;
        service_instance_inst->eventgroups[g_evtgrp] = eventgroup;
    }   
    config_manager.m_aa_config->m_required_services[service_instance] = service_instance_inst;

    auto MAX_ALLOC_PTR = static_cast<size_t*>(dlsym(RTLD_NEXT, "MAX_ALLOC"));
    // Set an allocation limit
    if (MAX_ALLOC_PTR != nullptr)
    {
        *MAX_ALLOC_PTR = 900;
    }
    EXPECT_THROW(config_manager.get_required_eventgroup_id(config_type, g_service_id, g_instance_id, g_major), std::bad_alloc);
    if (MAX_ALLOC_PTR != nullptr)
    {
        *MAX_ALLOC_PTR = 0;
    }
    EXPECT_NO_THROW(config_manager.get_required_eventgroup_id(config_type, g_service_id, g_instance_id, g_major));
}
#endif // _QNX_

///
/// @brief Tests that gets an eventgroup Id list in an existing Service-Instance with no eventgroups in SD Config
///
/// Expected:
/// - json eventgroup ID list is correctly matched with an expected empty eventgroup ID list
///
TEST_F(ConfigManagerTest, GetRequiredEventgroupIdNoEventgroupsSDConfig)
{
    // Configuration File Data
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x14};
    const ara::com::someip::major_version_t g_major{0x1};

    // Test Parameters
    const ara::com::someip::e_config_app config_type{ara::com::someip::e_config_app::SD};

    const ara::core::Vector<ara::com::someip::eventgroup_id_t> eventgroup_ids{};
    ara::core::Vector<ara::com::someip::eventgroup_id_t> ret_eventgroup_ids;

    ret_eventgroup_ids = config_manager.get_required_eventgroup_id(config_type, g_service_id, g_instance_id, g_major);

    EXPECT_EQ(ret_eventgroup_ids, eventgroup_ids);
}

///
/// @brief Tests that gets an eventgroup Id list in a non-existing Service in SD Config
///
/// Expected:
/// - json eventgroup ID list is correctly matched with an expected empty eventgroup ID list
///
TEST_F(ConfigManagerTest, GetRequiredEventgroupIdServiceNotFoundSDConfig)
{
    // Configuration File Data
    const ara::com::someip::service_id_t g_service_id{0x73};
    const ara::com::someip::instance_id_t g_instance_id{0x13};
    const ara::com::someip::major_version_t g_major{0x1};

    // Test Parameters
    const ara::com::someip::e_config_app config_type{ara::com::someip::e_config_app::SD};

    const ara::core::Vector<ara::com::someip::eventgroup_id_t> eventgroup_ids{};
    ara::core::Vector<ara::com::someip::eventgroup_id_t> ret_eventgroup_ids;

    ret_eventgroup_ids = config_manager.get_required_eventgroup_id(config_type, g_service_id, g_instance_id, g_major);

    EXPECT_EQ(ret_eventgroup_ids, eventgroup_ids);
}

///
/// @brief Tests that gets an eventgroup Id list in a non-existing Instance in SD Config
///
/// Expected:
/// - json eventgroup ID list is correctly matched with an expected empty eventgroup ID list
///
TEST_F(ConfigManagerTest, GetRequiredEventgroupIdInstanceNotFoundSDConfig)
{
    // Configuration File Data
    const ara::com::someip::service_id_t g_service_id{0x63};
    const ara::com::someip::instance_id_t g_instance_id{0x23};
    const ara::com::someip::major_version_t g_major{0x1};

    // Test Parameters
    const ara::com::someip::e_config_app config_type{ara::com::someip::e_config_app::SD};

    const ara::core::Vector<ara::com::someip::eventgroup_id_t> eventgroup_ids{};
    ara::core::Vector<ara::com::someip::eventgroup_id_t> ret_eventgroup_ids;

    ret_eventgroup_ids = config_manager.get_required_eventgroup_id(config_type, g_service_id, g_instance_id, g_major);

    EXPECT_EQ(ret_eventgroup_ids, eventgroup_ids);
}

///
/// @brief Tests that checks if someip able to read and load json configuration file
///
/// Expected:
/// - true is returned by the config_manager
///
TEST_F(ConfigManagerTest, LoadJSONConfiguration)
{
    ara::core::String path{"./cfg/com_someip.json"};
    ara::com::someip::e_config_app config_type{ara::com::someip::e_config_app::SD};
    bool ret{false};

    ret = config_manager.load_json_configuration(config_type, path);
    EXPECT_TRUE(ret);
}

///
/// @brief Tests that gets service id and instance id define in sd config
///
/// Expected:
/// - 0x0063 is returned to the service_id
/// - 0x0013 is returned to the instance_id
///
TEST_F(ConfigManagerTest, GetServiceServiceInstanceIdIsFoundInSDConfig)
{
    ara::com::someip::e_config_app config_type{ara::com::someip::e_config_app::SD};
    ara::com::someip::service_id_t g_service_id   = 0x0063;
    ara::com::someip::instance_id_t g_instance_id = 0x0013;
    ara::com::someip::major_version_t g_major     = 0x1;

    auto ret = config_manager.get_service(config_type, g_service_id, g_instance_id, g_major, false);
    EXPECT_EQ(g_service_id, ret->service_id);
    EXPECT_EQ(g_instance_id, ret->instance_id);
}

///
/// @brief Tests that gets service id and instance id define in aa config
///
/// Expected:
/// - 0x0063 is returned to the service_id
/// - 0x0013 is returned to the instance_id
///
TEST_F(ConfigManagerTest, GetServiceServiceInstanceIdIsFoundInAAConfig)
{
    ara::com::someip::e_config_app config_type{ara::com::someip::e_config_app::AA};
    ara::com::someip::service_id_t g_service_id   = 0x0063;
    ara::com::someip::instance_id_t g_instance_id = 0x0013;
    ara::com::someip::major_version_t g_major     = 0x1;

    auto ret = config_manager.get_service(config_type, g_service_id, g_instance_id, g_major, true);
    EXPECT_EQ(g_service_id, ret->service_id);
    EXPECT_EQ(g_instance_id, ret->instance_id);
}

///
/// @brief Tests that gets unmatched service id in sd config
///
/// Expected:
/// - nullptr is returned by the config_manager
///
TEST_F(ConfigManagerTest, GetServiceServiceIdNotFoundInSDConfig)
{
    ara::com::someip::e_config_app config_type{ara::com::someip::e_config_app::SD};
    ara::com::someip::service_id_t g_service_id   = 0x0073;
    ara::com::someip::instance_id_t g_instance_id = 0x0013;
    ara::com::someip::major_version_t g_major     = 0x1;

    auto ret = config_manager.get_service(config_type, g_service_id, g_instance_id, g_major, false);
    EXPECT_EQ(nullptr, ret);
}

///
/// @brief Tests that gets service eventgroup define in aa json file
///
/// Expected:
/// - eventgroup id is correctly matched with the expected eventgroup id
///
TEST_F(ConfigManagerTest, GetAAServicesEventgroupServiceIDFoundInConfig)
{
    ara::com::someip::service_id_t g_service_id   = 0x0063;
    ara::com::someip::instance_id_t g_instance_id = 0x0013;
    ara::com::someip::eventgroup_id_t g_evtgrp_a  = 0x0001;
    ara::com::someip::major_version_t g_major     = 0x1;

    auto ret = config_manager.get_aa_services_eventgroup(g_service_id, g_instance_id, g_major, g_evtgrp_a);
    EXPECT_EQ(g_evtgrp_a, ret->eventgroup_id);
}

///
/// @brief Tests that gets service eventgroup with unmatched service id define in aa json file
///
/// Expected:
/// - nullptr is returned by the config_manager
///
TEST_F(ConfigManagerTest, GetAAServicesEventgroupServiceIDNotFoundInConfig)
{
    // Tests Parameters
    ara::com::someip::service_id_t g_service_id   = 0x0073;
    ara::com::someip::instance_id_t g_instance_id = 0x0013;
    ara::com::someip::major_version_t g_major     = 0x1;
    ara::com::someip::eventgroup_id_t g_evtgrp_a  = 0x0001;

    auto ret = config_manager.get_aa_services_eventgroup(g_service_id, g_instance_id, g_major, g_evtgrp_a);
    EXPECT_EQ(nullptr, ret);
}

///
/// @brief Tests that gets service eventgroup with unmatched eventgroup id define in aa json file
///
/// Expected:
/// - nullptr is returned by the config_manager
///
TEST_F(ConfigManagerTest, GetAAServicesEventgroupEventgroupIDNotFoundInConfig)
{
    ara::com::someip::service_id_t g_service_id   = 0x0063;
    ara::com::someip::instance_id_t g_instance_id = 0x0013;
    ara::com::someip::major_version_t g_major     = 0x1;
    ara::com::someip::eventgroup_id_t g_evtgrp_a  = 0x000a;

    auto ret = config_manager.get_aa_services_eventgroup(g_service_id, g_instance_id, g_major, g_evtgrp_a);
    EXPECT_EQ(nullptr, ret);
}

///
/// @brief Tests that gets service eventgroup define in aa json file
///
/// Expected:
/// - eventgroup id is correctly matched with the expected eventgroup id
///
TEST_F(ConfigManagerTest, GetServicesEventgroupServiceIDFoundInAAConfig)
{
    ara::com::someip::service_id_t g_service_id   = 0x0063;
    ara::com::someip::instance_id_t g_instance_id = 0x0013;
    ara::com::someip::major_version_t g_major     = 0x1;
    ara::com::someip::eventgroup_id_t g_evtgrp_a  = 0x0001;

    auto ret = config_manager.get_services_eventgroup(ara::com::someip::e_config_app::AA,
                                                      g_service_id,
                                                      g_instance_id,
                                                      g_major,
                                                      g_evtgrp_a);
    EXPECT_EQ(g_evtgrp_a, ret->eventgroup_id);
}

///
/// @brief Tests that gets service eventgroup with unmatched service id define in aa json file
///
/// Expected:
/// - nullptr is returned by the config_manager
///
TEST_F(ConfigManagerTest, GetServicesEventgroupServiceIDNotFoundInAAConfig)
{
    ara::com::someip::service_id_t g_service_id   = 0x0073;
    ara::com::someip::instance_id_t g_instance_id = 0x0013;
    ara::com::someip::major_version_t g_major     = 0x1;
    ara::com::someip::eventgroup_id_t g_evtgrp_a  = 0x0001;

    auto ret = config_manager.get_services_eventgroup(ara::com::someip::e_config_app::AA,
                                                      g_service_id,
                                                      g_instance_id,
                                                      g_major,
                                                      g_evtgrp_a);
    EXPECT_EQ(nullptr, ret);
}

///
/// @brief Tests that gets service eventgroup with unmatched eventgroup id define in aa json file
///
/// Expected:
/// - nullptr is returned by the config_manager
///
TEST_F(ConfigManagerTest, GetServicesEventgroupEventgroupIDNotFoundInAAConfig)
{
    ara::com::someip::service_id_t g_service_id   = 0x0063;
    ara::com::someip::instance_id_t g_instance_id = 0x0013;
    ara::com::someip::major_version_t g_major     = 0x1;
    ara::com::someip::eventgroup_id_t g_evtgrp_a  = 0x000a;

    auto ret = config_manager.get_services_eventgroup(ara::com::someip::e_config_app::AA,
                                                      g_service_id,
                                                      g_instance_id,
                                                      g_major,
                                                      g_evtgrp_a);
    EXPECT_EQ(nullptr, ret);
}

///
/// @brief Tests that gets service eventgroup define in sd json file
///
/// Expected:
/// - eventgroup id is correctly matched with the expected eventgroup id
///
TEST_F(ConfigManagerTest, GetServicesEventgroupServiceIDFoundInSDConfig)
{
    ara::com::someip::service_id_t g_service_id   = 0x0063;
    ara::com::someip::instance_id_t g_instance_id = 0x0013;
    ara::com::someip::major_version_t g_major     = 0x1;
    ara::com::someip::eventgroup_id_t g_evtgrp_a  = 0x0001;

    auto ret = config_manager.get_services_eventgroup(ara::com::someip::e_config_app::SD,
                                                      g_service_id,
                                                      g_instance_id,
                                                      g_major,
                                                      g_evtgrp_a);
    EXPECT_EQ(g_evtgrp_a, ret->eventgroup_id);
}

///
/// @brief Tests that gets service eventgroup with unmatched service id define in sd json file
///
/// Expected:
/// - nullptr is returned by the config_manager
///
TEST_F(ConfigManagerTest, GetServicesEventgroupServiceIDNotFoundInSDConfig)
{
    ara::com::someip::service_id_t g_service_id   = 0x0073;
    ara::com::someip::instance_id_t g_instance_id = 0x0013;
    ara::com::someip::eventgroup_id_t g_evtgrp_a  = 0x0001;
    ara::com::someip::major_version_t g_major     = 0x1;

    auto ret = config_manager.get_services_eventgroup(ara::com::someip::e_config_app::SD,
                                                      g_service_id,
                                                      g_instance_id,
                                                      g_major,
                                                      g_evtgrp_a);
    EXPECT_EQ(nullptr, ret);
}

///
/// @brief Tests that gets service eventgroup with unmatched eventgroup id define in sd json file
///
/// Expected:
/// - nullptr is returned by the config_manager
///
TEST_F(ConfigManagerTest, GetServicesEventgroupEventgroupIDNotFoundInSDConfig)
{
    ara::com::someip::service_id_t g_service_id   = 0x0063;
    ara::com::someip::instance_id_t g_instance_id = 0x0013;
    ara::com::someip::major_version_t g_major     = 0x1;
    ara::com::someip::eventgroup_id_t g_evtgrp_a  = 0x000a;

    auto ret = config_manager.get_services_eventgroup(ara::com::someip::e_config_app::SD,
                                                      g_service_id,
                                                      g_instance_id,
                                                      g_major,
                                                      g_evtgrp_a);
    EXPECT_EQ(nullptr, ret);
}

///
/// @brief Tests that gets required eventgroup define in aa json file
///
/// Expected:
/// - eventgroup id is correctly matched with the expected eventgroup id
///
TEST_F(ConfigManagerTest, GetRequiredEventgroupServiceIDFoundInAAConfig)
{
    ara::com::someip::service_id_t g_service_id   = 0x0063;
    ara::com::someip::instance_id_t g_instance_id = 0x0013;
    ara::com::someip::major_version_t g_major     = 0x1;
    ara::com::someip::eventgroup_id_t g_evtgrp_a  = 0x0001;

    auto ret = config_manager.get_required_eventgroup(ara::com::someip::e_config_app::AA,
                                                      g_service_id,
                                                      g_instance_id,
                                                      g_major,
                                                      g_evtgrp_a);
    EXPECT_EQ(g_evtgrp_a, ret->eventgroup_id);
}

///
/// @brief Tests that gets required eventgroup with unmatched service id define in aa json file
///
/// Expected:
/// - nullptr is returned by the config_manager
///
TEST_F(ConfigManagerTest, GetRequiredEventgroupServiceIDNotFoundInAAConfig)
{
    ara::com::someip::service_id_t g_service_id   = 0x0073;
    ara::com::someip::instance_id_t g_instance_id = 0x0013;
    ara::com::someip::major_version_t g_major     = 0x1;
    ara::com::someip::eventgroup_id_t g_evtgrp_a  = 0x0001;

    auto ret = config_manager.get_required_eventgroup(ara::com::someip::e_config_app::AA,
                                                      g_service_id,
                                                      g_instance_id,
                                                      g_major,
                                                      g_evtgrp_a);
    EXPECT_EQ(nullptr, ret);
}

///
/// @brief Tests that gets required eventgroup with unmatched eventgroup id define in aa json file
///
/// Expected:
/// - nullptr is returned by the config_manager
///
TEST_F(ConfigManagerTest, GetRequiredEventgroupEventgroupIDNotFoundInAAConfig)
{
    ara::com::someip::service_id_t g_service_id   = 0x0063;
    ara::com::someip::instance_id_t g_instance_id = 0x0013;
    ara::com::someip::major_version_t g_major     = 0x1;
    ara::com::someip::eventgroup_id_t g_evtgrp_a  = 0x000a;

    auto ret = config_manager.get_required_eventgroup(ara::com::someip::e_config_app::AA,
                                                      g_service_id,
                                                      g_instance_id,
                                                      g_major,
                                                      g_evtgrp_a);
    EXPECT_EQ(nullptr, ret);
}

///
/// @brief Tests that gets required eventgroup define in sd json file
///
/// Expected:
/// - eventgroup id is correctly matched with the expected eventgroup id
///
TEST_F(ConfigManagerTest, GetRequiredEventgroupServiceIDFoundInSDConfig)
{
    ara::com::someip::service_id_t g_service_id   = 0x0063;
    ara::com::someip::instance_id_t g_instance_id = 0x0013;
    ara::com::someip::major_version_t g_major     = 0x1;
    ara::com::someip::eventgroup_id_t g_evtgrp_a  = 0x0001;

    auto ret = config_manager.get_required_eventgroup(ara::com::someip::e_config_app::SD,
                                                      g_service_id,
                                                      g_instance_id,
                                                      g_major,
                                                      g_evtgrp_a);
    EXPECT_EQ(g_evtgrp_a, ret->eventgroup_id);
}

///
/// @brief Tests that gets required eventgroup with unmatched service id define in sd json file
///
/// Expected:
/// - nullptr is returned by the config_manager
///
TEST_F(ConfigManagerTest, GetRequiredEventgroupServiceIDNotFoundInSDConfig)
{
    ara::com::someip::service_id_t g_service_id   = 0x0073;
    ara::com::someip::instance_id_t g_instance_id = 0x0013;
    ara::com::someip::major_version_t g_major     = 0x1;
    ara::com::someip::eventgroup_id_t g_evtgrp_a  = 0x0001;

    auto ret = config_manager.get_required_eventgroup(ara::com::someip::e_config_app::SD,
                                                      g_service_id,
                                                      g_instance_id,
                                                      g_major,
                                                      g_evtgrp_a);
    EXPECT_EQ(nullptr, ret);
}

///
/// @brief Tests that gets required eventgroup with unmatched eventgroup id define in sd json file
///
/// Expected:
/// - nullptr is returned by the config_manager
///
TEST_F(ConfigManagerTest, GetRequiredEventgroupEventgroupIDNotFoundInSDConfig)
{
    ara::com::someip::service_id_t g_service_id   = 0x0063;
    ara::com::someip::instance_id_t g_instance_id = 0x0013;
    ara::com::someip::major_version_t g_major     = 0x1;
    ara::com::someip::eventgroup_id_t g_evtgrp_a  = 0x000a;

    auto ret = config_manager.get_required_eventgroup(ara::com::someip::e_config_app::SD,
                                                      g_service_id,
                                                      g_instance_id,
                                                      g_major,
                                                      g_evtgrp_a);
    EXPECT_EQ(nullptr, ret);
}

///
/// @brief Tests that checks whether Dispatch Queue Limit matched value in config file
///
/// Expected:
/// - dispatch queue limit is correctly matched with the expected dispatch queue limit
///
TEST_F(ConfigManagerTest, GetDispatchQueueLimit)
{
    config_manager.m_aa_config->m_thread_config.dispatch_queue_limit = 21;
    uint32_t expected_ret{21};

    EXPECT_EQ(expected_ret, config_manager.get_dispatch_queue_limit());
}

/// @addtogroup ConfigManager_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigManagerTest
///     :id: TS_UT_ConfigManager_GetMethodResponseTimeout
///     :status: accepted
///     :tags: test_interface
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of get_method_response_timeout.
///
///     **Expected Result:**
///
///     Value of method_response_timeout parameter is correctly retrieved.
///
/// @endverbatim
TEST_F(ConfigManagerTest, GetMethodResponseTimeout)
{
    constexpr uint32_t preset_value                       = static_cast<uint32_t>(1234);
    config_manager.m_aa_config->m_method_response_timeout = preset_value;

    EXPECT_EQ(preset_value, config_manager.get_method_reponse_timeout());
}

/// @addtogroup ConfigManager_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigManagerTest
///     :id: TS_UT_ConfigManager_GetSdSockPollingTimeout
///     :status: accepted
///     :tags: test_interface
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of get_sd_sock_polling_timeout.
///
///     **Expected Result:**
///
///     Value of m_sock_polling_timeout is correctly retrieved.
///
/// @endverbatim
TEST_F(ConfigManagerTest, GetSdSockPollingTimeout)
{
    ara::com::someip::e_config_app config_type{ara::com::someip::e_config_app::SD};
    constexpr uint32_t timeout = static_cast<uint32_t>(1234);
    constexpr uint32_t period  = static_cast<uint32_t>(30);
    ara::com::someip::socket_op_timeout_s  socket_polling{std::chrono::milliseconds{timeout}, 
                                                          std::chrono::milliseconds{period}};
    config_manager.m_sd_config->m_sock_polling_timeout = socket_polling;
    auto ret_socket_polling = config_manager.get_sd_sock_polling_timeout();

    EXPECT_EQ(socket_polling.timeout, ret_socket_polling.timeout);
    EXPECT_EQ(socket_polling.poll_period, ret_socket_polling.poll_period);
}

/// @addtogroup ConfigManager_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigManagerTest
///     :id: TS_UT_ConfigManager_GetSomeipSockPollingTimeout
///     :status: accepted
///     :tags: test_interface
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of get_someip_sock_polling_timeout().
///
///     **Expected Result:**
///
///     Value of m_sock_polling_timeout is correctly retrieved.
///
/// @endverbatim
TEST_F(ConfigManagerTest, GetSomeipSockPollingTimeout)
{
    ara::com::someip::e_config_app config_type{ara::com::someip::e_config_app::AA};
    constexpr uint32_t timeout = static_cast<uint32_t>(1234);
    constexpr uint32_t period  = static_cast<uint32_t>(30);
    ara::com::someip::socket_op_timeout_s  socket_polling{std::chrono::milliseconds{timeout}, 
                                                          std::chrono::milliseconds{period}};
    config_manager.m_aa_config->m_sock_polling_timeout = socket_polling;
    auto ret_socket_polling = config_manager.get_someip_sock_polling_timeout();

    EXPECT_EQ(socket_polling.timeout, ret_socket_polling.timeout);
    EXPECT_EQ(socket_polling.poll_period, ret_socket_polling.poll_period);
}

/// @addtogroup ConfigManager_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigManagerTest
///     :id: TS_UT_ConfigManager_GetMonitorLinkStatePeriod
///     :status: accepted
///     :tags: test_interface
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of get_monitor_link_state_period().
///
///     **Expected Result:**
///
///     Value of monitor link state period parameter is correctly retrieved.
///
/// @endverbatim
TEST_F(ConfigManagerTest, GetMonitorLinkStatePeriod)
{
    constexpr uint32_t preset_value = static_cast<uint32_t>(1234);
    config_manager.m_sd_config->m_monitor_link_state_period = preset_value;

    EXPECT_EQ(preset_value, config_manager.get_monitor_link_state_period());
}


/// @addtogroup ConfigManager_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigManagerTest
///     :id: TS_UT_ConfigManager_GetMulticastLoopSD
///     :status: accepted
///     :tags: test_interface
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of get_multicast_loop() on SD.
///
///     **Expected Result:**
///
///     Value of get_multicast_loop is correctly retrieved.
///
/// @endverbatim
TEST_F(ConfigManagerTest, GetMulticastLoopSD)
{
    ara::com::someip::e_config_app config_type{ara::com::someip::e_config_app::SD};
    config_manager.m_sd_config->m_multicast_loop = true;
    bool expected_ret{true};

    EXPECT_EQ(expected_ret, config_manager.get_multicast_loop(config_type));
}

/// @addtogroup ConfigManager_Test_Cases
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigManagerTest
///     :id: TS_UT_ConfigManager_GetMulticastLoopAA
///     :status: accepted
///     :tags: test_interface
///     :tests:
///
///     **Test Case:**
///
///     Tests the behavior of get_multicast_loop() on AA.
///
///     **Expected Result:**
///
///     Value of get_multicast_loop is correctly retrieved.
///
/// @endverbatim
TEST_F(ConfigManagerTest, GetMulticastLoopAA)
{
    ara::com::someip::e_config_app config_type{ara::com::someip::e_config_app::AA};
    config_manager.m_aa_config->m_multicast_loop = true;
    bool expected_ret{true};

    EXPECT_EQ(expected_ret, config_manager.get_multicast_loop(config_type));
}

///
/// @brief Tests that checks whether service map from sd config is successfully retrieved
///
/// Expected:
/// - 0x0063 is returned by 1st service id
/// - 0x0063 is returned by 2nd service id
/// - 0x0013 is returned by 1st instance id
/// - 0x0013 is returned by 2nd instance id
///
TEST_F(ConfigManagerTest, GetRequireServicesServiceInstanceIDFoundInSDConfig)
{
    ara::com::someip::service_id_t g_service_id   = 0x0063;
    ara::com::someip::instance_id_t g_instance_id = 0x0013;
    ara::com::someip::major_version_t g_major     = 0x1;

    ara::com::someip::e_config_app config_type{ara::com::someip::e_config_app::SD};
    auto service_instance = service_instance_t{g_service_id, g_instance_id, g_major};
    config_manager.m_sd_config->m_required_services.clear();
    config_manager.m_sd_config->m_required_services[service_instance]
        = std::make_shared<ara::com::someip::service_instance_config_s>();
    config_manager.m_sd_config->m_required_services[service_instance]->service_id  = g_service_id;
    config_manager.m_sd_config->m_required_services[service_instance]->instance_id = g_instance_id;

    auto ret = config_manager.get_required_services(config_type);
    EXPECT_EQ(g_service_id, ret.begin()->first.service_id);
    EXPECT_EQ(g_service_id, ret.begin()->second->service_id);

    EXPECT_EQ(g_instance_id, ret.begin()->first.instance_id);
    EXPECT_EQ(g_instance_id, ret.begin()->second->instance_id);
}

///
/// @brief Tests that checks whether service map from aa config is successfully retrieved
///
/// Expected:
/// - 0x0063 is returned by 1st service id
/// - 0x0063 is returned by 2nd service id
/// - 0x0013 is returned by 1st instance id
/// - 0x0013 is returned by 2nd instance id
///
TEST_F(ConfigManagerTest, GetRequireServicesServiceInstanceIDFoundInAAConfig)
{
    ara::com::someip::service_id_t g_service_id   = 0x0063;
    ara::com::someip::instance_id_t g_instance_id = 0x0013;
    ara::com::someip::major_version_t g_major     = 0x1;

    ara::com::someip::e_config_app config_type{ara::com::someip::e_config_app::AA};
    auto service_instance = service_instance_t{g_service_id, g_instance_id, g_major};
    config_manager.m_aa_config->m_required_services.clear();
    config_manager.m_aa_config->m_required_services[service_instance]
        = std::make_shared<ara::com::someip::service_instance_config_s>();
    config_manager.m_aa_config->m_required_services[service_instance]->service_id  = g_service_id;
    config_manager.m_aa_config->m_required_services[service_instance]->instance_id = g_instance_id;

    auto ret = config_manager.get_required_services(config_type);
    EXPECT_EQ(g_service_id, ret.begin()->first.service_id);
    EXPECT_EQ(g_service_id, ret.begin()->second->service_id);

    EXPECT_EQ(g_instance_id, ret.begin()->first.instance_id);
    EXPECT_EQ(g_instance_id, ret.begin()->second->instance_id);
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
