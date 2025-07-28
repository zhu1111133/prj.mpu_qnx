//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/bosch/vrte/stm/sh/mock_base.h
/// @brief     Class for helper to automate some stuff for unit tests.
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

// The file is copied to the folder "tests/VRTE_UT/mocks/bosch/vrte/stm/sh" to overcome
// the issue with the inclusion of the mocked/stubbed versions which are located under
// "tests/VRTE_UT/mocks" and which would be used instead of the original files from the
// installed Conan packages of the respective FC.
//
// The unit tests of sh::CSupervisionHandlerProject needs to used the original files :
//
//   - "ara/core/instance_specifier.h" from package "core-types"
//   - "ara/phm/supervised_entity.h"   from package "ara-phm"

#ifndef MOCK_BASE_H_INCLUDED
#define MOCK_BASE_H_INCLUDED

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <vector>

namespace MockHelper
{

class MockBase
{
public:
    virtual ~MockBase() = default;
    virtual void verify() {}
    virtual void remove() {}
};

class MockList
{
public:
    void verify()
    {
        for (auto it : m_mocklist)
        {
            it->verify();
        }
    }
    void remove()
    {
        for (auto it : m_mocklist)
        {
            it->remove();
        }
    }
    void push_back(MockBase* mockbase)
    {
        m_mocklist.push_back(mockbase);
    }
    std::vector<MockBase*> m_mocklist;
};

static MockList mockList;

template <class T> class MockBaseImpl : public MockBase
{
public:
    MockBaseImpl(T*& ptr)
        : m_ptr(ptr)
    {
        m_ptr = new T();
        mockList.push_back(this);
    }
    ~MockBaseImpl()
    {
        if (m_ptr)
        {
            delete m_ptr;
        }
    }
    virtual void remove()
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
    T*& m_ptr;
};

};  // namespace MockHelper

#define CREATE_MOCK_INSTANCE(cl, ptr) MockHelper::MockBaseImpl<cl> cl##instance(ptr);

#define DELETE_ALL_MOCKS MockHelper::mockList.remove();
#define VERIFY_ALL_MOCKS MockHelper::mockList.verify();

#endif  // MOCK_BASE_H_INCLUDED
