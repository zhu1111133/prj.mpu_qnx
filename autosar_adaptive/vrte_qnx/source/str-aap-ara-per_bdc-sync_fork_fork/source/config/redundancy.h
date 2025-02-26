/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#ifndef CONFIG_REDUNDANCY_H
#define CONFIG_REDUNDANCY_H

#include "_detail/config_factory_fwd.h"
#include "utils/mocked.h"

#include <ara/core/optional.h>
#include <ara/core/result.h>
#include <ara/core/variant.h>

#include <cstdint>

// forward declaration of types required for RedundancyHandling declaration
namespace STRFlatBuffer
{
class PersistencyRedundancyHandling;
}  // namespace STRFlatBuffer

namespace config
{
// forward declare derived classes so that we can use them in base class's API
class RedundancyHandlingMOutOfN;
class RedundancyHandlingCrc;
class RedundancyHandlingHash;

/// @brief   Base class for all redundancy handling implementations.
/// @details All other redundancy handling classes can only be obtained through an instance of this class.
class RedundancyHandling
{
    // friend helper class so it can access our constructors
    // RULECHECKER_comment(1, 1, check_friend_declaration, "Design decision requires usage of friend class to keep constructor private", true);
    friend _detail::ConfigFactory;

protected:
    // member typedefs
    using RhT = STRFlatBuffer::PersistencyRedundancyHandling;

    /// @note Raw pointers are ok here because they point directly to a configuration file buffer.
    const RhT* m_rh {};

public:
    /// @brief Represents which implementation an instance represents.
    enum class Kind
    {
        M_OUT_OF_N,
        CHECKSUM_CRC,
        CHECKSUM_HASH
    };

    /// @brief Scope to which redundancy handling implementation is applied.
    enum class Scope
    {
        ELEMENT,
        STORAGE
    };

#if defined(ARA_PER_UT) || defined(ARA_PER_CT)
    /// @brief Constructor to be used when class is mocked.
    explicit RedundancyHandling(const utils::MockedT&) noexcept
    { }

    /// @brief Forwarding constructor to be used when unit testing class.
    RedundancyHandling(const utils::MockedT&,
                       const RhT& prh,
                       ara::core::StringView storageName,
                       ara::core::Result<void>& resOut) noexcept
        : RedundancyHandling(prh, storageName, resOut)
    { }
#endif

    /// @brief Copy constructor is almost free since class is small and has trivial layout.
    /// @note  No corresponding move constructor declared since it would be identical to copy.
    RedundancyHandling(const RedundancyHandling&) noexcept = default;

    /// @brief Copy assignment operator is almost free since class is small and has trivial layout.
    /// @note  No corresponding move assignment operator declared since it would be identical to copy.
    RedundancyHandling&
    operator=(const RedundancyHandling&) noexcept = default;

    /// @brief Underlying kind of implementation this instance represents.
    Kind
    kind() const noexcept;

    /// @brief Scope to which this redundancy handling implementation is applied.
    Scope
    scope() const noexcept;

    /// @brief Converts instance to MOutOfN implementation.
    /// @note  If kind() != Kind::M_OUT_OF_N, will return nullopt.
    ara::core::Optional<RedundancyHandlingMOutOfN>
    asMOutOfN() const noexcept;

    /// @brief Converts instance to Crc implementation.
    /// @note  If kind() != Kind::CHECKSUM_CRC, will return nullopt.
    ara::core::Optional<RedundancyHandlingCrc>
    asCrc() const noexcept;

    /// @brief Converts instance to Hash implementation.
    /// @note  If kind() != Kind::CHECKSUM_HASH, will return nullopt.
    ara::core::Optional<RedundancyHandlingHash>
    asHash() const noexcept;

private:
    /// @brief Constructor can only be accessed by storage classes.
    RedundancyHandling(const RhT& phr, ara::core::StringView storageName, ara::core::Result<void>& resOut) noexcept;

    // data members
    Kind m_kind {};
    Scope m_scope {};
};

/// @brief   Class representing MOutOfN redundancy handling implementation.
/// @details Instance can only be obtained through member function in top level Redundancy class.
class RedundancyHandlingMOutOfN : public RedundancyHandling
{
    // friend parent so that it can construct this class
    // RULECHECKER_comment(1, 1, check_friend_declaration, "Design decision requires usage of friend class to keep constructor private", true);
    friend class RedundancyHandling;

public:
#if defined(ARA_PER_UT) || defined(ARA_PER_CT)
    /// @brief Constructor to be used when class is mocked.
    explicit RedundancyHandlingMOutOfN(const utils::MockedT& m) noexcept : RedundancyHandling(m)
    { }

