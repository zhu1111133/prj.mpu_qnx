
#include <dia_Lock.h>
#include <dia_LockScope.h>

namespace dia {
namespace ukernel {

LockScope::LockScope ( Lock& rLock ) : mLock(rLock)
{
    mLock.lock();
}

LockScope::~LockScope ( void )
{
    mLock.unlock();
}

} // namespace ukernel
} // namespace dia
