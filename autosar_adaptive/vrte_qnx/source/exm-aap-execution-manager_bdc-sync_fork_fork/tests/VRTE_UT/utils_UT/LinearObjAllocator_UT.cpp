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
/// @file      LinearObjAllocator_UT.cpp
/// @brief     Declaration/Definition of T_UTILS_Vector
/// @author    crg2fe
//====================================================================================

#include "gtest/gtest.h"
#include "TestMacros.hpp"

#include "utils/Allocator.hpp"
#include "log/Debug.hpp"
#include <string.h>
#include "function_replacement/Mutex.hpp"

namespace exm
{

namespace testing
{

/// @brief Fixture for LinearObjAllocator unit testing
///
/// @page LinearObjAllocator_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: LinearObjAllocator_UT
///      :id: TS_UT_LinearObjAllocator
///      :status: accepted
///      :tests:
///         SC_EXM_THCLT
///      :tags:
///         test_equi_class,
///         no_test_boundary,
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
///         This test is focusing on LinearObjAllocator class.
///
///      **Test Design**
///
///         Google test for LinearObjAllocator class.
///
///      **Test Method Rationales**
///
///         The methods do not use the numeric input values, but rather pass them to other functions, or they are not directly included
///         in any mathematical operations or array accesing, so therefore boundary testing is not applicable.
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: LinearObjAllocator_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
// Use a distinct namespace to prevent naming conflicts due to same test class names
namespace LinearObjAllocator_UT
{

/// @brief Class for testing correct construction & destruction within an allocator context
class CtorDtorCount
{
public:
    CtorDtorCount(int val = 42) : value(val)
    {
        CtorInvocations += 1;
    }
    CtorDtorCount(const CtorDtorCount& other)
    {
        value = other.value;
        CtorInvocations += 1;
    }
    ~CtorDtorCount()
    {
        DtorInvocations += 1;
        self.deallocateForObjDestructor();
    }

    int getValue()
    {
        return value;
    }

    void retrieveOwnerShip(utils::AllocObjPtr<CtorDtorCount>&& objPtr)
    {
        self = std::move(objPtr);
    }

    void destroy()
    {
        self.deallocate();
    }

    static int CtorInvocations;
    static int DtorInvocations;
    int value;
    utils::AllocObjPtr<CtorDtorCount> self;
};
int CtorDtorCount::CtorInvocations = 0;
int CtorDtorCount::DtorInvocations = 0;

/// @brief Class for testing creation of an abstract class allocator and allocating concrete instances
class Abstract
{
public:
    virtual int foo() = 0;
};

/// @brief Class for testing creation of an abstract class allocator and allocating concrete instances
class Concrete0 : public Abstract
{
public:
    int foo()
    {
        return 0;
    }
};

/// @brief Class for testing creation of an abstract class allocator and allocating concrete instances
class Concrete1 : public Abstract
{
public:
    int foo()
    {
        return 1;
    }
};

/// @class    LinearObjAllocator_UT
class LinearObjAllocator_UT : public ::testing::Test
{
public:
    LinearObjAllocator_UT()
    {
        CtorDtorCount::CtorInvocations = 0;
        CtorDtorCount::DtorInvocations = 0;
    }

