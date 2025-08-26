/*
 * GenericUdsServiceAppl.h
 *
 *  Created on: 20.11.2020
 *      Author: HEX6LR
 */

#ifndef LIBS_RB_DIAG_SRC_GENERICUDSSERVICEAPPL_H_
#define LIBS_RB_DIAG_SRC_GENERICUDSSERVICEAPPL_H_

#include "CancellationHandlerTest.h"
#include <ara/diag/generic_uds_service.h>
namespace ara {

namespace diag {

namespace swc1 {

class GenericUdsServiceAppl
   : public ara::diag::GenericUDSService
{
public:
   GenericUdsServiceAppl( ara::core::String context );

   ~GenericUdsServiceAppl() override;

   virtual ara::core::Future<OperationOutput> HandleMessage( std::uint8_t sid, ara::core::Span<const std::uint8_t> request_data,
                                                             const ara::diag::MetaInfo& meta_info,
                                                             ara::diag::CancellationHandler cancellation_handler ) override;

   //! To record the CancellationHandler status for BT
   //! Status is:
   //!   - the value of CancellationHandler.IsCanceled()
   //!   - the callback that is registered with CancellationHandler.SetNotifier() is called or not
   void setCancellationHandlerTest( CancellationHandlerTest* cancellation_handler_test );

private:
   CancellationHandlerTest* m_cancellationHandlerTest; //!< Storage class of CancellationHandler status
};

} // namespace swc1

} // namespace diag

} // namespace ara
#endif // include protection
