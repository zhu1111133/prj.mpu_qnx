//! @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_SRC_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_DATAIDENTIFIERPROXY_H_INCLUDED
#define LIBS_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_SRC_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_DATAIDENTIFIERPROXY_H_INCLUDED

#include <cstdint>
#include <memory>

#include <ara/core/future.h>
#include <ara/core/optional.h>
#include <ara/core/string.h>

#include <bosch/vrte/dia/rb_diag_udsservices/ServiceResponse.h>
#include <dia/vrte/rbdiag/diagnosticservices/IDataIdentifierReader.h>
#include <dia/vrte/rbdiag/diagnosticservices/IUdsServiceHandlerWrapper.h>

namespace dia {

namespace vrte {

namespace rbdiag {

namespace diagnosticservices {

struct DidConfig
{
   std::uint16_t did { 0U };
   std::uint32_t minRespLength { 0U };
   std::uint32_t maxRespLength { 0U };
};

class DataIdentifierProxy final
   : public IDataIdentifierReader
{
public:
   DataIdentifierProxy(
      const DidConfig&                                                                    f_didData,
      std::shared_ptr<dia::vrte::rbdiag::diagnosticservices::IUdsServiceHandlerWrapper>&& f_process_proxy,
      ara::core::String&&                                                                 f_ara_diag_instance_specifier
      );

   DataIdentifierProxy( DataIdentifierProxy&& ) = delete;

   DataIdentifierProxy( const DataIdentifierProxy& ) = delete;

   DataIdentifierProxy& operator=( const DataIdentifierProxy& ) = delete;
   DataIdentifierProxy& operator=( DataIdentifierProxy&& )      = delete;


   /// @brief Read DID value
   ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> read( std::shared_ptr<ukernel::Message> f_message ) const override;

   /// @brief Read data elements and replace any data elements that are not available with the padding value
   ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> readWithPadding( std::shared_ptr<ukernel::Message> f_message, std::uint8_t f_paddingValue ) const override;

   /// @brief Cancel the reading of DID
   void cancel() const override;

private:
   ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> onResponseFutureReady(
      ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> f_serviceResponse ) const;

   std::uint16_t                                                                     m_did {};
   std::uint32_t                                                                     m_minRespLength {};
   std::uint32_t                                                                     m_maxRespLength {};
   std::shared_ptr<dia::vrte::rbdiag::diagnosticservices::IUdsServiceHandlerWrapper> m_processProxy { nullptr };
   ara::core::String                                                                 m_araDiagInstanceSpecifier {};
};

} // namespace diagnosticservices

} // namespace rbdiag

} // namespace vrte

} // namespace dia

#endif // LIBS_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_SRC_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_DATAIDENTIFIERPROXY_H_INCLUDED