    /// @brief Forwarding constructor to be used when unit testing class.
    RedundancyHandlingMOutOfN(const utils::MockedT&,
                              const RedundancyHandling& rh,
                              ara::core::StringView storageName,
                              ara::core::Result<void>& resOut) noexcept
        : RedundancyHandlingMOutOfN(rh, storageName, resOut)
    { }
#endif

    /// @brief Copy constructor is almost free since class is small and has trivial layout.
    /// @note  No corresponding move constructor declared since it would be identical to copy.
    RedundancyHandlingMOutOfN(const RedundancyHandlingMOutOfN&) noexcept = default;

    /// @brief Copy assignment operator is almost free since class is small and has trivial layout.
    /// @note  No corresponding move assignment operator declared since it would be identical to copy.
    /* RULECHECKER_comment(2, 1, check_inherited_member_function_hidden, "The function signature is different from the base class, so it's not hiding.", false); */
    RedundancyHandlingMOutOfN&
    operator=(const RedundancyHandlingMOutOfN&) noexcept = default;

    /// @brief Number of identical copies required to meet recovery threshold.
    std::uint8_t
    m() const noexcept;

    /// @brief Total number of copies.
    std::uint8_t
    n() const noexcept;

    /// @brief Alias of .m() with less error-prone name.
    std::uint8_t
    mike() const noexcept;

    /// @brief Alias of .n() with less error-prone name.
    std::uint8_t
    november() const noexcept;

private:
    /// @brief Constructor can only be accessed by RedundancyHandling base class.
    /// @pre rh.kind() == Kind::M_OUT_OF_N
    RedundancyHandlingMOutOfN(const RedundancyHandling& rh,
                              ara::core::StringView storageName,
                              ara::core::Result<void>& resOut) noexcept;

    // data members
    std::uint8_t m_mike {};
    std::uint8_t m_november {};
};

/// @brief Base class for all redundancy handling checksum implementations.
/// @note  Intermediary class, not intended to be used directly.
class RedundancyHandlingChecksum : public RedundancyHandling
{
    // friend parent so that it can construct this class
    // RULECHECKER_comment(1, 1, check_friend_declaration, "Design decision requires usage of friend class to keep constructor private", true);
    friend class RedundancyHandling;

public:
    /// @brief Supported algorithm families used to compute checksum.
    /// @note  If more algorithms are added, make sure to update toAlgorithmFamily in redundancy.cpp file.
    enum class AlgorithmFamily
    {
        CRC_J1850,
        CRC_CCITT_FALSE,
        CRC_ETHERNET,
        CRC_0x42F0E1EBA9EA3693,
        CRC_8H2F,
        // CRC_16ARC,  unsupported
        CRC_32P4,
        // CRC_H04C11DB7,  unsupported (also not in AUTOSAR spec)
    };

#if defined(ARA_PER_UT) || defined(ARA_PER_CT)
    /// @brief Constructor to be used when class is mocked.
    explicit RedundancyHandlingChecksum(const utils::MockedT& m) noexcept : RedundancyHandling(m)
    { }

    /// @brief Forwarding constructor to be used when unit testing class.
    RedundancyHandlingChecksum(const utils::MockedT&,
                               const RedundancyHandling& rh,
                               ara::core::StringView storageName,
                               ara::core::Result<void>& resOut) noexcept
        : RedundancyHandlingChecksum(rh, storageName, resOut)
    { }
#endif

    /// @brief Copy constructor is almost free since class is small and has trivial layout.
    /// @note  No corresponding move constructor declared since it would be identical to copy.
    RedundancyHandlingChecksum(const RedundancyHandlingChecksum&) noexcept = default;

    /// @brief Copy assignment operator is almost free since class is small and has trivial layout.
    /// @note  No corresponding move assignment operator declared since it would be identical to copy.
    /* RULECHECKER_comment(2, 1, check_inherited_member_function_hidden, "The function signature is different from the base class, so it's not hiding.", false); */
    RedundancyHandlingChecksum&
    operator=(const RedundancyHandlingChecksum&) noexcept = default;

