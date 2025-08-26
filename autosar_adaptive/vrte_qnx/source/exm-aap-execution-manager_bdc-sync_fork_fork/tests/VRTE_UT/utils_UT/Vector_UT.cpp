//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
/// @file      Vector_UT.cpp
/// @brief     Declaration/Definition of Vector_UT
/// @author    baetz
//====================================================================================

#include "gtest/gtest.h"
#include "TestMacros.hpp"

#define private public
#include "utils/vector.hpp"
#undef private
#include "log/Debug.hpp"
#include <string.h>
#include <vector>

namespace exm
{

namespace testing
{
static constexpr uint32_t intVectorSize = 10;
static constexpr uint32_t stringVectorSize = 4;

class TestInterface
{
public:
    // TestInterface();
    virtual ~TestInterface() {}
    virtual void test() = 0;
};
/// @brief Dummy class which allocates memory to check for leaks.
///
class TestClass : public TestInterface
{
public:
    TestClass() : a(0), b(""), c(0.0)
    {
        values = new int[intVectorSize];
        for (uint32_t i = 0; i < intVectorSize; i++)
        {
            values[i] = i;
        }
    }

    TestClass(int aa, std::string bb, double cc) : a(aa), b(bb), c(cc)
    {
        values = new int[intVectorSize];
        for (uint32_t i = 0; i < intVectorSize; i++)
        {
            values[i] = i;
        }
    }

    TestClass(const TestClass& lhs) : a(lhs.a), b(lhs.b), c(lhs.c)
    {
        values = new int[intVectorSize];
        memcpy(values, lhs.values, sizeof(int[intVectorSize]));
    }

    ~TestClass()
    {
        delete[] values;
        // For the unit tests reset values to nullptr, so we can test whether the dtor has been called
        values = nullptr;
    }

    TestClass& operator=(const TestClass& other) // copy assignment
    {
        a = other.a;
        b = other.b;
        c = other.c;
        memcpy(values, other.values, sizeof(int[intVectorSize]));
        return *this;
    }
    bool operator==(const TestClass& Ref) const
    {
        return ((this->a == Ref.a) && !(this->b.compare(Ref.b)) && (this->c == Ref.c));
    }

    void test()
    {
        std::cout << "TestInterfaceMethod" << std::endl;
    }

    void print()
    {
        for (uint32_t i = 0; i < intVectorSize; i++)
        {
            std::cout << values[i] << " ";
        }
        std::cout << std::endl;
    }

