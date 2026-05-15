//! @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "ara/diag/diag_uds_nrc_error_domain.h"
//#include "TestApps_fileParser.h"
#include <algorithm>
#include <ara/core/promise.h>
#include <iostream>
#include <diag_app_secure_access.h>
#include "diag_app_ipc.h"

using diagapp::SEC_LEVEL2_SUBFUN_03;
using diagapp::SEC_LEVEL2_SUBFUN_04;
using diagapp::SID_SECURITY_ACCESS;
using diagapp::MAX_RESP_BUFFER_SIZE;
using diagapp::ARRAY_INDEX_0;
using diagapp::ARRAY_INDEX_1;
using diagapp::ARRAY_INDEX_2;
using diagapp::POS_RESP_SECURITY_ACCESS;

namespace ara {
namespace diag {
namespace swc1 {

SecurityAccessAppl::SecurityAccessAppl( ara::core::String context )
   : SecurityAccess(ara::core::InstanceSpecifier(ara::core::String(context) + "/diag_app_ApplicationComponent/PPortPrototype_SecaLvl2"))
   , m_OEMSeed{}
   , m_OEMKey{}
   , m_getSeedCalled{0U}
{
}


// PRQA S 2008  3 # this function parameter (cancellationHandler) is defined by VRTE code gen, can't modify

ara::core::Future<ara::core::Span<std::uint8_t>> SecurityAccessAppl::GetSeed( ara::core::Span<const std::uint8_t> security_access_data_record,
                                                                              const ara::diag::MetaInfo&          meta_info,
                                                                              ara::diag::CancellationHandler      cancellation_handler )
{
   std::ignore = security_access_data_record;
   std::ignore = meta_info;
   std::ignore = cancellation_handler;
   
   ara::core::Promise<ara::core::Span<std::uint8_t>, ara::core::ErrorCode> promise {};

   const uint8_t subfunc_to_request = SEC_LEVEL2_SUBFUN_03;
   std::vector<uint8_t> request_msg;
   
   request_msg.push_back(SID_SECURITY_ACCESS);
   request_msg.push_back(static_cast<uint8_t>(subfunc_to_request));

   std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE); 
   const int32_t result = ipc_request_response(request_msg, response_msg);

   m_OEMSeed.assign(&response_msg[ARRAY_INDEX_2], &response_msg[ARRAY_INDEX_2 + SEEDKEY_LENGTH]);

   const ara::core::Span<std::uint8_t> getSeed_output( m_OEMSeed.data(), m_OEMSeed.size() );
   
   std::cout << "Request Seed:result" <<result<< std::endl;

   if (result > 0 && response_msg[ARRAY_INDEX_0] == POS_RESP_SECURITY_ACCESS)
   {
      std::cout << "Request Seed: 1." << std::endl;
      promise.set_value(getSeed_output);
   } 
   else 
   {
      std::cout << "Request Seed: 2." <<result<< std::endl;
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

   // Unlocking the server
   const uint8_t subfunc_to_request = SEC_LEVEL2_SUBFUN_04;
   std::vector<uint8_t> request_msg;
   std::vector<uint8_t> response_msg(MAX_RESP_BUFFER_SIZE);

   request_msg.push_back(SID_SECURITY_ACCESS);
   request_msg.push_back(subfunc_to_request);
   static_cast<void>(request_msg.insert(request_msg.cend(),&key[0],&key[SEEDKEY_LENGTH]));

   const int result = ipc_request_response(request_msg, response_msg);

   std::cout << "Compare Resp: 1." <<static_cast<unsigned int>(response_msg[ARRAY_INDEX_0])<<static_cast<unsigned int>(response_msg[ARRAY_INDEX_1])<<static_cast<unsigned int>(response_msg[ARRAY_INDEX_2])<< std::endl;
   std::cout << "Compare Resp: 2." <<result<< std::endl;

   if (result > 0 && response_msg[ARRAY_INDEX_0] == POS_RESP_SECURITY_ACCESS && response_msg[ARRAY_INDEX_1] == subfunc_to_request)
   {
      std::cout << "Compare Seed: 1." << std::endl;
      promise.set_value( KeyCompareResultType::kKeyValid );
   } 
   else 
   {
      std::cout << "Compare Seed: 2." << std::endl;
      promise.set_value( KeyCompareResultType::kKeyInvalid );
   }

   return promise.get_future();
}

} // namespace swc1
} // namespace diag
} // namespace ara
