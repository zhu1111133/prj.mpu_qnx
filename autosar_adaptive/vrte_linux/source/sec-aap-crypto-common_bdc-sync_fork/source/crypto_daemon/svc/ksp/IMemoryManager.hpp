#ifndef I_MEMORYMANAGER_HPP
#define I_MEMORYMANAGER_HPP

#include <cstddef>

namespace svc
{
namespace crypto
{
namespace keystore
{

class IMemoryManager
{
public:
    using MemoryHandleType = void*;

    virtual ~IMemoryManager()
    {}

    virtual MemoryHandleType allocateMemory(size_t requiredSize) = 0;
    virtual void freeMemory(MemoryHandleType target) = 0;
    // TODO: This shall idelly be removed and instead, the capacity shall be stored in the container
    virtual size_t getSizeOfMemHandle(MemoryHandleType target) const = 0;
};

} // namespace keystore
} // namespace crypto
} // namespace svc

#endif
