/*!
 * \file
 *
 * \brief
 *
 * \details    -
 *
 * \component  rbdiag_udsservices_test_app
 *
 * \ingroup
 *
 * \copyright  (c) 2020 - 2021 Robert Bosch GmbH. All rights reserved.
 */

#ifndef ARA_DIAG_GENERIC_DATA_ELEMENT_SERVICE_APPL_H_
#define ARA_DIAG_GENERIC_DATA_ELEMENT_SERVICE_APPL_H_


#include <bosch/vrte/dia/generic_data_element.h>
#include "DiagnosticConversationTest.h"
#include "CancellationHandlerTest.h"
#include <string>

namespace ara {

namespace diag {

namespace swc1 {

class GenericDataElementServiceAppl
   : public bosch::vrte::dia::GenericDataElement
{
public:
   GenericDataElementServiceAppl( ara::core::String context, ara::diag::ReentrancyType reentrancyType = ara::diag::ReentrancyType::kNot );

   ~GenericDataElementServiceAppl() override;

   virtual ara::core::Future<OperationOutput> ReadGenericDataElement( const ara::diag::MetaInfo&     metaInfo,
                                                                      ara::diag::CancellationHandler cancellation_handler )override;

   //! To record the CancellationHandler status for BT
   //! Status is:
   //!   - the value of CancellationHandler.IsCanceled()
   //!   - the callback that is registered with CancellationHandler.SetNotifier() is called or not
   void setCancellationHandlerTest( CancellationHandlerTest* cancellation_handler_test );

private:
   CancellationHandlerTest* m_cancellationHandlerTest; //!< Storage class of CancellationHandler status

   std::string m_dataElementInstanceSpecifier;
};

} //namespace ara

} //namespace diag

} //namespace swc1


#endif // include protection
