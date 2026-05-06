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
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2025 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef LIBS_RB_DIAG_SRC_SERVICEVALIDATIONAPPL_H_
#define LIBS_RB_DIAG_SRC_SERVICEVALIDATIONAPPL_H_

#include <ara/diag/service_validation.h>


namespace ara {

namespace diag {

namespace swc1 {

class ServiceValidationAppl
   : public ara::diag::ServiceValidation
{
public:
   explicit ServiceValidationAppl( const ara::core::StringView& root_ctx );

   ~ServiceValidationAppl() override;

   ara::core::Future<void> Validate( ara::core::Span<const std::uint8_t> requestData, const ara::diag::MetaInfo& metaInfo ) override;

   ara::core::Future<void> Confirmation( ara::diag::ConfirmationStatusType status, const ara::diag::MetaInfo& metaInfo ) override;
};

} // namespace swc1

} // namespace diag

} // namespace ara
#endif // include protection
