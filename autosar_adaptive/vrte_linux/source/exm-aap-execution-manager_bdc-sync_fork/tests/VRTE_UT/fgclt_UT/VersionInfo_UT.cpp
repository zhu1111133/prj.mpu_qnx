//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file
 *  \brief     FGCLT Test Cases for VersionInfo_LibrbStateClient
 *  \copyright DENSO Corporation
 *  \author    Denis Gurita
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */

#include "gtest/gtest.h"
#include "TestMacros.hpp"
#include "VersionInfo_LibrbStateClient.h"


namespace exm
{
namespace testing
{
/// @brief Fixture for unit testing of the VersionInfo_LibrbStateClient

/// @page VersionInfo_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: VersionInfo_UT
///      :id: TS_UT_VersionInfo
///      :status: accepted
///      :tests: SC_EXM_FGCLT
///
///      **Test Scope**
///
///           This test is focusing on the functionality of the VersionInfo_Librb_StateClient function.
///
///      **Test Design**
///
///          Google test with mocked interfaces for VersionInfo_LibrbStateClient_UT.
///
///      **Test cases**
///
///      .. doxygenpage:: VersionInfo_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    VersionInfo_UT
/// @brief    Fixture for VersionInfo_LibrbStateClient component testing
///
class VersionInfo_UT : public ::testing::Test
{
    public:

    VersionInfo_UT() {}

    virtual void SetUp() override
    {

    }

    virtual void TearDown() override
    {

    }
};

/// @page VersionInfo_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Calling the VersionInfo_Librb_StateClient function and verifying the returned value**
///
/// @endverbatim
/// @}
TEST_F(VersionInfo_UT, ReturnTest)
{
    const char *versionInfo = "";
    versionInfo = VersionInfo_Librb_StateClient();
    ASSERT_NE(versionInfo, "");
}

}
}