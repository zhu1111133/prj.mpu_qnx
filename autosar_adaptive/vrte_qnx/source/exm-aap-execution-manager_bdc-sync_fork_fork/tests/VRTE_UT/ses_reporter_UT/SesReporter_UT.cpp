//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file      SesReporter_UT.cpp
 *  \brief     REP Test Cases
 *  \copyright DENSO Corporation 2024
 *  \author    Yuki Yasui
 */

#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "Mock_supervised_entity.hpp"

#define protected public
#define private public

#include "SesReporter.hpp"
#include "utils/DaemonMemoryPool.hpp"
#undef private
#undef protected

#include <iostream>

namespace exm
{

namespace ses
{
class SesReporter_Test : public SesReporter
{
public:
    SesReporter_Test() : SesReporter::SesReporter()
    {
        // left empty
    }
};
} // namespace ses

namespace testing
{
/// @class   SesReporter_UT
/// @brief   Fixture for SesReporter unit test

/// @page SesReporter_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SesReporter_UT
///      :id: TS_UT_SesReporter
///      :status: accepted
///      :tests: SC_EXM_SES_REPORTER
///
///      **Test Scope**
///
///          This unit test case is to verify the functionalities of SesReporter_UT class.
///
///      **Test Design**
///
///          Google test for SesReporter_UT class.
///
///      **Test cases**
///
///      .. doxygenpage:: SesReporter_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    SesReporter_UT
class SesReporter_UT : public ::testing::Test
{
public:

    /*! \brief  Sets up the stuff shared by all tests in this test case.
     *
     * Google Test will call Foo::SetUpTestCase() before running the first
     * test in test case Foo.  Hence a sub-class can define its own
     * SetUpTestCase() method to shadow the one defined in the super class
     */
    static void SetUpTestCase()
    {
        exm::utils::InitDaemonMemoryPool();
    }

    /*! \brief Tears down the stuff shared by all tests in this test case.
     *
     * Google Test will call Foo::TearDownTestCase() after running the last
     * test in test case Foo.  Hence a sub-class can define its own
     * TearDownTestCase() method to shadow the one defined in the super class
     */
    static void TearDownTestCase()
    {
        exm::utils::DeInitDaemonMemoryPool();
    }
    
    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    virtual void SetUp() {}

    /*! \brief TearDown Test Fixture
     *
     *  This is called for every test fixture (TEST_F) after the test body execution
     *
     *  \return void
     *
     */
    virtual void TearDown() {}

    ses::SesReporter_Test sesReporter{};
};

/// @page SesReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test successful call to notificateCheckpoint**
///
/// @endverbatim
/// @}
TEST_F(SesReporter_UT, notificateCheckpoint)
{
    ara::core::StringView g_se_alive_sup_exm_rportInstancePath("exm/RootSwComponentPrototype_exm/se_alive_sup_exm_RPort");
    ara::core::InstanceSpecifier g_se_alive_sup_exm_rportInstance =
            ara::core::InstanceSpecifier::Create(g_se_alive_sup_exm_rportInstancePath).Value();
    ara::phm::s_mockSupervisedEntity_p = std::make_unique<ara::phm::MockSupervisedEntity>(g_se_alive_sup_exm_rportInstance);

    EXPECT_CALL(*ara::phm::s_mockSupervisedEntity_p, ReportCheckpoint(::testing::_)).Times(0);

    sesReporter.notificateCheckpoint();

    EXPECT_CALL(*ara::phm::s_mockSupervisedEntity_p, ReportCheckpoint(::testing::_)).Times(2);

    sesReporter.enableNotification();
    sesReporter.notificateCheckpoint();
    sesReporter.notificateCheckpoint();

    EXPECT_CALL(*ara::phm::s_mockSupervisedEntity_p, ReportCheckpoint(::testing::_)).Times(0);

    sesReporter.disableNotification();
    sesReporter.notificateCheckpoint();

    ara::phm::s_mockSupervisedEntity_p = nullptr;
}

/// @page SesReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test suervisedEntity creation runtime error**
///
/// @endverbatim
/// @}
TEST_F(SesReporter_UT, supervisedEntityCreateRuntimeError)
{
    ara::core::StringView g_se_alive_sup_exm_rportInstancePath("exm/RootSwComponentPrototype_exm/se_alive_sup_exm_RPort");
    ara::core::InstanceSpecifier g_se_alive_sup_exm_rportInstance =
            ara::core::InstanceSpecifier::Create(g_se_alive_sup_exm_rportInstancePath).Value();
    ara::phm::s_mockSupervisedEntity_p = std::make_unique<ara::phm::MockSupervisedEntity>(g_se_alive_sup_exm_rportInstance);

    ara::phm::s_runtime_error_flg = true;
    EXPECT_CALL(*ara::phm::s_mockSupervisedEntity_p, ReportCheckpoint(::testing::_)).Times(0);

    sesReporter.enableNotification();
    sesReporter.notificateCheckpoint();
    sesReporter.notificateCheckpoint();

    ara::phm::s_runtime_error_flg = false;
    ara::phm::s_mockSupervisedEntity_p = nullptr;
}

/// @page SesReporter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test suervisedEntity creation bad alloc**
///
/// @endverbatim
/// @}
TEST_F(SesReporter_UT, supervisedEntityCreateBadAlloc)
{
    ara::core::StringView g_se_alive_sup_exm_rportInstancePath("exm/RootSwComponentPrototype_exm/se_alive_sup_exm_RPort");
    ara::core::InstanceSpecifier g_se_alive_sup_exm_rportInstance =
            ara::core::InstanceSpecifier::Create(g_se_alive_sup_exm_rportInstancePath).Value();
    ara::phm::s_mockSupervisedEntity_p = std::make_unique<ara::phm::MockSupervisedEntity>(g_se_alive_sup_exm_rportInstance);

    ara::phm::s_bad_alloc_flg = true;
    EXPECT_CALL(*ara::phm::s_mockSupervisedEntity_p, ReportCheckpoint(::testing::_)).Times(0);

    sesReporter.enableNotification();
    sesReporter.notificateCheckpoint();
    sesReporter.notificateCheckpoint();

    ara::phm::s_bad_alloc_flg = false;
    ara::phm::s_mockSupervisedEntity_p = nullptr;
}

} // namespace testing
} // namespace exm
