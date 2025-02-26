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
};

} // namespace engine

} // namespace dia

#endif
