#ifndef DIAG_APP_PPJ_FVG4_SOFT_RESET_H_
#define DIAG_APP_PPJ_FVG4_SOFT_RESET_H_


#include <ara/diag/ecu_reset_request.h>
#include <ara/core/string_view.h> 
#include <ara/core/future.h>
#include <ara/core/optional.h>
#include <cstdint>


namespace diagapp { 

class EcuResetSoftResetHandler 
   : public ara::diag::EcuResetRequest
{
public:
   
   explicit EcuResetSoftResetHandler( const ara::core::StringView& root_ctx );

 
   ~EcuResetSoftResetHandler() override;

   
   ara::core::Future<void> EnableRapidShutdown( bool enable, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler ) override;

   ara::core::Future<void> RequestReset( ara::diag::ResetRequestType resetType, ara::core::Optional<uint8_t> id, const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellationHandler ) override;

   
   void ExecuteReset( const ara::diag::MetaInfo& metaInfo ) override;

  
private:
   uint8_t tx_id_from_response{0};
};

} // namespace diagapp

#endif // DIAG_APP_PPJ_FVG4_SOFT_RESET_H_
