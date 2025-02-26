//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/bosch/vrte/stm/mock_githash.hpp
/// @brief     Mock for class "CSupervisionHandler"
/// @copyright Robert Bosch GmbH 2022-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_GITHASH_HPP_INCLUDED
#define MOCK_GITHASH_HPP_INCLUDED

#include "bosch/vrte/stm/mock_base.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{

class MockGitHash
{
public:
    MOCK_METHOD0(GitHash, char*());
};

MockGitHash* g_MockGitHashPtr = nullptr;

CREATE_MOCK_INSTANCE(MockGitHash, g_MockGitHashPtr);

const char* GitHash()
{
    return g_MockGitHashPtr->GitHash();
}

}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_GITHASH_HPP_INCLUDED
