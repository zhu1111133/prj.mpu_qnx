//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef TESTS_COMMON_MOCK_CLASS_HPP
#define TESTS_COMMON_MOCK_CLASS_HPP

#include <gmock/gmock.h>

/**
 * @brief A generic mock class.
 *
 * This mock represents a generic class used for testing.
 * It can be used to check whether the class is constructed, destroyed,
 * copied, moved as expected.
 */
class MockClass
{
public:
    /** @brief Constructor. */
    MockClass(size_t id = 0) : id(id)
    {
        if (throwExceptionConstructorFlag)
        {
            throw std::runtime_error("throw an exception in the constructor");
        }
        ConstructorCnt++;
    }

    /** @brief Copy constructor. */
    MockClass(const MockClass& other)
    {
        if (throwExceptionCopyConstructorFlag)
        {
            throw std::runtime_error("throw an exception in the copy constructor");
        }
        id = other.id;
        CopyConstructorCnt++;
    }

    /** @brief Copy assignment. */
    MockClass& operator=(const MockClass& other)
    {
        if (throwExceptionCopyAssignmentFlag)
        {
            throw std::runtime_error("throw an exception in the copy assignment");
        }
        id = other.id;
        copyAssignment();
        return *this;
    }

    /** @brief Move constructor. */
    MockClass(MockClass&& other)
    {
        if (throwExceptionMoveConstructorFlag)
        {
            throw std::runtime_error("throw an exception in the move constructor");
        }
        id              = other.id;
        other.movedFrom = true;
        MoveConstructorCnt++;
    }

    /** @brief Move assignment. */
    MockClass& operator=(MockClass&& other)
    {
        if (throwExceptionMoveAssignmentFlag)
        {
            throw std::runtime_error("throw an exception in the move assignment");
        }
        id              = other.id;
        other.movedFrom = true;
        moveAssignment();
        return *this;
    }

    /** @brief Destructor. */
    ~MockClass()
    {
        id = 0;
        destructor();
        DestructorCnt++;
    }

    /** @brief Comparison operator. */
    bool operator==(const MockClass& other) const
    {
        bool same = (movedFrom == other.movedFrom);
        if (same && !movedFrom)
        {
            same &= (id == other.id);
        }
        return same;
    }

    /** @brief Comparison operator. */
    bool operator!=(const MockClass& other) const
    {
        return !(*this == other);
    }

    /** @brief Mock which can be checked for calling the object's copy assignment. */
    MOCK_METHOD0(copyAssignment, void());

    /** @brief Mock which can be checked for calling the object's move assignment. */
    MOCK_METHOD0(moveAssignment, void());

    /** @brief Mock which can be checked for calling the object's destructor. */
    MOCK_METHOD0(destructor, void());

    /** @brief Reset the constructor & destructor counters. */
    static void ResetCounters()
    {
        ConstructorCnt     = 0;
        CopyConstructorCnt = 0;
        MoveConstructorCnt = 0;
        DestructorCnt      = 0;
    }

    /** @brief Reset the throw exception flags. */
    static void ResetThrowExceptionFlags()
    {
        throwExceptionConstructorFlag     = false;
        throwExceptionCopyConstructorFlag = false;
        throwExceptionMoveConstructorFlag = false;
        throwExceptionCopyAssignmentFlag  = false;
        throwExceptionMoveAssignmentFlag  = false;
    }

    /** @brief Counters for things we cannot keep track of in the in the object itself. */
    static size_t ConstructorCnt;
    static size_t CopyConstructorCnt;
    static size_t MoveConstructorCnt;
    static size_t DestructorCnt;

    /** @brief Flag to check whether this object has been moved from. */
    bool movedFrom{false};

    /** @brief Some arbitrary value to assert for the identity of the object. */
    size_t id;

    /** @brief Flag for whether to throw an exception. */
    static bool throwExceptionConstructorFlag;
    static bool throwExceptionCopyConstructorFlag;
    static bool throwExceptionMoveConstructorFlag;
    static bool throwExceptionCopyAssignmentFlag;
    static bool throwExceptionMoveAssignmentFlag;
};

#endif // TESTS_COMMON_MOCK_CLASS_HPP
