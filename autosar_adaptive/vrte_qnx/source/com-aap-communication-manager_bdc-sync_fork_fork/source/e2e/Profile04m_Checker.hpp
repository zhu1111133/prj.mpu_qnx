//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by DENSO CORPORATION and Robert Bosch GmbH.
// All rights reserved.
//
// This file is property of DENSO CORPORATION and Robert Bosch GmbH. Any
// unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law. Its content is
// company confidential.
//=============================================================================

#ifndef PROFILE_04M_CHECKER_HPP
#define PROFILE_04M_CHECKER_HPP

#include "Profile04m_Common.hpp"
#include "StateMachine.hpp"

namespace com
{
namespace e2e
{
namespace profile04m
{
class Checker : public IE2EChecker, protected ProfileCommon
{
public:
    using E2ESMState = ara::com::e2e::SMState;

    Checker(const ProfileConfig_04m& profileConfig);

    std::size_t getE2EHeaderLength() override;
    e2eResult check(const uint8_t* buffer,
                    std::size_t length,
                    const uint8_t* additionalHeader,
                    std::size_t additionalHeaderLength) override;
    e2eResult check(MessageType messageType,
                    MessageResult messageResult,
                    uint32_t counter,
                    const uint8_t* buffer,
                    std::size_t length) override;
    e2eResult check(MessageType messageType,
                    MessageResult messageResult,
                    uint32_t& dataId,
                    uint32_t& sourceId,
                    uint32_t& counter,
                    const uint8_t* buffer,
                    std::size_t length) override;
    void setOffset(uint32_t offset) override;

private:
    /**
     * @brief Checks the E2E header to be valid (exclude checking sourceId and counter)
     * @param messageType MessageType
     * @param messageResult MessageResult
     * @param sourceId Received sourceId
     * @param counter Received counter
     * @param buffer Input buffer which contains the E2E header
     * @param length Size of the Input buffer
     * @return validation
     */
    bool checkData(MessageType messageType,
                   MessageResult messageResult,
                   uint32_t& sourceId,
                   uint16_t& counter,
                   const uint8_t* buffer,
                   uint16_t length) const;

    /**
     * @brief Compare counters and output appropriate checkstatus
     * @param[in] receivedCounter Received counter
     * @param[in] counter Request counter
     * @return checkStatus
     */
    static InternalProfileCheckStatus getCheckStatus(uint16_t receivedCounter, uint32_t counter);

    E2ESMState m_smStatus{E2ESMState::kNoData};
    bool m_receivedAny{false};
    StateMachine m_stateMachine;
};

} // namespace profile04m
} // namespace e2e
} // namespace com

#endif
