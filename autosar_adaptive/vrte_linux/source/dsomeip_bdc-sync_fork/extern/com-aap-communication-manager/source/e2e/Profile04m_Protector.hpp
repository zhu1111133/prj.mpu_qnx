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

#ifndef PROFILE_04M_PROTECTOR_HPP
#define PROFILE_04M_PROTECTOR_HPP

#include "Profile04m_Common.hpp"

namespace com
{
namespace e2e
{
namespace profile04m
{
class Protector : public IE2EProtector, protected ProfileCommon
{
public:
    Protector(const ProfileConfig_04m& profileConfig);

    std::size_t getE2EHeaderLength() override;
    ProtectStatus protect(uint8_t* buffer,
                                  std::size_t length,
                                  const uint8_t* additionalHeader,
                                  std::size_t additionalHeaderLength) override;
    ProtectStatus protect(MessageType messageType,
                                  MessageResult messageResult,
                                  uint32_t& counter,
                                  uint8_t* buffer,
                                  std::size_t length) override;
    ProtectStatus protect(MessageType messageType,
                                  MessageResult messageResult,
                                  uint32_t sourceId,
                                  uint32_t counter,
                                  uint8_t* buffer,
                                  std::size_t length) override;
    void setOffset(uint32_t offset) override;
};

} // namespace profile04m
} // namespace e2e
} // namespace com

#endif
