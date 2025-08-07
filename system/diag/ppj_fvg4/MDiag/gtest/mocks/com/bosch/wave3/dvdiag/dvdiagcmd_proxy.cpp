#include "dvdiagcmd_proxy.h"

namespace com{
namespace bosch{
namespace wave3{
namespace dvdiag{
namespace proxy{
    using Mock_FindService = com::bosch::wave3::dvdiag::proxy::Mock_FindService;
    Mock_FindService* DvDiagCmdProxy::mock_findService = nullptr;

}   // proxy
}   // dvdiag
}   // wave3
}   // bosch
}   // com