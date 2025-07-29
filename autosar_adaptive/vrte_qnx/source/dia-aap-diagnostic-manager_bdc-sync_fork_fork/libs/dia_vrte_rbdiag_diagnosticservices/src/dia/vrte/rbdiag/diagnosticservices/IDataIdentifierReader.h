//! @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_SRC_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_IDATAIDENTIFIERREADER_H_INCLUDED
#define LIBS_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_SRC_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_IDATAIDENTIFIERREADER_H_INCLUDED

#include <ara/core/future.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ServiceResponse.h>
#include <dia/vrte/rbdiag/diagnosticservices/UdsServiceRequest.h>
#include <dia_Message.h>
namespace dia {

namespace vrte {

namespace rbdiag {

namespace diagnosticservices {

class IDataIdentifierReader
{
public:
   virtual ~IDataIdentifierReader() = default;

   /// @brief Read DID value
   virtual ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> read( std::shared_ptr<ukernel::Message> f_message ) const = 0;

   /// @brief Read data elements and replace any data elements that are not available with the padding value
   virtual ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> readWithPadding( std::shared_ptr<ukernel::Message> f_message, std::uint8_t f_paddingValue ) const = 0;

   /// @brief Cancel the reading of DID
   virtual void cancel() const = 0;
};

} // namespace diagnosticservices

} // namespace rbdiag

} // namespace vrte

} // namespace dia

#endif // LIBS_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_SRC_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_IDATAIDENTIFIERREADER_H_INCLUDED
