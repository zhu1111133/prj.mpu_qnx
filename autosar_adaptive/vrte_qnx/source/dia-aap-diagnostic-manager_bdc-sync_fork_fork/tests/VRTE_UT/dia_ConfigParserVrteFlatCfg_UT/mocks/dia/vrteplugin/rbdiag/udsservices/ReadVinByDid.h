//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_DIA_CONFIGPARSERVRTEFLATCFG_UT_MOCKS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_READVINBYDID_H_INCLUDED
#define TESTS_VRTE_UT_DIA_CONFIGPARSERVRTEFLATCFG_UT_MOCKS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_READVINBYDID_H_INCLUDED

#include <aradiagd_flatcfg_generated.h>
#include <string>
#include <mock_delegatee.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

class ReadVinByDidMock
   : public MockDelegatee<ReadVinByDidMock>
{
public:
   static inline const char* GetMockName()
   {
      return "ReadVinByDidMock";
   }

   static ReadVinByDidMock& GetDelegatee()
   {
      return MockDelegatee<ReadVinByDidMock>::GetDelegatee();
   }

   MOCK_METHOD( std::string, readDynamicVIN, ( ) );
};

class ReadVinByDid
{
public:
   //! \brief Reads the vehicle identification number from application.
   //!
   //! \details This method forwards RDBI request to read vehicle identification request from application.
   //! \return  "00000000000000000" if the issue while reading VIN otherwise number returned from application.
   static std::string readDynamicVIN()
   {
      return ReadVinByDidMock::GetDelegatee().readDynamicVIN();
   }
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // TESTS_VRTE_UT_DIA_CONFIGPARSERVRTEFLATCFG_UT_MOCKS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_READVINBYDID_H_INCLUDED
