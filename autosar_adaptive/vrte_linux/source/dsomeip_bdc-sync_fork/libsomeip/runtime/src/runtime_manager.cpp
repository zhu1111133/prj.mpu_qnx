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

#include "runtime_manager.h"

#include "config_manager.h"
#include "log_manager.h"
#include "message_impl.h"
#include "runtime_application.h"
#include "thread_pool.h"
#include "timer_thread_pool.h"

namespace ara
{
namespace com
{
namespace someip
{
log_manager m_log_mgr;
thread_pool m_thr_pool;
timer_thread_pool m_tmr_thr_pool;

/**
 * \brief Creates SOME/IP application
 * \param[in] apl_name Application name
 * \return runtime_application instance
 */
std::shared_ptr<application> runtime_manager::create_application(const ara::core::String& apl_name)
{
#ifdef _POSIX_THREADS
    pthread_t runtime_manager_thread = pthread_self();
    (void)pthread_setname_np(runtime_manager_thread, "runtime_mgr_th");
#endif

    m_log_mgr.init();

    LOG_TRACE("START")
    LOG_DEBUG("creating application { app:" << apl_name << "}")

    std::shared_ptr<application> apl_impl = nullptr;

    if (!m_cfg_loaded)
    {
#ifdef VERSION_2
        const char* ptr_cfg_path = getenv("DSOMEIP_CONFIGURATION");
        // Checks if DSOMEIP_CONFIGURATION is exported to the environment
        // getenv() returns null if it founds nothing
        if (nullptr == ptr_cfg_path)
        {
            LOG_FATAL(
                "could not create application : environment variable ' DSOMEIP_CONFIGURATION ' is not defined { app:"
                << apl_name << "}")
            return nullptr;
        }
        ara::core::String cfg_path(ptr_cfg_path);
#else
        // Load configuration file/
        const char* ptr_work_dir_name = getenv("WORKING_DIRECTORY");
        if (nullptr == ptr_work_dir_name)
        {
            LOG_FATAL("could not create application : environment variable ' WORKING_DIRECTORY ' is not defined { app:"
                      << apl_name << "}")
            return nullptr;
        }
        ara::core::String work_dir_name(ptr_work_dir_name);
        ara::core::String cfg_path = work_dir_name + "/etc/com_someip.json";
#endif
        LOG_DEBUG("loading configuration file { path:" << cfg_path << "}")

        if (config_manager::get_instance().load_json_configuration(e_config_app::AA, cfg_path))
        {
            m_cfg_loaded = true;
            std::unique_lock<std::mutex> lock(m_apl_map_mutex);
            // Add applications in JSON to the list of valid applications
            for (const auto& apl : config_manager::get_instance().get_applications(e_config_app::AA))
            {
                m_apl_map[apl.first] = nullptr;
            }

            // Initialize thread_pool and timer_thread_pool
            m_thr_pool.set_max_size(static_cast<size_t>(
                                        config_manager::get_instance().get_maximum_threads(e_config_app::AA)),
                                    static_cast<size_t>(config_manager::get_instance().get_maximum_dispatch_threads()));
            m_tmr_thr_pool.set_max_size(
                static_cast<size_t>(config_manager::get_instance().get_maximum_timers(e_config_app::AA)));

            auto apl_itr = m_apl_map.find(apl_name);
            if (apl_itr != m_apl_map.end())
            {
                lock.unlock();
                if (nullptr == apl_itr->second)
                {
                    // Create application the following conditions are satisfied:
                    // (a) application exists in config file
                    // (b) application has not yet been created
                    apl_impl = std::make_shared<runtime_application>(apl_name);
                }
            }
            else
            {
                lock.unlock();
                LOG_FATAL("could not create application : application does not exist in the configuration file { app:"
                          << apl_name << "}")
            }

            if (apl_impl != nullptr)
            {
                // Update application list
                std::lock_guard<std::mutex> apl_map_lock(m_apl_map_mutex);
                m_apl_map[apl_name] = apl_impl;
            }
        }
    }

    LOG_TRACE("END")
    return apl_impl;
}

/**
 * \brief Deletes SOMEI/IP application
 * \param[in] apl_name Application name
 */
void runtime_manager::delete_application(const ara::core::String& apl_name){
    LOG_TRACE("START")
        LOG_DEBUG("deleting application { app:" << apl_name << "}"){std::lock_guard<std::mutex> lock(m_apl_map_mutex);
auto apl_index = m_apl_map.find(apl_name);
if (apl_index != m_apl_map.end())
{
    static_cast<void>(m_apl_map.erase(apl_name));
}
} // namespace someip
LOG_TRACE("END")
} // namespace com

/**
 * \brief Creates SOME/IP message
 * \return SOME/IP message
 */
std::shared_ptr<message> runtime_manager::create_message()
{
    LOG_TRACE("START")
    LOG_DEBUG("creating empty message")
    std::shared_ptr<message> msg = std::make_shared<message_impl>();
    LOG_TRACE("END")
    return msg;
}

} // namespace ara
} // namespace com
} // namespace ara
