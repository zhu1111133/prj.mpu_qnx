//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/ara/diag/mock_diagmonitor.cpp
/// @brief     Stub implementation of ara::diag::Monitor class
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#include "mock_diagmonitor.hpp"
#include <ara/diag/monitor.h>

namespace ara
{
namespace diag
{
Monitor::Monitor(const ara::core::InstanceSpecifier& /*specifier*/,
                 std::function<void(InitMonitorReason)> initMonitor,
                 std::function<int8_t(void)> /*getFaultDetectionCounter*/)
{
    bosch::vrte::stm::mock::MockCAraDiagMonitor::GetDelegatee().setInitMonitorPtr(initMonitor);
}
void Monitor::ReportMonitorAction(MonitorAction f_action) const
{
    bosch::vrte::stm::mock::MockCAraDiagMonitor::GetDelegatee().ReportMonitorAction(f_action);
}
}  // namespace diag
}  // namespace ara
