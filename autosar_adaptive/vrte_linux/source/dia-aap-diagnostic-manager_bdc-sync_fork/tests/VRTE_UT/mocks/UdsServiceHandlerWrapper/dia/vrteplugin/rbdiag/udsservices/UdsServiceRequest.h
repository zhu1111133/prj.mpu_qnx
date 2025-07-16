//! @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef VRTEPLUGIN_RBDIAG_UDSSERVICES_UDSSERVICEREQUEST_H_INCLUDED
#define VRTEPLUGIN_RBDIAG_UDSSERVICES_UDSSERVICEREQUEST_H_INCLUDED

#include <bosch/vrte/dia/rb_diag_udsservices/UdsServiceRequestType.h>
#include <ara/core/span.h>
#include "gmock/gmock.h"
#include "mock_delegatee.h"
#include <ara/core/exception.h>
#include <dia_Message.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

class UdsServiceRequestMock
   : public MockDelegatee<UdsServiceRequestMock>
{
public:
   static inline const char* GetMockName()
   {
      return "UdsServiceRequestMock";
   }

   static UdsServiceRequestMock& GetDelegatee()
   {
      return MockDelegatee<UdsServiceRequestMock>::GetDelegatee();
   }

   MOCK_METHOD( void, UdsServiceRequest, ( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType, ara::core::Span<const std::uint8_t> ) );
   MOCK_METHOD( void, UdsServiceRequest, ( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType f_type, ara::core::Span<const std::uint8_t> f_data, const std::shared_ptr<ukernel::Message>& f_message ) );
   MOCK_METHOD( ara::core::Span<const std::uint8_t>, getData, ( ) );
   MOCK_METHOD( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType, getType, ( ) );
   MOCK_METHOD( std::shared_ptr<ukernel::Message>, getMessage, ( ) );
};

class UdsServiceRequest
{
public:
   UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType f_type, ara::core::Span<const std::uint8_t> f_data )
      : m_type( f_type ),
        m_data( f_data )
   {
      UdsServiceRequestMock::GetDelegatee().UdsServiceRequest( f_type, f_data );
   }

   UdsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType f_type, ara::core::Span<const std::uint8_t> f_data, const std::shared_ptr<ukernel::Message>& f_message )
      : m_type( f_type ),
        m_data( f_data ),
        m_message( f_message )
   {
      UdsServiceRequestMock::GetDelegatee().UdsServiceRequest( f_type, f_data, f_message );
   }

   /// @brief Getter for the UDS request data buffer pointer.
   /// @return returns a span of request data.
   ara::core::Span<const std::uint8_t> getData()
   {
      return UdsServiceRequestMock::GetDelegatee().getData();
   }

   /// @brief Getter for the UDS request type
   /// @return returns a const type of uds request (UdsServiceRequestType)
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType getType()
   {
      return UdsServiceRequestMock::GetDelegatee().getType();
   }

   /// @brief Getter for ukernel::Message
   /// @return returns pointer to ukernel::Message
   std::shared_ptr<ukernel::Message> getMessage()
   {
      return UdsServiceRequestMock::GetDelegatee().getMessage();
   }

   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType m_type;
   ara::core::Span<const std::uint8_t>                          m_data;
   std::shared_ptr<ukernel::Message>                            m_message { nullptr };
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // include protection
