//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      Credentials_UT.cpp
/// @brief     UTILS Test Cases for Credentials
/// @copyright Robert Bosch GmbH  2019
/// @author
/// @remarks   to be changed by user: no <BR>
///            platform dependent:    no
///

#include "gtest/gtest.h"
#include "utils/Credentials.hpp"

namespace exm
{

namespace testing
{
/// @brief Fixture for Credentials unit testing
///
/// @page Credentials_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Credentials_UT
///      :id: TS_UT_Credentials
///      :status: accepted
///      :tests:
///         SC_EXM_THCLT
///
///      **Test Scope**
///
///          This test is focusing on Credentials class.
///
///      **Test Design**
///
///          Google test for Credentials class.
///
///      **Test cases**
///
///      .. doxygenpage:: Credentials_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class Credentials_UT
class Credentials_UT : public ::testing::Test
{
public:
    utils::Credentials credentials;
};

/// @page Credentials_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Successful construction**
///
/// @endverbatim
/// @}
TEST_F(Credentials_UT, empty)
{

}

} // namespace testing
} // namespace exm
