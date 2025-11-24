#pragma once

#include <string>
#include <vector>
#include <cstdint>

namespace bosch {
namespace bsw {
namespace swupdate {
namespace utl {

// Basic type aliases (mirroring originals)
using String  = std::string;
using Bool    = bool;
using UInt8   = std::uint8_t;
template<typename T, std::size_t N> struct Array {
    T data[N]{};
    T& operator[](std::size_t i) { return data[i]; }
    const T& operator[](std::size_t i) const { return data[i]; }
};
template<typename T> using Vector = std::vector<T>;
using Array16 = Array<UInt8,16>;

// Simple splitter (no regex, no edge-case trimming)
inline Vector<String> stringSplit(const String& str, const String& delim) {
    Vector<String> parts;
    if (delim.empty()) {
        parts.push_back(str);
        return parts;
    }
    std::size_t start = 0;
    while (true) {
        auto pos = str.find(delim, start);
        if (pos == String::npos) {
            parts.emplace_back(str.substr(start));
            break;
        }
        parts.emplace_back(str.substr(start, pos - start));
        start = pos + delim.size();
    }
    return parts;
}

// In‑place replace (first occurrence only for simplicity)
inline void replaceStr(String& originStr, const String& toReplaceStr, const String& replaceStr) {
    if (toReplaceStr.empty()) return;
    auto pos = originStr.find(toReplaceStr);
    if (pos != String::npos) {
        originStr.replace(pos, toReplaceStr.size(), replaceStr);
    }
}

// Hex check (same logic)
inline Bool isHexStr(const String& hex) {
    if (hex.empty() || hex.size() % 2 != 0) return false;
    for (auto c : hex) {
        if (!((c >= '0' && c <= '9') ||
              (c >= 'a' && c <= 'f') ||
              (c >= 'A' && c <= 'F'))) return false;
    }
    return true;
}

// Convert Array16 -> hex string
inline Bool array2HexStr(String& result, const Array16& value) {
    static const char* digits = "0123456789ABCDEF";
    result.clear();
    for (std::size_t i = 0; i < 16; ++i) {
        UInt8 b = value.data[i];
        result.push_back(digits[(b >> 4) & 0xF]);
        result.push_back(digits[b & 0xF]);
    }
    return true;
}

// Convert hex string -> Array16 (expects length 32)
inline Bool hexStr2Array(Array16& result, const String& hex) {
    if (!isHexStr(hex) || hex.size() != 32) return false;
    auto hexVal = [](char c)->UInt8 {
        if (c >= '0' && c <= '9') return static_cast<UInt8>(c - '0');
        if (c >= 'a' && c <= 'f') return static_cast<UInt8>(c - 'a' + 10);
        return static_cast<UInt8>(c - 'A' + 10);
    };
    for (std::size_t i = 0; i < 16; ++i) {
        UInt8 hi = hexVal(hex[2*i]);
        UInt8 lo = hexVal(hex[2*i + 1]);
        result.data[i] = static_cast<UInt8>((hi << 4) | lo);
    }
    return true;
}

} // namespace utl
} // namespace swupdate
} // namespace bsw
} // namespace bosch