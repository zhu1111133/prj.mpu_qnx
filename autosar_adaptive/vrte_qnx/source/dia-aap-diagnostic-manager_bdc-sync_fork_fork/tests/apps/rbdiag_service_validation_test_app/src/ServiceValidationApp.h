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
#ifndef LIBS_RB_DIAG_SRC_SERVICEVALIDATIONAPPL_H_
#define LIBS_RB_DIAG_SRC_SERVICEVALIDATIONAPPL_H_

#include <ara/diag/service_validation.h>


namespace ara {

namespace diag {

namespace swc1 {

enum class validationBehaviour : uint8_t
{
   kPositive = 0,
   kTemperatureTooHigh,
   kTemperatureTooLow,
   kTimeout,
   kNoProcessingNoResponse,
};

class ServiceValidationAppl
   : public ara::diag::ServiceValidation
{
public:
   ServiceValidationAppl( ara::core::String context );

   ~ServiceValidationAppl() override;

   void Initialize();
   ara::core::Future<void> Validate( ara::core::Span<const std::uint8_t> requestData, const ara::diag::MetaInfo& metaInfo ) override;

   ara::core::Future<void> Confirmation( ara::diag::ConfirmationStatusType status, const ara::diag::MetaInfo& metaInfo ) override;

   inline void SetTestCase( validationBehaviour testCase )
   {
      m_TestCase = testCase;
   };

   inline validationBehaviour GetTestCase()
   {
      return m_TestCase;
   };

   inline void SetConfirmationResult( uint8_t confResult )
   {
      m_ConfirmationResult = confResult;
   };

   inline uint8_t GetConfirmationResult()
   {
      return m_ConfirmationResult;
   };

private:
   ara::core::String   m_instanceSpecifier;
   uint8_t             m_ConfirmationResult { 0xFFU };
   validationBehaviour m_TestCase { validationBehaviour::kPositive };
   bool                m_isValidateCalledByRoutine { false };
};

} // namespace swc1

} // namespace diag

} // namespace ara
#endif // include protection
