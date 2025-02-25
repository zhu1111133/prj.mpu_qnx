
#include "factory/PowerModeReceiver.hpp"
#include "ara_com/ShutdownPrepareListener.hpp"
#include "signal_client/SignalClient.hpp"

namespace prd
{
namespace lcm
{

// static
PowerModeReceiver* PowerModeReceiver::Create()
{
    return new SignalClient(new ShutdownPrepareListener());
}

}  // namespace lcm
}  // namespace prd
