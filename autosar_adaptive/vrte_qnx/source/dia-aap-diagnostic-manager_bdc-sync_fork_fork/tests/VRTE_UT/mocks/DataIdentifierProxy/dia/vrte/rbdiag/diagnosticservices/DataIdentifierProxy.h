//! @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCKS_DATAIDENTIFIERPROXY_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_DATAIDENTIFIERPROXY_H_INCLUDED
#define TESTS_VRTE_UT_MOCKS_DATAIDENTIFIERPROXY_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_DATAIDENTIFIERPROXY_H_INCLUDED

#include <cstdint>
#include <memory>
#include <gmock/gmock.h>
#include <mock_delegatee.h>

#include <ara/core/string.h>
#include <ara/core/future.h>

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


//create class DataIdentifierMock who inherits from MockDelegatee
class DataIdentifierMock
   : public MockDelegatee<DataIdentifierMock>
{
public:
   static inline const char* GetMockName()
   {
      return "DataIdentifierMock";
   }

   static DataIdentifierMock& GetDelegatee()
   {
      return MockDelegatee<DataIdentifierMock>::GetDelegatee();
   }

   MOCK_METHOD( void, constructor, ( const DidConfig&, std::shared_ptr<dia::vrte::rbdiag::diagnosticservices::IUdsServiceHandlerWrapper> &&, ara::core::String && ) );
   MOCK_METHOD( ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>, read, ( std::shared_ptr<ukernel::Message> ) );
   MOCK_METHOD( ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>, readWithPadding, ( std::shared_ptr<ukernel::Message>, std::uint8_t ) );
   MOCK_METHOD( ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>, onResponseFutureReady, ( ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> ) );
   MOCK_METHOD( void, cancel, ( ) );
};


class DataIdentifierProxy final
   : public IDataIdentifierReader
{
public:
   DataIdentifierProxy(
      const DidConfig&                                                                    f_didData,
      std::shared_ptr<dia::vrte::rbdiag::diagnosticservices::IUdsServiceHandlerWrapper>&& f_process_proxy,
      ara::core::String&&                                                                 f_ara_diag_instance_specifier
      )
   {
      //call DataIdentifierMock via getdelegatee the constructor method
      DataIdentifierMock::GetDelegatee().constructor( f_didData, std::move( f_process_proxy ), std::move( f_ara_diag_instance_specifier ) );
   }

   /// @brief Read DID value
   ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> read( std::shared_ptr<ukernel::Message> f_message ) const override
   {
      return DataIdentifierMock::GetDelegatee().read( f_message );
   }

   ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> readWithPadding( std::shared_ptr<ukernel::Message> f_message, std::uint8_t f_paddingValue ) const override
   {
      return DataIdentifierMock::GetDelegatee().readWithPadding( f_message, f_paddingValue );
   }

   /// @brief Cancel the reading of DID
   void cancel() const override
   {
      return DataIdentifierMock::GetDelegatee().cancel();
   }

private:
   ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> onResponseFutureReady( ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> f_serviceResponse )
   {
      return DataIdentifierMock::GetDelegatee().onResponseFutureReady( std::move( f_serviceResponse ) );
   }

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

#endif // TESTS_VRTE_UT_MOCKS_DATAIDENTIFIERPROXY_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_DATAIDENTIFIERPROXY_H_INCLUDED
