#ifndef DIAG_APP_PPJ_FVG4_HARD_RESET_H_
#define DIAG_APP_PPJ_FVG4_HARD_RESET_H_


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
   
   explicit EcuResetHardResetHandler( const ara::core::StringView& root_ctx );
 
   ~EcuResetHardResetHandler() override;
   
   ara::core::Future<void> EnableRapidShutdown( bool enable, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler ) override;

   ara::core::Future<void> RequestReset( ara::diag::ResetRequestType resetType, ara::core::Optional<uint8_t> id, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler ) override;

   
   void ExecuteReset( const ara::diag::MetaInfo& metaInfo ) override;

  
private:
  
};

} // namespace diagapp

#endif // DIAG_APP_PPJ_FVG4_HARD_RESET_H_
