//! @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_SRC_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_DATAELEMENTPROXY_H_INCLUDED
#define LIBS_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_SRC_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_DATAELEMENTPROXY_H_INCLUDED

#include <cstdint>
#include <memory>
#include <vector>
#include <ara/core/optional.h>
#include <ara/core/future.h>
#include <ara/core/string.h>
#include <dia_Message.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ServiceResponse.h>
#include <dia/vrte/rbdiag/diagnosticservices/IDataIdentifierReader.h>
#include <dia/vrte/rbdiag/diagnosticservices/IUdsServiceHandlerWrapper.h>

namespace dia {

namespace vrte {

namespace rbdiag {

namespace diagnosticservices {

struct ProcessProxyHandler
{
   std::shared_ptr<dia::vrte::rbdiag::diagnosticservices::IUdsServiceHandlerWrapper> processProxy {};
   ara::core::String                                                                 araDiagInstanceSpecifier {};
   std::uint32_t                                                                     byteOffset {};
   std::uint32_t                                                                     minDataElementLength {};
};

class DataElementProxy final
   : public IDataIdentifierReader
{
public:
   DataElementProxy(
      std::vector<ProcessProxyHandler>&& f_processProxyHandlerLst,
      std::uint32_t                      f_maxResponseLength );

   DataElementProxy( DataElementProxy&& ) = delete;

   DataElementProxy( const DataElementProxy& ) = delete;

   DataElementProxy& operator=( const DataElementProxy& ) = delete;
   DataElementProxy& operator=( DataElementProxy&& )      = delete;

   ~DataElementProxy() override = default;

   /// @brief Read DID value
   /// @param f_message pointer to ukernel::Message.
   ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> read( const std::shared_ptr<ukernel::Message> f_message ) const override;

   /// @brief Read data elements and replace any data elements that are not available with the padding value
   /// @param f_message pointer to ukernel::Message.
   /// @param paddingValue
   ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> readWithPadding( const std::shared_ptr<ukernel::Message> f_message, std::uint8_t paddingValue ) const override;

   /// @brief Cancel the reading of DID
   virtual void cancel() const override;

private:
   static ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> onServiceResponse(
      bosch::vrte::dia::rb_diag_udsservices::ServiceResponse                    f_finalResponse,
      const ProcessProxyHandler&                                                f_proxyHandler,
      ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> f_responseFuture,
      ara::core::Optional<std::uint8_t>                                         f_padding );

   const std::vector<ProcessProxyHandler> m_processProxyHandlerVec;
   const std::uint32_t                    m_maxResponseLength;
};

} // namespace diagnosticservices

} // namespace rbdiag

} // namespace vrte

} // namespace dia

#endif // LIBS_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_SRC_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_DATAELEMENTPROXY_H_INCLUDED
