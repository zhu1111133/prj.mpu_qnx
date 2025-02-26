#include "sd_map_handler.h"

namespace ara
{
namespace com
{
namespace someip
{
sd_map_handler::sd_map_handler()
{
}

sd_map_handler::~sd_map_handler()
{
}

sd_map_handler& sd_map_handler::get()
{
    static sd_map_handler the_sd_map_handler;
    return the_sd_map_handler;
}

void sd_map_handler::add_rx_offer_service(service_id_t service_id,
                                          instance_id_t instance_id,
                                          major_version_t major_ver,
                                          minor_version_t,
                                          std::shared_ptr<rx_offer_service> insert_offer)
{
    if (insert_offer != nullptr)
    {
        offer_service_keys_s offer_keys = {service_id, instance_id, major_ver};
        std::lock_guard<std::mutex> rx_offer_lock(m_rx_offer_mutex);
        m_rx_offer_map.emplace(offer_keys, insert_offer);
    }
}

std::shared_ptr<rx_offer_service> sd_map_handler::get_rx_offer_service(service_id_t service_id,
                                                                       instance_id_t instance_id,
                                                                       major_version_t major_ver)
{
    std::shared_ptr<rx_offer_service> get_rx_offer = nullptr;
    {
        std::lock_guard<std::mutex> rx_offer_lock(m_rx_offer_mutex);
        auto it_rx_offer = m_rx_offer_map.find(offer_service_keys_s{service_id, instance_id, major_ver});
        if (it_rx_offer != m_rx_offer_map.end())
        {
            get_rx_offer = it_rx_offer->second;
        }
    }
    return get_rx_offer;
}

} // namespace someip
} // namespace com
} // namespace ara
