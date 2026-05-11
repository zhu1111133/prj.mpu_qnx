// PRQA S 2203 EOF # Bulk suppress from qacli-view-analysis.csv iteration 2 aggressive low-severity policy
#ifndef DIAG_APP_REPORTSUPPORTDTC_H
#define DIAG_APP_REPORTSUPPORTDTC_H



#include <ara/core/string_view.h> 
#include <ara/core/future.h>
#include <ara/core/optional.h>
#include <ara/diag/generic_uds_service.h>
#include <cstdint>


namespace diagapp { 


class GenericReadDtcUdsServiceAppl
   : public ara::diag::GenericUDSService
{
public:
   // PRQA S 2203,2136,1041 EOF
   GenericReadDtcUdsServiceAppl( const ara::core::StringView& context );

   ~GenericReadDtcUdsServiceAppl() override;

   virtual ara::core::Future<ara::diag::GenericUDSService::OperationOutput>HandleMessage( std::uint8_t sid, ara::core::Span<const std::uint8_t> request_data,
                                                             const ara::diag::MetaInfo& meta_info,
                                                             ara::diag::CancellationHandler cancellation_handler ) override;

   //! To record the CancellationHandler status for BT
   //! Status is:
   //!   - the value of CancellationHandler.IsCanceled()
   //!   - the callback that is registered with CancellationHandler.SetNotifier() is called or not
  // void setCancellationHandlerTest( CancellationHandlerTest* cancellation_handler_test );

private:
   //CancellationHandlerTest* m_cancellationHandlerTest; //!< Storage class of CancellationHandler status
};



} // namespace diag



#endif // DIAG_APP_REPORTSUPPORTDTC_H