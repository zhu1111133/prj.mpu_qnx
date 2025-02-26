/// @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCKS_ARACOMUDSSERVICEHANDLERWRAPPERMANAGER_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_ARACOMUDSSERVICEHANDLERWRAPPERMANAGER_H_INCLUDED
#define TESTS_VRTE_UT_MOCKS_ARACOMUDSSERVICEHANDLERWRAPPERMANAGER_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_ARACOMUDSSERVICEHANDLERWRAPPERMANAGER_H_INCLUDED

#include <dia/vrte/rbdiag/diagnosticservices/IUdsServiceHandlerWrapper.h>
#include <ara/core/string.h>

#include <map>
#include <memory>

#include <mock_delegatee.h>

namespace dia {

namespace vrte {

namespace rbdiag {

namespace diagnosticservices {

class AraComUdsServiceHandlerWrapperManager
   : public MockDelegatee<AraComUdsServiceHandlerWrapperManager>
{
public:
   static inline const char* GetMockName()
   {
      return "AraComUdsServiceHandlerWrapperManagerMock";
   }

   static AraComUdsServiceHandlerWrapperManager& GetDelegatee()
   {
      return MockDelegatee<AraComUdsServiceHandlerWrapperManager>::GetDelegatee();
   }

   MOCK_METHOD( AraComUdsServiceHandlerWrapperManager&, getInstanceMock, ( ) );

   static AraComUdsServiceHandlerWrapperManager& getInstance()
   {
      return GetDelegatee().getInstanceMock();
   }

   MOCK_METHOD( std::shared_ptr<dia::vrte::rbdiag::diagnosticservices::IUdsServiceHandlerWrapper>, getProcessProxy, ( const ara::core::String& f_processIdentifier ) );
};

} // namespace diagnosticservices

} // namespace rbdiag

} // namespace vrte

} // namespace dia

#endif // TESTS_VRTE_UT_MOCKS_ARACOMUDSSERVICEHANDLERWRAPPERMANAGER_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_ARACOMUDSSERVICEHANDLERWRAPPERMANAGER_H_INCLUDED
