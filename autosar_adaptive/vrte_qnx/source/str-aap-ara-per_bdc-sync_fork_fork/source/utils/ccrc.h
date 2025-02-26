/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef UTILS_CCRC_H
#define UTILS_CCRC_H

#include "utils/icrc.h"
#include "utils/pmr.h"

#include "ara/core/result.h"
#include "ara/core/string.h"

#include <cstdint>

namespace utils
{

class CCrcJ1850 : public CICrc
{
public:
    CCrcJ1850() = default;
    ~CCrcJ1850() override = default;

    ara::core::Result<uint64_t>
    calc(const uint8_t* data, uint32_t length, uint64_t init, bool first) override;
    ara::core::Result<uint64_t>
    calc(const utils::pmr::String& data, uint64_t init, bool first) override;
};

class CCrc8H2F : public CICrc
{
public:
    CCrc8H2F() = default;
    ~CCrc8H2F() override = default;

    ara::core::Result<uint64_t>
    calc(const uint8_t* data, uint32_t length, uint64_t init, bool first) override;
    ara::core::Result<uint64_t>
    calc(const utils::pmr::String& data, uint64_t init, bool first) override;
};

class CCrcCCITFalse : public CICrc
{
public:
    CCrcCCITFalse() = default;
    ~CCrcCCITFalse() override = default;

    ara::core::Result<uint64_t>
    calc(const uint8_t* data, uint32_t length, uint64_t init, bool first) override;
    ara::core::Result<uint64_t>
    calc(const utils::pmr::String& data, uint64_t init, bool first) override;
};

class CCrcEthernet : public CICrc
{
public:
    CCrcEthernet() = default;
    ~CCrcEthernet() override = default;

    ara::core::Result<uint64_t>
    calc(const uint8_t* data, uint32_t length, uint64_t init, bool first) override;
    ara::core::Result<uint64_t>
    calc(const utils::pmr::String& data, uint64_t init, bool first) override;
};

class CCrc32P4 : public CICrc
{
public:
    CCrc32P4() = default;
    ~CCrc32P4() override = default;

    ara::core::Result<uint64_t>
    calc(const uint8_t* data, uint32_t length, uint64_t init, bool first) override;
    ara::core::Result<uint64_t>
    calc(const utils::pmr::String& data, uint64_t init, bool first) override;
};

class CCrc0x42F0E1EBA9EA3693 : public CICrc
{
public:
    CCrc0x42F0E1EBA9EA3693() = default;
    ~CCrc0x42F0E1EBA9EA3693() override = default;

    ara::core::Result<uint64_t>
    calc(const uint8_t* data, uint32_t length, uint64_t init, bool first) override;
    ara::core::Result<uint64_t>
    calc(const utils::pmr::String& data, uint64_t init, bool first) override;
};

}  // namespace utils

#endif  // UTILS_CCRC_H
