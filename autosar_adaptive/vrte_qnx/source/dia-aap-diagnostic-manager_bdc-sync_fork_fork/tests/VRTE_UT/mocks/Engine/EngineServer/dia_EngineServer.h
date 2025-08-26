//! @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef __INCLUDED_DIA_ENGINE_SERVER__
#define __INCLUDED_DIA_ENGINE_SERVER__

#include <dia_ServiceHandler.h>
#include <gmock/gmock.h>

namespace dia {

namespace engine {

class EngineServer
{
public:
   MOCK_METHOD( tDiaResult, bAddServiceHandler, ( ServiceHandler* ) );
   MOCK_METHOD( uint8_t, getActiveSessionID, ( ) );
};

} // namespace engine

} // namespace dia

#endif // include protection
