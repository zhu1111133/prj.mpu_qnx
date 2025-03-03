//! @copyright 2020-2023 ETAS GmbH. All rights reserved.

#ifndef ARA_DIAG_TEST_APPS_FILE_PARSER_H_
#define ARA_DIAG_TEST_APPS_FILE_PARSER_H_


#include <TestAppData_generated.h>

#include "ara/diag/diag_uds_nrc_error_domain.h"
#include "IObserver.h"
#include "ISubject.h"
#include "ara/core/utility.h"

#include <atomic>
#include <cstdint>
#include <errno.h>
#include <fcntl.h>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <memory>
#include <mutex>
#include <netinet/in.h>
#include <set>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <thread>
#include <unistd.h>
#include <unistd.h>
#include <utility>
#include <vector>


namespace ara {

namespace diag {

namespace test {

enum class CommandTypes : uint32_t
{
   enUpdateFromJson          = 0x00000001,
   enUpdateDirect            = 0x00000002,
   enTriggerTimeout          = 0x00000003,
   enResetActivityCounter    = 0x00000004,
   enGetConversationValues   = 0x00000005,
   enResetRingbuffers        = 0x00000006,
   enGetSessionShortName     = 0x00000007,
   enResetCancellationStatus = 0x00000008,
   enGetCancellationValues   = 0x00000009
};
struct UpdateInfo
{
   CommandTypes commandType;
   uint32_t     length;
   char         buffer[65536];
};

const std::string  TEST_ELEMENT_DATA_MAP_NODE_NAME    = "elementDataMap";
const std::string  TEST_APP_RESULT_SEQUENCE_NODE_NAME = "appResultSequence";
const std::string  TEST_TIME_OUT_NODE_NAME            = "timeOut";
const std::string  TEST_REPETITION_NODE_NAME          = "repetition";
constexpr uint32_t TEST_POS_ACK                       = 0x00000001;
constexpr uint32_t TEST_NEG_ACK                       = 0x000000FF;
const std::string  TEST_CONVERSATION_VALUES           = "DiagnosticConversationValues";
const std::string  TEST_CANCELLATION_VALUES           = "CancellationValues";

class ResponseOnEventTestConfiguration
{
public:
   ResponseOnEventTestConfiguration() = default;

   ~ResponseOnEventTestConfiguration()
   {
      clear();
   }

   struct DIDEntry
   {
      uint16_t             m_DID;
      std::vector<uint8_t> m_Data;
   };

   //! [thread safe] get the data for a DID
   std::vector<uint8_t> getDIDData( uint16_t u_DID )
   {
      std::cout << "[ROE-Config] >> getDIDData()" << std::endl;

      const std::lock_guard<std::mutex> guard( m_DIDsRepositoryMutex );

      const auto result = m_DIDsRepository.find( u_DID );

      if( result != m_DIDsRepository.end() )
      {
         std::cout << "[ROE-Config] << getDIDData()" << std::endl;

         return result->second.m_Data;
      }

      std::cout << "[ROE-Config] << getDIDData() not found" << std::endl;

      return {};
   }

   //! [thread safe] update/add the data for a DID
   void setDIDData( uint16_t u_DID, std::vector<uint8_t>&& v_Data )
   {
      std::cout << "[ROE-Config] >> setDIDData()" << std::endl;

      const std::lock_guard<std::mutex> guard( m_DIDsRepositoryMutex );

      auto result = m_DIDsRepository.find( u_DID );

      if( result == m_DIDsRepository.end() )
      {
         m_DIDsRepository.insert( { u_DID, { u_DID, std::forward<std::vector<uint8_t>>( v_Data ) } } );
      }
      else
      {
         result->second.m_Data = std::forward<std::vector<uint8_t>>( v_Data );
      }

      std::cout << "[ROE-Config] << setDIDData()" << std::endl;
   }

   //! [thread safe] is the ROE configuration enabled
   bool isEnabled() const
   {
      return m_bEnabled.load( std::memory_order_acquire );
   }

   //! [thread safe] set is the ROE configuration enabled
   void setIsEnabled( bool bIsEnabled )
   {
      m_bEnabled.store( bIsEnabled, std::memory_order_release );
   }

