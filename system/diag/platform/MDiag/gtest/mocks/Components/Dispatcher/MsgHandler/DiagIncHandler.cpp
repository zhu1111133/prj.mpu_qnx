#include "DiagIncHandler.h"

namespace Diag {
namespace MDiag {
DiagIncHandler& DiagIncHandler::getInstance()
{
    static DiagIncHandler sInstance;
    return sInstance;
}
} // namespace MDiag
} // namespace Diag