//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/bosch/vrte/stm/mock_base.hpp
/// @brief     Class for helper to automate some stuff for unit tests.
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_BASE_HPP_INCLUDED
#define MOCK_BASE_HPP_INCLUDED

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <vector>

#define CHECK_THIS_POINTER                                                                                             \
    const auto ptr = reinterpret_cast<const void*>(this);                                                              \
    EXPECT_NE(nullptr, ptr);

namespace bosch
{
namespace vrte
{
namespace stm
{

class IMockContainer
{
public:
    virtual void setup()    = 0;
    virtual void teardown() = 0;
    virtual void verify()   = 0;
};

class MockList
{
public:
    /// call verify() on all mocks in order to make sure
    /// that all expectations are met at the end of a test case.
    void verify()
    {
        for (auto* elem : m_mocklist)
        {
            elem->verify();
        }
    }

    // Call setup() on all mocks in order to make sure that
    // the mock objects (it->m_ptr) are created after the
    // test environment setup.
    void setup()
    {
        for (auto* mock : m_mocklist)
        {
            mock->setup();
        }
    }

    // Call remove() on all mocks in order to make sure that
    // the mock objects (it->m_ptr) are destroyed when the
    // test finished (TearDownTestCase) and before the
    // test environment teardown.
    void teardown()
    {
        for (auto* mock : m_mocklist)
        {
            mock->teardown();
        }
    }

    void push_back(IMockContainer* mock)
    {
        m_mocklist.push_back(mock);
    }

private:
    std::vector<IMockContainer*> m_mocklist;
};

static MockList g_mockList;

template <class T> class MockContainer : public IMockContainer
{
public:
    MockContainer(T*& ptr)
        : m_ptr(ptr)
    {
        m_ptr = nullptr;
        g_mockList.push_back(this);
    }

    ~MockContainer()
    {
        if (m_ptr)
        {
            delete m_ptr;
        }
    }

    void setup() override
    {
        if (!m_ptr)
        {
            m_ptr = new T();
        }
    }

    void teardown() override
    {
        if (m_ptr)
        {
            delete m_ptr;
            m_ptr = nullptr;
        }
    }

    void verify() override
    {
        if (m_ptr)
        {
            ::testing::Mock::VerifyAndClearExpectations(m_ptr);
        }
    }

private:
    T*& m_ptr;
};

}  // namespace stm
}  // namespace vrte
}  // namespace bosch

/// This macro is used to automatically add a mock pointer to the global mock pointer list.
/// This list of mocks will be automatically created in SetUpTestCase() and destroyed in
/// TearDownTestCase(). After every test case (in TearDown()), these mocks will be verified.
/// In order for this to work, the test class has to be subclass of StateManagementTest.
///
/// Parameters:
///     CLASS       Mock class
///     POINTER     Pointer to global mock object
#define CREATE_MOCK_INSTANCE(CLASS, POINTER) bosch::vrte::stm::MockContainer<CLASS> CLASS##instance(POINTER)

/// Specialized version of the above macro, if a macro is templated.
///
/// Parameters:
///     CLASS       Mock class
///     DELEGATE    Delegate class which holds the mock pointer as static member.
///     TEMPLATE    Template parameter of mock class.
///     TYPENAME    A typename to be used in CREATE_MOCK_INSTANCE
#define CREATE_MOCK_INSTANCE_T(CLASS, DELEGATE, TEMPLATE, TYPENAME)                                                    \
    template <> CLASS<TEMPLATE>* DELEGATE<TEMPLATE>::mock = nullptr;                                                   \
    typedef CLASS<TEMPLATE>      TYPENAME;                                                                             \
    CREATE_MOCK_INSTANCE(TYPENAME, DELEGATE<TEMPLATE>::mock);

/// @brief Base class for tests using STM mocks.
/// @note When overriding `TearDown()`, you have to call `StateManagementTest::TearDown()`.
class StateManagementTest : public ::testing::Test
{
public:
    static void SetUpTestCase()
    {
        bosch::vrte::stm::g_mockList.setup();
    }

    static void TearDownTestCase()
    {
        bosch::vrte::stm::g_mockList.teardown();
    }

    void TearDown() override
    {
        bosch::vrte::stm::g_mockList.verify();
    }
};

#endif  // MOCK_BASE_HPP_INCLUDED
