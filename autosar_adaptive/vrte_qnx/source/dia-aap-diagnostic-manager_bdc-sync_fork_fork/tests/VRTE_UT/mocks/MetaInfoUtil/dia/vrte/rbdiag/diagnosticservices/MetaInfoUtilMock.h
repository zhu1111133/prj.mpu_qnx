//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCKS_METAINFOUTIL_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_METAINFOUTILMOCK_H_INCLUDED
#define TESTS_VRTE_UT_MOCKS_METAINFOUTIL_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_METAINFOUTILMOCK_H_INCLUDED

#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/impl_type_metainfotype.h>
#include <dia_Message.h>

namespace dia {

namespace vrte {

namespace rbdiag {

namespace diagnosticservices {

class MetaInfoUtilMock
   : public MockDelegatee<MetaInfoUtilMock>
{
public:
   static inline const char* GetMockName()
   {
      return "MetaInfoUtilMock";
   }

   static MetaInfoUtilMock& GetDelegatee()
   {
      return MockDelegatee<MetaInfoUtilMock>::GetDelegatee();
   }

   MOCK_METHOD( bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType, createMetaInfoFromMessage, ( std::shared_ptr<ukernel::Message> ) );
};

}

}

}

}


#endif // TESTS_VRTE_UT_MOCKS_METAINFOUTIL_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_METAINFOUTILMOCK_H_INCLUDED
