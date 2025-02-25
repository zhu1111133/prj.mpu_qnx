
#include "factory/PowerModeReceiver.hpp"
#include "protobuf_client/PBClient.hpp"

namespace prd
{
namespace lcm
{

// static
PowerModeReceiver* PowerModeReceiver::Create()
{
    return new PBClient(STR_MODULE_CLIENT_ID);
}

}  // namespace lcm
}  // namespace prd
