//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TEST_APPS_RBDIAG_UDSSERVICES_TEST_APP_SRC_RESPONSEONEVENTTESTHELPER_H_INCLUDED
#define TEST_APPS_RBDIAG_UDSSERVICES_TEST_APP_SRC_RESPONSEONEVENTTESTHELPER_H_INCLUDED

#include <iostream>
#include <cstdint>
#include <map>
#include <vector>
#include <memory>
#include <atomic>
#include <mutex>
#include <thread>

//! Helper class used to update DIDs for ResponseOnEvent service
class ResponseOnEventTestHelper
{
public:
   //! the DID to be updated and its data
   struct DIDEntry
   {
      uint16_t             m_DID { 0U };
      std::vector<uint8_t> m_Data {};
   };

   //! ROE ticker configuration
   struct ROETickerConfig
   {
      bool     m_tickOneDIDPerCycle { false };
      uint16_t m_delay_s { 0U };
      uint32_t m_interval_ms { 0U };
      uint32_t m_tickCount { 0U };
   };

   //! constructor
   ResponseOnEventTestHelper() = default;

   //! destructor
   ~ResponseOnEventTestHelper()
   {
      clear();
   }

   //! [thread safe] set the ROE ticker to enabled
   void setIsEnabled( bool bIsEnabled )
   {
      m_isEnabled.store( bIsEnabled, std::memory_order_release );
   }

   //! [thread safe] is the ROE ticker enabled
   bool isEnabled() const
   {
      return m_isEnabled.load( std::memory_order_acquire );
   }

   //! returns true if there are any DIDs to tick
   bool hasAnyDIDsToTick() const
   {
      return false == m_tickerDIDs.empty();
   }

   //! [thread safe] get the data for a DID
   std::vector<uint8_t> getDIDData( uint16_t f_did );

   //! [thread safe] update/add the data for a DID
   void setDIDData( uint16_t f_did, std::vector<uint8_t>&& f_data );

   //! [thread safe] set the ROE ticker configuration
   void setROETickerConfig( ROETickerConfig f_tickerConfig );

   //! [thread safe] stop ROE ticker thread and clear all DIDs
   void clear();

   //! [thread safe] stop ROE ticker thread
   void stop();

   //! add a DID to be ticked
   void addDIDToBeTicked( uint16_t f_did );

   //! start the DID ticker thread
   void startDIDTicker();

private:
   //! executed by the DID ticker thread to update the configured DIDs
   void updateROEDIDs();

   std::atomic<bool>            m_isEnabled { false };
   std::map<uint16_t, DIDEntry> m_DIDsRepository {};
   std::mutex                   m_DIDsRepositoryMutex {};
   std::thread                  m_tickerThread {};
   std::atomic<bool>            m_tickerThreadRunning { false };
   ROETickerConfig              m_tickerConfig {};
   std::mutex                   m_tickerConfigMutex {};
   std::vector<uint16_t>        m_tickerDIDs {};
};

#endif /* TEST_APPS_RBDIAG_UDSSERVICES_TEST_APP_SRC_RESPONSEONEVENTTESTHELPER_H_INCLUDED */
