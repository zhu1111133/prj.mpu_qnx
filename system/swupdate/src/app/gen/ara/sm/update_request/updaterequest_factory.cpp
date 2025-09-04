
#include "config/InstanceSpecCfg.hpp"
#include "updaterequest_factory.h"

namespace ara {
namespace sm {
namespace update_request {

UpdateRequestInstanceSpecMapping::UpdateRequestInstanceSpecMapping()
{
}

void UpdateRequestInstanceSpecMapping::Init()
{
    static UpdateRequestInstanceSpecMapping UpdateRequestSpecMapping;
}

} // namespace update_request
} // namespace sm
} // namespace ara
