//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================
#ifndef MEMORY_ALLOCATION_OPERATORS
#define MEMORY_ALLOCATION_OPERATORS

#include <iostream>
#include <new>

bool memoryAllocated = false;

void* operator new(size_t n)
{
    memoryAllocated = true;

    void* tmp = std::malloc(n);

    if(tmp == NULL)
    {
        throw std::bad_alloc{};
    }

    return tmp;
}

#endif // MEMORY_ALLOCATION_OPERATORS