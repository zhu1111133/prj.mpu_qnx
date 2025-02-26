#ifndef LIBS_SRC_CRYPTO_API_INCLUDE_BYTESUTIL_HPP_
#define LIBS_SRC_CRYPTO_API_INCLUDE_BYTESUTIL_HPP_

#include <cstdint>
#include <cstring>
#include <iomanip>
#include <sstream>
#include <vector>

#include "ara/core/span.h"
#include "ara/core/string_view.h"
#include "ara/core/utility.h"
#include "ara/core/vector.h"
#include "mem_region.h"

namespace api
{
namespace utils
{
namespace bytes
{

inline bool byteEq(std::uint8_t x, std::uint8_t y)
{
    // coverity[autosar_cpp14_a4_7_1_violation] Cannot lead to data loss.
    return ((static_cast<std::uint32_t>(x ^ y) - 1U) >> 31U) != 0U;
}

/*
 * @brief compare two byte arrays
 * @param[in] l: left hand side array
 * @param[in] lLen: length of left hand side array
 * @param[in] r: right hand side array
 * @param[in] rLen: length of right hand side array
 * @return true if equal, false otherwise
 */
// clang-format off
// RULECHECKER_comment(3, 1, check_max_parameters, "Cannot reduce the number any further", true)
// clang-format on
inline bool
eq(const std::uint8_t* l, const std::size_t lLen, const std::uint8_t* r, const std::size_t rLen)
{
    if ((l == nullptr) && (lLen == 0U) && (r == nullptr) && (rLen == 0U))
    {
        // empty == empty
        return true;
    }
    if (lLen != rLen)
    {
        return false;
    }
    if ((l == nullptr) || (r == nullptr))
    {
        return false;
    }
    std::uint8_t v{0U};
    for (size_t i{0U}; i < lLen; ++i)
    {
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] -> bracket operator PWI #62176
        v |= l[i] ^ r[i];
    }
    return byteEq(v, 0U);
}

/*
 * @brief compare two byte arrays
 * @param[in] l: left hand side array
 * @param[in] r: right hand side array
 * @return
 * < 0, if l.size() != r.size()
 * = 0, if l == r
 * > 0, if l != r, value is index of the first element that is different
 */
inline bool eq(const std::vector<std::uint8_t>& l, const std::vector<std::uint8_t>& r)
{
    return eq(l.data(), l.size(), r.data(), r.size());
}

// clang-format off
// RULECHECKER_comment(5, 4, check_reinterpret_cast, "Required because eq() needs uint8_t* but l.data() and r.data() are ara::core::Byte*", true)
// clang-format on
inline bool eq(const ara::core::Vector<ara::core::Byte>& l,
               const ara::core::Vector<ara::core::Byte>& r)
{
    return eq(reinterpret_cast<const std::uint8_t*>(l.data()),
              l.size(),
              reinterpret_cast<const std::uint8_t*>(r.data()),
              r.size());
}

// clang-format off
// RULECHECKER_comment(4, 1, check_reinterpret_cast, "Required because eq() needs uint8_t* but l.data() and r.data() are ara::core::Byte*", true)
// clang-format on
inline bool eq(const ara::core::Vector<ara::core::Byte>& l, ara::crypto::ReadOnlyMemRegion r)
{
    return eq(reinterpret_cast<const std::uint8_t*>(l.data()), l.size(), r.data(), r.size());
}

inline bool eq(ara::crypto::ReadOnlyMemRegion l, ara::crypto::ReadOnlyMemRegion r)
{
    return eq(l.data(), l.size(), r.data(), r.size());
}

/*
 * @brief convert byte array to hex string
 * @param[in] buf: byte array
 * @param[in] len: length of byte array
 * @return hex string
 */
inline std::string toHex(const std::uint8_t* buf, const std::size_t len)
{
    if (buf == nullptr)
    {
        return "";
    }

    static constexpr std::array<std::uint8_t, 16> hexTable{{0x30U,
                                                            0x31U,
                                                            0x32U,
                                                            0x33U,
                                                            0x34U,
                                                            0x35U,
                                                            0x36U,
                                                            0x37U,
                                                            0x38U,
                                                            0x39U,
                                                            0x61U,
                                                            0x62U,
                                                            0x63U,
                                                            0x64U,
                                                            0x65U,
                                                            0x66U}};

    const size_t outLen{len * 2U};
    if (outLen < len)
    {
        return "Len above boundary";
    }

    std::string out{};
    out.reserve(outLen);
    std::size_t i{};

    for (i = 0U; i < len; ++i)
    {
        // clang-format off
        out.push_back(
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] -> False positive, bracket operator is used, not pointer arithmetic - PWI #62176
            static_cast<char>(hexTable.at(static_cast<std::size_t>((buf[i] >> 4U) & 0x0fU))));
            // coverity[autosar_cpp14_m5_0_15_violation:FALSE] -> False positive, bracket operator is used, not pointer arithmetic - PWI #62176
        out.push_back(static_cast<char>(hexTable.at(static_cast<std::size_t>(buf[i] & 0x0fU))));
        // clang-format on
    }

    return out;
}

/*
 * @brief convert byte array to hex string
 * @param[in] buf: byte array
 * @return hex string
 */
inline std::string toHex(const std::vector<std::uint8_t>& buf)
{
    return toHex(buf.data(), buf.size());
}

// clang-format off
// RULECHECKER_comment(4, 1, check_reinterpret_cast, "Required because toHex() needs uint8_t* buf.data() is ara::core::Byte*", true)
// clang-format on
inline std::string toHex(const ara::core::Vector<ara::core::Byte>& buf)
{
    return toHex(reinterpret_cast<const std::uint8_t*>(buf.data()), buf.size());
}

inline std::string toHex(ara::core::Span<const std::uint8_t> buf)
{
    return toHex(buf.data(), buf.size());
}

/*
 * @brief convert hex string to byte array
 * @param[in] hex: hex string
 * @param[in] len: length of hex string
 * @return byte array
 */
inline std::vector<std::uint8_t> fromHex(const char* hex, const std::size_t len)
{
    if ((hex == nullptr) || (len == 0U))
    {
        return {};
    }

    std::vector<std::uint8_t> v{};
    v.resize(len / 2U);

    for (std::size_t i{0U}; ((i < len) && ((i / 2U) < v.size())); i += 2U)
    {
        // clang-format off
        // coverity[autosar_cpp14_m5_0_15_violation:FALSE] -> False positive - cannot avoid pointer arithmetic - PWI #62176
        static_cast<void>(sscanf(hex + i, "%2hhx", &v[i / 2U]));
        // clang-format on
    }
    return v;
}

/*
 * @brief convert hex string to byte array
 * @param[in] hex: hex string
 * @return byte array
 */
inline std::vector<std::uint8_t> fromHex(ara::core::StringView hex)
{
    return fromHex(hex.data(), hex.length());
}

} // namespace bytes
} // namespace utils
} // namespace api

#endif
