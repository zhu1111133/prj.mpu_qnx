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
/// @file      tests/VRTE_UT/mocks/std/mock_queue.hpp
/// @brief     Mock of std::queue
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_QUEUE_HPP_INCLUDED
#define MOCK_QUEUE_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"
#include "bosch/vrte/stm/types.hpp"

namespace std
{

template <typename T> class Mock_queue
{
public:
    MOCK_CONST_METHOD0_T(front, const T&());
    MOCK_CONST_METHOD0_T(back, const T&());
    MOCK_CONST_METHOD0_T(empty, bool());
    MOCK_CONST_METHOD0_T(size, size_t());
    MOCK_METHOD1_T(push, void(const T&));
    MOCK_METHOD1_T(push, void(T&));
    MOCK_METHOD0_T(pop, void());
};

template <typename T> class Mock_queueDelegate
{
public:
    static Mock_queue<T>* mock;

    const T& front() const
    {
        return mock->front();
    }

    const T& back() const
    {
        return mock->back();
    }

    bool empty() const
    {
        return mock->empty();
    }

    size_t size() const
    {
        return mock->size();
    }

    void push(const T& value)
    {
        mock->push(value);
    }

    void push(T& value)
    {
        mock->push(value);
    }

    void pop()
    {
        mock->pop();
    }
};

}  // namespace std

#endif  // MOCK_QUEUE_HPP_INCLUDED
