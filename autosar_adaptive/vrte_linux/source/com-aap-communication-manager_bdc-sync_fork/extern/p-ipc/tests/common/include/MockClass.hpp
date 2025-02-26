/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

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
        ConstructorCnt++;
    }

    /** @brief Copy constructor. */
    MockClass(const MockClass& other)
    {
        id = other.id;
        CopyConstructorCnt++;
    }

    /** @brief Copy assignment. */
    MockClass& operator=(const MockClass& other)
    {
        id = other.id;
        copyAssignment();
        return *this;
    }

    /** @brief Move constructor. */
    MockClass(MockClass&& other)
    {
        id              = other.id;
        other.movedFrom = true;
        MoveConstructorCnt++;
    }

    /** @brief Move assignment. */
    MockClass& operator=(MockClass&& other)
    {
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
    bool operator==(const MockClass& other)
    {
        bool same = (movedFrom == other.movedFrom);
        if (same && !movedFrom)
        {
            same &= (id == other.id);
        }
        return same;
    }

    /** @brief Comparison operator. */
    bool operator!=(const MockClass& other)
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

    /** @brief Counters for things we cannot keep track of in the in the object itself. */
    static size_t ConstructorCnt;
    static size_t CopyConstructorCnt;
    static size_t MoveConstructorCnt;
    static size_t DestructorCnt;

    /** @brief Flag to check whether this object has been moved from. */
    bool movedFrom{false};

    /** @brief Some arbitrary value to assert for the identity of the object. */
    size_t id;
};

#endif // TESTS_COMMON_MOCK_CLASS_HPP
