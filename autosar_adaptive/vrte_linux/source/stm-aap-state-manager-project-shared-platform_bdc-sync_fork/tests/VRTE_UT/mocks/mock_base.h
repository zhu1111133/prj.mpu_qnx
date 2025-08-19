//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
// class for helper to automate some stuff for unit tests
//=============================================================================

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

#endif  // MOCK_LOGGING_H_INCLUDED
