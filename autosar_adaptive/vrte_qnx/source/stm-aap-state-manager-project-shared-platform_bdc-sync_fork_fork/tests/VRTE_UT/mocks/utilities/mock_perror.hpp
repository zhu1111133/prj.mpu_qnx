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
/// @file      tests/VRTE_UT/mocks/utilities/mock_perror.hpp
/// @brief     Mock checking perror
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_PERROR_HPP_INCLUDED
#define MOCK_PERROR_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"

class MockPerror
{
public:
    MOCK_METHOD1(perror, void(const char*));
};

MockPerror* g_MockPerrorPtr = nullptr;

CREATE_MOCK_INSTANCE(MockPerror, g_MockPerrorPtr);

void perrorMock(const char* errorString)
{
    return g_MockPerrorPtr->perror(errorString);
}

#endif  // MOCK_PERROR_HPP_INCLUDED
