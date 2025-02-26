#ifndef NMNETWORKHANDLESTATEPROVIDER_H_INCLUDED
#define NMNETWORKHANDLESTATEPROVIDER_H_INCLUDED

#include <NmStateMachine.h>
#include <ara/core/vector.h>
#include "ara/nm/networkstate_skeleton.h"
#include <functional> // needed for std::function
#include <memory>

namespace nm
{

class CNmNetworkHandleStateProvider
{
public:
    explicit CNmNetworkHandleStateProvider(ara::core::Vector<std::shared_ptr<CNmStateMachine>>){}
    ~CNmNetworkHandleStateProvider(){}

    MOCK_METHOD0(initialize, void());
    MOCK_METHOD0(terminate, void());

};

} // namespace nm

#endif
