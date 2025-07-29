//! @copyright 2018-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "ServiceValidationApp.h"
#include "ara/diag/diag_uds_nrc_error_domain.h"
#include <ara/core/promise.h>
#include <MetaInfoUtil.h>

#include <chrono>
#include <sstream>
#include <thread>

namespace ara {

namespace diag {

namespace swc1 {

constexpr validationBehaviour TESTCASE_INITDATA           = validationBehaviour::kPositive;
constexpr uint8_t             CONFIRMATIONRESULT_INITDATA = 0xFFU;

ServiceValidationAppl::ServiceValidationAppl( ara::core::String context )
   : ServiceValidation( ara::core::InstanceSpecifier( ara::core::StringView( context ) ) ),
     m_instanceSpecifier( context )
{
}

ServiceValidationAppl::~ServiceValidationAppl()
{
}

ara::core::Future<void> ServiceValidationAppl::Validate( ara::core::Span<const std::uint8_t> requestData, const ara::diag::MetaInfo& meta_info )
{
   std::cout << "ServiceValidationAppl::Validate received" << std::endl;
   std::cout << "ServiceValidationAppl::Validate requestData: " << requestData.size() << " BYTE: " << std::hex;

   auto testerAddress = meta_info.GetValue( "kSA" ).value_or( ara::core::String {} );

   std::cout << "ServiceValidationAppl::Validate - Tester Source Address : " << testerAddress << std::endl;

   ara::diag::swc1::MetaInfoUtil::setMetaInfoOfLastUdsRequest( meta_info );

   std::stringstream outString;

   outString << "ServiceValidationAppl::Validate MetaInfo: " << ara::diag::swc1::MetaInfoUtil::getMetaInfoOfLastUdsRequest() << " received!";
   std::cout << outString.str().c_str() << std::endl;

   m_isValidateCalledByRoutine = false;

   for( auto byte : requestData )
   {
      std::cout << "0x" << (int) byte << std::hex << ",";
   }
   std::cout << std::endl;

   ara::core::Promise<void, ara::core::ErrorCode> promise;

   if( ( requestData[0] == 0x10 ) && ( requestData[1] == 0x02 ) && ( m_instanceSpecifier == "RbdiagServiceValidationTestApp/RootSwComponentPrototype_0/supplierValidation/validation" ) )
   {
      std::cout << "ServiceValidationAppl:Application sleeping for 30s when 10 02 is received." << std::endl;
      std::this_thread::sleep_for( std::chrono::milliseconds( 30000 ) );//sleep for 30s to simulate the behaviour of WAVE3.
      promise.set_value();

      return promise.get_future();
   }

   // not to update confirmation status when validation is called by set test case or get test result
   if( requestData[0] == 0x31U && requestData[2] == 0xF0U && requestData[3] == 0x0CU )
   {
      SetTestCase( TESTCASE_INITDATA );
      m_isValidateCalledByRoutine = true;

      // Return positive when validation is called for RoutineControl RequestResult getting Service Validation result
      if( requestData[1] == 0x03U )
      {
         std::cout << "ServiceValidationAppl::Validation not needed for RoutineControl RequestResult" << std::endl;
         promise.set_value();

         return promise.get_future();
      }
   }

   switch( GetTestCase() )
   {
      case validationBehaviour::kTemperatureTooHigh:
         std::cout << "TESTCASE1" << std::endl;
         std::cout << "ServiceValidationAppl::Validate return negative response with kTemperatureTooHigh" << std::endl;
         promise.SetError( ara::diag::DiagUdsNrcErrc::kTemperatureTooHigh );
         break;

      case validationBehaviour::kTemperatureTooLow:
         std::cout << "TESTCASE2" << std::endl;
         std::cout << "ServiceValidationAppl::Validate return negative response with kTemperatureTooHigh" << std::endl;
         promise.SetError( ara::diag::DiagUdsNrcErrc::kTemperatureTooLow );
         break;

      case validationBehaviour::kNoProcessingNoResponse:
         std::cout << "TESTCASE3" << std::endl;
         std::cout << "ServiceValidationAppl::Validate return negative response with kNoProcessingNoResponse" << std::endl;
         promise.SetError( ara::diag::DiagUdsNrcErrc::kNoProcessingNoResponse );
         break;

      case validationBehaviour::kTimeout:
         std::cout << "TESTCASE4" << std::endl;
         std::cout << "ServiceValidationAppl::Validate wait until timeout occurs in dm" << std::endl;
         SetTestCase( TESTCASE_INITDATA );
         std::this_thread::sleep_for( std::chrono::milliseconds( 700 ) );
         break;

      default:
         std::cout << "ServiceValidationAppl::Validate other case return positive response" << std::endl;
         promise.set_value();
         break;
   }
   SetTestCase( TESTCASE_INITDATA );

   return promise.get_future();
}

ara::core::Future<void> ServiceValidationAppl::Confirmation( ara::diag::ConfirmationStatusType status, const ara::diag::MetaInfo& meta_info )
{
   std::cout << "ServiceValidationAppl::Confirmation received status " << std::hex << static_cast<int>( status ) << std::endl;

   auto testerAddress = meta_info.GetValue( "kSA" ).value_or( ara::core::String {} );

   std::cout << "ServiceValidationAppl::Confirmation - Tester Source Address : " << testerAddress << std::endl;

   ara::diag::swc1::MetaInfoUtil::setMetaInfoOfLastUdsRequest( meta_info );
   std::stringstream outString;

   outString << "ServiceValidationAppl::Confirmation MetaInfo: " << ara::diag::swc1::MetaInfoUtil::getMetaInfoOfLastUdsRequest() << " received!";
   std::cout << outString.str().c_str() << std::endl;

   // update confirmationresult only when service validation test is done
   if( !m_isValidateCalledByRoutine )
   {
      SetConfirmationResult( static_cast<uint8_t>( status ) );
   }
   ara::core::Promise<void, ara::core::ErrorCode> promise;

   promise.set_value();

   return promise.get_future();
}

void ServiceValidationAppl::Initialize()
{
   m_TestCase           = TESTCASE_INITDATA;
   m_ConfirmationResult = CONFIRMATIONRESULT_INITDATA;
}

} // namespace swc1

} // namespace diag

} // namespace ara
