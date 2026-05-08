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

// PRQA S 2009 # context passed by const reference - cannot use Span/StringView here as SecurityAccess requires String
SecurityAccessAppl::SecurityAccessAppl( const ara::core::String& context )
   : SecurityAccess{ara::core::InstanceSpecifier(context + "/diag_app_ApplicationComponent/PPortPrototype_SecaLvl1")},
     m_OEMSeed{},
     m_OEMKey{}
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

   const uint8_t subfunc_to_request = diagapp::SEC_LEVEL1_SUBFUN_01;
   std::vector<uint8_t> request_msg;
   
   request_msg.push_back(diagapp::SID_SECURITY_ACCESS);
   request_msg.push_back(static_cast<uint8_t>(subfunc_to_request));

   std::vector<uint8_t> response_msg(diagapp::MAX_RESP_BUFFER_SIZE); 
   const int32_t result = diagapp::ipc_diag_request_response(request_msg, response_msg);

   m_OEMSeed.assign(&response_msg[diagapp::ARRAY_INDEX_2], &response_msg[diagapp::ARRAY_INDEX_2 + SEEDKEY_LENGTH]);

   const ara::core::Span<std::uint8_t> getSeed_output( m_OEMSeed.data(), m_OEMSeed.size() );
   
   if (result > 0 && response_msg[diagapp::ARRAY_INDEX_0] == diagapp::POS_RESP_SECURITY_ACCESS)
   {
      promise.set_value(getSeed_output);
   } 
   else if (result > 0 && response_msg[diagapp::ARRAY_INDEX_0] == diagapp::NEG_RESP) 
   {
      promise.SetError(ara::core::ErrorCode(static_cast<ara::diag::DiagUdsNrcErrc>(response_msg[diagapp::ARRAY_INDEX_2])));
   }
   else 
   {
      promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
   }

   return promise.get_future();
}

// PRQA S 2008  3 # this function parameter (cancellationHandler) is defined by VRTE code gen, can't modify
ara::core::Future<KeyCompareResultType> SecurityAccessAppl::CompareKey( ara::core::Span<const std::uint8_t> key,
                                                                        const ara::diag::MetaInfo&          meta_info,
                                                                        ara::diag::CancellationHandler      cancellation_handler )
{
   std::ignore = meta_info;
   std::ignore = cancellation_handler;

   ara::core::Promise<KeyCompareResultType, ara::core::ErrorCode> promise {};

   // Unlocking the server
   const uint8_t subfunc_to_request = diagapp::SEC_LEVEL1_SUBFUN_02;
   std::vector<uint8_t> request_msg;
   std::vector<uint8_t> response_msg(diagapp::MAX_RESP_BUFFER_SIZE);

   request_msg.push_back(diagapp::SID_SECURITY_ACCESS);
   request_msg.push_back(subfunc_to_request);
   static_cast<void>(request_msg.insert(request_msg.cend(),&key[0],&key[SEEDKEY_LENGTH]));

   const int32_t result = diagapp::ipc_diag_request_response(request_msg, response_msg);

   if ((result > 0) && (response_msg[diagapp::ARRAY_INDEX_0] == diagapp::POS_RESP_SECURITY_ACCESS) && (response_msg[diagapp::ARRAY_INDEX_1] == subfunc_to_request))
   {
      promise.set_value( KeyCompareResultType::kKeyValid );
   }
   else if ((result > 0) && (response_msg[diagapp::ARRAY_INDEX_0] == diagapp::NEG_RESP) && (response_msg[diagapp::ARRAY_INDEX_1] == diagapp::SID_SECURITY_ACCESS) 
            && (response_msg[diagapp::ARRAY_INDEX_2] == diagapp::SEC_NRC_INVALID_KEY))
   {
      promise.set_value( KeyCompareResultType::kKeyInvalid );
   }
   else if (result > 0 && response_msg[diagapp::ARRAY_INDEX_0] == diagapp::NEG_RESP) 
   {
      promise.SetError(ara::core::ErrorCode(static_cast<ara::diag::DiagUdsNrcErrc>(response_msg[diagapp::ARRAY_INDEX_2])));
   }
   else 
   {
      promise.SetError(ara::core::ErrorCode(ara::diag::DiagUdsNrcErrc::kConditionsNotCorrect));
   }

   return promise.get_future();
}

} // namespace swc1
} // namespace diag
} // namespace ara
