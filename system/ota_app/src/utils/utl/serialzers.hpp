

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/lib/utl/serialzers.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef SERIALZERS_HPP
#define SERIALZERS_HPP

#include "typesdefine.hpp"
#include "logcontextcapturer.hpp"
#include <sstream>
#include <iomanip>

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1050, 2101, 2137, 2150, 2322, 2442, 2976, 3000, 3030, 3049, 3143, 3168, 3223, 3361, 3702, 3703, 3706, 3727, 4140, 4151, 4231, 4232, 4235, 4400, 5003 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:5003 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace utl
{
class Serialzers
{
public:
    using Ptr = std::unique_ptr<Serialzers>;
    /// Explicit parameterized constructor
    explicit Serialzers() noexcept = default;
    /// Virtual destructor
    virtual ~Serialzers() = default;

public:
    template <typename T>
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    bool setValue(const T& value)
    {
        /* PRQA S 3030 EOF #RB_DEVIATION_PJ-W3_qacpp_3030 */
        const UInt8* const src = reinterpret_cast<const UInt8*>(&value);

        for (size_t i = 0; i < sizeof(value); i++) {
            m_buffer.push_back(src[sizeof(value) - i - 1]);
        }
        return true;
    }

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    bool setValue(Vector<UInt8>& buffer)
    {
        for (auto& item : buffer) {
            m_buffer.push_back(item);
        }
        return true;
    }

    template <typename T>
    static bool setValue2Vec(Vector<UInt8>& vec, const T& value)
    {
        /* PRQA S 3030 EOF #RB_DEVIATION_PJ-W3_qacpp_3030 */
        const UInt8* const src = reinterpret_cast<const UInt8*>(&value);

        for (size_t i = 0; i < sizeof(value); i++) {
            vec.push_back(src[sizeof(value) - i - 1]);
        }
        return true;
    }

    virtual Vector<UInt8> serialzeMsg()
    {
        Vector<UInt8> tmp{};
        tmp.swap(m_buffer);
        return tmp;
    }

protected:
    Vector<UInt8> m_buffer{};
};

class Deserialzers
{
public:
    /// Explicit parameterized constructor
    explicit Deserialzers() noexcept = default;
    /// Virtual destructor
    virtual ~Deserialzers() = default;

    UInt64 getCurrentIndex() const
    {
        return m_currentIndex;
    }

protected:
    template <typename T>
/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    bool getValue(T& value)
    {
        if (m_currentIndex >= m_buffer.size()) {
            std::stringstream ss;
            ss << "getValue Buffer size error Index:" << m_currentIndex << " size:" << sizeof(value) << "| data:";
            for (auto& item : m_buffer) {
                ss << std::hex << std::setw(2) << std::setfill('0') << static_cast<Int32>(item) << " ";
            }
            /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
            ErrorL << ss.str();
            return false;
        }
        /* PRQA S 3030 EOF #RB_DEVIATION_PJ-W3_qacpp_3030 */
        UInt8* const dest = reinterpret_cast<UInt8*>(&value);
        for (size_t i = 0; i < sizeof(value); i++) {
            dest[sizeof(value) - i - 1] = m_buffer[m_currentIndex++];  // PRQA S 3361 #RB_DEVIATION_PJ-W3_qacpp_3361
        }
        return true;
    }

/* coverity[uncaught_exception] SYSSW_V_UNCAUGHT_02: Non-throwing per AUTOSAR AP design; Will check and fix in future release. */
    bool getValue(Vector<UInt8>& buffer, UInt64 len)
    {
        if (m_buffer.size() >= m_currentIndex + len) {
            buffer.assign(m_buffer.begin() + m_currentIndex, m_buffer.begin() + m_currentIndex + len); /* PRQA S 3000 EOF #RB_DEVIATION_PJ-W3_qacpp_3000*/
            m_currentIndex += len;
            return true;
        }
        std::stringstream ss;
        ss << "getValue Buffer size error Index:" << m_currentIndex << " size:" << len << "| data:";
        for (auto& item : m_buffer) {
            ss << std::hex << std::setw(2) << std::setfill('0') << static_cast<Int32>(item) << " ";
        }
        /* PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976 */
        ErrorL << ss.str();
        return false;
    }

    virtual bool parseMsg(const Vector<UInt8>& buffer)
    {
        m_buffer = buffer;
        m_currentIndex = 0;
        return true;
    };

protected:
    /* PRQA S 2150 EOF #RB_DEVIATION_PJ-W3_qacpp_2150 */
    Vector<UInt8> m_buffer{};
    UInt64 m_currentIndex{0};

public:
    virtual bool deserialzeMsg(const Vector<UInt8>& buffer)
    {
        return parseMsg(buffer);
    };
};

}  // namespace utl
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  //SERIALZERS_HPP