    int a;
    std::string b;
    double c;
    int* values;
};

class CtorDtorCount
{
public:
    CtorDtorCount()
    {
        CtorInvocations += 1;
    }
    CtorDtorCount(const CtorDtorCount& other)
    {
        (void)other;
        CtorInvocations += 1;
    }
    ~CtorDtorCount()
    {
        DtorInvocations += 1;
    }
    static int CtorInvocations;
    static int DtorInvocations;
};
int CtorDtorCount::CtorInvocations = 0;
int CtorDtorCount::DtorInvocations = 0;

/// @brief   Fixture for unit testing of Vector

/// @page Vector_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec::  Vector_UT
///      :id: TS_UT_Vector
///      :status: accepted
///      :tests: SC_EXM_UTILS
///      :tags:
///         test_equi_class,
///         test_boundary,
///         test_fault_inj
///
///      **Test Environment**
///         The script `ut_setup.py` is used to build the unit tests for Linux and QNX. The same script then copies the built artifacts on a QEMU machine, and calls the script `ut_run.py` to handle the test execution.
///         The build artifacts are the test executables and various dynamic and static libraries.
///         The target image for the Unit tests downloads the required libraries from conan packages.
///
///      **Test Preparation**
///         The Unit Tests are run via the `ut_run.py` script. Once the tests are built, they are copied over to the QEMU machine.
///         Each test is run sequentially due to various system calls which may affect the results if run parallelly. The test script opens a SSH connection to the QEMU machine and runs the test executable.
///         The script collects both the manner in which the test finishes and its output for creating the test reports which will be available as artifacts and also for generating the documentation.
///
///      **Test Scope**
///
///         This unit test case is to verify the functionalities of Vector class.
///
///      **Test Design**
///
///         Google test with mocked interfaces for Vector class.
///
///         The following parameters have been boundary-tested:
///         +---------------------+--------------+-------------------------------------+-----------------------------------------------------------------+
///         | Parameter           | Type         | Value                               | TestCase                                                        |
///         +=====================+==============+=====================================+=================================================================+
///         | pos                 | Valid        | [-1 <= 0 <= UINT32MAX]              | | -1: `BoundedAccessWithAt`_                                    |
///         |                     |              |                                     | | 0: `BoundedAccessWithAt`_                                     |
///         |                     |              |                                     | | UINT32_MAX: `At_BoundaryMAX`_                                 |
///         +---------------------+--------------+-------------------------------------+-----------------------------------------------------------------+
///         | pos                 | Valid        | [-1 <= 0 <= UINT32MAX]              | | -1: `BoundedAccessWithAtConst`_                               |
///         |                     |              |                                     | | 0: `BoundedAccessWithAtConst`_                                |
///         |                     |              |                                     | | UINT32_MAX: `AtConst_BoundaryMAX`_                            |
///         +---------------------+--------------+-------------------------------------+-----------------------------------------------------------------+
///
///      **Test Method Rationales**
///
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: Vector_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    Vector_UT
class Vector_UT : public ::testing::Test
{

public:
    // Create reference std::vector to compare results
    std::vector<int> intVector_ref;
    //    reference_vec.reserve(10);

    utils::vector<int, 0> zeroCapacityVector;
    utils::vector<int, intVectorSize> intVector;
    utils::vector<TestClass, intVectorSize> testClassVector;
    utils::vector<std::string, stringVectorSize> stringVector;

