/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include "redundancy.h"

#include "flatc/str_flatcfg_generated.h"
#include "utils/logging.h"

#include <ara/per/per_error_domain.h>

#include <ara/core/abort.h>
#include <ara/core/array.h>
#include <ara/core/string.h>
#include <ara/core/string_view.h>

#include <algorithm>
#include <iterator>
#include <limits>

using ara::core::Array;
using ara::core::Optional;
using ara::core::Result;
using ara::core::String;
using ara::core::StringView;
using ara::core::Variant;
using ara::per::PerErrc;
using utils::Log;

// namespace for internal linkage (better than static)
namespace
{
// MOutOfN bounding constants
constexpr int MIN_NOVEMBER = 2;
constexpr int MAX_NOVEMBER = 255;
constexpr int MIN_MIKE = 1;

// MAX_MIKE is the value of november(), which is dynamic

/// @brief Parse enum value from string. Returns nullopt if no valid value could be parsed.
Optional<config::RedundancyHandlingChecksum::AlgorithmFamily>
toAlgorithmFamily(StringView sv) noexcept
{
    const Array<StringView, 7U> names { "CRC_J1850", "CRC_CCITT_FALSE", "CRC_ETHERNET", "CRC_0x42F0E1EBA9EA3693",
                                        "CRC_8H2F",  "CRC_32P4" };

    auto it = std::find(names.begin(), names.end(), sv);
    if (it != names.end())
    {
        auto index = std::distance(names.begin(), it);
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
        Result<void> res;
        // called after initialisation by user, so don't need storage name since no errors should be logged
        RedundancyHandlingMOutOfN rh(*this, "", &res);
        if (!res.HasValue())
        {
            ara::core::Abort("Failed to convert pre-checked RedundancyHandling object to MOutOfN");
        }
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
        Result<void> res;
        // called after initialisation by user, so don't need storage name since no errors should be logged
        RedundancyHandlingCrc rh(*this, "", &res);
        if (!res.HasValue())
        {
            ara::core::Abort("Failed to convert pre-checked RedundancyHandling object to Crc");
        }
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
    if (kind() == Kind::CHECKSUM_HASH)
    {
        Result<void> res;
        // called after initialisation by user, so don't need storage name since no errors should be logged
        RedundancyHandlingHash rh(*this, "", &res);
        if (!res.HasValue())
        {
            ara::core::Abort("Failed to convert pre-checked RedundancyHandling object to Hash");
        }
        return rh;
    }
    else
    {
        return ara::core::nullopt;
    }
}

const RedundancyHandling::RhFsT*
RedundancyHandling::pFs() const noexcept
{
    auto* ppFs = ara::core::get_if<const RhFsT*>(&m_rh);
    return (ppFs == nullptr) ? nullptr : *ppFs;
}

const RedundancyHandling::RhKvsT*
RedundancyHandling::pKvs() const noexcept
{
    auto* ppKvs = ara::core::get_if<const RhKvsT*>(&m_rh);
    return (ppKvs == nullptr) ? nullptr : *ppKvs;
}

RedundancyHandling::RedundancyHandling(const RhFsT& fs, StringView fsName, Result<void>* resOut) noexcept : m_rh(&fs)
{
    // parse kind
    if (fs.kind() != nullptr)
    {
        StringView fsKind { fs.kind()->c_str(), fs.kind()->size() };
        if (fsKind == "PersistencyRedundancyMOutOfN")
        {
            m_kind = Kind::M_OUT_OF_N;
        }
        else if (fsKind == "PersistencyRedundancyCrc")
        {
            m_kind = Kind::CHECKSUM_CRC;
        }
        else if (fsKind == "PersistencyRedundancyHash")
        {
            m_kind = Kind::CHECKSUM_HASH;
        }
        else
        {
            Log.LogError() << "RedundancyHandling::" << __func__ << " parsing redundancy handling in file storage '"
                           << fsName << "' with unknown implementation kind: " << fsKind;
            *resOut = Result<void>::FromError(PerErrc::kExtInternal);
            return;
        }
    }
    else
    {
        Log.LogError() << "RedundancyHandling::" << __func__ << " parsing redundancy handling in file storage '"
                       << fsName << "' missing implementation kind";
        *resOut = Result<void>::FromError(PerErrc::kExtInternal);
        return;
    }

    // parse scope
    if (fs.scope() != nullptr)
    {
        StringView fsScope { fs.scope()->c_str(), fs.scope()->size() };
        if (fsScope == "PersistencyRedundancyHandlingScopeStorage")
        {
            m_scope = Scope::STORAGE;
        }
        else if (fsScope == "PersistencyRedundancyHandlingScopeElement")
        {
            m_scope = Scope::ELEMENT;
        }
        else
        {
            Log.LogError() << "RedundancyHandling::" << __func__ << " parsing redundancy handling in file storage '"
                           << fsName << "' with unknown scope: " << fsScope;
            *resOut = Result<void>::FromError(PerErrc::kExtInternal);
            return;
        }
    }
    else
    {
        Log.LogWarn() << "RedundancyHandling::" << __func__ << " parsing redundancy handling in file storage '"
                      << fsName << "' missing scope, falling back to STORAGE scope";
        m_scope = Scope::STORAGE;
    }
}

RedundancyHandling::RedundancyHandling(const RhKvsT& kvs, StringView kvsName, Result<void>* resOut) noexcept
    : m_rh(&kvs)
{
    // parse kind
    if (kvs.kind() != nullptr)
    {
        StringView kvsKind { kvs.kind()->c_str(), kvs.kind()->size() };
        if (kvsKind == "PersistencyRedundancyMOutOfN")
        {
            m_kind = Kind::M_OUT_OF_N;
        }
        else if (kvsKind == "PersistencyRedundancyCrc")
        {
            m_kind = Kind::CHECKSUM_CRC;
        }
        else if (kvsKind == "PersistencyRedundancyHash")
        {
            m_kind = Kind::CHECKSUM_HASH;
        }
        else
        {
            Log.LogError() << "RedundancyHandling::" << __func__ << " parsing redundancy handling in key-value storage '"
                           << kvsName << "' with unknown implementation kind: " << kvsKind;
            *resOut = Result<void>::FromError(PerErrc::kExtInternal);
            return;
        }
    }
    else
    {
        Log.LogError() << "RedundancyHandling::" << __func__ << " parsing redundancy handling in key-value storage '"
                       << kvsName << "' missing implementation kind";
        *resOut = Result<void>::FromError(PerErrc::kExtInternal);
        return;
    }

    // parse scope
    switch (kvs.scope())
    {
        case STRFlatBuffer::PersistencyRedundancyHandlingScopeEnum_PersistencyRedundancyHandlingScopeStorage:
            m_scope = Scope::STORAGE;
            break;
        case STRFlatBuffer::PersistencyRedundancyHandlingScopeEnum_PersistencyRedundancyHandlingScopeElement:
            m_scope = Scope::ELEMENT;
            break;
        default:
            Log.LogError() << "RedundancyHandling::" << __func__ << " parsing redundancy handling in key-value storage '"
                           << kvsName << "' with unknown scope (enum): " << static_cast<int>(kvs.scope());
            *resOut = Result<void>::FromError(PerErrc::kExtInternal);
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
                                                     Result<void>* resOut) noexcept
    : RedundancyHandling(rh)
{
    // underlying storage is file storage
    if (const RhFsT* pfs = pFs())
    {
        const RhFsT& fs = *pfs;

        // parse N
        if (fs.mn_n() != nullptr)
        {
            String nstr { fs.mn_n()->c_str(), fs.mn_n()->size() };
            try
            {
                int n = ara::core::stoi(nstr);
                if (n >= MIN_NOVEMBER && n <= MAX_NOVEMBER)
                {
                    m_november = static_cast<std::uint8_t>(n);
                }
                else
                {
                    Log.LogError() << "RedundancyHandlingMOutOfN::" << __func__ << " parsing redundancy handling in "
                                   << "file storage '" << storageName << "' with N out of expected range ["
                                   << MIN_NOVEMBER << ".." << MAX_NOVEMBER << "], value: " << n;
                    *resOut = Result<void>::FromError(PerErrc::kExtInternal);
                    return;
                }
            }
            catch (...)
            {
                Log.LogError() << "RedundancyHandlingMOutOfN::" << __func__ << "parsing redundancy handling in "
                               << "file storage '" << storageName << "' with invalid value for N: " << nstr;
                *resOut = Result<void>::FromError(PerErrc::kExtInternal);
                return;
            }
        }
        else
        {
            Log.LogError() << "RedundancyHandlingMOutOfN::" << __func__ << " parsing redundancy handling in "
                           << "file storage '" << storageName << "' missing N";
            *resOut = Result<void>::FromError(PerErrc::kExtInternal);
            return;
        }

        // parse M
        if (fs.mn_m() != nullptr)
        {
            String mstr { fs.mn_m()->c_str(), fs.mn_m()->size() };
            try
            {
                int m = ara::core::stoi(mstr);
                if (m >= MIN_MIKE && m <= static_cast<int>(november()))
                {
                    m_mike = static_cast<std::uint8_t>(m);
                }
                else
                {
                    Log.LogError() << "RedundancyHandlingMOutOfN::" << __func__ << " parsing redundancy handling in "
                                   << "file storage '" << storageName << "' with M out of expected range [" << MIN_MIKE
                                   << ".." << november() << "], value: " << m;
                    *resOut = Result<void>::FromError(PerErrc::kExtInternal);
                    return;
                }
            }
            catch (...)
            {
                Log.LogError() << "RedundancyHandlingMOutOfN::" << __func__ << " parsing redundancy handling in "
                               << "file storage '" << storageName << "' with invalid value for M: " << mstr;
                *resOut = Result<void>::FromError(PerErrc::kExtInternal);
                return;
            }
        }
        else
        {
            Log.LogError() << "RedundancyHandlingMOutOfN::" << __func__ << " parsing redundancy handling in "
                           << "file storage '" << storageName << "' missing M";
            *resOut = Result<void>::FromError(PerErrc::kExtInternal);
            return;
        }
    }
    // underlying storage is key-value storage
    else if (const RhKvsT* pkvs = pKvs())
    {
        const RhKvsT& kvs = *pkvs;

        // parse N
        if (kvs.mn_n() >= static_cast<unsigned>(MIN_NOVEMBER) && kvs.mn_n() <= static_cast<unsigned>(MAX_NOVEMBER))
        {
            m_november = static_cast<std::uint8_t>(kvs.mn_n());

            // parse M
            if (kvs.mn_m() >= static_cast<unsigned>(MIN_MIKE) && kvs.mn_m() <= november())
            {
                m_mike = static_cast<std::uint8_t>(kvs.mn_m());
            }
            else
            {
                Log.LogError() << "RedundancyHandlingMOutOfN::" << __func__ << " parsing redundancy handling in "
                               << "key-value storage '" << storageName << "' with M out of expected range [" << MIN_MIKE
                               << ".." << november() << "], value: " << kvs.mn_m();
                *resOut = Result<void>::FromError(PerErrc::kExtInternal);
                return;
            }
        }
        else
        {
            Log.LogError() << "RedundancyHandlingMOutOfN::" << __func__ << " parsing redundancy handling in "
                           << "key-value storage '" << storageName << "' with N out of expected range [" << MIN_NOVEMBER
                           << ".." << MAX_NOVEMBER << "], value: " << kvs.mn_n();
            *resOut = Result<void>::FromError(PerErrc::kExtInternal);
            return;
        }
    }
    // unreachable - variant holds trivial types, so will always be in a valid state
    else
    { }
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
                                                       Result<void>* resOut) noexcept
    : RedundancyHandling(rh)
{
    // underlying storage is file storage
    if (const RhFsT* pfs = pFs())
    {
        const RhFsT& fs = *pfs;

        // parse algorithm family
        if (fs.crc_algorithmFamily() != nullptr)
        {
            StringView afSv { fs.crc_algorithmFamily()->c_str(), fs.crc_algorithmFamily()->size() };
            Optional<AlgorithmFamily> optAf = toAlgorithmFamily(afSv);
            if (optAf)
            {
                m_algorithmFamily = *optAf;
            }
            else
            {
                Log.LogError() << "RedundancyHandlingChecksum::" << __func__ << " parsing redundancy handling in "
                               << "file storage '" << storageName << "' with unsupported algorithmFamily: " << afSv;
                *resOut = Result<void>::FromError(PerErrc::kExtInternal);
                return;
            }
        }
        else
        {
            Log.LogError() << "RedundancyHandlingChecksum::" << __func__ << " parsing redundancy handling in "
                           << "file storage '" << storageName << "' missing algorithmFamily";
            *resOut = Result<void>::FromError(PerErrc::kExtInternal);
            return;
        }

        // parse length
        if (fs.crc_length() != nullptr)
        {
            String lstr { fs.crc_length()->c_str(), fs.crc_length()->size() };
            try
            {
                unsigned long length = ara::core::stoul(lstr);
                if (length <= std::numeric_limits<std::uint32_t>::max())
                {
                    m_length = static_cast<std::uint32_t>(length);
                }
                else
                {
                    Log.LogError() << "RedundancyHandlingChecksum::" << __func__ << " parsing redundancy handling in "
                                   << "file storage '" << storageName << "' with length out of expected range [0.."
                                   << std::numeric_limits<std::uint32_t>::max() << "], value: " << length;
                    *resOut = Result<void>::FromError(PerErrc::kExtInternal);
                    return;
                }
            }
            catch (...)
            {
                Log.LogError() << "RedundancyHandlingChecksum::" << __func__ << " parsing redundancy handling in "
                               << "file storage '" << storageName << "' with invalid value for length: " << lstr;
                *resOut = Result<void>::FromError(PerErrc::kExtInternal);
                return;
            }
        }
        else
        {
            Log.LogError() << "RedundancyHandlingChecksum::" << __func__ << " parsing redundancy handling in "
                           << "file storage '" << storageName << "' missing length";
            *resOut = Result<void>::FromError(PerErrc::kExtInternal);
            return;
        }
    }
    // underlying storage is key-value storage
    else if (const RhKvsT* pkvs = pKvs())
    {
        const RhKvsT& kvs = *pkvs;

        // parse algorithm family
        if (kvs.crc_algorithmFamily() != nullptr)
        {
            StringView afSv { kvs.crc_algorithmFamily()->c_str(), kvs.crc_algorithmFamily()->size() };
            Optional<AlgorithmFamily> optAf = toAlgorithmFamily(afSv);
            if (optAf)
            {
                m_algorithmFamily = *optAf;
            }
            else
            {
                Log.LogError() << "RedundancyHandlingChecksum::" << __func__ << " parsing redundancy handling in "
                               << "key-value storage '" << storageName << "' with unsupported algorithmFamily: " << afSv;
                *resOut = Result<void>::FromError(PerErrc::kExtInternal);
                return;
            }
        }
        else
        {
            Log.LogError() << "RedundancyHandlingChecksum::" << __func__ << " parsing redundancy handling in "
                           << "key-value storage '" << storageName << "' missing algorithmFamily";
            *resOut = Result<void>::FromError(PerErrc::kExtInternal);
            return;
        }

        // parse length
        // don't static cast, so that we get error if its type/width changes
        m_length = kvs.crc_length();
    }
    // unreachable - variant holds trivial types, so will always be in a valid state
    else
    { }
}

}  // namespace config

// definitions for RedundancyHandlingCrc declarations from header file
namespace config
{

RedundancyHandlingCrc::RedundancyHandlingCrc(const RedundancyHandling& rh, StringView storageName, Result<void>* resOut) noexcept
    : RedundancyHandlingChecksum(rh, storageName, resOut)
{ }

}  // namespace config

// definitions for RedundancyHandlingHash declarations from header file
namespace config
{

std::uint32_t
RedundancyHandlingHash::initializationVectorLength() const noexcept
{
    return m_initializationVectorLength;
}

RedundancyHandlingHash::RedundancyHandlingHash(const RedundancyHandling& rh,
                                               StringView storageName,
                                               Result<void>* resOut) noexcept
    : RedundancyHandlingChecksum(rh, storageName, resOut)
{
    StringView storageKind = (pFs() == nullptr) ? "key-value storage" : "file storage";
    Log.LogError() << "RedundancyHandlingHash::" << __func__ << " parsing redundancy handling in " << storageKind
                   << '\'' << storageName << "' with unsupported implementation kind PersistencyRedundancyHash";
    *resOut = Result<void>::FromError(PerErrc::kExtNotImplemented);

    // initialise to shut up static analysis warnings
    m_initializationVectorLength = 0U;
}

}  // namespace config
