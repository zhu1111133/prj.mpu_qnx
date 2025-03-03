/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include "redundancy.h"

#include "flatc/str_flatcfg_generated.h"
#include "utils/common.h"
#include "utils/logging.h"

#include <ara/per/per_error_domain.h>

#include <ara/core/abort.h>
#include <ara/core/array.h>
#include <ara/core/string.h>
#include <ara/core/string_view.h>

#include <algorithm>
#include <iterator>
#include <limits>
#include <string>

using ara::core::Array;
using ara::core::Optional;
using ara::core::Result;
using ara::core::StringView;
using ara::core::Variant;
using ara::per::PerErrc;

// namespace for internal linkage (better than static)
namespace
{
// MOutOfN bounding constants
// coverity[autosar_cpp14_m3_4_1_violation] constants grouped at top of file for easy configuration, increasing readability.
constexpr int MIN_NOVEMBER { 2 };
// coverity[autosar_cpp14_m3_4_1_violation] constants grouped at top of file for easy configuration, increasing readability.
constexpr int MAX_NOVEMBER { 255 };
// coverity[autosar_cpp14_m3_4_1_violation] constants grouped at top of file for easy configuration, increasing readability.
constexpr int MIN_MIKE { 1 };

// MAX_MIKE is the value of november(), which is dynamic

/// @brief Parse enum value from string. Returns nullopt if no valid value could be parsed.
Optional<config::RedundancyHandlingChecksum::AlgorithmFamily>
toAlgorithmFamily(StringView sv) noexcept
{
    const Array<StringView, 7U> names { "CRC_J1850", "CRC_CCITT_FALSE", "CRC_ETHERNET", "CRC_0x42F0E1EBA9EA3693",
                                        "CRC_8H2F",  "CRC_32P4" };

    auto it { std::find(names.begin(), names.end(), sv) };
    if (it != names.end())
    {
        auto index { std::distance(names.begin(), it) };
        return static_cast<config::RedundancyHandlingChecksum::AlgorithmFamily>(index);
    }
    else
    {
        return ara::core::nullopt;
    }
}

}  // namespace

