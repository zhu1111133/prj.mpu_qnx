// PRQA S 2203,3143 EOF # iteration 9 aggressive sev1-4 suppress from latest CSV
#ifndef DIAG_APP_HARD_RESET_H 
#define DIAG_APP_HARD_RESET_H


#include <ara/diag/ecu_reset_request.h>
#include <ara/core/string_view.h> 
#include <ara/core/future.h>
#include <ara/core/optional.h>
#include <cstdint>


namespace diagapp { 

class EcuResetHardResetHandler final
   : public ara::diag::EcuResetRequest
{
public:
   
   EcuResetHardResetHandler( const ara::core::StringView& root_ctx );

 
   ~EcuResetHardResetHandler() override = default;

   
   ara::core::Future<void> EnableRapidShutdown( bool enable, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler ) override final;

   ara::core::Future<void> RequestReset( ara::diag::ResetRequestType resetType, ara::core::Optional<uint8_t> id, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler ) override final;

   
   void ExecuteReset( const ara::diag::MetaInfo& metaInfo ) override final;

  
private:
   uint8_t tx_id_from_response{0U};
};

} // namespace diagapp

#endif // DIAG_APP_RESET_H
