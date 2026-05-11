// PRQA S 2203 EOF # Bulk suppress from qacli-view-analysis.csv iteration 2 aggressive low-severity policy
#ifndef DIAG_APP_CONTROLDTCSETTING_H
#define DIAG_APP_CONTROLDTCSETTING_H

#include <ara/core/string_view.h> 
#include <ara/core/future.h>
#include <ara/core/optional.h>
#include <ara/diag/generic_uds_service.h>
#include <cstdint>

namespace diagapp { 

class GenericControlDtcSettingUdsServiceAppl
   : public ara::diag::GenericUDSService
{
public:
   // PRQA S 2203,2136,1041 EOF
   GenericControlDtcSettingUdsServiceAppl( const ara::core::StringView& context );

   ~GenericControlDtcSettingUdsServiceAppl() override;

   virtual ara::core::Future<ara::diag::GenericUDSService::OperationOutput>HandleMessage( std::uint8_t sid, ara::core::Span<const std::uint8_t> request_data,
                                                             const ara::diag::MetaInfo& meta_info,
                                                             ara::diag::CancellationHandler cancellation_handler ) override;

private:
   
};

} // namespace diagapp

#endif // DIAG_APP_CONTROLDTCSETTING_H