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

/// @file         src/lib/utl/hashHelper.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef HASHHELPER_HPP
#define HASHHELPER_HPP
#include "typesdefine.hpp"
#include "poco/poco_hash_includes.hpp"
#include <memory>

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace utl
{
class HashHelper
{
public:
    enum class Algorithm : UInt8
    {
        MD5 = 0x01,
        SHA1 = 0x02,
        SHA256 = 0x03,
        SHA384 = 0x04,
        SHA512 = 0x05,
    };

    explicit HashHelper(const String& filePath, Algorithm algorithm);
    String getHash() const;

    HashHelper() noexcept = delete;
    /// Copy Semantics
    HashHelper(const HashHelper&) = delete;
    /// Move Semantics
    HashHelper(HashHelper&& that) noexcept = delete;
    /// Copy Semantics
    HashHelper& operator=(const HashHelper& that) = delete;
    /// Move Semantics
    HashHelper& operator=(HashHelper&&) = delete;

    ~HashHelper() = default;

private:
    std::unique_ptr<Poco::DigestEngine> createDigestEngine() const;

private:
    String m_filePath;
    Algorithm m_algorithm;
};

}  // namespace utl
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
#endif
