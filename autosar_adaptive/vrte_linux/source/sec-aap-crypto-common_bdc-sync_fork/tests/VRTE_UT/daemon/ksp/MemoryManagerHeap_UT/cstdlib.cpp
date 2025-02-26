#include <cstdint>
#include <cstdlib>
#include <stdio.h>

#include "MockCstdlib.hpp"
#include "ksp/IMemoryManager.hpp"

extern MockCstdlib* MCstdlib;
extern std::vector<svc::crypto::keystore::IMemoryManager::MemoryHandleType> AddrList;

void free(void* ptr)
{
    if (std::find(AddrList.begin(), AddrList.end(), ptr) != AddrList.end())
    {
        MCstdlib->Free(ptr);
    }
}
