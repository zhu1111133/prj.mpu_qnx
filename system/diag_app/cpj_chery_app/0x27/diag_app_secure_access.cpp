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
   std::cout << "[INFO] SecurityAccessAppl constructor called" << std::endl;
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
   std::cout << "[INFO] SecurityAccessAppl GetSeed called" << std::endl;

   m_OEMSeed = std::vector<uint8_t>(16, 0);

   ara::core::Span<std::uint8_t> getSeed_output( m_OEMSeed.data(), m_OEMSeed.size() );

   promise.set_value(getSeed_output);

   return promise.get_future();
}

ara::core::Future<KeyCompareResultType> SecurityAccessAppl::CompareKey( ara::core::Span<const std::uint8_t> key,
                                                                        const ara::diag::MetaInfo&          meta_info,
                                                                        ara::diag::CancellationHandler      cancellation_handler )
{
   std::ignore = meta_info;
   std::ignore = cancellation_handler;

   ara::core::Promise<KeyCompareResultType, ara::core::ErrorCode> promise {};
   std::cout << "[INFO] SecurityAccessAppl CompareKey called" << std::endl;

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

      std::cout << "[INFO] SecurityAccessAppl CompareKey response kKeyValid" << std::endl;
      promise.set_value( KeyCompareResultType::kKeyValid );

      m_getSeedCalled = 0U;
   }

   return promise.get_future();
}


SecurityAccessProg::SecurityAccessProg( ara::core::String context )
   : SecurityAccess(ara::core::InstanceSpecifier(ara::core::String(context) + "/diag_app_ApplicationComponent/PPortPrototype_SecaLvl3"))
{
   std::cout << "[INFO] SecurityAccessProg constructor called" << std::endl;
   m_getSeedCalled_Lev3 = 0U;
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
   std::cout << "[INFO] SecurityAccessProg GetSeed called" << std::endl;
   ara::core::Promise<ara::core::Span<std::uint8_t>, ara::core::ErrorCode> promise {};

   m_getSeedCalled_Lev3 = 1U;

   m_OEMSeed_Lev3 = std::vector<uint8_t>(16, 0);

   ara::core::Span<std::uint8_t> getSeed_output( m_OEMSeed_Lev3.data(), m_OEMSeed_Lev3.size() );

   promise.set_value(getSeed_output);

   return promise.get_future();
}

ara::core::Future<KeyCompareResultType> SecurityAccessProg::CompareKey( ara::core::Span<const std::uint8_t> key,
                                                                        const ara::diag::MetaInfo&          meta_info,
                                                                        ara::diag::CancellationHandler      cancellation_handler )
{
   std::ignore = meta_info;
   std::ignore = cancellation_handler;

   ara::core::Promise<KeyCompareResultType, ara::core::ErrorCode> promise {};

   std::cout << "[INFO] SecurityAccessProg CompareKey called" << std::endl;

   if( 0U == m_getSeedCalled_Lev3 )
   {
      std::cout << "Request ComapareKey: wrong sequence." << std::endl;
      promise.SetError( ara::diag::DiagUdsNrcErrc::kRequestSequenceError );
   }
   else
   {
      std::cout << "[INFO] SecurityAccessProg CompareKey response kKeyValid" << std::endl;
      promise.set_value( KeyCompareResultType::kKeyValid );

      m_getSeedCalled_Lev3 = 0U;
   }

   return promise.get_future();
}

} // namespace swc1
} // namespace diag
} // namespace ara
