//! @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCKS_DATAELEMENTPROXY_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_DATAELEMENTPROXY_H_INCLUDED
#define TESTS_VRTE_UT_MOCKS_DATAELEMENTPROXY_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_DATAELEMENTPROXY_H_INCLUDED

#include <cstdint>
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

struct ProcessProxyHandler
{
   std::shared_ptr<dia::vrte::rbdiag::diagnosticservices::IUdsServiceHandlerWrapper> processProxy {};
   ara::core::String                                                                 araDiagInstanceSpecifier {};
   std::uint32_t                                                                     byteOffset {};
   std::uint32_t                                                                     minDataElementLength {};
};


class DataElementProxyMock
   : public MockDelegatee<DataElementProxyMock>
{
public:
   static inline const char* GetMockName()
   {
      return "DataElementProxyMock";
   }

   static DataElementProxyMock& GetDelegatee()
   {
      return MockDelegatee<DataElementProxyMock>::GetDelegatee();
   }

   MOCK_METHOD( void, constructor, ( std::vector<ProcessProxyHandler>, uint32_t ) );
   MOCK_METHOD( ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>, read, ( std::shared_ptr<ukernel::Message> ), ( const override ) );
   MOCK_METHOD( ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>, readWithPadding, ( std::shared_ptr<ukernel::Message>, std::uint8_t ), ( const override ) );
   MOCK_METHOD( void, cancel, ( ), ( const override ) );
};

class DataElementProxy final
   : public IDataIdentifierReader
{
public:
   DataElementProxy(
      std::vector<ProcessProxyHandler>&& processProxyHandlerLst,
      std::uint32_t                      maxResponseLength )
   {
      DataElementProxyMock::GetDelegatee().constructor( std::move( processProxyHandlerLst ), maxResponseLength );
   }

   DataElementProxy( DataElementProxy&& ) = default;

   DataElementProxy( const DataElementProxy& ) = delete;

   DataElementProxy& operator=( const DataElementProxy& ) = delete;
   DataElementProxy& operator=( DataElementProxy&& )      = default;

   ~DataElementProxy() override = default;

   ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> read( std::shared_ptr<ukernel::Message> f_message ) const override
   {
      return DataElementProxyMock::GetDelegatee().read( f_message );
   }

   ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> readWithPadding( std::shared_ptr<ukernel::Message> f_message, std::uint8_t paddingValue ) const override
   {
      return DataElementProxyMock::GetDelegatee().readWithPadding( f_message, paddingValue );
   }

   virtual void cancel() const override
   {
      return DataElementProxyMock::GetDelegatee().cancel();
   }
};

} // namespace diagnosticservices

} // namespace rbdiag

} // namespace vrte

} // namespace dia


#endif // TESTS_VRTE_UT_MOCKS_DATAELEMENTPROXY_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_DATAELEMENTPROXY_H_INCLUDED
