#include "../include/config_manager.h"

namespace ara
{
namespace com
{
namespace someip
{
config_manager::config_manager()
{
}

config_manager::~config_manager()
{
}

config_manager& config_manager::get_instance()
{
    static config_manager the_manager;
    return the_manager;
}

std::shared_ptr<service_instance_config_s> config_manager::get_service(e_config_app p_config_type,
                                                                       service_id_t service_id,
                                                                       instance_id_t instance_id,
                                                                       major_version_t major,
                                                                       bool is_req_svc)
{
    std::shared_ptr<service_instance_config_s> service_instance = nullptr;

    // services_config and required_services_config config
    auto services_config           = std::make_shared<service_instance_config_s>();
    auto required_services_config  = std::make_shared<service_instance_config_s>();
    auto method_config             = std::make_shared<method_config_s>();
    auto event_config_someip       = std::make_shared<event_config_s>();
    auto event_config_signal_based = std::make_shared<event_config_s>();
    auto eventgroup_1_config       = std::make_shared<eventgroup_config_s>();
    auto eventgroup_2_config       = std::make_shared<eventgroup_config_s>();

    // constant data
    service_id_t service_id_{0x0063};
    instance_id_t instance_id_{0x0013};
    method_id_t method_id{0x0c12};
    event_id_t event_id_someip{0x8001};
    event_id_t event_id_signal_based{0x8002};
    major_version_t major_ver{0x01};
    eventgroup_id_t event_g_1{0x01};
    eventgroup_id_t event_g_2{0x02};

    // method config
    method_config->method_id   = method_id;
    method_config->is_reliable = false;

    // event config for someip
    event_config_someip->event_id    = event_id_someip;
    event_config_someip->is_reliable = false;
    event_config_someip->serializer  = e_serializer::E_SOMEIP;

    // event config for signal based
    event_config_signal_based->event_id    = event_id_signal_based;
    event_config_signal_based->is_reliable = false;
    event_config_signal_based->serializer  = e_serializer::E_SIGNALBASED;

    // eventgroup_1 configuration
    eventgroup_1_config->eventgroup_id       = event_g_1;
    eventgroup_1_config->multicast_threshold = 0;
    eventgroup_1_config->multicast_endpoint  = {"224.244.224.245", 0x7722};
    eventgroup_1_config->events              = {event_id_someip};

    // eventgroup_2 configuration
    eventgroup_2_config->eventgroup_id       = event_g_2;
    eventgroup_2_config->multicast_threshold = 0;
    eventgroup_2_config->multicast_endpoint  = {"224.244.224.245", 0x7722};
    eventgroup_2_config->events              = {event_id_signal_based};

    // services_config config
    services_config->service_id          = service_id_;
    services_config->instance_id         = instance_id_;
    services_config->methods[method_id]  = method_config;
    services_config->major_version.value = major_ver;

    if (instance_id == 0x0033)
    {
        ara::core::Vector<source_endpoint_s> dst_addr;
        source_endpoint_s src{};
        src.ip_addr = "192.168.1.20";
        src.tcp_port = 0x8156;
        src.udp_port = 0x8157;
        dst_addr.emplace_back(src);

        required_services_config->static_sd_enabled = true;
        required_services_config->static_sd_config.dst_addresses = dst_addr;
    }

    // required_services_config config
    required_services_config->service_id                    = service_id_;
    required_services_config->instance_id                   = instance_id_;
    required_services_config->methods[method_id]            = method_config;
    required_services_config->major_version.value           = major_ver;
    required_services_config->eventgroups[event_g_1]        = eventgroup_1_config;
    required_services_config->eventgroups[event_g_2]        = eventgroup_2_config;
    required_services_config->events[event_id_someip]       = event_config_someip;
    required_services_config->events[event_id_signal_based] = event_config_signal_based;
    required_services_config->major_version.value           = major_ver;

    if (service_id == service_id_)
    {
        if (!is_req_svc)
        {
            service_instance = services_config;
        }
        else
        {
            service_instance = required_services_config;
        }
    }

    return service_instance;
}

} // namespace someip
} // namespace com
} // namespace ara
