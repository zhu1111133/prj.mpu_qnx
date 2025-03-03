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

#ifndef LIBS_RB_DIAG_SRC_VALIDATIONROUTINECONTROLSERVICEAPPL_H_
#define LIBS_RB_DIAG_SRC_VALIDATIONROUTINECONTROLSERVICEAPPL_H_

#include <cstdint>
#include <ara/diag/generic_routine.h>
#include "ServiceValidationApp.h"
namespace ara {
namespace diag {
namespace swc1 {
class ValidationRoutineControlServiceAppl
   : public ara::diag::GenericRoutine
{
public:
   ValidationRoutineControlServiceAppl( ara::core::String context );

   ValidationRoutineControlServiceAppl( ara::core::String context, std::shared_ptr<ara::diag::swc1::ServiceValidationAppl> f_manufacturerServiceValidationAppl_sp, std::shared_ptr<ara::diag::swc1::ServiceValidationAppl> f_supplierServiceValidationAppl_sp );

   ~ValidationRoutineControlServiceAppl() override;

   ara::core::Future<ara::diag::GenericRoutine::OperationOutput> Start( std::uint16_t routineId, ara::core::Span<const std::uint8_t> requestData,
                                                                        const ara::diag::MetaInfo& metaInfo,
                                                                        ara::diag::CancellationHandler cancellationHandler ) override;

   ara::core::Future<ara::diag::GenericRoutine::OperationOutput> Stop( std::uint16_t routine_id,
                                                                       ara::core::Span<const std::uint8_t> request_data, const ara::diag::MetaInfo& meta_info, ara::diag::CancellationHandler cancellation_handler ) override;

   ara::core::Future<ara::diag::GenericRoutine::OperationOutput> RequestResults( std::uint16_t routineId, ara::core::Span<const std::uint8_t> requestData,
                                                                                 const ara::diag::MetaInfo& metaInfo,
                                                                                 ara::diag::CancellationHandler cancellationHandler ) override;

   void setManufacturerServiceValidationAppl( std::shared_ptr<ara::diag::swc1::ServiceValidationAppl> f_manufacturerServiceValidationAppl_sp )
   {
      m_manufacturerServiceValidationAppl_sp = f_manufacturerServiceValidationAppl_sp;
   }

   void setSupplierServiceValidationAppl( std::shared_ptr<ara::diag::swc1::ServiceValidationAppl> f_supplierServiceValidationAppl_sp )
   {
      m_supplierServiceValidationAppl_sp = f_supplierServiceValidationAppl_sp;
   }

private:
   // ServiceValidationTestData* m_ServiceValidationTestData;
   std::shared_ptr<ara::diag::swc1::ServiceValidationAppl> m_manufacturerServiceValidationAppl_sp;
   std::shared_ptr<ara::diag::swc1::ServiceValidationAppl> m_supplierServiceValidationAppl_sp;
};
} // namespace swc1
} // namespace diag
} // namespace ara
#endif // include protection
