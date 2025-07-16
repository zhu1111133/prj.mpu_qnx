/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_CRC_H
#define MOCK_CRC_H

#include "utils/icrc.h"
#include "utils/pmr.h"

#include <gmock/gmock.h>

using ara::core::Result;

using utils::CICrc;

class MockCrc : public CICrc
{
public:
    ~MockCrc() {};
    MOCK_METHOD(Result<std::uint64_t>, calc, (const std::uint8_t*, std::uint32_t, std::uint64_t, bool), (override));
    MOCK_METHOD(Result<std::uint64_t>, calc, (const utils::pmr::String&, std::uint64_t, bool), (override));
};

class CCrcJ1850 : public CICrc
{
public:
    CCrcJ1850();
    ~CCrcJ1850();
    MOCK_METHOD(Result<std::uint64_t>, calc, (const std::uint8_t*, std::uint32_t, std::uint64_t, bool), (override));
    MOCK_METHOD(Result<std::uint64_t>, calc, (const utils::pmr::String&, std::uint64_t, bool), (override));
};

CCrcJ1850::CCrcJ1850()
{ }  // fix vrteb warning [-Wpedantic]

CCrcJ1850::~CCrcJ1850()
{ }  // fix vrteb warning [-Wpedantic]

class CCrcCCITFalse : public CICrc
{
public:
    CCrcCCITFalse();
    ~CCrcCCITFalse();
    MOCK_METHOD(Result<std::uint64_t>, calc, (const std::uint8_t*, std::uint32_t, std::uint64_t, bool), (override));
    MOCK_METHOD(Result<std::uint64_t>, calc, (const utils::pmr::String&, std::uint64_t, bool), (override));
};

CCrcCCITFalse::CCrcCCITFalse()
{ }  // fix vrteb warning [-Wpedantic]

CCrcCCITFalse::~CCrcCCITFalse()
{ }  // fix vrteb warning [-Wpedantic]

class CCrcEthernet : public CICrc
{
public:
    CCrcEthernet();
    ~CCrcEthernet();
    MOCK_METHOD(Result<std::uint64_t>, calc, (const std::uint8_t*, std::uint32_t, std::uint64_t, bool), (override));
    MOCK_METHOD(Result<std::uint64_t>, calc, (const utils::pmr::String&, std::uint64_t, bool), (override));
};

CCrcEthernet::CCrcEthernet()
{ }  // fix vrteb warning [-Wpedantic]

CCrcEthernet::~CCrcEthernet()
{ }  // fix vrteb warning [-Wpedantic]

class CCrc0x42F0E1EBA9EA3693 : public CICrc
{
public:
    CCrc0x42F0E1EBA9EA3693();
    ~CCrc0x42F0E1EBA9EA3693();
    MOCK_METHOD(Result<std::uint64_t>, calc, (const std::uint8_t*, std::uint32_t, std::uint64_t, bool), (override));
    MOCK_METHOD(Result<std::uint64_t>, calc, (const utils::pmr::String&, std::uint64_t, bool), (override));
};

CCrc0x42F0E1EBA9EA3693::CCrc0x42F0E1EBA9EA3693()
{ }  // fix vrteb warning [-Wpedantic]

CCrc0x42F0E1EBA9EA3693::~CCrc0x42F0E1EBA9EA3693()
{ }    // fix vrteb warning [-Wpedantic]

#endif /* MOCK_CRC_H */