    static constexpr uint32_t NRELEMENTS = 3U;
    utils::LinearObjAllocator<CtorDtorCount, NRELEMENTS> objAllocator;
};

/// @page LinearObjAllocator_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test basic allocation and deallocation**
///
/// @endverbatim
/// @}
TEST_F(LinearObjAllocator_UT, AllocDealloc)
{
    // Init state should be with no ctor & dtor invocations yet
    ASSERT_EQ(CtorDtorCount::CtorInvocations, 0U);
    ASSERT_EQ(CtorDtorCount::DtorInvocations, 0U);

    // Fill up the allocator and check for correct construction
    utils::AllocObjPtr<CtorDtorCount> obj0 = objAllocator.allocate();
    ASSERT_OK(obj0.assertion());
    ASSERT_EQ(obj0->getValue(), 42);
    utils::AllocObjPtr<CtorDtorCount> obj1 = objAllocator.allocate(22);
    ASSERT_OK(obj1.assertion());
    ASSERT_EQ(obj1->getValue(), 22);
    utils::AllocObjPtr<CtorDtorCount> obj2 = objAllocator.allocate();
    ASSERT_OK(obj2.assertion());
    ASSERT_EQ(CtorDtorCount::CtorInvocations, 3U);
    ASSERT_EQ(CtorDtorCount::DtorInvocations, 0U);

    // Check for correct return of INSUFFICIENT_RESOURCES
    utils::AllocObjPtr<CtorDtorCount> objInsufficientResources = objAllocator.allocate();
    ASSERT_EQ(objInsufficientResources.assertion(), StdReturnType::INSUFFICIENT_RESOURCES);
    ASSERT_EQ(CtorDtorCount::CtorInvocations, 3U);
    ASSERT_EQ(CtorDtorCount::DtorInvocations, 0U);

    // Check for correct reallocation and provoke a wrap-around scenario
    obj0.deallocate();
    ASSERT_EQ(obj0.assertion(), StdReturnType::INVALID_STATE);
    ASSERT_EQ(CtorDtorCount::CtorInvocations, 3U);
    ASSERT_EQ(CtorDtorCount::DtorInvocations, 1U);
    utils::AllocObjPtr<CtorDtorCount> obj4 = objAllocator.allocate();
    ASSERT_OK(obj4.assertion());
    ASSERT_EQ(CtorDtorCount::CtorInvocations, 4U);
    ASSERT_EQ(CtorDtorCount::DtorInvocations, 1U);
}

/// @page LinearObjAllocator_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test fail allocation when Mutex lock failed**
///
/// @endverbatim
/// @}
TEST_F(LinearObjAllocator_UT, AllocateFailsWithFailLock)
{
    // Init state should be with no ctor & dtor invocations yet
    EXPECT_EQ(CtorDtorCount::CtorInvocations, 0U);
    EXPECT_EQ(CtorDtorCount::DtorInvocations, 0U);

    // Fill up the allocator and check for fail construction
    FailLockingIn(1);
    utils::AllocObjPtr<CtorDtorCount> obj0 = objAllocator.allocate();
    EXPECT_EQ(obj0.assertion(), StdReturnType::FATAL_ERROR);
}

/// @page LinearObjAllocator_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test fail allocation when Mutex unlock failed**
///
/// @endverbatim
/// @}
TEST_F(LinearObjAllocator_UT, AllocateFailsWithFailUnLock)
{
    // Init state should be with no ctor & dtor invocations yet
    EXPECT_EQ(CtorDtorCount::CtorInvocations, 0U);
    EXPECT_EQ(CtorDtorCount::DtorInvocations, 0U);

    // Fill up the allocator and check for fail construction
    FailUnlockingIn(1);
    utils::AllocObjPtr<CtorDtorCount> obj0 = objAllocator.allocate();
    EXPECT_EQ(obj0.assertion(), StdReturnType::FATAL_ERROR);
}

/// @page LinearObjAllocator_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test specific functionality of AllocObjPtr**
///
/// @endverbatim
/// @}
TEST_F(LinearObjAllocator_UT, AllocObjPtr)
{
    // Check for return of INVALID_STATE, if no allocation has been done
    utils::AllocObjPtr<CtorDtorCount> objInvalid;
    ASSERT_EQ(objInvalid.assertion(), StdReturnType::INVALID_STATE);

    // Check for move constructor & move assignment
    utils::AllocObjPtr<CtorDtorCount> obj0 = objAllocator.allocate(10);
    ASSERT_OK(obj0.assertion());
    // Move assignment
    utils::AllocObjPtr<CtorDtorCount> obj1 = std::move(obj0);
    ASSERT_EQ(obj0.assertion(), StdReturnType::INVALID_STATE);
    ASSERT_OK(obj1.assertion());
    ASSERT_EQ(obj1->getValue(), 10);
    // Move constructor
    utils::AllocObjPtr<CtorDtorCount> obj2{std::move(obj1)};
    ASSERT_EQ(obj1.assertion(), StdReturnType::INVALID_STATE);
    ASSERT_OK(obj2.assertion());
    ASSERT_EQ(obj2->getValue(), 10);

    // Check for all possiblities to dereference the underyling object
    ASSERT_EQ(obj2->getValue(), 10);
    ASSERT_EQ((*obj2).getValue(), 10);
    ASSERT_EQ(obj2.get()->getValue(), 10);

    // Check for the correct boolean identity
    ASSERT_EQ(static_cast<bool>(obj2), true);
    ASSERT_EQ(static_cast<bool>(obj1), false);
}

/// @page LinearObjAllocator_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test correct deallocation when objects move out of scope**
///
/// @endverbatim
/// @}
TEST_F(LinearObjAllocator_UT, OutOfScopeDealloc)
{
    // If the ObjPtr moves out of scope, the resource needs to be deallocated
    {
        utils::AllocObjPtr<CtorDtorCount> obj = objAllocator.allocate();
        ASSERT_EQ(CtorDtorCount::CtorInvocations, 1U);
        ASSERT_EQ(CtorDtorCount::DtorInvocations, 0U);
    }
    ASSERT_EQ(CtorDtorCount::CtorInvocations, 1U);
    ASSERT_EQ(CtorDtorCount::DtorInvocations, 1U);

    // If the allocator moves out of scope, it needs to deallocate all resources
    utils::AllocObjPtr<CtorDtorCount> obj0;
    utils::AllocObjPtr<CtorDtorCount> obj1;
    {
        utils::LinearObjAllocator<CtorDtorCount, NRELEMENTS> innerObjAllocator;
        obj0 = innerObjAllocator.allocate();
        obj1 = innerObjAllocator.allocate();
        ASSERT_EQ(CtorDtorCount::CtorInvocations, 3U);
        ASSERT_EQ(CtorDtorCount::DtorInvocations, 1U);
    }
    ASSERT_EQ(CtorDtorCount::CtorInvocations, 3U);
    ASSERT_EQ(CtorDtorCount::DtorInvocations, 3U);
}

/// @page LinearObjAllocator_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test functionality of an object destroying itself**
///
/// @endverbatim
/// @}
TEST_F(LinearObjAllocator_UT, SelfDestruction)
{
    // Prepare and trigger an object to destroy itself
    utils::AllocObjPtr<CtorDtorCount> obj = objAllocator.allocate();
    CtorDtorCount* selfDestructObj = obj.get();
    selfDestructObj->retrieveOwnerShip(std::move(obj));
    selfDestructObj->destroy();
    ASSERT_EQ(CtorDtorCount::CtorInvocations, 1U);
    ASSERT_EQ(CtorDtorCount::DtorInvocations, 1U);

    // After destruction, we should be able to allocate 3 objects again
    utils::AllocObjPtr<CtorDtorCount> obj0 = objAllocator.allocate();
    ASSERT_OK(obj0.assertion());
    utils::AllocObjPtr<CtorDtorCount> obj1 = objAllocator.allocate();
    ASSERT_OK(obj1.assertion());
    utils::AllocObjPtr<CtorDtorCount> obj2 = objAllocator.allocate();
    ASSERT_OK(obj2.assertion());

    // Prepare and trigger an object to not destroy itself
    CtorDtorCount* selfDestructObj2 = obj2.get();
    selfDestructObj2->retrieveOwnerShip(std::move(obj2));
    ASSERT_EQ(CtorDtorCount::CtorInvocations, 4U);
    ASSERT_EQ(CtorDtorCount::DtorInvocations, 1U);
}

/// @page LinearObjAllocator_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test functionality of an allocator of an abstract class**
///
/// @endverbatim
/// @}
TEST_F(LinearObjAllocator_UT, AbstractClassAllocator)
{
    utils::LinearObjAllocator<Abstract, NRELEMENTS> allocator;

    // Allocate a concrete object and assign it to an abstract AllocObjPtr
    utils::AllocObjPtr<Abstract> obj0_a = static_cast<utils::AllocObjPtr<Abstract>>(allocator.allocate<Concrete0>());
    ASSERT_OK(obj0_a.assertion());
    ASSERT_EQ(obj0_a->foo(), 0);

    // Moving from an abstract AllocObjPtr to concrete AllocObjPtr
    utils::AllocObjPtr<Concrete0> obj0_c = static_cast<utils::AllocObjPtr<Concrete0>>(std::move(obj0_a));
    ASSERT_EQ(obj0_a.assertion(), StdReturnType::INVALID_STATE);
    ASSERT_OK(obj0_c.assertion());
    ASSERT_EQ(obj0_c->foo(), 0);

    // Allocate a concrete AllocObjPtr
    utils::AllocObjPtr<Concrete0> obj1_c = allocator.allocate<Concrete0>();
    ASSERT_OK(obj1_c.assertion());
    ASSERT_EQ(obj1_c->foo(), 0);
    utils::AllocObjPtr<Concrete1> obj2_c = allocator.allocate<Concrete1>();
    ASSERT_OK(obj2_c.assertion());
    ASSERT_EQ(obj2_c->foo(), 1);

    // Moving from a concrete AllocObjPtr to an abstract one
    utils::AllocObjPtr<Abstract> obj2_a = static_cast<utils::AllocObjPtr<Abstract>>(std::move(obj2_c));
    ASSERT_EQ(obj2_c.assertion(), StdReturnType::INVALID_STATE);
    ASSERT_OK(obj2_a.assertion());
    ASSERT_EQ(obj2_a->foo(), 1);
}

/// @page LinearObjAllocator_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Assigning same object for increasing coverage**
///
/// @endverbatim
/// @}
TEST_F(LinearObjAllocator_UT, AssigningSameAllocObjPtrObject)
{
    utils::AllocObjPtr<Abstract> allocObjPtr;
    allocObjPtr = std::move(allocObjPtr);
}

} // namespace LinearObjAllocator_UT

} // namespace testing

} // namespace exm
