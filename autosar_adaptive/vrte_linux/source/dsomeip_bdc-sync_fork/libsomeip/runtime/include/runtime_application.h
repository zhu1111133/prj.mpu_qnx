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

#ifndef SOMEIP_LIB_APL_IMPL_H
#define SOMEIP_LIB_APL_IMPL_H

#include "application.h"
#include "application_gateway.h"
#include "ara/core/vector.h"
#include "someip_types.h"
#include "thread_pool.h"
#include "timer_thread_pool.h"

#include <condition_variable>
#include <deque>
#include <mutex>
#include <unistd.h>

#ifdef _POSIX_THREADS
#    include <array>
#    include <pthread.h>
#endif

namespace ara
{
namespace com
{
namespace someip
{
class runtime_application : public application
{
public:
    runtime_application(const ara::core::String& apl_name);
    ~runtime_application() override;
    // rule of five
    runtime_application()                                      = delete;
    runtime_application(const runtime_application&)            = delete;
    runtime_application(runtime_application&&)                 = delete;
    runtime_application& operator=(const runtime_application&) = delete;
    runtime_application& operator=(runtime_application&&)      = delete;

    bool init() override;
    void start() override;
    void stop() override;
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void send_message(std::shared_ptr<message> message) override;

    void offer_service(service_id_t service_id,
                       instance_id_t instance_id,
                       major_version_t major_version,
                       minor_version_t minor_version) override;
    void stop_offer_service(service_id_t service_id,
                            instance_id_t instance_id,
                            major_version_t major_version,
                            minor_version_t minor_version) override;
    bool is_available(service_id_t service_id,
                      instance_id_t instance_id,
                      major_version_t major_version,
                      minor_version_t minor_version) override;
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void get_available_instances(std::shared_ptr<available_instance_map_t> instances) override;

    void register_availability_handler(service_id_t service_id,
                                       instance_id_t instance_id,
                                       const availability_handler_t& handler,
                                       major_version_t major,
                                       minor_version_t minor,
                                       bool any_flag) override;
    void unregister_availability_handler(service_id_t service_id,
                                         instance_id_t instance_id,
                                         major_version_t major,
                                         minor_version_t minor,
                                         bool any_flag) override;

    void subscribe(service_id_t service_id,
                   instance_id_t instance_id,
                   major_version_t major,
                   event_id_t event_id) override;
    void unsubscribe(service_id_t service_id,
                     instance_id_t instance_id,
                     event_id_t event_id,
                     major_version_t major) override;

    void register_subscriptionstate_handler(service_id_t service_id,
                                            instance_id_t instance_id,
                                            major_version_t major,
                                            event_id_t event_id,
                                            const sub_state_handler_t& handler) override;
    void unregister_subscriptionstate_handler(service_id_t service_id,
                                              instance_id_t instance_id,
                                              major_version_t major,
                                              event_id_t event_id) override;

    void register_message_handler(service_id_t service_id,
                                  instance_id_t instance_id,
                                  major_version_t major,
                                  method_id_t method_id,
                                  const message_handler_t& message_handler) override;
    void unregister_message_handler(service_id_t service_id,
                                    instance_id_t instance_id,
                                    major_version_t major,
                                    method_id_t method_id) override;

private:
    bool m_initialized;
    ara::core::String m_apl_name;
    std::shared_ptr<application_gateway> m_app_gw;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif // SOMEIP_LIB_APL_IMPL_H
