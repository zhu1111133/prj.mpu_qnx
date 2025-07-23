/*
 * EcuResetRequestAppl.h
 *
 *  Created on: 16.09.2021
 *      Author: UNH8KOR
 */

#ifndef ARA_DIAG_ECURESET_SERVICE_APPL_H_
#define ARA_DIAG_ECURESET_SERVICE_APPL_H_

#include "CancellationHandlerTest.h"
#include <ara/diag/ecu_reset_request.h>
namespace ara {

namespace diag {

namespace swc1 {

class EcuResetRequestAppl
   : public ara::diag::EcuResetRequest
{
public:
   EcuResetRequestAppl( ara::core::String context );

   ~EcuResetRequestAppl() override;

   ara::core::Future<void> EnableRapidShutdown( bool enable, const MetaInfo& metaInfo, CancellationHandler cancellationHandler ) override;

   ara::core::Future<void> RequestReset( ara::diag::ResetRequestType resetType, ara::core::Optional<uint8_t> id, const ara::diag::MetaInfo&, ara::diag::CancellationHandler ) override;

   virtual void ExecuteReset( const ara::diag::MetaInfo& ) override;

   //! To record the CancellationHandler status for BT
   //! Status is:
   //!   - the value of CancellationHandler.IsCanceled()
   //!   - the callback that is registered with CancellationHandler.SetNotifier() is called or not
   void setCancellationHandlerTest( CancellationHandlerTest* cancellation_handler_test );

private:
   CancellationHandlerTest* m_cancellationHandlerTest;  //!< Storage class of CancellationHandler status
};

} // namespace swc1

} // namespace diag

} // namespace ara
#endif // include protection
