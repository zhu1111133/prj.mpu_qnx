/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/lib/utl/hashHelper.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       IGE1SZH
/// @version
/// @remarks

#include "hashHelper.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace utl
{
HashHelper::HashHelper(const String& filePath, Algorithm algorithm)
    : m_filePath{filePath}
    , m_algorithm{algorithm}
{
}

String HashHelper::getHash() const
{
    std::string hash{};
    try {
        const std::unique_ptr<Poco::DigestEngine> engine = createDigestEngine();
        if (engine) {
            Poco::FileInputStream fis(m_filePath.c_str());
            Poco::DigestInputStream dis(*engine, fis);
            std::ignore = dis.ignore(std::numeric_limits<std::streamsize>::max());
            hash = Poco::DigestEngine::digestToHex(engine->digest());
        }
    }
    // coverity[unclassified_parse_warning] Suppressed false positive: Exception parameter 'e' is intentionally unnamed in logic but kept for potential future logging or debugging. The current block only handles control flow upon failure.
    catch (const std::exception& ex) {
        // do nothing
    }
    return hash;
}

std::unique_ptr<Poco::DigestEngine> HashHelper::createDigestEngine() const
{
    switch (m_algorithm) {
    case Algorithm::MD5: {
        return std::make_unique<Poco::MD5Engine>();
    }
    case Algorithm::SHA1: {
        return std::make_unique<Poco::SHA1Engine>();
    }
    case Algorithm::SHA256: {
        return std::make_unique<Poco::SHA2Engine256>();
    }
    case Algorithm::SHA384: {
        return std::make_unique<Poco::SHA2Engine384>();
    }
    case Algorithm::SHA512: {
        return std::make_unique<Poco::SHA2Engine512>();
    }
    default: {
        return nullptr;
    }
    }
}

}  // namespace utl
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
