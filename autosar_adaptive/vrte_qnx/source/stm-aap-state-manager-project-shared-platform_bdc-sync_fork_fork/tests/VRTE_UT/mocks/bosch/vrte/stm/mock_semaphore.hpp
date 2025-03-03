//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/bosch/vrte/stm/mock_semaphore.hpp
/// @brief     Mock for class "Semaphore"
/// @copyright Robert Bosch GmbH 2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_SEMAPHORE_HPP_INCLUDED
#define MOCK_SEMAPHORE_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"
#include "bosch/vrte/stm/semaphore.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{

class Mock_Semaphore
{
public:
    MOCK_CONST_METHOD0(release, void());
    MOCK_CONST_METHOD0(acquire, void());
    MOCK_CONST_METHOD1(acquire, bool(const std::chrono::milliseconds& f_timeout));
};

Mock_Semaphore* g_mock_Semaphore = nullptr;

CREATE_MOCK_INSTANCE(Mock_Semaphore, g_mock_Semaphore);

Semaphore::Semaphore(int32_t) {}

void Semaphore::release()
{
    g_mock_Semaphore->release();
}

void Semaphore::acquire()
{
    g_mock_Semaphore->acquire();
}

bool Semaphore::acquire(const std::chrono::milliseconds& f_timeout)
{
    return g_mock_Semaphore->acquire(f_timeout);
}

}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // #ifdef MOCK_SEMAPHORE_HPP_INCLUDED
