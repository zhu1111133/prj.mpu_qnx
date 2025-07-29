//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <mutex>
#include <string>
#include <random>

#include "ara/log/logger.h"

#include "ara/core/future.h"
#include "aubist/com_app/radarswcinterface_proxy.h"

namespace fusion {

/*!
 *  \brief Class implementing fusion activity.
 *
 *  Fusion activity implementing function of data fusion.
 */
class FusionActivity
{
public:
   FusionActivity( ara::core::String logPrefix );

   /*!
    *  \brief Initializes fusion activity.
    *
    *  Initializes fusion activity. This is called during initialization of the runtime.
    */
   void init();

   /*!
    *  \brief deInitializes fusion activity.
    *
    *  deInitializes fusion activity. This is called during deinitialization of the runtime.
    */
   void deinit();

   /*!
    *  \brief Runs fusion activity.
    *
    *  Executable unit triggered to perform fusion activity.
    */
   void act();

   /*!
    *  \brief Callback to change to radar service offer changes.
    *
    *  Callback executed whenever a change for radar service offers happen.
    *
    */
   void serviceAvailabilityCallback(
      ara::com::ServiceHandleContainer<aubist::com_app::proxy::RadarSwcInterfaceProxy::HandleType> handles,
      ara::com::FindServiceHandle )
   {
      for(auto it : handles)
      {
         m_pLogger->LogInfo() << m_logPrefix.c_str()
                              << std::string( "Instance " )
                              << it.GetInstanceId().ToString()
                              << std::string( " is available" );
      }
      {
         std::lock_guard<std::mutex> lock( m_proxy_mutex );

         if( handles.empty() )
         {
            if( m_proxy != nullptr )
            {
               m_stopped_offer = true;
            }
         }
         else
         {
            if( nullptr == m_proxy )
            {
               for(auto it : handles)
               {
                  //Search for Service instance Id is 19. If found, create proxy Object accordingly.
                  if( 19 == static_cast<std::uint32_t>( it.GetInstanceId() ) )
                  {
                     m_proxy = std::make_shared<aubist::com_app::proxy::RadarSwcInterfaceProxy>( it );
                     m_pLogger->LogInfo() << m_logPrefix.c_str()
                                          << std::string( "Created proxy from handle with instance: " )
                                          << it.GetInstanceId().ToString();
                  }
               }
            }
         }
      }
   }

protected:
   std::shared_ptr<aubist::com_app::proxy::RadarSwcInterfaceProxy> m_proxy;
   std::mutex                                                      m_proxy_mutex;
   bool                                                            m_stopped_offer { false };
   std::uint32_t                                                   m_sync_count = 0;
   std::uint32_t                                                   m_async_count;
   std::uint32_t                                                   m_act_count;
   std::default_random_engine                                      m_rand_eng;
   std::uniform_int_distribution<std::int16_t>                     m_ud_min_500_500;
   std::uniform_int_distribution<std::uint16_t>                    m_ud_5_30;
   // Prefix of log
   ara::core::String m_logPrefix;
   // Pointer to Logger
   ara::log::Logger*           m_pLogger = &( ara::log::CreateLogger( "ACTIVITY", "fusions RadarActivity class", ara::log::LogLevel::kVerbose ) );
   ara::com::FindServiceHandle m_handle;
};

}  // namespace fusion
