//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef MOCKNEWDELETEOPERATORS_HPP_INCLUDED
#define MOCKNEWDELETEOPERATORS_HPP_INCLUDED

#include <cstddef>
#include <new>

/// Variable to control the behaviour of the mocked regular "new" operator with size check
static bool s_mockNewfailNewOperation{false};

/// Variable to control the behaviour of the mocked nothrow "new" operator without size check
static bool s_mockForceNewfailNewNothrowOperation{false};

/// Variable to control the behaviour of the mocked nothrow "new" operator with size check
static bool s_mockNewfailNewNothrowOperation{false};

/// Variable to control the behaviour of the mocked array version of "new" operator
/// (which throws std::bad_alloc exception)
static bool s_mockNewfailNewArrayOperation{false};

/// Variable to control the behaviour of the mocked array version of nothrow"new" operator
static bool s_mockNewfailNewArrayNothrowOperation{false};

/// Number of execution of "new" operator after the last "new" operator was triggered
/// to fail
static uint16_t s_mockNewNumOfNewExecutionAfterLastFailTrigger{0U};

/// Size of the data for which, when the memory is tried to be allocated using "new" operator,
/// the new operator should throw std::bad_alloc exception
static std::size_t s_mockNewSizeOfElementInWhichAllocationToFail{0U};

/// Number of execution of "delete" operator
static uint16_t s_mockDeleteNumOfDeleteExecution{0U};

/// Number of execution of "delete" operator
static uint16_t s_mockDeleteNumOfDeleteArrayExecution{0U};

/// Flag which indicates whether the non-array version of mocked delete operator executed successfully
/// Note: Ensure that the flag is set to true before delete is called
static bool s_mockDeleteIsDeleteSuccess{true};

/// Flag which indicates whether the array version of mocked delete operator executed successfully
/// Note: Ensure that the flag is set to true before delete[] is called
static bool s_mockDeleteIsDeleteArraySuccess{true};

/// Mock of the regular version new operator (which throws std::bad_alloc exception)
void* operator new(std::size_t size)
{
    if ((s_mockNewfailNewOperation) && (s_mockNewSizeOfElementInWhichAllocationToFail == size) &&
        (s_mockNewNumOfNewExecutionAfterLastFailTrigger == 0))
    {
        s_mockNewNumOfNewExecutionAfterLastFailTrigger++;

        // Simulate std::bad_alloc exception
        throw std::bad_alloc{};
    }
    else
    {
        s_mockNewNumOfNewExecutionAfterLastFailTrigger = 0U;
        return std::malloc(size);
    }
}

/// Mock of the array version new operator (which throws std::bad_alloc exception)
void* operator new[](std::size_t size)
{
    if ((s_mockNewfailNewArrayOperation) && (s_mockNewSizeOfElementInWhichAllocationToFail == size) &&
        (s_mockNewNumOfNewExecutionAfterLastFailTrigger == 0))
    {
        s_mockNewNumOfNewExecutionAfterLastFailTrigger++;

        // Simulate std::bad_alloc exception
        throw std::bad_alloc{};
    }
    else
    {
        s_mockNewNumOfNewExecutionAfterLastFailTrigger = 0U;
        return std::malloc(size);
    }
}

/// Mock of the regular version of the new operator which is exception free
void* operator new(std::size_t size, const std::nothrow_t& nothrow_value) noexcept
{
    (void)nothrow_value;

    if ((s_mockNewfailNewNothrowOperation) && (s_mockNewSizeOfElementInWhichAllocationToFail == size) &&
        (s_mockNewNumOfNewExecutionAfterLastFailTrigger == 0))
    {
        s_mockNewNumOfNewExecutionAfterLastFailTrigger++;
        return nullptr;
    }
    if (s_mockForceNewfailNewNothrowOperation)
    {
        s_mockNewNumOfNewExecutionAfterLastFailTrigger++;
        return nullptr;
    }
    else
    {
        s_mockNewNumOfNewExecutionAfterLastFailTrigger = 0U;
        return std::malloc(size);
    }
}

/// Mock of the array version of the new operator which is exception free
void* operator new[](std::size_t size, const std::nothrow_t& nothrow_value) noexcept
{
    (void)nothrow_value;

    if ((s_mockNewfailNewArrayNothrowOperation) && (s_mockNewSizeOfElementInWhichAllocationToFail == size) &&
        (s_mockNewNumOfNewExecutionAfterLastFailTrigger == 0))
    {
        s_mockNewNumOfNewExecutionAfterLastFailTrigger++;
        return nullptr;
    }
    else
    {
        s_mockNewNumOfNewExecutionAfterLastFailTrigger = 0U;
        return std::malloc(size);
    }
}

/// Mock of the regular version new operator (exception free since C++11)
void operator delete(void* ptr) noexcept
{
    s_mockDeleteNumOfDeleteExecution++;
    std::free(ptr);
    s_mockDeleteIsDeleteSuccess = (s_mockDeleteIsDeleteSuccess && true);
}

/// Mock of the array version new operator (exception free since C++11)
void operator delete[](void* ptr) noexcept
{
    s_mockDeleteNumOfDeleteArrayExecution++;
    std::free(ptr);
    s_mockDeleteIsDeleteArraySuccess = (s_mockDeleteIsDeleteArraySuccess && true);
}

/// Mock of the regular version new operator (same behavior as version without the parameter
/// 'nothrow_constant', since C++11)
void operator delete(void* ptr, const std::nothrow_t& nothrow_constant) noexcept
{
    (void)nothrow_constant;

    s_mockDeleteNumOfDeleteExecution++;
    std::free(ptr);
    s_mockDeleteIsDeleteSuccess = (s_mockDeleteIsDeleteSuccess && true);
}

/// Mock of the array version new operator (same behavior as array version without the parameter
/// 'nothrow_constant', since C++11)
void operator delete[](void* ptr, const std::nothrow_t& nothrow_constant) noexcept
{
    (void)nothrow_constant;

    s_mockDeleteNumOfDeleteArrayExecution++;
    std::free(ptr);
    s_mockDeleteIsDeleteArraySuccess = (s_mockDeleteIsDeleteArraySuccess && true);
}

/// @remark sized deallocation since c++14
/// @note refer to c++ sized allocation
void operator delete(void* ptr, size_t size) noexcept
{
    (void)size;

    ::operator delete(ptr, std::nothrow);
}

/// @remark sized deallocation since c++14
/// @note refer to c++ sized allocation
void operator delete[](void* ptr, std::size_t size) noexcept
{
    ::operator delete(ptr, size);
}

#endif
