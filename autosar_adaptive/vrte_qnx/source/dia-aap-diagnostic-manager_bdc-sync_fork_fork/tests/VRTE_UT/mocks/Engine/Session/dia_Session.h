//! @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCKS_ENGINE_SESSION_DIA_SESSION_H_INCLUDED
#define TESTS_VRTE_UT_MOCKS_ENGINE_SESSION_DIA_SESSION_H_INCLUDED

#include <cstdint>
#include <gmock/gmock.h>

namespace dia {

namespace engine {

class Session
{
public:
   Session( uint8_t sessionID )
   {
      mID = sessionID;
   }

   Session()
   {
   }

   virtual ~Session()
   {
   }

   uint8_t getID( void ) const
   {
      return mID;
   }

private:
   uint8_t mID;
};

} // namespace engine

} // namespace dia

#endif // TESTS_VRTE_UT_MOCKS_ENGINE_SESSION_DIA_SESSION_H_INCLUDED