    /// @brief Algorithm family chosen to compute checksum.
    AlgorithmFamily
    algorithmFamily() const noexcept;

    /// @brief Length of checksum unit in bits.
    std::uint32_t
    length() const noexcept;

protected:
    /// @brief Constructor can be accessed by RedundancyHandling base class and derived classes.
    RedundancyHandlingChecksum(const RedundancyHandling& rh,
                               ara::core::StringView storageName,
                               ara::core::Result<void>& resOut) noexcept;

private:
    // data members
    AlgorithmFamily m_algorithmFamily {};
    std::uint32_t m_length {};
};

/// @brief   Class representing CRC redundancy handling implementation.
/// @details Instance can only be obtained through member function in top level Redundancy class.
class RedundancyHandlingCrc : public RedundancyHandlingChecksum
{
    // friend top level parent so that it can construct this class
    // RULECHECKER_comment(1, 1, check_friend_declaration, "Design decision requires usage of friend class to keep constructor private", true);
    friend class RedundancyHandling;

public:
#if defined(ARA_PER_UT) || defined(ARA_PER_CT)
    /// @brief Constructor to be used when class is mocked.
    explicit RedundancyHandlingCrc(const utils::MockedT& m) noexcept : RedundancyHandlingChecksum(m)
    { }
#endif

    /// @brief Copy constructor is almost free since class is small and has trivial layout.
    /// @note  No corresponding move constructor declared since it would be identical to copy.
    RedundancyHandlingCrc(const RedundancyHandlingCrc&) noexcept = default;

    /// @brief Copy assignment operator is almost free since class is small and has trivial layout.
    /// @note  No corresponding move assignment operator declared since it would be identical to copy.
    /* RULECHECKER_comment(2, 1, check_inherited_member_function_hidden, "The function signature is different from the base class, so it's not hiding.", false); */
    RedundancyHandlingCrc&
    operator=(const RedundancyHandlingCrc&) noexcept = default;

private:
    /// @brief Constructor can only be accessed by RedundancyHandling base class.
    /// @pre rh.kind() == Kind::CHECKSUM_CRC
    using RedundancyHandlingChecksum::RedundancyHandlingChecksum;
};

/// @brief   Class representing Hash redundancy handling implementation.
/// @details Instance can only be obtained through member function in top level Redundancy class.
class RedundancyHandlingHash : public RedundancyHandlingChecksum
{
    // friend top level parent so that it can construct this class
    // RULECHECKER_comment(1, 1, check_friend_declaration, "Design decision requires usage of friend class to keep constructor private", true);
    friend class RedundancyHandling;

public:
#if defined(ARA_PER_UT) || defined(ARA_PER_CT)
    /// @brief Constructor to be used when class is mocked.
    explicit RedundancyHandlingHash(const utils::MockedT& m) noexcept : RedundancyHandlingChecksum(m)
    { }

    /// @brief Forwarding constructor to be used when unit testing class.
    RedundancyHandlingHash(const utils::MockedT&,
                           const RedundancyHandling& rh,
                           ara::core::StringView storageName,
                           ara::core::Result<void>& resOut) noexcept
        : RedundancyHandlingHash(rh, storageName, resOut)
    { }
#endif

    /// @brief Copy constructor is almost free since class is small and has trivial layout.
    /// @note  No corresponding move constructor declared since it would be identical to copy.
    RedundancyHandlingHash(const RedundancyHandlingHash&) noexcept = default;

    /// @brief Copy assignment operator is almost free since class is small and has trivial layout.
    /// @note  No corresponding move assignment operator declared since it would be identical to copy.
    /* RULECHECKER_comment(2, 1, check_inherited_member_function_hidden, "The function signature is different from the base class, so it's not hiding.", false); */
    RedundancyHandlingHash&
    operator=(const RedundancyHandlingHash&) noexcept = default;

    /// @brief Length of the initialization vector used by the checksum algorithm.
    std::uint32_t
    initializationVectorLength() const noexcept;

private:
    /// @brief Constructor can only be accessed by RedundancyHandling base class.
    /// @pre rh.kind() == Kind::CHECKSUM_HASH
    RedundancyHandlingHash(const RedundancyHandling& rh,
                           ara::core::StringView storageName,
                           ara::core::Result<void>& resOut) noexcept;

    // data members
    std::uint32_t m_initializationVectorLength {};
};

}  // namespace config

#endif  // CONFIG_REDUNDANCY_H
