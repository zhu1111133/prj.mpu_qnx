//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/**
 * \file
 */

#ifndef SOMEIP_SD_RUNTIME_H
#define SOMEIP_SD_RUNTIME_H

#include "ara/core/map.h"
#include "ara/core/string.h"
#include "primitive_types.h"
#include "sd_handler_types.h"

#include <memory>

namespace ara
{
namespace com
{
namespace someip
{

class local_gateway;

class sd_runtime
{
public:
    sd_runtime(const ara::core::String& apl_name);
    virtual ~sd_runtime();
    // rule of five
    sd_runtime()                             = delete;
    sd_runtime(const sd_runtime&)            = delete;
    sd_runtime(sd_runtime&&)                 = delete;
    sd_runtime& operator=(const sd_runtime&) = delete;
    sd_runtime& operator=(sd_runtime&&)      = delete;

    bool init() const;
    void start() const;
    void stop() const;

    void register_availability_handler(const sd_availability_handler_t& handler) const;
    void register_subscription_handler(const sd_subscription_handler_t& handler) const;
    void register_subscriber_handler(const sd_subscriber_handler_t& handler) const;
    void register_tcp_state_handler(const sd_tcp_state_handler_t& handler) const;
    void offer_service(service_id_t service_id,
                       instance_id_t instance_id,
                       major_version_t major_version,
                       minor_version_t minor_version) const;
    void stop_offer_service(service_id_t service_id,
                            instance_id_t instance_id,
                            major_version_t major_version,
                            minor_version_t minor_version) const;
    void find_service(service_id_t service_id,
                      instance_id_t instance_id,
                      major_version_t major_version,
                      minor_version_t minor_version) const;
    void stop_find_service(service_id_t service_id,
                           instance_id_t instance_id,
                           major_version_t major_version,
                           minor_version_t minor_version) const;
    void subscribe(service_id_t service_id,
                   instance_id_t instance_id,
                   major_version_t major_version,
                   eventgroup_id_t eventgroup_id,
                   const ara::core::Map<protocol_type, endpoint_t>& endpoints) const;
    void unsubscribe(service_id_t service_id,
                     instance_id_t instance_id,
                     major_version_t major_version,
                     eventgroup_id_t eventgroup_id,
                     const ara::core::Map<protocol_type, endpoint_t>& endpoints) const;

private:
    class sd_runtime_impl;
    std::unique_ptr<sd_runtime_impl> m_sd_runtime;
};

class sd_runtime::sd_runtime_impl
{
public:
    sd_runtime_impl(const ara::core::String& apl_name);
    virtual ~sd_runtime_impl();
    // rule of five
    sd_runtime_impl()                                  = delete;
    sd_runtime_impl(const sd_runtime_impl&)            = delete;
    sd_runtime_impl(sd_runtime_impl&&)                 = delete;
    sd_runtime_impl& operator=(const sd_runtime_impl&) = delete;
    sd_runtime_impl& operator=(sd_runtime_impl&&)      = delete;

    bool init() const;
    void start() const;
    void stop() const;

    void register_availability_handler(const sd_availability_handler_t& handler) const;
    void register_subscription_handler(const sd_subscription_handler_t& handler) const;
    void register_subscriber_handler(const sd_subscriber_handler_t& handler) const;
    void register_tcp_state_handler(const sd_tcp_state_handler_t& handler) const;
    void offer_service(service_id_t service_id,
                       instance_id_t instance_id,
                       major_version_t major_version,
                       minor_version_t minor_version) const;
    void stop_offer_service(service_id_t service_id,
                            instance_id_t instance_id,
                            major_version_t major_version,
                            minor_version_t minor_version) const;
    void find_service(service_id_t service_id,
                      instance_id_t instance_id,
                      major_version_t major_version,
                      minor_version_t minor_version) const;
    void stop_find_service(service_id_t service_id,
                           instance_id_t instance_id,
                           major_version_t major_version,
                           minor_version_t minor_version) const;
    void subscribe(service_id_t service_id,
                   instance_id_t instance_id,
                   major_version_t major_version,
                   eventgroup_id_t eventgroup_id,
                   const ara::core::Map<protocol_type, endpoint_t>& endpoints) const;
    void unsubscribe(service_id_t service_id,
                     instance_id_t instance_id,
                     major_version_t major_version,
                     eventgroup_id_t eventgroup_id,
                     const ara::core::Map<protocol_type, endpoint_t>& endpoints) const;

private:
    std::shared_ptr<local_gateway> m_local_gw;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_SD_RUNTIME_H
