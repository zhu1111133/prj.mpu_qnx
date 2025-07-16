//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/tar/pax_extended_header.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Arthur Pichlkostner
/// @version
/// @remarks

#ifndef SAFE_TAR__UCM_TAR__PAXEXTENDEDHEADER_H_
#define SAFE_TAR__UCM_TAR__PAXEXTENDEDHEADER_H_

#include <sys/types.h>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/tar/archive.h"

#include "ara/core/array.h"
#include "ucm/tar/fun/string.h"
#include "ucm/tar/fun/vector.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace tar {

/// @brief Pax class
///
class PaxExtendedHeader final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_tar__pax_extended_header, parse_negative3);
    FRIEND_TEST(Test__ucm_tar__pax_extended_header, test_state_machine);
    FRIEND_TEST(Test__ucm_tar__pax_extended_header, test_parse_header);
#endif
    static constexpr size_t max_token_size_{
        1025U};  ///< maximum supported size for one token

    enum class State : uint16_t
    {
        kStart,
        kParseLen,
        kParseKey,
        kParseValue,
        kEnd,
        kError
    };

    struct ParserData
    {
        ara::core::Array<char, max_token_size_> buffer{};
        size_t pos{0U};
        size_t current_pair_pos{1U};
        size_t buffer_pos{0U};
        size_t val_size{0U};
        fun::string key{};
        fun::string value{};
    };

public:
    PaxExtendedHeader();

    /// @brief Parses a block with an extended header
    /// @param block Block of data
    /// @return True if parsing was successfull
    bool parse_header(ara::core::Array<char, 512U>& block,
                      size_t& remaining_bytes) noexcept;

    /// @brief Returns extracted key value pairs
    /// @return A vector with the key value pairs
    fun::vector<KeyValuePair> pax_key_value_pairs() const;
    void reset();

private:
    /// @brief State machine of the extended header parser
    /// @param c Next character to be processed
    /// @param buffer Buffer to store data
    /// @return True if the state machine has to be called with the next character
    bool state_machine(char c) noexcept;
    /// @brief State "parse length" of the state machine
    /// @param c Next character to be processed
    /// @return True if the state machine has to be called with the next character
    bool state_parse_len(char c) noexcept;
    /// @brief State "parse lkey" of the state machine
    /// @param c Next character to be processed
    /// @param buffer Buffer to store data
    /// @return TTrue if the state machine has to be called with the next character
    bool state_parse_key(char c) noexcept;
    /// @brief State "parse value" of the state machine
    /// @param c Next character to be processed
    /// @param buffer Buffer to store data
    /// @return True if the state machine has to be called with the next character
    bool state_parse_value(char c) noexcept;

    /// @brief Vector with extracted key value pairs
    fun::vector<KeyValuePair> pax_key_value_pairs_{};

    State state_{State::kStart};  ///< State of the state machine
    ParserData
        parser_data_{};  ///< Data structure for parsing the extended header
};

}  // namespace tar
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // SAFE_TAR__UCM_TAR__PAXEXTENDEDHEADER_H_
