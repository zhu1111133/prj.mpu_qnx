//! @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_SRC_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_UDSSERVICEREQUEST_H_INCLUDED
#define LIBS_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_SRC_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_UDSSERVICEREQUEST_H_INCLUDED

#include <bosch/vrte/dia/rb_diag_udsservices/UdsServiceRequestType.h>
#include <ara/core/span.h>
#include <memory>
#include <dia_Message.h>

namespace dia {

namespace vrte {

namespace rbdiag {

namespace diagnosticservices {

class UdsServiceRequest
{
public:
   using Type = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType;

   /// @brief Constructs a UdsServiceRequest object with the specified request type, request data, and meta-data.
   /// @param f_type Type of the received request.
   /// @param f_data Data of the received request.
   /// @param f_message pointer to ukernel::Message.
   UdsServiceRequest( Type f_type, ara::core::Span<const std::uint8_t> f_data, const std::shared_ptr<ukernel::Message>& f_message )
      : m_type( f_type ),
        m_data( f_data ),
        m_message( f_message )
   {
   }

   /// @brief Constructs a UdsServiceRequest object with the specified request type and request data.
   /// @param f_type Type of the received request.
   /// @param f_data Data of the received request.
   UdsServiceRequest( Type f_type, ara::core::Span<const std::uint8_t> f_data )
      : m_type( f_type ),
        m_data( f_data )
   {
   }

   /// @brief Getter for the UDS request data buffer pointer.
   /// @return returns a span of request data.
   ara::core::Span<const std::uint8_t> getData() const
   {
      return m_data;
   }

   /// @brief Getter for the UDS request type
   /// @return returns a const type of uds request (UdsServiceRequestType)
   Type getType() const
   {
      return m_type;
   }

   /// @brief Getter for ukernel::Message
   /// @return returns pointer to ukernel::Message
   std::shared_ptr<ukernel::Message> getMessage() const
   {
      return m_message;
   }

private:
   Type                                m_type;
   ara::core::Span<const std::uint8_t> m_data;
   std::shared_ptr<ukernel::Message>   m_message { nullptr };
};

} // namespace diagnosticservices

} // namespace rbdiag

} // namespace vrte

} // namespace dia

#endif // LIBS_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_SRC_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_UDSSERVICEREQUEST_H_INCLUDED