// definitions for RedundancyHandling declarations from header file
namespace config
{

RedundancyHandling::Kind
RedundancyHandling::kind() const noexcept
{
    return m_kind;
}

RedundancyHandling::Scope
RedundancyHandling::scope() const noexcept
{
    return m_scope;
}

Optional<RedundancyHandlingMOutOfN>
RedundancyHandling::asMOutOfN() const noexcept
{
    if (kind() == Kind::M_OUT_OF_N)
    {
        Result<void> res {};
        // called after initialisation by user, so don't need storage name since no errors should be logged
        RedundancyHandlingMOutOfN rh { *this, "", res };
        EXCLUDE_COVERAGE_START("Cannot cover ara::core::Abort, even with EXPECT_DEATH");
        if (!res.HasValue())
        {
            ara::core::Abort("Failed to convert pre-checked RedundancyHandling object to MOutOfN");
        }
        EXCLUDE_COVERAGE_END();
        return rh;
    }
    else
    {
        return ara::core::nullopt;
    }
}

Optional<RedundancyHandlingCrc>
RedundancyHandling::asCrc() const noexcept
{
    if (kind() == Kind::CHECKSUM_CRC)
    {
        Result<void> res {};
        // called after initialisation by user, so don't need storage name since no errors should be logged
        RedundancyHandlingCrc rh { *this, "", res };
        EXCLUDE_COVERAGE_START("Cannot cover ara::core::Abort, even with EXPECT_DEATH");
        if (!res.HasValue())
        {
            ara::core::Abort("Failed to convert pre-checked RedundancyHandling object to Crc");
        }
        EXCLUDE_COVERAGE_END();
        return rh;
    }
    else
    {
        return ara::core::nullopt;
    }
}

Optional<RedundancyHandlingHash>
RedundancyHandling::asHash() const noexcept
{
    // have to exclude the whole thing because can't exclude just one half of the conditional
    EXCLUDE_COVERAGE_START("Cannot cover ara::core::Abort, even with EXPECT_DEATH");
    if (kind() == Kind::CHECKSUM_HASH)
    {
        // Result<void> res {};
        // // called after initialisation by user, so don't need storage name since no errors should be logged
        // RedundancyHandlingHash rh { *this, "", res };
        // EXCLUDE_COVERAGE_START("Cannot cover ara::core::Abort, even with EXPECT_DEATH");
        // if (!res.HasValue())
        // {
        //     ara::core::Abort("Failed to convert pre-checked RedundancyHandling object to Hash");
        // }
        // EXCLUDE_COVERAGE_END();
        // return rh;

        // should never be called because it's not implemented
        // RedundancyHandlingHash construction will always fail
        ara::core::Abort("Should never be reached; RedundancyHandling has kind CHECKSUM_HASH but this should "
                         "have been caught in config initialization");
    }
    else
    {
        return ara::core::nullopt;
    }
    EXCLUDE_COVERAGE_END();
}


RedundancyHandling::RedundancyHandling(const RhT& phr, StringView StorageName, Result<void>& resOut) noexcept
    : m_rh(&phr)
{
    // parse kind
    if (phr.kind() != nullptr)
    {
        StringView storageKind { phr.kind()->c_str(), phr.kind()->size() };
        if (storageKind == "PersistencyRedundancyMOutOfN")
        {
            m_kind = Kind::M_OUT_OF_N;
        }
        else if (storageKind == "PersistencyRedundancyCrc")
        {
            m_kind = Kind::CHECKSUM_CRC;
        }
        else if (storageKind == "PersistencyRedundancyHash")
        {
            m_kind = Kind::CHECKSUM_HASH;
        }
        else
        {
            ARA_PER_LOG_ERROR() << "parsing redundancy handling in '" << StorageName
                                << "' with unknown implementation kind: " << storageKind;
            resOut = Result<void>::FromError(PerErrc::kExtInternal);
            return;
        }
    }
    else
    {
        ARA_PER_LOG_ERROR() << "parsing redundancy handling in '" << StorageName << "' missing implementation kind";
        resOut = Result<void>::FromError(PerErrc::kExtInternal);
        return;
    }

    // parse scope
    switch (phr.scope())
    {
        case STRFlatBuffer::PersistencyRedundancyHandlingScopeEnum::PersistencyRedundancyHandlingScopeStorage:
            m_scope = Scope::STORAGE;
            break;
        case STRFlatBuffer::PersistencyRedundancyHandlingScopeEnum::PersistencyRedundancyHandlingScopeElement:
            m_scope = Scope::ELEMENT;
            break;
        default:
            ARA_PER_LOG_ERROR() << "parsing redundancy handling in '" << StorageName
                                << "' with unknown scope (enum): " << static_cast<int>(phr.scope());
            resOut = Result<void>::FromError(PerErrc::kExtInternal);
            return;
    }
}

}  // namespace config

