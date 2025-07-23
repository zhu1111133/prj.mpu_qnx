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
/// @file      tests/VRTE_UT/mocks/utilities/mock_pipe.hpp
/// @brief     Mock checking pipe functions
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_PIPE_HPP_INCLUDED
#define MOCK_PIPE_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"

class MockPipe
{
public:
    MOCK_METHOD2(popen, FILE*(const char*, const char*));
    MOCK_METHOD1(pclose, int(FILE*));
};

MockPipe* g_MockPipePtr = nullptr;

CREATE_MOCK_INSTANCE(MockPipe, g_MockPipePtr);

FILE* popenMock(const char* command, const char* type)
{
    return g_MockPipePtr->popen(command, type);
}

int pcloseMock(FILE* f)
{
    return g_MockPipePtr->pclose(f);
}

#endif  // MOCK_PIPE_HPP_INCLUDED
