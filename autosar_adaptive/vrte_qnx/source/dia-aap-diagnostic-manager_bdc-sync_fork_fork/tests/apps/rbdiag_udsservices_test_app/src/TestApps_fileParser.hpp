//! @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_APPS_RBDIAG_UDSSERVICES_TEST_APP_SRC_TESTAPPS_FILEPARSER_HPP_INCLUDED
#define TESTS_APPS_RBDIAG_UDSSERVICES_TEST_APP_SRC_TESTAPPS_FILEPARSER_HPP_INCLUDED

#include <TestAppData_generated.h>

#include "ara/core/utility.h"
#include "ara/diag/diag_uds_nrc_error_domain.h"
#include "ara/diag/cancellation_handler.h"
#include "IObserver.h"
#include "ISubject.h"
#include <MetaInfoUtil.h>
#include "ClientAuthenticationAppl.h"
#include "DynamicAccessListAppl.h"
#include "ResponseOnEventTestHelper.h"
#include <cstdint>
#include <errno.h>
#include <fcntl.h>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <memory>
#include <netinet/in.h>
#include <set>
#include <sstream>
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
   enUpdateFromJson                  = 0x00000001,
   enUpdateDirect                    = 0x00000002,
   enTriggerTimeout                  = 0x00000003,
   enResetActivityCounter            = 0x00000004,
   enGetConversationValues           = 0x00000005,
   enResetRingbuffers                = 0x00000006,
   enGetSessionShortName             = 0x00000007,
   enResetCancellationStatus         = 0x00000008,
   enGetCancellationValues           = 0x00000009,
   enCallAuthenticate                = 0x0000000A,
   enCallAuthenticationGetState      = 0x0000000B,
   enGetAuthenticationState          = 0x0000000C,
   enGetAllExternalAuthentication    = 0x0000000D,
   enCallOverrideDefaultRole         = 0x0000000E,
   enRefreshTimers                   = 0x0000000F,
   enRevokeRoles                     = 0x00000010,
   enGetConversationIdentifier       = 0x00000011,
   enGetMetaInfoOfLastUdsRequest     = 0x00000012,
   enEraseMetaInfoOfLastUdsRequest   = 0x00000013,
   enCreateAndBuildDynamicAccessList = 0x00000014,
   enSetDynamicAccessList            = 0x00000015,
   enEnableROEUpdates                = 0x00000016,
   enDisableROEUpdates               = 0x00000017,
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
const std::string  TEST_CONVERSATION_IDENTIFIER       = "DiagnosticConversationIdentifier";
const std::string  TEST_CONVERSATION_SESSION_NAME     = "DiagnosticConversationSessionName";
const std::string  TEST_CANCELLATION_VALUES           = "CancellationValues";

