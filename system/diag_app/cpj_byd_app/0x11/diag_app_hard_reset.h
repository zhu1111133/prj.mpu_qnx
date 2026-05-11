// PRQA S 2203 EOF # Bulk suppress from qacli-view-analysis.csv iteration 2 aggressive low-severity policy
#ifndef DIAG_APP_HARD_RESET_H 
#define DIAG_APP_HARD_RESET_H


#include <ara/diag/ecu_reset_request.h>
#include <ara/core/string_view.h> 
#include <ara/core/future.h>
#include <ara/core/optional.h>
#include <cstdint>


namespace diagapp { 

class EcuResetHardResetHandler 
   : public ara::diag::EcuResetRequest
{
public:
   
   EcuResetHardResetHandler( const ara::core::StringView& root_ctx );

 
   ~EcuResetHardResetHandler() override;

   
   ara::core::Future<void> EnableRapidShutdown( bool enable, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler ) override;

   ara::core::Future<void> RequestReset( ara::diag::ResetRequestType resetType, ara::core::Optional<uint8_t> id, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler ) override;

   
   void ExecuteReset( const ara::diag::MetaInfo& metaInfo ) override;

  
private:
   uint8_t tx_id_from_response = 0;
};

} // namespace diagapp

#endif // DIAG_APP_RESET_H
