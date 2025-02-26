//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      LinearObjAllocator_UT.cpp
/// @brief     Declaration/Definition of T_UTILS_Vector
/// @author    crg2fe
//=============================================================================

#include "gtest/gtest.h"
#include "TestMacros.hpp"

#include "utils/Allocator.hpp"
#include "log/Debug.hpp"
#include <string.h>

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
///
///      **Test Scope**
///
///          This test is focusing on LinearObjAllocator class.
///
///      **Test Design**
///
///          Google test for LinearObjAllocator class.
///
///      **Test cases**
///
///      .. doxygenpage:: LinearObjAllocator_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
// Use a distinct namespace to prevent naming conflicts due to same test class names
namespace LinearObjAllocator_UT {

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
        int foo() {return 0;}
};

/// @brief Class for testing creation of an abstract class allocator and allocating concrete instances
class Concrete1 : public Abstract
{
    public:
        int foo() {return 1;}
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
    utils::AllocObjPtr<Abstract> obj0_a = allocator.allocate<Concrete0>();
    ASSERT_OK(obj0_a.assertion());
    ASSERT_EQ(obj0_a->foo(), 0);

    // Moving from an abstract AllocObjPtr to concrete AllocObjPtr
    utils::AllocObjPtr<Concrete0> obj0_c = std::move(obj0_a);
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
    utils::AllocObjPtr<Abstract> obj2_a = std::move(obj2_c);
    ASSERT_EQ(obj2_c.assertion(), StdReturnType::INVALID_STATE);
    ASSERT_OK(obj2_a.assertion());
    ASSERT_EQ(obj2_a->foo(), 1);
}

} // namespace LinearObjAllocator_UT

} // namespace testing

} // namespace exm