static constexpr uint32_t CLIENT_ADDRESS_LENGTH { 4U };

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
         iterator->update( m_ObserverMessage, m_ID );
      }
   }

   void createMessage( std::string f_message = "Empty", uint32_t f_id = 0U )
   {
      m_ObserverMessage = f_message;
      m_ID              = f_id;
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
   void update( const std::string& f_value, const std::string& f_key ) override
   {
      if( TEST_CONVERSATION_IDENTIFIER == f_key )
      {
         m_DiagnosticConversationIdentifierStr = f_value;
      }
      else if( TEST_CONVERSATION_SESSION_NAME == f_key )
      {
         m_sessionShortName = f_value;
      }
      else
      {
         std::cout << "Unknown update received from subject" << std::endl;
      }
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

      m_responseOnEventTestHelper.clear();

      auto* ROEConfig { testAppData->roe_config() };

      if( nullptr != ROEConfig )
      {
         m_responseOnEventTestHelper.setIsEnabled( ROEConfig->enable() );

         if( m_responseOnEventTestHelper.isEnabled() )
         {
            if( nullptr != ROEConfig->DIDs() )
            {
               for( auto* DIDEntry : *ROEConfig->DIDs() )
               {
                  ResponseOnEventTestHelper::DIDEntry NewDIDEntry { DIDEntry->DID(), {} };

                  if( DIDEntry->Data() && 0U < DIDEntry->Data()->size() )
                  {
                     NewDIDEntry.m_Data.reserve( DIDEntry->Data()->size() );

                     for( auto byteValue : *DIDEntry->Data() )
                     {
                        NewDIDEntry.m_Data.push_back( byteValue );
                     }

                     if( 0U != NewDIDEntry.m_DID )
                     {
                        std::cout << "[ROEConfig] Added DID: " << NewDIDEntry.m_DID << "!" << std::endl;
                        m_responseOnEventTestHelper.setDIDData( NewDIDEntry.m_DID, std::move( NewDIDEntry.m_Data ) );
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
                              m_responseOnEventTestHelper.addDIDToBeTicked( tick_DID->target_DID() );
                           }
                        }
                     }
                  }
               }

               if( m_responseOnEventTestHelper.hasAnyDIDsToTick() )
               {
                  bool     ROETickerOneDIDPerCycle { ROEConfig->tick_DIDs()->tickOneDIDPerCycle() };
                  uint16_t ROETickerDelay { ROEConfig->tick_DIDs()->delay_s() };
                  uint32_t ROETickerInterval { ROEConfig->tick_DIDs()->interval_ms() };
                  uint32_t ROETickerTickCount { ROEConfig->tick_DIDs()->tickCount() };

                  m_responseOnEventTestHelper.setROETickerConfig( { ROETickerOneDIDPerCycle, ROETickerDelay, ROETickerInterval, ROETickerTickCount } );

                  std::cout << "[ROEConfig] Successfully added ROE configuration!" << std::endl;
               }
            }
            else
            {
               std::cout << "[ROEConfig] The DIDs array is not present in the json data event though ROEConfig is enabled!" << std::endl;
               m_responseOnEventTestHelper.setIsEnabled( false );
            }
         }
      }
      else
      {
         //! if the ROEConfig node is not present we disable the ROE behavior
         m_responseOnEventTestHelper.setIsEnabled( false );
      }

      std::cout << "[ROEConfig] Enabled : " << ( m_responseOnEventTestHelper.isEnabled() ? "true" : "false" ) << "!" << std::endl;

      timeOut            = testAppData->time_out();
      repetition         = testAppData->repetition();
      m_isCancelExpected = testAppData->isCancelExpected();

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

   ara::core::Vector<uint8_t> convertStringToByteVector( std::string bufferAsString )
   {
      ara::core::Vector<uint8_t> byteStringPatternVector;

      for(uint32_t i = 0; i < bufferAsString.length(); i += 2)
      {
         std::string byteString = bufferAsString.substr( i, 2 );

         char byte = (char) strtol( byteString.c_str(), NULL, 16 );

         byteStringPatternVector.push_back( byte );
      }

      return byteStringPatternVector;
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
            memset( &updateInfo, 0, sizeof( updateInfo ) );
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
               ack = TEST_NEG_ACK;
               char conversationIDStr[8U];
               memset( conversationIDStr, 0, sizeof( conversationIDStr ) );

               if( updateInfo.length > sizeof( conversationIDStr ) )
               {
                  std::cout << "CommandTypes::enResetActivityCounter, input buffer [updateInfo.length : " << updateInfo.length << " ], " << " local buffer [conversationIDStr: " << sizeof( conversationIDStr ) << " ]" << std::endl;
               }
               else
               {
                  uint32_t conversationID { 0U };
                  std::memcpy( &conversationIDStr, updateInfo.buffer, updateInfo.length );

                  conversationID = std::stoi( std::string( conversationIDStr ) );

                  std::cout << "ResetActivityCounter via TCP/IP called for conversationID:" << std::to_string( conversationID ) << std::endl;

                  // notify clients
                  createMessage( "RESET_ACTIVITY_COUNTER", conversationID - 1U );
                  ack = TEST_POS_ACK;
               }
               send( new_socket, &ack, sizeof( ack ), 0 );
               std::cout << "Acknowledgment Sent" << std::endl;
            }
            else if( CommandTypes::enGetConversationValues == updateInfo.commandType )
            {
               std::cout << "GetConversationValues via TCP/IP called" << std::endl;
               char conversationIDStr[8U];
               memset( conversationIDStr, 0, sizeof( conversationIDStr ) );

               if( updateInfo.length > sizeof( conversationIDStr ) )
               {
                  std::cout << "CommandTypes::enGetConversationValues, input buffer [updateInfo.length : " << updateInfo.length << " ], " << " local buffer [conversationIDStr: " << sizeof( conversationIDStr ) << " ]" << std::endl;
                  m_DiagnosticConversationValues.assign( 1U, TEST_NEG_ACK );
               }
               else
               {
                  uint32_t conversationID { 0U };
                  std::memcpy( &conversationIDStr, updateInfo.buffer, updateInfo.length );

                  conversationID = std::stoi( std::string( conversationIDStr ) );

                  std::cout << "GetConversationValues via TCP/IP called for conversationID:" << std::to_string( conversationID ) << std::endl;

                  // notify clients
                  createMessage( "GET_CURRENT_CONVERSATION_VALUES", conversationID - 1U );

                  if( m_DiagnosticConversationValues.empty() )
                  {
                     std::cout << "TEST_NEG_ACK" << std::endl;
                     m_DiagnosticConversationValues.push_back( TEST_NEG_ACK );
                  }
               }
               send( new_socket, (const char*) m_DiagnosticConversationValues.data(), m_DiagnosticConversationValues.size(), 0 );
            }
            else if( CommandTypes::enGetConversationIdentifier == updateInfo.commandType )
            {
               std::cout << "GetConversationIdentifier via TCP/IP called" << std::endl;
               char conversationIDStr[8U];
               memset( conversationIDStr, 0, sizeof( conversationIDStr ) );

               if( updateInfo.length > sizeof( conversationIDStr ) )
               {
                  std::cout << "CommandTypes::enGetConversationIdentifier, input buffer [updateInfo.length : " << updateInfo.length << " ], " << " local buffer [conversationIDStr: " << sizeof( conversationIDStr ) << " ]" << std::endl;
                  m_DiagnosticConversationIdentifierStr = "";
               }
               else
               {
                  uint32_t conversationID { 0U };
                  std::memcpy( &conversationIDStr, updateInfo.buffer, updateInfo.length );

                  conversationID = std::stoi( std::string( conversationIDStr ) );

                  std::cout << "GetConversationIdentifier via TCP/IP called for conversationID:" << std::to_string( conversationID ) << std::endl;

                  // notify clients
                  createMessage( "GET_CONVERSATION_IDENTIFIER", conversationID - 1U );
               }

               // When this method returns, the value will be available in m_DiagnosticConversationIdentifierStr
               send( new_socket, (const char*) m_DiagnosticConversationIdentifierStr.data(), m_DiagnosticConversationIdentifierStr.size(), 0 );
               std::cout << "ConversationIdentifier sent: " << m_DiagnosticConversationIdentifierStr << std::endl;
            }
            else if( CommandTypes::enResetRingbuffers == updateInfo.commandType )
            {
               std::cout << "ResetRingbuffers via TCP/IP called" << std::endl;
               ack = TEST_NEG_ACK;
               char conversationIDStr[8U];
               memset( conversationIDStr, 0, sizeof( conversationIDStr ) );

               if( updateInfo.length > sizeof( conversationIDStr ) )
               {
                  std::cout << "CommandTypes::enResetRingbuffers, input buffer [updateInfo.length : " << updateInfo.length << " ], " << " local buffer [conversationIDStr: " << sizeof( conversationIDStr ) << " ]" << std::endl;
               }
               else
               {
                  uint32_t conversationID { 0U };
                  std::memcpy( &conversationIDStr, updateInfo.buffer, updateInfo.length );

                  conversationID = std::stoi( std::string( conversationIDStr ) );

                  std::cout << "ResetRingbuffers via TCP/IP called for conversationID:" << std::to_string( conversationID ) << std::endl;

                  // notify clients
                  createMessage( "RESET_RINGBUFFERS", conversationID - 1U );
                  ack = TEST_POS_ACK;
               }
               send( new_socket, &ack, sizeof( ack ), 0 );
               std::cout << "Acknowledgment Sent" << std::endl;
            }
            else if( CommandTypes::enGetSessionShortName == updateInfo.commandType )
            {
               std::cout << "GetSessionShortName via TCP/IP called" << std::endl;
               char conversationIDStr[8U];
               memset( conversationIDStr, 0, sizeof( conversationIDStr ) );

               if( updateInfo.length > sizeof( conversationIDStr ) )
               {
                  std::cout << "CommandTypes::enGetSessionShortName, input buffer [updateInfo.length : " << updateInfo.length << " ], " << " local buffer [conversationIDStr: " << sizeof( conversationIDStr ) << " ]" << std::endl;
                  m_sessionShortName = "";
               }
               else
               {
                  uint32_t conversationID { 0U };
                  std::memcpy( &conversationIDStr, updateInfo.buffer, updateInfo.length );

                  conversationID = std::stoi( std::string( conversationIDStr ) );

                  std::cout << "GetSessionShortName via TCP/IP called for conversationID:" << std::to_string( conversationID ) << std::endl;

                  // notify clients
                  createMessage( "GET_DIAGNOSTIC_SESSION", conversationID - 1U );
               }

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
            else if( CommandTypes::enCallAuthenticate == updateInfo.commandType )
            {
               std::cout << "CommandTypes::enCallAuthenticate called" << std::endl;
               ack = TEST_NEG_ACK;
               char authRolesString[255];
               memset( authRolesString, 0, sizeof( authRolesString ) );

               if( updateInfo.length > CLIENT_ADDRESS_LENGTH + sizeof( authRolesString ) )
               {
                  std::cout << "CommandTypes::enCallAuthenticate, input buffer size exceeds " << std::endl;
                  std::cout << "CommandTypes::enCallAuthenticate, input buffer [updateInfo.length : " << updateInfo.length << " ], " << " local buffer [authRolesString: " << sizeof( authRolesString ) << " ]" << std::endl;
               }
               else
               {
                  auto clientAddress = ara::diag::swcl::ClientAuthenticationAppl::ClientAuthenticationAppl::getClientAddress( updateInfo.buffer );

                  // fetch received authRoles string into local buffer(authRolesString)
                  memcpy( authRolesString, updateInfo.buffer + CLIENT_ADDRESS_LENGTH, updateInfo.length - CLIENT_ADDRESS_LENGTH );

                  ara::core::Vector<ara::core::String> userRolesVector;
                  std::stringstream                    rolesStringStream( authRolesString );
                  std::string                          authRole;

                  // separate out each auth role from the string of concatenated roles ( e.g, role1,role2 )
                  while( std::getline( rolesStringStream, authRole, ',' ) )
                  {
                     userRolesVector.push_back( authRole );
                  }

                  auto clientAuthenticationWrapper = ara::diag::swcl::ClientAuthenticationAppl::getInstanceOfClientAuthenticationAppl();

                  if( nullptr != clientAuthenticationWrapper )
                  {
                     auto authenticateResult = clientAuthenticationWrapper->authenticate( clientAddress, userRolesVector );

                     if( authenticateResult )
                     {
                        ack = TEST_POS_ACK;
                        std::cout << "CommandTypes::enCallAuthenticate, roles authentication successful" << std::endl;
                     }
                     else
                     {
                        std::cout << "CommandTypes::enCallAuthenticate, roles authentication failed" << std::endl;
                     }
                  }
                  else
                  {
                     std::cout << "CommandTypes::enCallAuthenticate, clientAuthenticationWrapper is nullptr" << std::endl;
                  }
               }

               send( new_socket, &ack, sizeof( ack ), 0 );
               std::cout << "Acknowledgment Sent" << std::endl;
            }
            else if( CommandTypes::enCallAuthenticationGetState == updateInfo.commandType )
            {
               auto clientAddress = ara::diag::swcl::ClientAuthenticationAppl::ClientAuthenticationAppl::getClientAddress( updateInfo.buffer );

               std::cout << "CommandTypes::enCallAuthenticationGetState called" << std::endl;
               auto clientAuthenticationWrapper = ara::diag::swcl::ClientAuthenticationAppl::getInstanceOfClientAuthenticationAppl();

               if( nullptr != clientAuthenticationWrapper )
               {
                  auto state = clientAuthenticationWrapper->getAuthenticationState( clientAddress );
                  send( new_socket, &state, sizeof( state ), 0 );
                  std::cout << "CommandTypes::enCallAuthenticationGetState authentication state sent" << std::endl;
               }
               else
               {
                  std::cout << "CommandTypes::enCallAuthenticationGetState ,clientAuthenticationWrapper is nullptr" << std::endl;
                  ack = TEST_NEG_ACK;
                  send( new_socket, &ack, sizeof( ack ), 0 );
                  std::cout << "CommandTypes::enCallAuthenticationGetState, TEST_NEG_ACK sent" << std::endl;
               }
            }
            else if( CommandTypes::enGetAuthenticationState == updateInfo.commandType )
            {
               std::cout << "CommandTypes::enGetAuthenticationState called" << std::endl;
               auto clientAddress = ara::diag::swcl::ClientAuthenticationAppl::ClientAuthenticationAppl::getClientAddress( updateInfo.buffer );

               auto clientAuthenticationWrapper = ara::diag::swcl::ClientAuthenticationAppl::getInstanceOfClientAuthenticationAppl();

               if( nullptr != clientAuthenticationWrapper )
               {
                  auto state = clientAuthenticationWrapper->getNotifiedAuthenticationState( clientAddress );
                  send( new_socket, &state, sizeof( state ), 0 );
               }
               else
               {
                  std::cout << "CommandTypes::enGetAuthenticationState, clientAuthenticationWrapper is nullptr" << std::endl;
                  ack = TEST_NEG_ACK;
                  send( new_socket, &ack, sizeof( ack ), 0 );
                  std::cout << "CommandTypes::enGetAuthenticationState, TEST_NEG_ACK sent" << std::endl;
               }
            }
            else if( CommandTypes::enGetAllExternalAuthentication == updateInfo.commandType )
            {
               std::cout << "CommandTypes::enGetAllExternalAuthentication called" << std::endl;

               auto clientAuthenticationWrapper = ara::diag::swcl::ClientAuthenticationAppl::getInstanceOfClientAuthenticationAppl();

               if( nullptr != clientAuthenticationWrapper )
               {
                  auto countClientAuthenticationInstances = clientAuthenticationWrapper->getAllExternalAuthentication();
                  send( new_socket, &countClientAuthenticationInstances, sizeof( countClientAuthenticationInstances ), 0 );
               }
               else
               {
                  std::cout << "CommandTypes::enGetAllExternalAuthentication, clientAuthenticationWrapper is nullptr" << std::endl;
                  ack = TEST_NEG_ACK;
                  send( new_socket, &ack, sizeof( ack ), 0 );
                  std::cout << "CommandTypes::enGetAllExternalAuthentication, TEST_NEG_ACK sent" << std::endl;
               }
            }
            else if( CommandTypes::enCallOverrideDefaultRole == updateInfo.commandType )
            {
               std::cout << "CommandTypes::enCallOverrideDefaultRole called" << std::endl;
               ack = TEST_NEG_ACK;
               char authRolesString[255];
               memset( authRolesString, 0, sizeof( authRolesString ) );

               if( updateInfo.length > sizeof( authRolesString ) )
               {
                  std::cout << "CommandTypes::enCallOverrideDefaultRole ,input buffer size exceeds " << std::endl;
                  std::cout << "CommandTypes::enCallOverrideDefaultRole ,input buffer [updateInfo.length : " << updateInfo.length << " ], " << " local buffer [authRolesString: " << sizeof( authRolesString ) << " ]" << std::endl;
               }
               else if( static_cast<std::uint32_t>( valread ) < ( sizeof( uint32_t ) + sizeof( uint32_t ) + updateInfo.length ) )
               {
                  std::cout << "CommandTypes::enCallOverrideDefaultRole, message bytes received are lesser than expected!" << std::endl;
               }
               else
               {
                  auto clientAddress = ara::diag::swcl::ClientAuthenticationAppl::ClientAuthenticationAppl::getClientAddress( updateInfo.buffer );

                  char timeoutStr[4];
                  memcpy( &timeoutStr, &updateInfo.buffer[4], sizeof( uint32_t ) );
                  uint32_t timeout = std::stoi( timeoutStr, nullptr, 10 );

                  memcpy( authRolesString, updateInfo.buffer + 8, updateInfo.length - 8 );
                  ara::core::Vector<ara::core::String> userRolesVector;
                  std::stringstream                    rolesStringStream( authRolesString );
                  std::string                          authRole;

                  while( std::getline( rolesStringStream, authRole, ',' ) )
                  {
                     userRolesVector.push_back( authRole );
                  }
                  auto clientAuthenticationWrapper = ara::diag::swcl::ClientAuthenticationAppl::getInstanceOfClientAuthenticationAppl();

                  if( nullptr != clientAuthenticationWrapper )
                  {
                     std::cout << "CommandTypes::enCallOverrideDefaultRole, timeout value: " << timeout << std::endl;
                     auto overrideDefaultRolesResult = clientAuthenticationWrapper->overrideDefaultRoles( static_cast<uint16_t>( clientAddress ), userRolesVector, std::chrono::milliseconds( timeout ) );

                     if( overrideDefaultRolesResult )
                     {
                        ack = TEST_POS_ACK;
                        std::cout << "CommandTypes::enCallOverrideDefaultRole, overriding default role successfull" << std::endl;
                     }
                     else
                     {
                        std::cout << "CommandTypes::enCallOverrideDefaultRole, overriding default role failed" << std::endl;
                     }
                  }
                  else
                  {
                     std::cout << "CommandTypes::enCallOverrideDefaultRole, clientAuthenticationWrapper is nullptr" << std::endl;
                  }
               }
               send( new_socket, &ack, sizeof( ack ), 0 );
               std::cout << "Acknowledgment Sent" << std::endl;
            }
            else if( CommandTypes::enRefreshTimers == updateInfo.commandType )
            {
               auto clientAddress = ara::diag::swcl::ClientAuthenticationAppl::ClientAuthenticationAppl::getClientAddress( updateInfo.buffer );
               std::cout << "CommandTypes::enRefreshTimers called" << std::endl;

               auto clientAuthenticationWrapper = ara::diag::swcl::ClientAuthenticationAppl::getInstanceOfClientAuthenticationAppl();

               if( nullptr != clientAuthenticationWrapper )
               {
                  std::uint8_t status = 0;
                  auto         result = clientAuthenticationWrapper->RefreshTimers( static_cast<uint16_t>( clientAddress ) );

                  if( result )
                  {
                     status = 1;
                  }
                  send( new_socket, &status, sizeof( status ), 0 );
               }
               else
               {
                  std::cout << "CommandTypes::enRefreshTimers, clientAuthenticationWrapper is nullptr" << std::endl;
                  ack = TEST_NEG_ACK;
                  send( new_socket, &ack, sizeof( ack ), 0 );
               }
            }
            else if( CommandTypes::enRevokeRoles == updateInfo.commandType )
            {
               auto clientAddress = ara::diag::swcl::ClientAuthenticationAppl::ClientAuthenticationAppl::getClientAddress( updateInfo.buffer );
               std::cout << "CommandTypes::enRevokeRoles called" << std::endl;

               auto clientAuthenticationWrapper = ara::diag::swcl::ClientAuthenticationAppl::getInstanceOfClientAuthenticationAppl();

               if( nullptr != clientAuthenticationWrapper )
               {
                  std::uint8_t status = 0;
                  auto         result = clientAuthenticationWrapper->Revoke( static_cast<uint16_t>( clientAddress ) );

                  if( result )
                  {
                     status = 1;
                  }
                  send( new_socket, &status, sizeof( status ), 0 );
               }
               else
               {
                  std::cout << "CommandTypes::enRevokeRoles, clientAuthenticationWrapper is nullptr" << std::endl;
                  ack = TEST_NEG_ACK;
                  send( new_socket, &ack, sizeof( ack ), 0 );
               }
            }
            else if( CommandTypes::enGetMetaInfoOfLastUdsRequest == updateInfo.commandType )
            {
               std::cout << "CommandTypes::enGetMetaInfoOfLastUdsRequest called" << std::endl;
               auto meta_info = ara::diag::swc1::MetaInfoUtil::getMetaInfoOfLastUdsRequest();
               send( new_socket, meta_info.c_str(), meta_info.size(), 0 );
            }
            else if( CommandTypes::enEraseMetaInfoOfLastUdsRequest == updateInfo.commandType )
            {
               std::cout << "CommandTypes::enEraseMetaInfoOfLastUdsRequest called" << std::endl;
               ara::diag::swc1::MetaInfoUtil::eraseMetaInfoOfLastUdsRequest();
               std::uint8_t status = 0;
               send( new_socket, &status, sizeof( status ), 0 );
            }
            else if( CommandTypes::enCreateAndBuildDynamicAccessList == updateInfo.commandType )
            {
               std::cout << "CommandTypes::enCreateAndBuildDynamicAccessList called" << std::endl;
               std::stringstream              bufferAsStringStream = std::stringstream( updateInfo.buffer );
               std::string                    str;
               ara::core::Vector<std::string> stringPatternVector;
               auto                           clientAuthenticationInstance = ara::diag::swcl::ClientAuthenticationAppl::getInstanceOfClientAuthenticationAppl();

               while( getline( bufferAsStringStream, str, ':' ) )
               {
                  stringPatternVector.push_back( str );
               }

               //Create the dynamic access list using the SID or Service Header
               if( stringPatternVector.front().length() <= 2 )
               {
                  uint8_t sid = static_cast<uint8_t>( strtol( stringPatternVector.front().c_str(), NULL, 16 ) );
                  clientAuthenticationInstance->createDynamicAccessList( sid );
               }
               else
               {
                  ara::core::Vector<uint8_t> byteStringPatternVector = convertStringToByteVector( stringPatternVector.front() );
                  clientAuthenticationInstance->createDynamicAccessList( byteStringPatternVector );
               }

               //Reserve the max number of patterns
               clientAuthenticationInstance->getDynamicAccessListApplInstance()->reserveMaxNumberOfPatters( stringPatternVector.size() );

               //Remove the SID/Service Head from the string vector
               stringPatternVector.erase( stringPatternVector.begin() );

               while( stringPatternVector.empty() != true )
               {
                  //Add a byte/bytestring pattern to the  dynamic access list
                  if( stringPatternVector.front().length() <= 2 )
                  {
                     uint8_t byte = static_cast<uint8_t>( strtol( stringPatternVector.front().c_str(), NULL, 16 ) );
                     clientAuthenticationInstance->getDynamicAccessListApplInstance()->addBytePatternToDynamicAccessList( byte );
                  }
                  else
                  {
                     ara::core::Vector<uint8_t> byteStringPatternVector = convertStringToByteVector( stringPatternVector.front() );
                     clientAuthenticationInstance->getDynamicAccessListApplInstance()->addByteStringPatternToDynamicAccessList( byteStringPatternVector );
                  }
                  stringPatternVector.erase( stringPatternVector.begin() );
               }

               // Build or Finalize the Dynamic Access List
               clientAuthenticationInstance->getDynamicAccessListApplInstance()->buildDynamicAccessList();

               std::uint8_t status = 0;
               send( new_socket, &status, sizeof( status ), 0 );
            }
            else if( CommandTypes::enSetDynamicAccessList == updateInfo.commandType )
            {
               std::cout << "CommandTypes::enSetDynamicAccessList called" << std::endl;
               auto         clientAuthenticationInstance = ara::diag::swcl::ClientAuthenticationAppl::getInstanceOfClientAuthenticationAppl();
               uint16_t     clientAddress                = static_cast<uint16_t>( ara::diag::swcl::ClientAuthenticationAppl::ClientAuthenticationAppl::getClientAddress( updateInfo.buffer ) );
               bool         retValue                     = clientAuthenticationInstance->setDynamicAccessList( clientAddress );
               std::uint8_t status                       = ( retValue ) ? 1 : 0;
               send( new_socket, &status, sizeof( status ), 0 );
            }
            else if( CommandTypes::enEnableROEUpdates == updateInfo.commandType )
            {
               std::cout << "EnableROEUpdates via TCP/IP called" << std::endl;
               ack = TEST_POS_ACK;

               if( m_responseOnEventTestHelper.isEnabled() )
               {
                  m_responseOnEventTestHelper.startDIDTicker();
               }
               else
               {
                  std::cout << "Could not start the DID ticker thread, ROE behavior is not enabled!" << std::endl;
                  ack = TEST_NEG_ACK;
               }

               send( new_socket, &ack, sizeof( ack ), 0 );
               std::cout << "Acknowledgment Sent" << std::endl;
            }
            else if( CommandTypes::enDisableROEUpdates == updateInfo.commandType )
            {
               std::cout << "DisableROEUpdates via TCP/IP called" << std::endl;
               ack = TEST_POS_ACK;

               if( m_responseOnEventTestHelper.isEnabled() )
               {
                  m_responseOnEventTestHelper.stop();
               }
               else
               {
                  std::cout << "ROE behavior not enabled, nothing to stop..." << std::endl;
               }

               send( new_socket, &ack, sizeof( ack ), 0 );
               std::cout << "Acknowledgment Sent" << std::endl;
            }
            else
            {
               std::cout << "received cmd : " << static_cast<std::uint32_t>( updateInfo.commandType ) << std::endl;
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
      m_responseOnEventTestHelper.clear();
      std::cout << "Stopped tcp thread" << std::endl;
   }

   template<class resType>
   bool getResponseValue( resType& f_responseValue_r, ara::diag::CancellationHandler* f_cancellationHandler_p = nullptr )
   {
      bool     isPosResp = false;
      uint16_t vec_size  = static_cast<uint16_t>( appResultSequence.size() );

      if( index_count >= vec_size * repetition )
      {    // Feature: if the index is bigger than sample size, the value then return PosResp
         isPosResp = true;
      }
      else
      {
         f_responseValue_r = (resType) appResultSequence[index_count % vec_size];
         isPosResp         = ( f_responseValue_r == (resType) 0 );
      }

      if( isTimeoutActive )
      {
         isTimeoutActive = false;

         // if the request won't be cancelled just use the timeOut value (to not introduce extra processing and possibly increase the total NRC78 count)
         if( ( nullptr == f_cancellationHandler_p ) || ( !m_isCancelExpected ) )
         {
            std::this_thread::sleep_for( std::chrono::milliseconds( timeOut ) );
         }
         else
         {
            constexpr uint32_t granularity { 100 }; // 100ms
            uint32_t const     timeoutCycles { timeOut / granularity };
            uint32_t const     remainingTimeoutTime { timeOut % granularity };

            // first sleep for remainingTimeoutTime [ms]
            std::this_thread::sleep_for( std::chrono::milliseconds( remainingTimeoutTime ) );

            // Now sleep in a loop for granularity [ms] times
            // Before each sleep check if the routine was canceled.
            // If the routine was canceled, then the delay must end.
            // Therefore the loop will be left in this case.
            for(uint32_t i { 0U }; i < timeoutCycles; ++i)
            {
               if( f_cancellationHandler_p->IsCanceled() )
               {
                  std::cout << "cancelation detected, interrupting the delay" << std::endl;
                  break;
               }
               std::this_thread::sleep_for( std::chrono::milliseconds( granularity ) );
            }
         }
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
         *i = ara::core::Byte( value.at( i - first_idx ) );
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

   ResponseOnEventTestHelper& getROETestHelper()
   {
      return m_responseOnEventTestHelper;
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
   uint32_t               m_ID;
   std::vector<ISubject*> m_Subjects;
   std::vector<uint8_t>   m_DiagnosticConversationValues;
   std::vector<uint8_t>   m_CancellationValues;
   std::string            m_sessionShortName;
   std::string            m_DiagnosticConversationIdentifierStr;

   std::map<std::string, std::vector<std::vector<uint8_t>>> elementDataMap;       // Mapping between service instance ID and response data
   std::vector<uint8_t>                                     appResultSequence;    // sequence of expected response, e.g., Positive Response, General Rejected and Service not supported
   uint32_t                                                 timeOut;
   uint32_t                                                 repetition;
   uint16_t                                                 index_count = 0;
   std::thread                                              tcpServerThread;
   static std::shared_ptr<TestAppHelper>                    mpInstance;
   char                                                     m_jsonFile[65536];
   uint32_t                                                 m_jsonFileSize  = 0;
   bool                                                     isTimeoutActive = false;
   ResponseOnEventTestHelper                                m_responseOnEventTestHelper;
   bool                                                     m_isCancelExpected { false };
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

#endif // TESTS_APPS_RBDIAG_UDSSERVICES_TEST_APP_SRC_TESTAPPS_FILEPARSER_HPP_INCLUDED