   //! [thread safe] clear all DIDs
   void clear()
   {
      std::cout << "[ROE-Config] >> clear()" << std::endl;

      if( m_tickerThreadRunning )
      {
         m_tickerThreadRunning = false;
         m_tickerThread.join();
      }
      else if( m_tickerThread.joinable() )
      {
         m_tickerThread.join();
      }

      {
         const std::lock_guard<std::mutex> lock( m_DIDsRepositoryMutex );
         m_DIDsRepository.clear();
      }

      m_tickerDIDs.clear();

      std::cout << "[ROE-Config] << clear()" << std::endl;
   }

   void addDIDToBeTicked( uint16_t f_did )
   {
      if( false == m_tickerThreadRunning )
      {
         m_tickerDIDs.push_back( f_did );
      }
      else
      {
         std::cout << "[ROE-Cnfig] Cannot add did to be ticker while the ticker is running!" << std::endl;
      }
   }

   void startDIDTicker( bool f_tickOneDIDPerCycle, uint16_t f_delay, uint32_t f_interval, uint32_t f_tickCount = 0 )
   {
      m_tickerThreadTickOnDIDPerCycle = f_tickOneDIDPerCycle;

      if( false == m_tickerThreadRunning.exchange( true ) )
      {
         if( m_tickerThread.joinable() )
         {
            m_tickerThread.join();
         }

         m_tickerThread = std::thread( &ResponseOnEventTestConfiguration::updateROEDIDs, this, f_delay, f_interval, f_tickCount );
      }
      else
      {
         std::cout << "[ROE-Cnfig] DID ticker already running!" << std::endl;
      }
   }

   bool hasAnyDIDsToTick() const
   {
      return false == m_tickerDIDs.empty();
   }

