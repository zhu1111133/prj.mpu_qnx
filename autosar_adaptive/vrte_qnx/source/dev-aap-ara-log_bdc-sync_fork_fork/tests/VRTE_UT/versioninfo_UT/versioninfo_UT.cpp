//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) [2024] ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "VersionInfo_LibrbAralog.h"

/// @brief VersionInfo Unit-Tests
///
/// @page VersionInfoLibRbAraLogUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: VersionInfo_LibrbAralog
///    :id: TS_UT_VERSION_INFO
///    :status: accepted
///    :tests: SC_LOG_CORE, SWS_AUTOSAR_LOGANDTRACE_EXT_183944
///    :satisfied_by: UT_TESTFILE_VERSION_INFO
///    :tags: test_interface, test_req_based, no_test_equi_class, no_test_fault_inj, no_test_boundary
///
///    Test Design
///    """""""""""
///    - The internal method``VersionInfo_LibrbAralog()`` is tested.
///    - Current Version Information written into the VersionInfo section of the ELF is verified.
///
///    .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///       :project: dev-aap-ara-log
///
///    Justification for unused test strategies
///    """"""""""""""""""""""""""""""""""""""""
///
///    1. There is no different group of inputs and all threads execute the same logic, so there is no need for equivalence class test strategy.
///    2. There are no specific faults that can be injected into these functions due to their simplistic nature of implementation,
///       hence fault-injection technique is not employed here.
///    3. The test does not involve any specific boundary condition so we do not use boundary value test strategy.
///
///@endverbatim

namespace versioninfo_ut {

TEST(VersionInfo_LibrbAralog, getVersionInfo)
{
   ASSERT_STREQ( VersionInfo_LibrbAralog(), "{\"name\":\"librb-aralog\",\"version\":\"5.2.11\"}" );
}

} // namespace versioninfo_ut
