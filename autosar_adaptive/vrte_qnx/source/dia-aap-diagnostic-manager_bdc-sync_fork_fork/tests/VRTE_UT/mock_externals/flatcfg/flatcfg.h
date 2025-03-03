//! @copyright 2022-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCK_EXTERNALS_FLATCFG_FLATCFG_H_INCLUDED
#define TESTS_VRTE_UT_MOCK_EXTERNALS_FLATCFG_FLATCFG_H_INCLUDED

#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/vector.h"
#include "mock_delegatee.h"
#include <ara/core/exception.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

namespace flatbuffers {

namespace vrte {

struct ARADIAGD;
struct LIBARADIAG;

}  // namespace vrte

}  // namespace flatbuffers

namespace flatcfg {

class FlatCfgErrorDomain
   : public ara::core::ErrorDomain
{
   constexpr static ErrorDomain::IdType kId = 0x8000000000000401;
public:
   constexpr FlatCfgErrorDomain() noexcept
      : ErrorDomain( kId )
   {
   }

   const char* Name() const noexcept override
   {
      return "FlatCfgErrorDomain";
   }

   const char* Message( ara::core::ErrorDomain::CodeType ) const noexcept override
   {
      return "error";
   }

   void ThrowAsException( const ara::core::ErrorCode& errorCode ) const noexcept( false ) override
   {
      ara::core::ThrowOrTerminate<ara::core::Exception>( errorCode );
   }
};

class FlatCfgMock
   : public MockDelegatee<FlatCfgMock>
{
public:
   static inline const char* GetMockName()
   {
      return "FlatCfgMock";
   }

   static FlatCfgMock& GetDelegatee()
   {
      return MockDelegatee<FlatCfgMock>::GetDelegatee();
   }

   MOCK_METHOD1( FlatCfg_ARADIAGD, void (const flatbuffers::vrte::ARADIAGD& fcInfo) );
   MOCK_METHOD1( FlatCfg_LIBARADIAG, void (const flatbuffers::vrte::LIBARADIAG& fcInfo) );
   MOCK_METHOD0( getSwClusterList, ara::core::Result<ara::core::Vector<ara::core::String>>() );
   MOCK_METHOD1( load, ara::core::Result<std::shared_ptr<void>>( const ara::core::String& SwClusterName ) );
};

class FlatCfg
{
public:

   FlatCfg( const flatbuffers::vrte::ARADIAGD& fcInfo )
   {
      FlatCfgMock::GetDelegatee().FlatCfg_ARADIAGD( fcInfo );
   }

   FlatCfg( const flatbuffers::vrte::LIBARADIAG& fcInfo )
   {
      FlatCfgMock::GetDelegatee().FlatCfg_LIBARADIAG( fcInfo );
   }

   virtual ara::core::Result<ara::core::Vector<ara::core::String>> getSwClusterList( void ) noexcept
   {
      return FlatCfgMock::GetDelegatee().getSwClusterList();
   }

   virtual ara::core::Result<std::shared_ptr<void>> load( const ara::core::String& SwClusterName ) noexcept
   {
      return FlatCfgMock::GetDelegatee().load( SwClusterName );
   }
};

} // namespace flatcfg

#endif // TESTS_VRTE_UT_MOCK_EXTERNALS_FLATCFG_FLATCFG_H_INCLUDED
