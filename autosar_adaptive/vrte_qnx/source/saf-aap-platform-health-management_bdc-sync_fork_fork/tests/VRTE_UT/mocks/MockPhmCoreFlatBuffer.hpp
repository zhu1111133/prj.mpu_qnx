//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#ifndef MOCK_PHM_CORE_FLAT_BUFFER_HPP_INCLUDED
#define MOCK_PHM_CORE_FLAT_BUFFER_HPP_INCLUDED

#include <cstdint>

#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/vector.h"
#include "flatc/phmcore_flatcfg_generated.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "mock_flatcfg.h"

namespace PHMCOREFlatBuffer
{

// Mock of class PHMFlatBuffer::PHMEcuCfg
class MockPHMCOREEcuCfg : public PHMCOREFlatBuffer::PHMCOREEcuCfg
{
public:
    MockPHMCOREEcuCfg() : PHMCOREFlatBuffer::PHMCOREEcuCfg()
    {
    }
    MOCK_METHOD((const FlatBufferVector<PHMCOREFlatBuffer::Watchdog*>*), watchdogs, (), (const));
    MOCK_METHOD((const FlatBufferVector<PHMCOREFlatBuffer::PhmConfig*>*), config, (), (const));
};

static MockPHMCOREEcuCfg* s_mockPHMCOREEcuCfg_p;

int32_t PHMCOREEcuCfg::versionMajor() const
{
    return m_versionMajor;
}

int32_t PHMCOREEcuCfg::versionMinor() const
{
    return m_versionMinor;
}

const FlatBufferVector<PHMCOREFlatBuffer::Watchdog*>* PHMCOREEcuCfg::watchdogs() const
{
    return s_mockPHMCOREEcuCfg_p->watchdogs();
}

const FlatBufferVector<PHMCOREFlatBuffer::PhmConfig*>* PHMCOREEcuCfg::config() const
{
    return s_mockPHMCOREEcuCfg_p->config();
}

bool PhmConfig::enableTerminationRequest() const
{
    return *m_enableTerminationRequest;
}

bool PhmConfig::hasValueEnableTerminationRequest() const
{
    return m_enableTerminationRequest.has_value();
}

std::uint32_t PhmConfig::periodicity() const
{
    return m_periodicity;
}

std::uint16_t PhmConfig::bufferSizeSupervisedEntity() const
{
    return m_bufferSizeSupervisedEntity;
}

std::uint16_t PhmConfig::bufferSizeAliveSupervision() const
{
    return m_bufferSizeAliveSupervision;
}

std::uint16_t PhmConfig::bufferSizeDeadlineSupervision() const
{
    return m_bufferSizeDeadlineSupervision;
}

std::uint16_t PhmConfig::bufferSizeLogicalSupervision() const
{
    return m_bufferSizeLogicalSupervision;
}

std::uint16_t PhmConfig::bufferSizeLocalSupervision() const
{
    return m_bufferSizeLocalSupervision;
}

std::uint16_t PhmConfig::bufferSizeGlobalSupervision() const
{
    return m_bufferSizeGlobalSupervision;
}

Watchdog::Watchdog(const Watchdog& rhs) :
    m_shortName(rhs.m_shortName),
    m_maxTimeout(rhs.m_maxTimeout),
    m_deviceFilePath(rhs.m_deviceFilePath),
    m_deactivateOnShutdown(rhs.m_deactivateOnShutdown),
    m_requireMagicClose(rhs.m_requireMagicClose)
{
}

const ara::core::String* Watchdog::shortName() const
{
    return &m_shortName;
}

const ara::core::String* Watchdog::deviceFilePath() const
{
    return &m_deviceFilePath;
}

uint32_t Watchdog::maxTimeout() const
{
    return m_maxTimeout;
}

bool Watchdog::deactivateOnShutdown() const
{
    return *m_deactivateOnShutdown;
}

bool Watchdog::hasValueDeactivateOnShutdown() const
{
    return m_deactivateOnShutdown.has_value();
}

bool Watchdog::requireMagicClose() const
{
    return *m_requireMagicClose;
}

bool Watchdog::hasValueRequireMagicClose() const
{
    return m_requireMagicClose.has_value();
}

}  // namespace PHMCOREFlatBuffer

#endif  // MOCK_PHM_CORE_FLAT_BUFFER_HPP_INCLUDED
