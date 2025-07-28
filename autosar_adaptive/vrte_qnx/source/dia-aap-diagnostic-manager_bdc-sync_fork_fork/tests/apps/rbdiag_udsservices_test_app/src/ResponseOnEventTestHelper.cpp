//! @copyright 2024 ETAS GmbH. All rights reserved.

#include "ResponseOnEventTestHelper.h"

std::vector<uint8_t> ResponseOnEventTestHelper::getDIDData( uint16_t f_did )
{
   const std::lock_guard<std::mutex> guard( m_DIDsRepositoryMutex );

   std::cout << "[ROE-TestHelper] >> getDIDData()" << std::endl;

   const auto result { m_DIDsRepository.find( f_did ) };

   if( result != m_DIDsRepository.end() )
   {
      std::cout << "[ROE-TestHelper] << getDIDData()" << std::endl;

      return result->second.m_Data;
   }

   std::cout << "[ROE-TestHelper] << getDIDData() not found" << std::endl;

   return {};
}

//----------------------------------------------------------------------------------------------

void ResponseOnEventTestHelper::setDIDData( uint16_t f_did, std::vector<uint8_t>&& f_data )
{
   const std::lock_guard<std::mutex> guard( m_DIDsRepositoryMutex );

   std::cout << "[ROE-TestHelper] >> setDIDData()" << std::endl;

   auto result { m_DIDsRepository.find( f_did ) };

   if( result == m_DIDsRepository.end() )
   {
      m_DIDsRepository.insert( { f_did, { f_did, std::forward<std::vector<uint8_t>>( f_data ) } } );
   }
   else
   {
      result->second.m_Data = std::forward<std::vector<uint8_t>>( f_data );
   }

   std::cout << "[ROE-TestHelper] << setDIDData()" << std::endl;
}

//----------------------------------------------------------------------------------------------

void ResponseOnEventTestHelper::setROETickerConfig( ROETickerConfig f_tickerConfig )
{
   const std::lock_guard<std::mutex> guard( m_tickerConfigMutex );

   std::cout << "[ROE-TestHelper] >> setROETickerConfig()" << std::endl;

   m_tickerConfig = f_tickerConfig;
}

//----------------------------------------------------------------------------------------------

void ResponseOnEventTestHelper::stop()
{
   std::cout << "[ROE-TestHelper] >> stop()" << std::endl;

   if( m_tickerThreadRunning )
   {
      m_tickerThreadRunning = false;
      m_tickerThread.join();
   }
   else if( m_tickerThread.joinable() )
   {
      m_tickerThread.join();
   }

   std::cout << "[ROE-TestHelper] << stop()" << std::endl;
}

//----------------------------------------------------------------------------------------------

void ResponseOnEventTestHelper::clear()
{
   std::cout << "[ROE-TestHelper] >> clear()" << std::endl;

   // first stop the ticker thread
   stop();

   {
      const std::lock_guard<std::mutex> lock( m_DIDsRepositoryMutex );
      m_DIDsRepository.clear();
   }

   m_tickerDIDs.clear();

   std::cout << "[ROE-TestHelper] << clear()" << std::endl;
}

//----------------------------------------------------------------------------------------------

void ResponseOnEventTestHelper::addDIDToBeTicked( uint16_t f_did )
{
   std::cout << "[ROE-TestHelper] >> addDIDToBeTicked()" << std::endl;

   if( false == m_tickerThreadRunning )
   {
      m_tickerDIDs.push_back( f_did );
   }
   else
   {
      std::cout << "[ROE-TestHelper] Cannot add did to be ticked while the ticker is running!" << std::endl;
   }

   std::cout << "[ROE-TestHelper] << addDIDToBeTicked()" << std::endl;
}

//----------------------------------------------------------------------------------------------

void ResponseOnEventTestHelper::startDIDTicker()
{
   std::cout << "[ROE-TestHelper] >> startDIDTicker()" << std::endl;

   if( false == m_tickerThreadRunning.exchange( true ) )
   {
      if( m_tickerThread.joinable() )
      {
         m_tickerThread.join();
      }

      m_tickerThread = std::thread( &ResponseOnEventTestHelper::updateROEDIDs, this );
   }
   else
   {
      std::cout << "[ROE-TestHelper] DID ticker already running!" << std::endl;
   }

   std::cout << "[ROE-TestHelper] << startDIDTicker()" << std::endl;
}

//----------------------------------------------------------------------------------------------

void ResponseOnEventTestHelper::updateROEDIDs()
{
   bool     tickOneDIDPerCycle { false };
   uint16_t delay { 0U };
   uint32_t interval { 0U };
   uint32_t tickCount { 0U };

   {
      std::lock_guard<std::mutex> lock( m_tickerConfigMutex );

      tickOneDIDPerCycle = m_tickerConfig.m_tickOneDIDPerCycle;
      delay              = m_tickerConfig.m_delay_s;
      interval           = m_tickerConfig.m_interval_ms;
      tickCount          = m_tickerConfig.m_tickCount;
   }

   if( 0U == interval )
   {
      std::cout << "[ROE-DIDTicker] Interval is 0! Stopping!" << std::endl;

      ( void ) m_tickerThreadRunning.exchange( false );

      return;
   }

   m_tickerThreadRunning = true;
   std::cout << "[ROE-DIDTicker] Started!" << std::endl;

   if( 0U < delay )
   {
      std::cout << "[ROE-DIDTicker] Delaying for " << delay << " second(s)" << std::endl;
      std::this_thread::sleep_for( std::chrono::seconds( delay ) );
   }

   size_t index { 0U };
   size_t cycle { 0U };

   while( m_tickerThreadRunning == true )
   {
      if( tickOneDIDPerCycle )
      {
         // tick one did per cycle

         auto tickDID { m_tickerDIDs[( index++ ) % m_tickerDIDs.size()] };
         auto didData { getDIDData( tickDID ) };

         if( false == didData.empty() )
         {
            std::cout << "[ROE-DIDTicker][Cycle:" << cycle << "] DID " << tickDID << " modified!" << std::endl;

            // Increment a random byte
            const size_t indexOfByteToModify { static_cast<size_t>( rand() ) % didData.size() };
            didData[indexOfByteToModify] = ++didData[indexOfByteToModify];

            setDIDData( tickDID, std::move( didData ) );
         }
      }
      else
      {
         // tick all dids per cycle

         for( auto tickDID : m_tickerDIDs )
         {
            auto didData { getDIDData( tickDID ) };

            if( false == didData.empty() )
            {
               std::cout << "[ROE-DIDTicker][Cycle:" << cycle << "] DID " << tickDID << " modified!" << std::endl;

               // Increment a random byte
               const size_t indexOfByteToModify { static_cast<size_t>( rand() ) % didData.size() };
               didData[indexOfByteToModify] = ++didData[indexOfByteToModify];

               setDIDData( tickDID, std::move( didData ) );
            }
         }
      }

      ++cycle;

      if( ( 0U < tickCount ) && ( cycle == tickCount ) )
      {
         break;
      }

      std::this_thread::sleep_for( std::chrono::milliseconds( interval ) );
   }

   ( void ) m_tickerThreadRunning.exchange( false );

   std::cout << "[ROE-DIDTicker] Stopped!" << std::endl;
}
