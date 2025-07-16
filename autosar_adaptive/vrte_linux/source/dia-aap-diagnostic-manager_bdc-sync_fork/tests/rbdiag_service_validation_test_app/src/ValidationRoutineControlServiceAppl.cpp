/*!
 * \file
 *
 * \brief      Test For Service Validation
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    tests/rbdiag_service_validation_test_app
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */

#include "ValidationRoutineControlServiceAppl.h"
#include <ara/core/promise.h>
#include <iostream>
#include "ara/diag/diag_uds_nrc_error_domain.h"

namespace ara {

namespace diag {

namespace swc1 {

constexpr uint8_t TESTCASE1 = 0x01U; // ManufacturerValidation is rejected with NRC=kTemperatureTooHigh, SupplierValidation is rejected with NRC=kTemperatureTooLow.
constexpr uint8_t TESTCASE2 = 0x02U; // ManufacturerValidation is accepted with positive response code,  SupplierValidation is rejected with NRC=kTemperatureTooLow.
constexpr uint8_t TESTCASE3 = 0x03U; // ManufacturerValidation is rejected with NRC=kNoProcessingNoResponse.
constexpr uint8_t TESTCASE4 = 0x04U; // ManufacturerValidation is accepted with positive response code,  SupplierValidation is rejected with NRC=kNoProcessingNoResponse.
constexpr uint8_t TESTCASE5 = 0x05U; // ManufacturerValidation is rejected with timeout.
constexpr uint8_t TESTCASE6 = 0x06U; // ManufacturerValidation is accepted with positive response code,  SupplierValidation is rejected with timeout.


ValidationRoutineControlServiceAppl::ValidationRoutineControlServiceAppl( ara::core::String context )
   : GenericRoutine( ara::core::InstanceSpecifier( ara::core::String( context ) ) )
{
}

ValidationRoutineControlServiceAppl::ValidationRoutineControlServiceAppl( ara::core::String context, std::shared_ptr<ara::diag::swc1::ServiceValidationAppl> f_manufacturerServiceValidationAppl_sp, std::shared_ptr<ara::diag::swc1::ServiceValidationAppl> f_supplierServiceValidationAppl_sp )
   : GenericRoutine( ara::core::InstanceSpecifier( ara::core::String( context ) ) ),
     m_manufacturerServiceValidationAppl_sp( f_manufacturerServiceValidationAppl_sp ),
     m_supplierServiceValidationAppl_sp( f_supplierServiceValidationAppl_sp )
{
}

ValidationRoutineControlServiceAppl::~ValidationRoutineControlServiceAppl()
{
}

ara::core::Future<ara::diag::GenericRoutine::OperationOutput> ValidationRoutineControlServiceAppl::Start(
   std::uint16_t routineId, ara::core::Span<const std::uint8_t> requestData, const ara::diag::MetaInfo&,
   ara::diag::CancellationHandler )
{
   std::cout << "ValidationRoutineControlServiceAppl::Start RID: 0x" << std::hex << routineId << std::dec << std::endl;

   ara::core::Promise<ara::diag::GenericRoutine::OperationOutput, ara::core::ErrorCode> promise;
   ara::diag::GenericRoutine::OperationOutput                                           operationOutput;

   m_manufacturerServiceValidationAppl_sp->Initialize();
   m_supplierServiceValidationAppl_sp->Initialize();

   if( 0 == requestData.size() )
   {
      std::cout << "ValidationRoutineControlServiceAppl::Start ERROR: option records are empty for start routine of 0x" << std::hex << routineId
                << std::endl;
      std::cout << "ValidationRoutineControlServiceAppl::Start RID : negative response = 0x" << std::hex
                << static_cast<uint16_t>( ara::diag::DiagUdsNrcErrc::kRequestOutOfRange ) << std::endl;
      promise.SetError( ara::diag::DiagUdsNrcErrc::kRequestOutOfRange );

      return promise.get_future();
   }

   operationOutput.responseData.clear();
   operationOutput.responseData = { { 0x00 } };
   std::cout << "ValidationRoutineControlServiceAppl::Start Routine is started successfully. TestCase 0x" << std::hex
             << static_cast<int>( requestData[0] ) << std::endl;
   switch( requestData[0] )
   {
      case TESTCASE1:
         m_manufacturerServiceValidationAppl_sp->SetTestCase( validationBehaviour::kTemperatureTooHigh );
         m_supplierServiceValidationAppl_sp->SetTestCase( validationBehaviour::kTemperatureTooLow );
         break;

      case TESTCASE2:
         m_manufacturerServiceValidationAppl_sp->SetTestCase( validationBehaviour::kPositive );
         m_supplierServiceValidationAppl_sp->SetTestCase( validationBehaviour::kTemperatureTooLow );
         break;

      case TESTCASE3:
         m_manufacturerServiceValidationAppl_sp->SetTestCase( validationBehaviour::kNoProcessingNoResponse );
         m_supplierServiceValidationAppl_sp->SetTestCase( validationBehaviour::kPositive );
         break;

      case TESTCASE4:
         m_manufacturerServiceValidationAppl_sp->SetTestCase( validationBehaviour::kPositive );
         m_supplierServiceValidationAppl_sp->SetTestCase( validationBehaviour::kNoProcessingNoResponse );
         break;

      case TESTCASE5:
         m_manufacturerServiceValidationAppl_sp->SetTestCase( validationBehaviour::kTimeout );
         m_supplierServiceValidationAppl_sp->SetTestCase( validationBehaviour::kPositive );
         break;

      case TESTCASE6:
         m_manufacturerServiceValidationAppl_sp->SetTestCase( validationBehaviour::kPositive );
         m_supplierServiceValidationAppl_sp->SetTestCase( validationBehaviour::kTimeout );
         break;

      default:
         m_manufacturerServiceValidationAppl_sp->SetTestCase( validationBehaviour::kPositive );
         m_supplierServiceValidationAppl_sp->SetTestCase( validationBehaviour::kPositive );
         break;
   }
   promise.set_value( operationOutput );

   return promise.get_future();
}

ara::core::Future<ara::diag::GenericRoutine::OperationOutput> ValidationRoutineControlServiceAppl::RequestResults(
   std::uint16_t routineId, ara::core::Span<const std::uint8_t>, const ara::diag::MetaInfo&,
   ara::diag::CancellationHandler )
{
   std::cout << "ValidationRoutineControlServiceAppl::RequestResults RID: 0x" << std::hex << routineId << std::dec << std::endl;

   ara::core::Promise<ara::diag::GenericRoutine::OperationOutput, ara::core::ErrorCode> promise;
   ara::diag::GenericRoutine::OperationOutput                                           operationOutput;

   operationOutput.responseData.clear();
   uint8_t manufacturerConfirmationResult = m_manufacturerServiceValidationAppl_sp->GetConfirmationResult();
   uint8_t supplierConfirmationResult     = m_supplierServiceValidationAppl_sp->GetConfirmationResult();

   operationOutput.responseData = { { manufacturerConfirmationResult, supplierConfirmationResult } };

   std::cout << "ValidationRoutineControlServiceAppl::RequestResults OK: request routine result is called successfully. response data 0x" << std::hex
             << static_cast<int>( manufacturerConfirmationResult ) << "," << static_cast<int>( supplierConfirmationResult ) << std::endl;
   promise.set_value( operationOutput );

   return promise.get_future();
}

} // namespace swc1

} // namespace diag

} // namespace ara