    void FillIntVector()
    {
        int expectedValue = 0;
        for (size_t i = 0; i < intVector.capacity(); i++)
        {
            ASSERT_OK(intVector.try_push_back(expectedValue));
            ASSERT_EQ(intVector[i], expectedValue);
            ASSERT_EQ(intVector.size(), i + 1);
            expectedValue++;
        }
    }
};

/// @page Vector_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Construction and destruction works**
///
/// @endverbatim
/// @}
TEST_F(Vector_UT, BasicInit) {}

/// @page Vector_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Copy ctor succecss**
///
/// @endverbatim
/// @}
TEST_F(Vector_UT, CopyCtor)
{
    FillIntVector();
    utils::vector<int, intVectorSize> intVector2 = intVector;
    EXPECT_EQ(intVector2.full(), true);
}

/// @page Vector_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Copy ctor fails due to exceeding max size**
///
/// @endverbatim
/// @}
TEST_F(Vector_UT, CopyCtorFails)
{
    FillIntVector();
    intVector.usedElements++;
    utils::vector<int, intVectorSize> intVector2 = intVector;
    EXPECT_EQ(intVector2.empty(), true);
}

/// @page Vector_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Copy assignment operator fails due to exceeding max size**
///
/// @endverbatim
/// @}
TEST_F(Vector_UT, CopyAssignFails)
{
    FillIntVector();
    intVector.usedElements++;
    utils::vector<int, intVectorSize> intVector2;
    intVector2 = intVector;
    EXPECT_EQ(intVector2.empty(), true);
}

/// @page Vector_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Copy assignment operator fails due to exceeding max size**
///
/// @endverbatim
/// @}
TEST_F(Vector_UT, AssigningSameVectorObject)
{
    utils::vector<int, intVectorSize> intVector2;
    intVector2 = intVector2;
}

/// @page Vector_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test functionality of an empty vector**
///
/// @endverbatim
/// @}
TEST_F(Vector_UT, EmptyVector)
{
    size_t vectorSize = intVectorSize;
    ASSERT_EQ(intVector.begin(), intVector.end());
    ASSERT_EQ(intVector.capacity(), vectorSize);
    ASSERT_EQ(intVector.max_size(), vectorSize);
    ASSERT_EQ(intVector.size(), 0u);
    ASSERT_EQ(intVector.empty(), true);
    ASSERT_EQ(intVector.full(), false);
    intVector.clear();
    ASSERT_EQ(intVector.begin(), intVector.end());
    ASSERT_EQ(intVector.size(), 0u);
    ASSERT_EQ(intVector.empty(), true);
    ASSERT_EQ(intVector.full(), false);

    // Check if zero capacity vector is full and empty at the same time
    ASSERT_EQ(zeroCapacityVector.empty(), true);
    ASSERT_EQ(zeroCapacityVector.full(), true);
}

/// @page Vector_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test the correct invocation count of ctors & dtors**
///
/// @endverbatim
/// @}
TEST_F(Vector_UT, CtorDtorInvocations)
{
    CtorDtorCount::CtorInvocations = 0;
    CtorDtorCount::DtorInvocations = 0;
    int cmpCtorInvocations;
    int cmpDtorInvocations;

    // Create vector in local scope to check destructor count after it's out of scope
    {
        // Start with an empty vector
        utils::vector<CtorDtorCount, 2> ctorDtorVect;
        cmpCtorInvocations = 0;
        cmpDtorInvocations = 0;
        ASSERT_EQ(CtorDtorCount::CtorInvocations, cmpCtorInvocations);
        ASSERT_EQ(CtorDtorCount::DtorInvocations, cmpDtorInvocations);

        // Filling up to capacity
        ASSERT_OK(ctorDtorVect.try_push_back(CtorDtorCount()));
        cmpCtorInvocations += 2;
        cmpDtorInvocations += 1;
        ASSERT_EQ(CtorDtorCount::CtorInvocations, cmpCtorInvocations);
        ASSERT_EQ(CtorDtorCount::DtorInvocations, cmpDtorInvocations);
        ASSERT_OK(ctorDtorVect.try_emplace_back());
        cmpCtorInvocations += 1;
        ASSERT_EQ(CtorDtorCount::CtorInvocations, cmpCtorInvocations);
        ASSERT_EQ(CtorDtorCount::DtorInvocations, cmpDtorInvocations);

        // Filling above capacity
        ASSERT_ERR(ctorDtorVect.try_push_back(CtorDtorCount()));
        cmpCtorInvocations += 1;
        cmpDtorInvocations += 1;
        ASSERT_EQ(CtorDtorCount::CtorInvocations, cmpCtorInvocations);
        ASSERT_EQ(CtorDtorCount::DtorInvocations, cmpDtorInvocations);
        ASSERT_ERR(ctorDtorVect.try_emplace_back());
        ASSERT_EQ(CtorDtorCount::CtorInvocations, cmpCtorInvocations);
        ASSERT_EQ(CtorDtorCount::DtorInvocations, cmpDtorInvocations);

        // Clearing by pop
        ctorDtorVect.pop_back();
        cmpDtorInvocations += 1;
        ASSERT_EQ(CtorDtorCount::CtorInvocations, cmpCtorInvocations);
        ASSERT_EQ(CtorDtorCount::DtorInvocations, cmpDtorInvocations);
        ctorDtorVect.pop_back();
        cmpDtorInvocations += 1;
        ASSERT_EQ(CtorDtorCount::CtorInvocations, cmpCtorInvocations);
        ASSERT_EQ(CtorDtorCount::DtorInvocations, cmpDtorInvocations);
        ctorDtorVect.pop_back();
        ASSERT_EQ(CtorDtorCount::CtorInvocations, cmpCtorInvocations);
        ASSERT_EQ(CtorDtorCount::DtorInvocations, cmpDtorInvocations);

        // Clearing by clear
        ASSERT_OK(ctorDtorVect.try_emplace_back());
        ASSERT_OK(ctorDtorVect.try_emplace_back());
        ctorDtorVect.clear();
        cmpCtorInvocations += 2;
        cmpDtorInvocations += 2;
        ASSERT_EQ(CtorDtorCount::CtorInvocations, cmpCtorInvocations);
        ASSERT_EQ(CtorDtorCount::DtorInvocations, cmpDtorInvocations);
        ctorDtorVect.clear();
        ASSERT_EQ(CtorDtorCount::CtorInvocations, cmpCtorInvocations);
        ASSERT_EQ(CtorDtorCount::DtorInvocations, cmpDtorInvocations);

        // Leave one element inside to test the vector's destructor
        ASSERT_OK(ctorDtorVect.try_push_back(CtorDtorCount()));
        cmpCtorInvocations += 2;
        cmpDtorInvocations += 1;
        ASSERT_EQ(CtorDtorCount::CtorInvocations, cmpCtorInvocations);
        ASSERT_EQ(CtorDtorCount::DtorInvocations, cmpDtorInvocations);
    }
    ASSERT_EQ(CtorDtorCount::CtorInvocations, CtorDtorCount::DtorInvocations);
}

/// @page Vector_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test filling and clearing vector. Also try to push more than capacity**
///
/// @endverbatim
/// @}
TEST_F(Vector_UT, PushAndPop)
{
    const uint32_t nrOfRepetitions = intVectorSize;

    for (uint32_t m = 0; m < nrOfRepetitions; m++)
    {

        int expectedValue = 0;
        for (size_t i = 0; i < intVector.capacity(); i++)
        {
            ASSERT_OK(intVector.try_push_back(expectedValue));
            ASSERT_EQ(intVector[i], expectedValue);
            ASSERT_EQ(intVector.size(), i + 1);
            expectedValue++;
        }
        expectedValue--;
        // Check if pushing more than capacity does not change the vector
        ASSERT_EQ(intVector.full(), true);
        ASSERT_EQ(intVector.empty(), false);
        ASSERT_EQ(intVector.size(), intVector.capacity());
        ASSERT_ERR(intVector.try_push_back(expectedValue));
        ASSERT_EQ(intVector.back(), expectedValue);
        ASSERT_EQ(intVector.size(), intVector.capacity());
        ASSERT_EQ(intVector.full(), true);
        ASSERT_EQ(intVector.empty(), false);

        for (size_t i = intVector.capacity(); i > 0; i--)
        {
            ASSERT_EQ(intVector.size(), i);
            ASSERT_EQ(intVector.back(), expectedValue);
            intVector.pop_back();
            expectedValue--;
        }
        ASSERT_EQ(intVector.size(), 0u);
    }
}

/// @page Vector_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test insert function**
///
/// @endverbatim
/// @}
TEST_F(Vector_UT, Emplace_back)
{
    ASSERT_OK(intVector.try_push_back(0));
    ASSERT_OK(intVector.try_push_back(1));
    ASSERT_OK(intVector.try_push_back(2));
    ASSERT_OK(intVector.try_emplace_back(5));
    ASSERT_EQ(intVector.size(), 4u);
    ASSERT_TRUE(intVector[0] == 0);
    ASSERT_TRUE(intVector[1] == 1);
    ASSERT_TRUE(intVector[2] == 2);
    ASSERT_TRUE(intVector[3] == 5);

    ASSERT_OK(testClassVector.try_emplace_back(5, "test", 12.3));
    ASSERT_OK(testClassVector.try_emplace_back(10, "other", 112.543));
    ASSERT_OK(testClassVector.try_emplace_back(1, "string", 7.8));

    ASSERT_EQ(testClassVector[0].a, 5);
    ASSERT_STREQ("test", testClassVector[0].b.c_str());
    ASSERT_EQ(testClassVector[0].c, 12.3);
    ASSERT_EQ(testClassVector[1].a, 10);
    ASSERT_STREQ("other", testClassVector[1].b.c_str());
    ASSERT_EQ(testClassVector[1].c, 112.543);
    ASSERT_EQ(testClassVector[2].a, 1);
    ASSERT_STREQ("string", testClassVector[2].b.c_str());
    ASSERT_EQ(testClassVector[2].c, 7.8);
}

/// @page Vector_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test failing emplace_back due to full vector**
///
/// @endverbatim
/// @}
TEST_F(Vector_UT, EmplaceBackFullVectorFail)
{
    ASSERT_EQ(zeroCapacityVector.try_emplace_back(0), StdReturnType::INSUFFICIENT_RESOURCES);
    ASSERT_EQ(zeroCapacityVector.size(), 0);

    for (uint32_t i = 0; i < intVectorSize; i++)
    {
        ASSERT_EQ(intVector.try_emplace_back(i), StdReturnType::OK);
    }
    ASSERT_EQ(intVector.try_emplace_back(0), StdReturnType::INSUFFICIENT_RESOURCES);
    ASSERT_TRUE((intVector.size() == intVectorSize));

    for (uint32_t i = 0; i < intVectorSize; i++)
    {
        ASSERT_EQ(testClassVector.try_emplace_back(i, "test", (i / 1.0)), StdReturnType::OK);
    }
    ASSERT_EQ(testClassVector.try_emplace_back(0, "test", 0.0), StdReturnType::INSUFFICIENT_RESOURCES);
    ASSERT_EQ(testClassVector.size(), intVectorSize);

    for (uint32_t i = 0; i < stringVectorSize; i++)
    {
        ASSERT_EQ(stringVector.try_emplace_back("test"), StdReturnType::OK);
    }
    ASSERT_EQ(stringVector.try_emplace_back("test"), StdReturnType::INSUFFICIENT_RESOURCES);
    ASSERT_EQ(stringVector.size(), stringVectorSize);
}

/// @page Vector_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test filling and clearing vector with reporting push**
///
/// @endverbatim
/// @}
TEST_F(Vector_UT, PushAndPopSpecial)
{
    const uint32_t nrOfRepetitions = intVectorSize;
    bool success = false;
    for (uint32_t m = 0; m < nrOfRepetitions; m++)
    {

        int expectedValue = 0;
        for (size_t i = 0; i < intVector.capacity(); i++)
        {
            success = intVector.Push_back(expectedValue);
            ASSERT_TRUE(success);
            ASSERT_EQ(intVector[i], expectedValue);
            ASSERT_EQ(intVector.size(), i + 1);
            expectedValue++;
        }
        expectedValue--;
        // Check if pushing more than capacity does not change the vector
        ASSERT_EQ(intVector.size(), intVector.capacity());
        ASSERT_EQ(intVector.full(), true);
        ASSERT_EQ(intVector.empty(), false);
        success = intVector.Push_back(expectedValue);
        ASSERT_FALSE(success);
        ASSERT_EQ(intVector.back(), expectedValue);
        ASSERT_EQ(intVector.size(), intVector.capacity());
        ASSERT_EQ(intVector.full(), true);
        ASSERT_EQ(intVector.empty(), false);
        for (size_t i = intVector.capacity(); i > 0; i--)
        {
            ASSERT_EQ(intVector.size(), i);
            ASSERT_EQ(intVector.back(), expectedValue);
            intVector.pop_back();
            expectedValue--;
        }
        ASSERT_EQ(intVector.size(), 0u);
    }
}

/// @page Vector_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test filling and clearing vector with try push**
///
/// @endverbatim
/// @}
TEST_F(Vector_UT, PushAndPopTry)
{
    const uint32_t nrOfRepetitions = intVectorSize;
    for (uint32_t m = 0; m < nrOfRepetitions; m++)
    {

        int expectedValue = 0;
        for (size_t i = 0; i < intVector.capacity(); i++)
        {
            ASSERT_EQ(intVector.try_push_back(expectedValue), StdReturnType::OK);
            ASSERT_EQ(intVector[i], expectedValue);
            ASSERT_EQ(intVector.size(), i + 1);
            expectedValue++;
        }
        expectedValue--;
        // Check if pushing more than capacity does not change the vector
        ASSERT_EQ(intVector.size(), intVector.capacity());
        ASSERT_EQ(intVector.full(), true);
        ASSERT_EQ(intVector.empty(), false);
        ASSERT_NE(intVector.try_push_back(expectedValue), StdReturnType::OK);
        ASSERT_EQ(intVector.back(), expectedValue);
        ASSERT_EQ(intVector.size(), intVector.capacity());
        ASSERT_EQ(intVector.full(), true);
        ASSERT_EQ(intVector.empty(), false);
        for (size_t i = intVector.capacity(); i > 0; i--)
        {
            ASSERT_EQ(intVector.size(), i);
            ASSERT_EQ(intVector.back(), expectedValue);
            intVector.pop_back();
            expectedValue--;
        }
        ASSERT_EQ(intVector.size(), 0u);
    }
}

/// @page Vector_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test with pushing and popping a vector with objects which allocate memory. Useful when looking for potential memory leaks**
///
/// @endverbatim
/// @}
TEST_F(Vector_UT, ComplexObjectsPushPop)
{
    const uint32_t nrOfRepetitions = intVectorSize;

    ASSERT_EQ(testClassVector.empty(), true);

    for (uint32_t m = 0; m < nrOfRepetitions; m++)
    {

        TestClass myTestClass(42, "42", 42.0);
        for (size_t i = 0; i < testClassVector.capacity(); i++)
        {
            ASSERT_OK(testClassVector.try_push_back(myTestClass));
            ASSERT_EQ(testClassVector.size(), i + 1);
            ASSERT_EQ(testClassVector.back().a, 42);
        }
        for (size_t i = testClassVector.capacity(); i > 0; i--)
        {
            ASSERT_EQ(testClassVector.size(), i);
            testClassVector.pop_back();
            // Check if the destructor has been called
            ASSERT_EQ(testClassVector[testClassVector.size()].values, nullptr);
        }
        ASSERT_EQ(testClassVector.size(), 0u);
    }
}

/// @page Vector_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Using the begin and end functionality**
///
/// @endverbatim
/// @}
TEST_F(Vector_UT, BeginAndEnd)
{
    // use the ":" for-loop
    FillIntVector();
    int expectedValue = 0;
    for (auto element : intVector)
    {
        ASSERT_EQ(element, expectedValue);
        expectedValue++;
    }
    // Same, but explicitly using iterators
    expectedValue = 0;
    for (auto iter = intVector.begin(); iter != intVector.end(); iter++)
    {
        ASSERT_EQ(*iter, expectedValue);
        expectedValue++;
    }
}

/// @page Vector_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Using the cbegin and cend functionality**
///
/// @endverbatim
/// @}
TEST_F(Vector_UT, CBeginAndCEnd)
{
    // use the ":" for-loop
    FillIntVector();
    int expectedValue = 0;
    for (auto iter = intVector.cbegin(); iter != intVector.cend(); iter++)
    {
        ASSERT_EQ(*iter, expectedValue);
        expectedValue++;
    }
}

/// @page Vector_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Testing access with At**
///
/// @endverbatim
/// @}
TEST_F(Vector_UT, BoundedAccessWithAt)
{
    // use the ":" for-loop
    FillIntVector();
    // Try some random access.
    int* returnedValue = nullptr;
    ASSERT_TRUE(intVector.At(0, returnedValue));
    ASSERT_EQ(*returnedValue, 0);
    ASSERT_TRUE(intVector.At(5, returnedValue));
    ASSERT_EQ(*returnedValue, 5);
    ASSERT_TRUE(intVector.At(9, returnedValue));
    ASSERT_EQ(*returnedValue, 9);
    ASSERT_FALSE(intVector.At(10, returnedValue));
    ASSERT_FALSE(intVector.At(100, returnedValue));
    ASSERT_FALSE(intVector.At(-1, returnedValue));

    // Try At within capacity, but with unfilled vector
    ASSERT_TRUE(intVector.At(9, returnedValue));
    ASSERT_EQ(*returnedValue, 9);
    intVector.pop_back();
    ASSERT_FALSE(intVector.At(9, returnedValue));
    ASSERT_TRUE(intVector.At(8, returnedValue));
    ASSERT_EQ(*returnedValue, 8);

    TestClass* myTestClass = nullptr;
    ASSERT_FALSE(testClassVector.At(0, myTestClass));

    TestClass myRealTestClass;
    myRealTestClass.a = 5;
    myRealTestClass.b = "myRealTestClass";
    myRealTestClass.c = 7.0;

    ASSERT_OK(testClassVector.try_push_back(myRealTestClass));

    ASSERT_TRUE(testClassVector.At(0, myTestClass));
    ASSERT_EQ(*myTestClass, myRealTestClass);
}

/// @page Vector_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Testing access with At**
///
/// @endverbatim
/// @}
TEST_F(Vector_UT, At_BoundaryMAX)
{
    FillIntVector();
    int* returnedValue = nullptr;

    ASSERT_FALSE(intVector.At(UINT32_MAX, returnedValue));
}

/// @page Vector_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Testing access with const At**
///
/// @endverbatim
/// @}
TEST_F(Vector_UT, AtConst_BoundaryMAX)
{
    FillIntVector();
    const int* returnedValue = nullptr;

    ASSERT_FALSE(intVector.At(UINT32_MAX, returnedValue));
}

/// @page Vector_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Testing access with const At**
///
/// @endverbatim
/// @}
TEST_F(Vector_UT, BoundedAccessWithAtConst)
{
    // use the ":" for-loop
    FillIntVector();
    // Try some random access.
    const int* returnedValue = nullptr;
    ASSERT_TRUE(intVector.At(0, returnedValue));
    ASSERT_EQ(*returnedValue, 0);
    ASSERT_TRUE(intVector.At(5, returnedValue));
    ASSERT_EQ(*returnedValue, 5);
    ASSERT_TRUE(intVector.At(9, returnedValue));
    ASSERT_EQ(*returnedValue, 9);
    ASSERT_FALSE(intVector.At(10, returnedValue));
    ASSERT_FALSE(intVector.At(100, returnedValue));
    ASSERT_FALSE(intVector.At(-1, returnedValue));

    // Try At within capacity, but with unfilled vector
    ASSERT_TRUE(intVector.At(9, returnedValue));
    ASSERT_EQ(*returnedValue, 9);
    intVector.pop_back();
    ASSERT_FALSE(intVector.At(9, returnedValue));
    ASSERT_TRUE(intVector.At(8, returnedValue));
    ASSERT_EQ(*returnedValue, 8);

    const TestClass* myTestClass = nullptr;
    ASSERT_FALSE(testClassVector.At(0, myTestClass));

    TestClass myRealTestClass;
    myRealTestClass.a = 5;
    myRealTestClass.b = "myRealTestClass";
    myRealTestClass.c = 7.0;

    ASSERT_OK(testClassVector.try_push_back(myRealTestClass));

    ASSERT_TRUE(testClassVector.At(0, myTestClass));
    ASSERT_EQ(*myTestClass, myRealTestClass);
}

/// @page Vector_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Testing pop on an empty vector**
///
/// @endverbatim
/// @}
TEST_F(Vector_UT, PopOnEmptyVector)
{
    ASSERT_EQ(intVector.size(), 0);
    intVector.pop_back();
    ASSERT_EQ(intVector.size(), 0);
}

/// @page Vector_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test clearing the vector**
///
/// @endverbatim
/// @}
TEST_F(Vector_UT, Clear)
{
    FillIntVector();
    ASSERT_FALSE(intVector.empty());
    ASSERT_TRUE(intVector.full());
    intVector.clear();
    ASSERT_TRUE(intVector.empty());
    ASSERT_FALSE(intVector.full());
    for (auto iter = intVector.begin(); iter != intVector.end(); iter++)
    {
        // As vector should be empty, loop should never be executed.
        FAIL();
    }
    // Refill cleared vector should pass
    FillIntVector();

    // Fill and clear more complex vector to detect memory leaks.
    ASSERT_OK(testClassVector.try_emplace_back(5, "test", 12.3));
    ASSERT_OK(testClassVector.try_emplace_back(10, "other", 112.543));
    ASSERT_OK(testClassVector.try_emplace_back(1, "string", 7.8));

    testClassVector.clear();
}

/// @page Vector_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test data() access functionality**
///
/// @endverbatim
/// @}
TEST_F(Vector_UT, Data)
{
    FillIntVector();
    int* dataPtr = intVector.data();
    for (int i = 0; i < static_cast<int>(intVectorSize); i++)
    {
        ASSERT_EQ(dataPtr[i], i);
    }
    int newContent[intVectorSize] = {10, 11, 12, 13, 14, 15, 16, 17, 18, 19};
    // Ugly, but ensures that data() actually points to a raw array, as required by vector spec.
    memcpy(dataPtr, newContent, sizeof(int) * intVectorSize);
    for (int i = 0; i < static_cast<int>(intVectorSize); i++)
    {
        ASSERT_EQ(dataPtr[i], newContent[i]);
    }
}

/// @page Vector_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Compatibility with std::vector implementation**
///
/// @endverbatim
/// @}
TEST_F(Vector_UT, Compatibility)
{
    EXPECT_EQ(10u, intVector.capacity());
    EXPECT_TRUE(intVector.empty() == intVector_ref.empty());

    // test fill vector
    for (size_t i = 0; i < intVector.capacity() + 1; i++)
    {
        (void)(intVector.try_push_back(i * 4));
        intVector_ref.push_back(i * 4);
        EXPECT_TRUE(intVector.empty() == intVector_ref.empty());
        EXPECT_EQ(intVector.front(), intVector_ref.front());
        if (i < intVector.capacity())
        {
            ASSERT_EQ(intVector.size(), intVector_ref.size());
            EXPECT_EQ(intVector.back(), intVector_ref.back());
            for (size_t j = 0; j < intVector.size(); j++)
            {
                EXPECT_EQ(intVector[j], intVector_ref[j]);
            }
        }
        else
        {
            EXPECT_NE(intVector.back(), intVector_ref.back());
        }
    }
}

/// @page Vector_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Check if indexing on const references to vectors works**
///
/// @endverbatim
/// @}
TEST_F(Vector_UT, ConstRefIndexing)
{
    ASSERT_OK(intVector.try_push_back(5));
    ASSERT_OK(intVector.try_push_back(10));
    const utils::vector<int, intVectorSize>& constRef = intVector;
    EXPECT_EQ(constRef[0], 5);
    EXPECT_EQ(constRef[1], 10);
    EXPECT_EQ(constRef.front(), 5);
    EXPECT_EQ(constRef.back(), 10);
}

/// @page Vector_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test data() on an empty vector should return nullptr.**
///
/// @endverbatim
/// @}
TEST_F(Vector_UT, DataOnEmptyVecReturnsNullptr)
{
    EXPECT_EQ(intVector.data(), nullptr);
}

/// @page Vector_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test emplace_back(...) on a full vector should return false**
///
/// @endverbatim
/// @}
TEST_F(Vector_UT, EmplaceBackOnFullVecReturnsFalse)
{
    EXPECT_EQ(zeroCapacityVector.try_emplace_back(0), StdReturnType::INSUFFICIENT_RESOURCES);
}

/// @page Vector_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that the checked .Push_back(...) method works.**
///
/// @endverbatim
/// @}
TEST_F(Vector_UT, CheckedPushBack)
{
    ASSERT_TRUE(intVector.Push_back(5));
    EXPECT_EQ(intVector.front(), 5);
    EXPECT_FALSE(zeroCapacityVector.Push_back(5));
}

} // namespace testing

} // namespace exm
