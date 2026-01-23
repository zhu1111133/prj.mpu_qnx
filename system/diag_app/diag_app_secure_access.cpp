//! @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "ara/diag/diag_uds_nrc_error_domain.h"
//#include "TestApps_fileParser.h"
#include <algorithm>
#include <ara/core/promise.h>
#include <iostream>
#include <diag_app_secure_access.h>

namespace ara {
namespace diag {
namespace swc1 {

SecurityAccessAppl::SecurityAccessAppl( ara::core::String context )
   : SecurityAccess(ara::core::InstanceSpecifier(ara::core::String(context) + "/pSecAccOEUK"))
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
   (void) security_access_data_record;
   (void) meta_info;

   std::cout << "SecurityAccessAppl: Request GetSeed received \n" << std::endl;

   auto testerAddress = meta_info.GetValue( "kSA" ).value_or( ara::core::String {} );

   std::cout << "SecurityAccessAppl: RequestGetSeed - Tester Source Address : " << testerAddress << std::endl;
   
   ara::core::Promise<ara::core::Span<std::uint8_t>, ara::core::ErrorCode> promise {};

   m_getSeedCalled = 1U;
   m_OEMSeed = {0x36, 0x57};

   std::cout << "OEMSeedSize = " << std::dec << m_OEMSeed.size() << std::endl;
   std::cout << "Server: sending Seed" << std::endl;
   ara::core::Span<std::uint8_t> getSeed_output( m_OEMSeed.data(), m_OEMSeed.size() );
   int                           i { 0 };

   for( const auto& elem : getSeed_output )
   {
      std::cout << " seed[ " << std::dec << i << " ]: 0x" << std::hex << static_cast<int>( elem ) << std::endl;
      ++i;
   }
   promise.set_value( getSeed_output );

   return promise.get_future();
}

ara::core::Future<KeyCompareResultType> SecurityAccessAppl::CompareKey( ara::core::Span<const std::uint8_t> key,
                                                                        const ara::diag::MetaInfo&          meta_info,
                                                                        ara::diag::CancellationHandler      cancellation_handler )
{
   std::cout << "SecurityAccessAppl: Request CompareKey received \n" << std::endl;

   auto testerAddress = meta_info.GetValue( "kSA" ).value_or( ara::core::String {} );

   std::cout << "SecurityAccessAppl: RequestCompareKey - Tester Source Address: " << testerAddress << std::endl;
   //ara::diag::swc1::MetaInfoUtil::setMetaInfoOfLastUdsRequest( meta_info );

   ara::core::Promise<KeyCompareResultType, ara::core::ErrorCode> promise {};

   if( 0U == m_getSeedCalled )
   {
      std::cout << "Request ComapareKey: wrong sequence." << std::endl;
      promise.SetError( ara::diag::DiagUdsNrcErrc::kRequestSequenceError );
   }
   else
   {
      bool unlock = true;

      // check whether the key given is equal to the key calculated in the server side.
      if( !std::equal( key.begin(), key.end(), m_OEMKey.begin(), m_OEMKey.end() ) )
      {
         unlock = false;
      }

      if( unlock )
      {
         // Unlocking the server
         std::cout << " Unlocking the server... \n";

         // Value returned
         promise.set_value( KeyCompareResultType::kKeyValid );
         m_getSeedCalled = 0U;
      }
      else
      {
         std::cout << " key comparison failed, locking the server... \n";
         // Setting ErrorCode in the answer
         promise.set_value( KeyCompareResultType::kKeyInvalid );
         std::cout << " Unlocking failed: wrong key ... \n";
      }
   }
   return promise.get_future();
}

} // namespace swc1
} // namespace diag
} // namespace ara