// definitions for RedundancyHandlingMOutOfN declarations from header file
namespace config
{

std::uint8_t
RedundancyHandlingMOutOfN::m() const noexcept
{
    return m_mike;
}

std::uint8_t
RedundancyHandlingMOutOfN::n() const noexcept
{
    return m_november;
}

std::uint8_t
RedundancyHandlingMOutOfN::mike() const noexcept
{
    return m_mike;
}

std::uint8_t
RedundancyHandlingMOutOfN::november() const noexcept
{
    return m_november;
}

RedundancyHandlingMOutOfN::RedundancyHandlingMOutOfN(const RedundancyHandling& rh,
                                                     StringView storageName,
                                                     Result<void>& resOut) noexcept
    : RedundancyHandling(rh)
{
    // parse N
    if (m_rh->mn_n() >= static_cast<unsigned>(MIN_NOVEMBER) && m_rh->mn_n() <= static_cast<unsigned>(MAX_NOVEMBER))
    {
        m_november = static_cast<std::uint8_t>(m_rh->mn_n());
    }
    else
    {
        ARA_PER_LOG_ERROR() << "parsing redundancy handling in storage '" << storageName
                            << "' with N out of expected range [" << MIN_NOVEMBER << ".." << MAX_NOVEMBER
                            << "], value: " << m_rh->mn_n();
        resOut = Result<void>::FromError(PerErrc::kExtInternal);
        return;
    }

    // parse M
    if (m_rh->mn_m() >= static_cast<unsigned>(MIN_MIKE) && m_rh->mn_m() <= november() && m_rh->mn_m() <= static_cast<unsigned>(MAX_NOVEMBER))
    {
        // coverity[autosar_cpp14_a4_7_1_violation:FALSE] Static cast is explicit and should not cause a violation.
        m_mike = static_cast<std::uint8_t>(m_rh->mn_m());
    }
    else
    {
        ARA_PER_LOG_ERROR() << "parsing redundancy handling in storage '" << storageName
                            << "' with M out of expected range [" << MIN_MIKE << ".." << november()
                            << "], value: " << m_rh->mn_m();
        resOut = Result<void>::FromError(PerErrc::kExtInternal);
        return;
    }
}

}  // namespace config

// definitions for RedundancyHandlingChecksum declarations from header file
namespace config
{

RedundancyHandlingChecksum::AlgorithmFamily
RedundancyHandlingChecksum::algorithmFamily() const noexcept
{
    return m_algorithmFamily;
}

std::uint32_t
RedundancyHandlingChecksum::length() const noexcept
{
    return m_length;
}

RedundancyHandlingChecksum::RedundancyHandlingChecksum(const RedundancyHandling& rh,
                                                       StringView storageName,
                                                       Result<void>& resOut) noexcept
    : RedundancyHandling(rh)
{
    // parse algorithm family
    if (m_rh->crc_algorithmFamily() != nullptr)
    {
        StringView afSv { m_rh->crc_algorithmFamily()->c_str(), m_rh->crc_algorithmFamily()->size() };
        Optional<AlgorithmFamily> optAf { toAlgorithmFamily(afSv) };
        if (optAf)
        {
            m_algorithmFamily = *optAf;
        }
        else
        {
            ARA_PER_LOG_ERROR() << "parsing redundancy handling in storage '" << storageName
                                << "' with unsupported algorithmFamily: " << afSv;
            resOut = Result<void>::FromError(PerErrc::kExtInternal);
            return;
        }
    }
    else
    {
        ARA_PER_LOG_ERROR() << "parsing redundancy handling in storage '" << storageName
                            << "' missing algorithmFamily";
        resOut = Result<void>::FromError(PerErrc::kExtInternal);
        return;
    }

    // parse crc length
    m_length = m_rh->crc_length();
}

}  // namespace config

// definitions for RedundancyHandlingHash declarations from header file
namespace config
{

std::uint32_t
RedundancyHandlingHash::initializationVectorLength() const noexcept
{
    return m_initializationVectorLength;
}

// coverity[autosar_cpp14_a0_1_3_violation] The function is a constructor and it does initialization.
RedundancyHandlingHash::RedundancyHandlingHash(const RedundancyHandling& rh,
                                               StringView storageName,
                                               Result<void>& resOut) noexcept
    : RedundancyHandlingChecksum(rh, storageName, resOut)
{
    ARA_PER_LOG_ERROR() << "parsing redundancy handling unsupported for \'" << storageName << "\' element"
                        << "implementation kind PersistencyRedundancyHash";
    resOut = Result<void>::FromError(PerErrc::kExtNotImplemented);

    // initialise to shut up static analysis warnings
    m_initializationVectorLength = 0U;
}

}  // namespace config
