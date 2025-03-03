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
/**
 * \brief Runtime application class, used for runtime operations such as offer service, subscribe, unsubscribe and the like
 */
class runtime_application : public application
{
public:
    /**
     * \brief Constructor
     * \param[in] apl_name Application name
     */
    runtime_application(const ara::core::String& apl_name);
    /**
     * \brief Destructor
     */
    ~runtime_application() override;
    // rule of five
    /**
     * \brief This function is deleted
     */
    runtime_application() = delete;
    /**
     * \brief This function is deleted
     */
    runtime_application(const runtime_application&) = delete;
    /**
     * \brief This function is deleted
     */
    runtime_application(runtime_application&&) = delete;
    /**
     * \brief This function is deleted
     */
    runtime_application& operator=(const runtime_application&) = delete;
    /**
     * \brief This function is deleted
     */
    runtime_application& operator=(runtime_application&&) = delete;

    /**
     * \brief Initializes application_gateway class
     * \return True if success, otherwise False
     */
    bool init() override;
    /**
     * \brief Starts the application_gateway class and sets the state handler to registered
     */
    void start() override;
    /**
     * \brief Stops the application_gateway class
     */
    void stop() override;
    /**
     * \brief Function used for sending SOME/IP message
     * \param[in] message Message to be sent
     */
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void send_message(std::shared_ptr<message> message) override;

    /**
     * \brief Function used for sending offer service message
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_version Major version of the service or service instance
     * \param[in] minor_version Minor version of the service or service instance
     */
    void offer_service(service_id_t service_id,
                       instance_id_t instance_id,
                       major_version_t major_version,
                       minor_version_t minor_version) override;
    /**
     * \brief Function used for sending stop offer service message
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_version Major version of the service or service instance
     * \param[in] minor_version Minor version of the service or service instance
     */
    void stop_offer_service(service_id_t service_id,
                            instance_id_t instance_id,
                            major_version_t major_version,
                            minor_version_t minor_version) override;
    /**
     * \brief Function used to check if service instance is available
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major_version Major version of the service or service instance
     * \param[in] minor_version Minor version of the service or service instance
     */
    bool is_available(service_id_t service_id,
                      instance_id_t instance_id,
                      major_version_t major_version,
                      minor_version_t minor_version) override;
    /**
     * \brief Function used to get all available service instances
     * \param[out] instances list of service instances
     */
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    void get_available_instances(std::shared_ptr<available_instance_map_t> instances) override;

    /**
     * \brief Function used for registering availability handler
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] handler function to be called when service is available
     * \param[in] major Major version of the service or service instance
     * \param[in] minor Minor version of the service or service instance
     * \param[in] any_flag Flag indicated whether minor version of FindService is minor version or ANY
     */
    void register_availability_handler(service_id_t service_id,
                                       instance_id_t instance_id,
                                       const availability_handler_t& handler,
                                       major_version_t major,
                                       minor_version_t minor,
                                       bool any_flag) override;
    /**
     * \brief Function used for unregistering availability handler
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] minor Minor version of the service or service instance
     * \param[in] any_flag Flag indicated whether minor version of FindService is minor version or ANY
     */
    void unregister_availability_handler(service_id_t service_id,
                                         instance_id_t instance_id,
                                         major_version_t major,
                                         minor_version_t minor,
                                         bool any_flag) override;

    /**
     * \brief Function used for sending subscribe message
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] event_id Event ID  of the service or service instance
     */
    void subscribe(service_id_t service_id,
                   instance_id_t instance_id,
                   major_version_t major,
                   event_id_t event_id) override;
    /**
     * \brief Function used for sending unsubscribe message
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] event_id Event ID  of the service or service instance
     * \param[in] major Major version of the service or service instance
     */
    void unsubscribe(service_id_t service_id,
                     instance_id_t instance_id,
                     event_id_t event_id,
                     major_version_t major) override;

    /**
     * \brief Function used for registering subscription handler
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] event_id Event ID  of the service or service instance
     * \param[in] handler function to be called when subscriptionstate is available
     */
    void register_subscriptionstate_handler(service_id_t service_id,
                                            instance_id_t instance_id,
                                            major_version_t major,
                                            event_id_t event_id,
                                            const sub_state_handler_t& handler) override;
    /**
     * \brief Function used for unregistering subscription handler
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] event_id Event ID  of the service or service instance
     */
    void unregister_subscriptionstate_handler(service_id_t service_id,
                                              instance_id_t instance_id,
                                              major_version_t major,
                                              event_id_t event_id) override;

    /**
     * \brief Function used for registering message handler
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] method_id Method ID of the service or service instance
     * \param[in] message_handler function to be called when message with the same method ID is received
     */
    void register_message_handler(service_id_t service_id,
                                  instance_id_t instance_id,
                                  major_version_t major,
                                  method_id_t method_id,
                                  const message_handler_t& message_handler) override;
    /**
     * \brief Function used for unregistering message handler
     * \param[in] service_id Service ID of the service or service instance
     * \param[in] instance_id Instance ID of the service or service instance
     * \param[in] major Major version of the service or service instance
     * \param[in] method_id Method ID of the service or service instance
     */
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
