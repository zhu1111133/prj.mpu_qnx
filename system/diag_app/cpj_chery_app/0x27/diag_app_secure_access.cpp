//! @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "ara/diag/diag_uds_nrc_error_domain.h"
//#include "TestApps_fileParser.h"
#include <algorithm>
#include <ara/core/promise.h>
#include <iostream>
#include <diag_app_secure_access.h>
#include "diag_app_ipc.h"

namespace ara {
namespace diag {
namespace swc1 {

SecurityAccessAppl::SecurityAccessAppl( ara::core::String context )
   : SecurityAccess(ara::core::InstanceSpecifier(ara::core::String(context) + "/diag_app_ApplicationComponent/PPortPrototype_SecaLvl1"))
{
   m_getSeedCalled = 0U;
}

SecurityAccessAppl::~SecurityAccessAppl()
{
}

ara::core::Future<ara::core::Span<std::uint8_t>> SecurityAccessAppl::GetSeed( ara::core::Span<const std::uint8_t> security_access_data_record,
                                                                              const ara::diag::MetaInfo&          meta_info,
                                                                              ara::diag::CancellationHandler      cancellation_handler )
{
   std::ignore = security_access_data_record;
   std::ignore = meta_info;
   std::ignore = cancellation_handler;
   
   ara::core::Promise<ara::core::Span<std::uint8_t>, ara::core::ErrorCode> promise {};

   m_getSeedCalled = 1U;

   const uint8_t subfunc_to_request = SEC_LEVEL1_SUBFUN_01;
   std::vector<uint8_t> request_msg;
   
   request_msg.push_back(SID_SECURITY_ACCESS);
   request_msg.push_back(static_cast<uint8_t>(subfunc_to_request));

   std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE); 
   int result = ipc_request_response(request_msg, response_msg);

   m_OEMSeed = {response_msg[2], response_msg[3]}; 

   ara::core::Span<std::uint8_t> getSeed_output( m_OEMSeed.data(), m_OEMSeed.size() );
   
   if (result > 0 && response_msg[ARRAY_INDEX_0] == POS_RESP_SECURITY_ACCESS)
   {
      promise.set_value(getSeed_output);
   } 
   else 
   {
      promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
   }

   return promise.get_future();
}

ara::core::Future<KeyCompareResultType> SecurityAccessAppl::CompareKey( ara::core::Span<const std::uint8_t> key,
                                                                        const ara::diag::MetaInfo&          meta_info,
                                                                        ara::diag::CancellationHandler      cancellation_handler )
{
   std::ignore = meta_info;
   std::ignore = cancellation_handler;

   ara::core::Promise<KeyCompareResultType, ara::core::ErrorCode> promise {};

   if( 0U == m_getSeedCalled )
   {
      std::cout << "Request ComapareKey: wrong sequence." << std::endl;
      promise.SetError( ara::diag::DiagUdsNrcErrc::kRequestSequenceError );
   }
   else
   {
      // Unlocking the server
      const uint8_t subfunc_to_request = SEC_LEVEL1_SUBFUN_02;
      std::vector<uint8_t> request_msg;
      std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE);

      request_msg.push_back(SID_SECURITY_ACCESS);
      request_msg.push_back(subfunc_to_request);
      request_msg.push_back(key[0]);
      request_msg.push_back(key[1]);

      int result = ipc_request_response(request_msg, response_msg);

      if (result > 0 && response_msg[ARRAY_INDEX_0] == POS_RESP_SECURITY_ACCESS && response_msg[ARRAY_INDEX_1] == subfunc_to_request)
      {
         promise.set_value( KeyCompareResultType::kKeyValid );
      } 
      else 
      {
         promise.set_value( KeyCompareResultType::kKeyInvalid );
      }

      m_getSeedCalled = 0U;
   }

   return promise.get_future();
}


SecurityAccessProg::SecurityAccessProg( ara::core::String context )
   : SecurityAccess(ara::core::InstanceSpecifier(ara::core::String(context) + "/diag_app_ApplicationComponent/PPortPrototype_SecaLvl11"))
{
   m_getSeedCalled_Lev11 = 0U;
}

SecurityAccessProg::~SecurityAccessProg()
{
}

ara::core::Future<ara::core::Span<std::uint8_t>> SecurityAccessProg::GetSeed( ara::core::Span<const std::uint8_t> security_access_data_record,
                                                                              const ara::diag::MetaInfo&          meta_info,
                                                                              ara::diag::CancellationHandler      cancellation_handler )
{
   std::ignore = security_access_data_record;
   std::ignore = meta_info;
   std::ignore = cancellation_handler;
   
   ara::core::Promise<ara::core::Span<std::uint8_t>, ara::core::ErrorCode> promise {};

   m_getSeedCalled_Lev11 = 1U;

   //const uint8_t subfunc_to_request = SEC_LEVEL1_SUBFUN_01;
   //std::vector<uint8_t> request_msg;
   
   //request_msg.push_back(SID_SECURITY_ACCESS);
   //request_msg.push_back(static_cast<uint8_t>(subfunc_to_request));

   //std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE); 
   //int result = ipc_request_response(request_msg, response_msg);

   //m_OEMSeed_Lev11 = {response_msg[2], response_msg[3]}; 
   m_OEMSeed_Lev11 = std::vector<uint8_t>(16, 0);

   ara::core::Span<std::uint8_t> getSeed_output( m_OEMSeed_Lev11.data(), m_OEMSeed_Lev11.size() );
   
   //if (result > 0 && response_msg[ARRAY_INDEX_0] == POS_RESP_SECURITY_ACCESS)
   //{
      promise.set_value(getSeed_output);
   //} 
   //else 
   //{
      //promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
   //}

   return promise.get_future();
}

ara::core::Future<KeyCompareResultType> SecurityAccessProg::CompareKey( ara::core::Span<const std::uint8_t> key,
                                                                        const ara::diag::MetaInfo&          meta_info,
                                                                        ara::diag::CancellationHandler      cancellation_handler )
{
   std::ignore = meta_info;
   std::ignore = cancellation_handler;

   ara::core::Promise<KeyCompareResultType, ara::core::ErrorCode> promise {};

   if( 0U == m_getSeedCalled_Lev11 )
   {
      std::cout << "Request ComapareKey: wrong sequence." << std::endl;
      promise.SetError( ara::diag::DiagUdsNrcErrc::kRequestSequenceError );
   }
   else
   {
      // Unlocking the server
      //const uint8_t subfunc_to_request = SEC_LEVEL1_SUBFUN_02;
      //std::vector<uint8_t> request_msg;
      //std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE);

      //request_msg.push_back(SID_SECURITY_ACCESS);
      //request_msg.push_back(subfunc_to_request);
      //request_msg.push_back(key[0]);
      //request_msg.push_back(key[1]);

      //int result = ipc_request_response(request_msg, response_msg);

      //if (result > 0 && response_msg[ARRAY_INDEX_0] == POS_RESP_SECURITY_ACCESS && response_msg[ARRAY_INDEX_1] == subfunc_to_request)
      //{
         promise.set_value( KeyCompareResultType::kKeyValid );
      //} 
      //else 
      //{
         //promise.set_value( KeyCompareResultType::kKeyInvalid );
      //}

      m_getSeedCalled_Lev11 = 0U;
   }

   return promise.get_future();
}



} // namespace swc1
} // namespace diag
} // namespace ara