   void updateROEDIDs( uint16_t f_delay, uint32_t f_interval, uint32_t f_tickCount )
   {
      if( 0 == f_interval )
      {
         std::cout << "[ROE-DIDTicker] Interval is 0! Stopping!" << std::endl;

         return;
      }

      m_tickerThreadRunning = true;
      std::cout << "[ROE-DIDTicker] Started!" << std::endl;

      if( 0 < f_delay )
      {
         std::cout << "[ROE-DIDTicker] Delaying for " << f_delay << " second(s)" << std::endl;
         std::this_thread::sleep_for( std::chrono::seconds( f_delay ) );
      }

      size_t index { 0 };
      size_t cycle { 0 };

      while( m_tickerThreadRunning == true )
      {
         if( m_tickerThreadTickOnDIDPerCycle )
         {
            // tick one did per cycle

            auto tickDID = m_tickerDIDs[( index++ ) % m_tickerDIDs.size()];
            auto didData = getDIDData( tickDID );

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
               auto didData = getDIDData( tickDID );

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

         if( 0 < f_tickCount && cycle == f_tickCount )
         {
            break;
         }

         std::this_thread::sleep_for( std::chrono::milliseconds( f_interval ) );
      }

      m_tickerDIDs.clear();

      ( void ) m_tickerThreadRunning.exchange( false );

      std::cout << "[ROE-DIDTicker] Stopped!" << std::endl;
   }

private:
   std::atomic<bool>            m_bEnabled { false };
   std::mutex                   m_DIDsRepositoryMutex {};
   std::map<uint16_t, DIDEntry> m_DIDsRepository {};
   std::thread                  m_tickerThread {};
   std::atomic<bool>            m_tickerThreadRunning { false };
   std::atomic<bool>            m_tickerThreadTickOnDIDPerCycle { false };
   std::vector<uint16_t>        m_tickerDIDs {};
};

class TestAppHelper
   : public ISubject,
     public IObserver
{
private:
   bool m_ThreadStopFlag;
   int  socket_id = -1;

public:
   void notify() override
   {
      for( auto iterator : m_SetOfObservers )
      {
         iterator->update( m_ObserverMessage );
      }
   }

   void createMessage( std::string f_Message = "Empty" )
   {
      m_ObserverMessage = f_Message;
      notify();
   }

   static std::shared_ptr<TestAppHelper> getInstance()
   {
      if( nullptr == mpInstance )
      {
         mpInstance = std::make_shared<TestAppHelper>();
         // mpInstance->startTCPServer();
      }

      return mpInstance;
   }

   static std::shared_ptr<TestAppHelper> getInstanceOfTesterHelper()
   {
      return TestAppHelper::getInstance();
   }

   void setSubject( ISubject* f_Subject )
   {
      if( f_Subject )
      {
         f_Subject->attach( this );
         m_Subjects.push_back( f_Subject );
      }
   }

   void unsetSubjects()
   {
      for( const auto& subject : m_Subjects )
      {
         subject->detach( this );
      }
      m_Subjects.clear();
   }

   // IObserver implementation
   void update( std::vector<uint8_t> values, const std::string& key ) override
   {
      if( TEST_CONVERSATION_VALUES == key )
      {
         // store DiagnosticConversationValues
         m_DiagnosticConversationValues = values;
      }
      else if( TEST_CANCELLATION_VALUES == key )
      {
         // store CancellationValues
         m_CancellationValues = values;
      }
      else
      {
         std::cout << "Unknown values received from Subject" << std::endl;
      }
   }

   // IObserver implementation
   void update( const std::string& f_value ) override
   {
      m_sessionShortName = f_value;
   }

   void getTestAppData( CommandTypes type )
   {
      appResultSequence.clear();                // reset appResultSequence
      elementDataMap.clear();                   // reset elementDataMap
      index_count = 0;                          // reset appResultSequence index counter to 0
      std::string           json_data_path = "TestAppData.bin";
      constexpr std::size_t pathLength     = 256;
      char                  cwd[pathLength];   // to store path of current working dir
      std::string           jsonfile;

      if( CommandTypes::enUpdateFromJson == type )
      {
         std::cout << "Reading TestAppData from file." << std::endl;
         std::ifstream input_file( json_data_path.c_str() );

         if( !input_file.is_open() )
         {
            std::cout << "Cannot read file " << json_data_path.c_str() << std::endl;
            auto retCode = getcwd( cwd, pathLength );

            if( nullptr == retCode )
            {
               std::cout << "Failed to get cwd. Error code :: " << strerror( errno ) << std::endl;
            }
            else
            {
               std::cout << "Please ensure that file is present in current working directory --> " << cwd << "." << std::endl;
            }

            return;
         }
         jsonfile = std::string( ( std::istreambuf_iterator<char>( input_file ) ), std::istreambuf_iterator<char>() );
         std::cout << "Read TestAppData from file." << std::endl;
      }
      else
      {
         std::cout << "Read TestAppData from TCP socket." << std::endl;
         std::string temp_json( m_jsonFile, m_jsonFile + m_jsonFileSize );
         jsonfile = temp_json;
      }

      auto testAppData = dia::testappdata::GetTestAppData( jsonfile.c_str() );

      m_ResponseOnEventTestConfiguration.clear();

      auto*    ROEConfig = testAppData->roe_config();
      uint16_t ROETickerDelay { 0U };
      uint32_t ROETickerInterval { 0U };
      uint32_t ROETickerTickCount { 0U };
      bool     ROETickerOneDIDPerCycle { false };

      if( nullptr != ROEConfig )
      {
         m_ResponseOnEventTestConfiguration.setIsEnabled( ROEConfig->enable() );

         if( true == m_ResponseOnEventTestConfiguration.isEnabled() )
         {
            if( nullptr != ROEConfig->DIDs() )
            {
               for( auto* DIDEntry : *ROEConfig->DIDs() )
               {
                  ResponseOnEventTestConfiguration::DIDEntry NewDIDEntry { DIDEntry->DID(), {} };

                  if( DIDEntry->Data() && 0 < DIDEntry->Data()->size() )
                  {
                     NewDIDEntry.m_Data.reserve( DIDEntry->Data()->size() );

                     for( auto byteValue : *DIDEntry->Data() )
                     {
                        NewDIDEntry.m_Data.push_back( byteValue );
                     }

                     if( 0 != NewDIDEntry.m_DID )
                     {
                        std::cout << "[ROEConfig] Added DID: " << NewDIDEntry.m_DID << "!" << std::endl;
                        m_ResponseOnEventTestConfiguration.setDIDData( NewDIDEntry.m_DID, std::move( NewDIDEntry.m_Data ) );
                     }
                     else
                     {
                        std::cout << "[ROEConfig] Invalid DID value!" << std::endl;
                     }

                     // check whether DID shall be cyclcally incremented for "RoE in default session" BTs
                     if( nullptr != ROEConfig->tick_DIDs() )
                     {
                        for( auto tick_DID : *ROEConfig->tick_DIDs()->target_DIDs() )
                        {
                           if( tick_DID->target_DID() == DIDEntry->DID() )
                           {
                              std::cout << "[ROEConfig][ROETicker] Added DID: " << tick_DID->target_DID() << "!" << std::endl;
                              m_ResponseOnEventTestConfiguration.addDIDToBeTicked( tick_DID->target_DID() );
                           }
                        }

                        if( m_ResponseOnEventTestConfiguration.hasAnyDIDsToTick() )
                        {
                           ROETickerOneDIDPerCycle = ROEConfig->tick_DIDs()->tickOneDIDPerCycle();
                           ROETickerDelay          = ROEConfig->tick_DIDs()->delay_s();
                           ROETickerInterval       = ROEConfig->tick_DIDs()->interval_ms();
                           ROETickerTickCount      = ROEConfig->tick_DIDs()->tickCount();
                        }
                     }
                  }
               }

               if( 0 < ROETickerInterval )
               {
                  // start the DID ticker
                  std::cout << "[ROEConfig][ROETicker] Will start!" << std::endl;
                  m_ResponseOnEventTestConfiguration.startDIDTicker( ROETickerOneDIDPerCycle, ROETickerDelay, ROETickerInterval, ROETickerTickCount );
               }
            }
            else
            {
               std::cout << "[ROEConfig] The DIDs array is not pressent in the json data event though ROEConfig is enabled!" << std::endl;
               m_ResponseOnEventTestConfiguration.setIsEnabled( false );
            }
         }
      }
      else
      {
         //! if the ROEConfig node is not preset we disable the ROE behavior
         m_ResponseOnEventTestConfiguration.setIsEnabled( false );
      }

      std::cout << "[ROEConfig] Enabled : " << ( m_ResponseOnEventTestConfiguration.isEnabled() ? "true" : "false" ) << "!" << std::endl;

      timeOut    = testAppData->time_out();
      repetition = testAppData->repetition();

      for( const auto& ars : *testAppData->app_result_sequence() )
      {
         appResultSequence.push_back( static_cast<uint8_t>( ars ) );
      }

      for( const auto& element_data : *testAppData->element_data_map() )
      {
         std::vector<std::vector<uint8_t>> element_data_messages;
         auto                              element_data_sid = element_data->sid()->str();

         for( const auto& message : *element_data->messages() )
         {
            std::vector<uint8_t> msg;

            for( const auto& msg_byte : *message->msg() )
            {
               msg.push_back( msg_byte );
            }
            element_data_messages.push_back( msg );
         }
         elementDataMap.insert( std::pair<std::string, std::vector<std::vector<uint8_t>>>( element_data_sid, element_data_messages ) );
      }

      // printTestAppdata();
   }

   void tcpServerThreadFunc( uint16_t port )
   {
      struct sockaddr_in address;
      int                socket_option = 1;
      int                sockAddrlen, new_socket;
      ssize_t            valread;
      char               buffer[65536];
      UpdateInfo         updateInfo;
      uint32_t           ack {};

      socket_id = socket( AF_INET, SOCK_STREAM, 0 );

      if( socket_id < 0 )
      {
         std::cout << "Error in opening socket " << strerror( errno ) << std::endl;
         exit( EXIT_FAILURE );
      }

      if( setsockopt( socket_id, SOL_SOCKET, SO_REUSEADDR, (void*) ( &socket_option ), sizeof( socket_option ) ) < 0 )
      {
         std::cout << "Error in setting socket options " << strerror( errno ) << std::endl;
         exit( EXIT_FAILURE );
      }
      address.sin_family      = AF_INET;
      address.sin_addr.s_addr = INADDR_ANY;
      address.sin_port        = htons( port );

      if( bind( socket_id, (sockaddr*) &address, sizeof( address ) ) < 0 )
      {
         std::cout << "Failed to bind socket" << std::endl;
         exit( EXIT_FAILURE );
      }
      std::cout << "Listening..." << std::endl;

      while( 0 == m_ThreadStopFlag )
      {
         if( listen( socket_id, 3 ) < 0 )
         {
            std::cout << "Failed to listen" << std::endl;
            exit( EXIT_FAILURE );
         }
         sockAddrlen = sizeof( address );
         std::cout << "Waiting for connections" << std::endl;

         if( ( new_socket = accept( socket_id, (sockaddr*) &address, (socklen_t*) &sockAddrlen ) ) < 0 )
         {
            if( true == m_ThreadStopFlag )
            {
               std::cout << "terminate process" << std::endl;
               continue;
            }
            else
            {
               std::cout << "Failed to accept connection" << std::endl;
               exit( EXIT_FAILURE );
            }
         }

         while( ( valread = recv( new_socket, &buffer, sizeof( buffer ), 0 ) ) > 0 )
         {
            memcpy( &updateInfo, buffer, valread );

            if( CommandTypes::enUpdateFromJson == updateInfo.commandType )
            {
               std::cout << "updating_testappdata..Sending POS ACK" << std::endl;
               getTestAppData( CommandTypes::enUpdateFromJson );
               ack = TEST_POS_ACK;
               send( new_socket, &ack, sizeof( ack ), 0 );
               std::cout << "Acknowledgment Sent" << std::endl;
            }
            else if( CommandTypes::enUpdateDirect == updateInfo.commandType )
            {
               ack = TEST_POS_ACK;
               std::cout << "Reading the TestAppData from TCP socket" << std::endl;
               std::cout << "Received buffer through TCP size = " << updateInfo.length << std::endl;

               while( valread < ( updateInfo.length + 8 ) )
               {
                  ssize_t num = recv( new_socket, buffer + valread, sizeof( buffer ) - valread, 0 );

                  if( num < 0 )
                  {
                     ack = TEST_NEG_ACK;
                     break;
                  }
                  valread += num;
               }
               memcpy( &updateInfo, buffer, valread );
               memset( m_jsonFile, 0, sizeof( m_jsonFile ) );
               memcpy( m_jsonFile, updateInfo.buffer, updateInfo.length );
               m_jsonFileSize = updateInfo.length;
               getTestAppData( CommandTypes::enUpdateDirect );
               send( new_socket, &ack, sizeof( ack ), 0 );
               std::cout << "Acknowledgment Sent" << std::endl;
            }
            else if( CommandTypes::enTriggerTimeout == updateInfo.commandType )
            {
               timeOut = ( ( updateInfo.buffer[3] << 24 ) & 0xFF000000 ) | ( ( updateInfo.buffer[2] << 16 ) & 0x00FF0000 ) |
                         ( ( updateInfo.buffer[1] << 8 ) & 0x0000FF00 ) | ( updateInfo.buffer[0] & 0x000000FF );

               isTimeoutActive = true;
               std::cout << "Received activation of timeout command of " << timeOut << "  ms" << std::endl;
               ack = TEST_POS_ACK;
               send( new_socket, &ack, sizeof( ack ), 0 );
               std::cout << "Acknowledgment Sent" << std::endl;
            }
            else if( CommandTypes::enResetActivityCounter == updateInfo.commandType )
            {
               std::cout << "ResetActivityCounter via TCP/IP called" << std::endl;
               // notify clients
               createMessage( "RESET_ACTIVITY_COUNTER" );
               ack = TEST_POS_ACK;
               send( new_socket, &ack, sizeof( ack ), 0 );
               std::cout << "Acknowledgment Sent" << std::endl;
            }
            else if( CommandTypes::enGetConversationValues == updateInfo.commandType )
            {
               std::cout << "GetConversationValues via TCP/IP called" << std::endl;
               createMessage( "GET_CURRENT_CONVERSATION_VALUES" );

               if( m_DiagnosticConversationValues.empty() )
               {
                  std::cout << "TEST_NEG_ACK" << std::endl;
                  m_DiagnosticConversationValues.push_back( TEST_NEG_ACK );
               }
               send( new_socket, (const char*) m_DiagnosticConversationValues.data(), m_DiagnosticConversationValues.size(), 0 );
            }
            else if( CommandTypes::enResetRingbuffers == updateInfo.commandType )
            {
               std::cout << "ResetRingbuffers via TCP/IP called" << std::endl;
               createMessage( "RESET_RINGBUFFERS" );
               ack = TEST_POS_ACK;
               send( new_socket, &ack, sizeof( ack ), 0 );
               std::cout << "Acknowledgment Sent" << std::endl;
            }
            else if( CommandTypes::enGetSessionShortName == updateInfo.commandType )
            {
               std::cout << "GetSessionShortName via TCP/IP called" << std::endl;
               createMessage( "GET_DIAGNOSTIC_SESSION" );
               // When this method returns, the value will be available in m_sessionShortName
               send( new_socket, (const char*) m_sessionShortName.data(), m_sessionShortName.size(), 0 );
               std::cout << "SessionName Sent" << std::endl;
            }
            else if( CommandTypes::enResetCancellationStatus == updateInfo.commandType )
            {
               std::cout << "ResetCancellationStatus via TCP/IP called" << std::endl;
               // notify clients
               createMessage( "RESET_CANCELLATION_STATUS" );
               ack = TEST_POS_ACK;
               send( new_socket, &ack, sizeof( ack ), 0 );
               std::cout << "Acknowledgment Sent" << std::endl;
            }
            else if( CommandTypes::enGetCancellationValues == updateInfo.commandType )
            {
               std::cout << "GetCancellationValues via TCP/IP called" << std::endl;

               if( m_CancellationValues.empty() )
               {
                  std::cout << "TEST_NEG_ACK" << std::endl;
                  m_CancellationValues.push_back( TEST_NEG_ACK );
               }
               send( new_socket, (const char*) m_CancellationValues.data(), m_CancellationValues.size(), 0 );
            }
            else
            {
               std::cout << "Unknown command received...Sending NACK" << std::endl;
               ack = TEST_NEG_ACK;
               send( new_socket, &ack, sizeof( ack ), 0 );
               std::cout << "Acknowledgment Sent" << std::endl;
            }
         }
         close( new_socket );
      }
   }

   void startTCPServer( uint16_t port )
   {
      std::cout << "Starting tcp thread" << std::endl;

      m_ThreadStopFlag = false;
      tcpServerThread  = std::thread( &TestAppHelper::tcpServerThreadFunc, this, port );
   }

   void stopTCPServerProtcol()
   {
      std::cout << "Stopping tcp thread" << std::endl;

      m_ThreadStopFlag = true;
      shutdown( socket_id, SHUT_RD );
      close( socket_id );
      tcpServerThread.join();
      m_ResponseOnEventTestConfiguration.clear();
      std::cout << "Stopped tcp thread" << std::endl;
   }

   template<class resType>
   bool getResponseValue( resType& lResponseValue )
   {
      bool     isPosResp = false;
      uint16_t vec_size  = static_cast<uint16_t>( appResultSequence.size() );

      if( index_count >= vec_size * repetition )
      { // Feature: if the index is bigger than sample size, the value then return PosResp
         isPosResp = true;
      }
      else
      {
         lResponseValue = (resType) appResultSequence[index_count % vec_size];
         isPosResp      = ( lResponseValue == (resType) 0 ) ? true : false;
      }

      if( isTimeoutActive )
      {
         isTimeoutActive = false;
         std::this_thread::sleep_for( std::chrono::milliseconds( timeOut ) );
         timeOut = 0;
      }
      index_count++;

      return isPosResp;
   }

   template<class T>
   void setElementValue( T first_idx, T last_idx, std::string service_id, uint8_t element_idx = 0 )
   {
      std::vector<uint8_t> value( last_idx - first_idx + 1, 0 );

      if( elementDataMap.find( service_id ) != elementDataMap.end() )
      {
         value = elementDataMap.find( service_id )->second.at( element_idx );
      }

      for( T i = first_idx; i <= last_idx && ( i - first_idx ) < value.size(); i++ )
      {
         *i = value.at( i - first_idx );
      }
   }

   void setElementByteValue( std::vector<ara::core::Byte>::iterator first_idx, std::vector<ara::core::Byte>::iterator last_idx, std::string service_id, uint8_t element_idx )
   {
      std::cout << "Vector TestAppHelper" << std::endl;
      std::vector<uint8_t> value {};

      if( elementDataMap.find( service_id ) != elementDataMap.end() )
      {
         value = elementDataMap.find( service_id )->second.at( element_idx );
      }

      for( auto i = first_idx; static_cast<size_t>( i - first_idx ) < value.size(); i++ )
      {
         *i = ara::core::Byte(value.at( i - first_idx ));
      }
      (void) last_idx;
   }

   template<typename T, std::size_t N>
   void isInitial( std::array<T, N>& vec, std::string service_id, uint8_t element_idx )
   {
      //*vec->resize(size);
   }

   template<typename T, typename A>
   void isInitial( std::vector<T, A>& vec, std::string service_id, uint8_t element_idx )
   {
      std::cout << "isInitial: service_id=" << service_id.c_str() << std::endl;
      std::vector<uint8_t> value {};

      if( elementDataMap.find( service_id ) != elementDataMap.end() )
      {
         value = elementDataMap.find( service_id )->second.at( element_idx );
         vec.resize( value.size() );
         std::cout << "isInitial: resize to " << value.size() << std::endl;
      }
   }

   ResponseOnEventTestConfiguration& getROEConfig()
   {
      return m_ResponseOnEventTestConfiguration;
   }

   void printElementDataMap()
   {
      std::cout << "ElementDataMap" << std::endl;

      for( const auto& elem : elementDataMap )
      {
         std::cout << elem.first << std::endl;

         for( auto msg : elem.second )
         {
            std::cout << std::dec << " " /* << index << ":"*/;

            for( auto msg_byte : msg )
            {
               std::cout << " " << std::setw( 2 ) << std::setfill( '0' ) << std::hex << int ( msg_byte );
            }
            std::cout << std::endl;
         }
      }
   }

   void printAppResultSequence()
   {
      std::cout << "AppResultSequence:";

      for( auto nrc : appResultSequence )
      {
         std::cout << " " << std::setw( 2 ) << std::setfill( '0' ) << std::hex << int ( nrc );
      }
      std::cout << std::endl;
   }

   void printTimeOut()
   {
      std::cout << "TimeOut: " << std::dec << timeOut << std::endl;
   }

   void printRepetition()
   {
      std::cout << "Repetition: " << std::dec << repetition << std::endl;
   }

   void printTestAppdata()
   {
      std::cout << "---------- TestAppData ----------" << std::endl;

      printAppResultSequence();
      printTimeOut();
      printRepetition();
      printElementDataMap();
      std::cout << "---------------------------------" << std::endl;
   }

private:
   //! current message for observers
   std::string            m_ObserverMessage;
   std::vector<ISubject*> m_Subjects;
   std::vector<uint8_t>   m_DiagnosticConversationValues;
   std::vector<uint8_t>   m_CancellationValues;
   std::string            m_sessionShortName;

   std::map<std::string, std::vector<std::vector<uint8_t>>> elementDataMap;    // Mapping between service instance ID and response data
   std::vector<uint8_t>                                     appResultSequence; // sequence of expected response, e.g., Positive Response, General Rejected and Service not supported
   uint32_t                                                 timeOut;
   uint32_t                                                 repetition;
   uint16_t                                                 index_count = 0;
   std::thread                                              tcpServerThread;
   static std::shared_ptr<TestAppHelper>                    mpInstance;
   char                                                     m_jsonFile[65536];
   uint32_t                                                 m_jsonFileSize  = 0;
   bool                                                     isTimeoutActive = false;
   ResponseOnEventTestConfiguration                         m_ResponseOnEventTestConfiguration;
};

template< >
inline void TestAppHelper::setElementValue( std::vector<uint8_t>::iterator first_idx, std::vector<uint8_t>::iterator last_idx, std::string service_id, uint8_t element_idx )
{
   std::cout << "Vector TestAppHelper" << std::endl;
   std::vector<uint8_t> value {};

   if( elementDataMap.find( service_id ) != elementDataMap.end() )
   {
      value = elementDataMap.find( service_id )->second.at( element_idx );
   }

   for( auto i = first_idx; static_cast<size_t>( i - first_idx ) < value.size(); i++ )
   {
      *i = value.at( i - first_idx );
   }
   (void) last_idx;
}

} // namespace test

} // namespace diag

} // namespace ara
#endif // include protection
