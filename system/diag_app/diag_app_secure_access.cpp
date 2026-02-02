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
   //m_OEMSeed = {0x36, 0x57};
   //m_OEMKey = {0xC9, 0xA9};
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

   //std::cout << "SecurityAccessAppl: Request GetSeed received \n" << std::endl;

   //auto testerAddress = meta_info.GetValue( "kSA" ).value_or( ara::core::String {} );

   //std::cout << "SecurityAccessAppl: RequestGetSeed - Tester Source Address : " << testerAddress << std::endl;
   
   ara::core::Promise<ara::core::Span<std::uint8_t>, ara::core::ErrorCode> promise {};

   m_getSeedCalled = 1U;

   std::cout << "OEMSeedSize = " << std::dec << m_OEMSeed.size() << std::endl;
   std::cout << "Server: sending Seed" << std::endl;
   ara::core::Span<std::uint8_t> getSeed_output( m_OEMSeed.data(), m_OEMSeed.size() );
   int                           i { 0 };

   for( const auto& elem : getSeed_output )
   {
      std::cout << " seed[ " << std::dec << i << " ]: 0x" << std::hex << static_cast<int>( elem ) << std::endl;
      ++i;
   }

    const uint8_t subfunc_to_request = SEC_LEVEL1_SUBFUN_01;
    std::vector<uint8_t> request_msg;

    request_msg.push_back(SID_SECURITY_ACCESS); // SID
    request_msg.push_back(static_cast<uint8_t>(subfunc_to_request));

    std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE); 

    int result = ipc_request_response(request_msg, response_msg);


   if (result > 0 && response_msg[ARRAY_INDEX_0] == POS_RESP_SECURITY_ACCESS) 
   {
      // Store 2 bytes from response_msg as output
      std::array<uint8_t, 2> output = {response_msg[ARRAY_INDEX_2], response_msg[ARRAY_INDEX_3]};
      promise.set_value(ara::core::Span<uint8_t>(output.data(), output.size()));
   } 
   else 
   {
      promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
   }

   //promise.set_value( getSeed_output );

   return promise.get_future();
}

ara::core::Future<KeyCompareResultType> SecurityAccessAppl::CompareKey( ara::core::Span<const std::uint8_t> key,
                                                                        const ara::diag::MetaInfo&          meta_info,
                                                                        ara::diag::CancellationHandler      cancellation_handler )
{
   std::ignore = meta_info;
   std::ignore = cancellation_handler;

   std::cout << "SecurityAccessAppl: Request CompareKey received \n" << std::endl;

   auto testerAddress = meta_info.GetValue( "kSA" ).value_or( ara::core::String {} );

   std::cout << "SecurityAccessAppl: RequestCompareKey - Tester Source Address: " << testerAddress << std::endl;

   ara::core::Promise<KeyCompareResultType, ara::core::ErrorCode> promise {};

   if( 0U == m_getSeedCalled )
   {
      std::cout << "Request ComapareKey: wrong sequence." << std::endl;
      promise.SetError( ara::diag::DiagUdsNrcErrc::kRequestSequenceError );
   }
   else
   {
      // Unlocking the server
      std::cout << " Unlocking the server... \n";

      const uint8_t subfunc_to_request = SEC_LEVEL1_SUBFUN_02;
      const uint16_t key_to_request = 0x3657;
      std::vector<uint8_t> request_msg;
      request_msg.push_back(SID_SECURITY_ACCESS);
      request_msg.push_back(subfunc_to_request);
      request_msg.push_back(static_cast<uint8_t>(key_to_request >> BITS_PER_BYTE));   
      request_msg.push_back(static_cast<uint8_t>(key_to_request & G_CONST_MASK_VALUE)); 

      std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE); 
      int result = ipc_request_response(request_msg, response_msg);


          if (result > 0 && response_msg[ARRAY_INDEX_0] == POS_RESP_SECURITY_ACCESS) 
          {
            // Pass only one index (ARRAY_INDEX_1) as KeyCompareResultType
            promise.set_value(static_cast<KeyCompareResultType>(response_msg[ARRAY_INDEX_1]));
          } 
          else 
          {
             promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
          }

      m_getSeedCalled = 0U;
   }
   return promise.get_future();
}

} // namespace swc1
} // namespace diag
} // namespace ara
