// PRQA S 2203 EOF # iteration 9 aggressive sev1-4 suppress from latest CSV
#ifndef DIAG_APP_COMMUNICATIONCONTROL_H
#define DIAG_APP_COMMUNICATIONCONTROL_H

#include <ara/core/string_view.h> 
#include <ara/core/future.h>
#include <ara/core/optional.h>
#include <ara/diag/generic_uds_service.h>
#include <cstdint>

namespace diagapp { 

class GenericCommunicationControlUdsServiceAppl final
   : public ara::diag::GenericUDSService
{
public:
   // PRQA S 2203,2136,1041 EOF
   GenericCommunicationControlUdsServiceAppl( const ara::core::StringView& root_ctx );

   ~GenericCommunicationControlUdsServiceAppl() override = default;

   ara::core::Future<ara::diag::GenericUDSService::OperationOutput>HandleMessage( std::uint8_t sid, ara::core::Span<const std::uint8_t> request_data,
                                                             const ara::diag::MetaInfo& meta_info,
                                                             ara::diag::CancellationHandler cancellation_handler ) override;

private:
   
};

} // namespace diagapp

#endif // DIAG_APP_COMMUNICATIONCONTROL_H
