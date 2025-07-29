//! @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef VRTEPLUGIN_RBDIAG_UDSSERVICES_UDSSERVICEREQUEST_H_INCLUDED
#define VRTEPLUGIN_RBDIAG_UDSSERVICES_UDSSERVICEREQUEST_H_INCLUDED

#include <bosch/vrte/dia/rb_diag_udsservices/UdsServiceRequestType.h>
#include <ara/core/span.h>
#include <memory>
#include <dia_Message.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

class UdsServiceRequest
{
public:
   /// @brief Constructs a UdsServiceRequest object with the specified request type and request data.
   /// @param f_type Type of the received request.
   /// @param f_data Data of the received request.
   /// @param f_message pointer to ukernel::Message.
   UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType f_type, ara::core::Span<const std::uint8_t> f_data, const std::shared_ptr<ukernel::Message>& f_message )
      : m_type( f_type ),
        m_data( f_data ),
        m_message( f_message )
   {
   }

   /// @brief Constructs a UdsServiceRequest object with the specified request type and request data.
   /// @param f_type Type of the received request.
   /// @param f_data Data of the received request.
   UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType f_type, ara::core::Span<const std::uint8_t> f_data )
      : m_type( f_type ),
        m_data( f_data )
   {
   }

   /// @brief Getter for the UDS request data buffer pointer.
   /// @return returns a span of request data.
   ara::core::Span<const std::uint8_t> getData()
   {
      return m_data;
   }

   /// @brief Getter for the UDS request type
   /// @return returns a const type of uds request (UdsServiceRequestType)
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType getType()
   {
      return m_type;
   }

   /// @brief Getter for ukernel::Message
   /// @return returns pointer to ukernel::Message
   std::shared_ptr<ukernel::Message> getMessage()
   {
      return m_message;
   }

private:
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType m_type;
   ara::core::Span<const std::uint8_t>                          m_data;
   std::shared_ptr<ukernel::Message>                            m_message { nullptr };
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif
