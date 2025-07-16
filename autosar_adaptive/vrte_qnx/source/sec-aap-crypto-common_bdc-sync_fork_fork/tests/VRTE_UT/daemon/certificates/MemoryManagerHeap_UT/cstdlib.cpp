//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include <cstdint>
#include <cstdlib>
#include <stdio.h>

#include "MockCstdlib.hpp"
#include "certificates/certstore/IMemoryManager.hpp"

extern MockCstdlib* MCstdlib;
extern std::vector<svc::crypto::certstore::IMemoryManager::MemoryHandleType> AddrList;

void free(void* ptr)
{
    if (std::find(AddrList.begin(), AddrList.end(), ptr) != AddrList.end())
    {
        MCstdlib->Free(ptr);
    }
}
