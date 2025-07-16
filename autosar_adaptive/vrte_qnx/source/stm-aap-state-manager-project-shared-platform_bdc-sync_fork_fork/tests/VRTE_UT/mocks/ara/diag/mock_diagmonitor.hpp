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
/// @file      tests/VRTE_UT/mocks/ara/diag/mock_diagmonitor.hpp
/// @brief     MockDelegatee for ara::diag::Monitor class
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================
#ifndef MOCK_DIAGMONITOR_HPP_INCLUDED
#define MOCK_DIAGMONITOR_HPP_INCLUDED

#include "ara/core/result.h"
#include "ara/diag/monitor.h"
#include "utilities/mock_delegatee.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace mock
{

/// @brief: MockDelegatee for ara::diag::Monitor class. All the functions of ara::diag::Monitor class shall call these
/// functions

class MockCAraDiagMonitor : public MockDelegatee<MockCAraDiagMonitor>
{
public:
    static inline const char* GetMockName()
    {
        return "MockCAraDiagMonitor";
    }
    static MockCAraDiagMonitor& GetDelegatee()
    {
        return MockDelegatee<MockCAraDiagMonitor>::GetDelegatee();
    }

    /// @brief: This function is called by the ara::diag::Monitor constructor (in stub implementation). The pointer is
    /// used to call the callback function iin tests
    /// @param[in]: f_initMonitor: callback function pointer
    void setInitMonitorPtr(std::function<void(ara::diag::InitMonitorReason)> f_initMonitor)
    {
        m_initMonitor = f_initMonitor;
    }
    MOCK_CONST_METHOD1(ReportMonitorAction, void(ara::diag::MonitorAction f_action));

    std::function<void(ara::diag::InitMonitorReason)> m_initMonitor;
};

}  // namespace mock
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // MOCK_DIAGMONITOR_HPP_INCLUDED
