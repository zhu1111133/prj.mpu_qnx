

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/lib/per/persistence.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef PERSISTENCE_HPP
#define PERSISTENCE_HPP
#include <memory>
#include <sstream>

#include "typesdefine.hpp"
#include <string>
#include "poco/poco_util_includes.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 1046, 1050, 2101, 2137, 3143, 4400, 4405 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4405 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 10:55:55 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace per
{
//template <typename key, typename variant>
//class Persistence_basic : public Map<key, variant>
//{
//};
//
//using PerVariant = Variant<String, UInt8, UInt16, UInt32, UInt64, Bool>;
//
//using PersistenceBase = Persistence_basic<String, PerVariant>;

//class Persistence : public PersistenceBase
class Persistence
{
public:
    using Ptr = std::shared_ptr<Persistence>;

    /// Explicit parameterized constructor
    explicit Persistence(const String& _name)
        :dbName{_name}
    {

    }

    /// Copy Semantics
    Persistence(const Persistence&) = default;
    /// Move Semantics
    Persistence(Persistence&& that) noexcept = default;
    /// Copy Semantics
    Persistence& operator=(const Persistence& that) = default;
    /// Move Semantics
    Persistence& operator=(Persistence&&) = default;

    /// Virtual destructor
    virtual ~Persistence() = default;

    /*PRQA S 0403, 0424 EOF*/
    virtual String GetValue(const String& _key, const String& _default_value) = 0;
//    {
//        if (count(_key) > 0) {
//
//            return *at(_key).get<String>();
//
//        }
//        return _default_value;
//    }
    virtual UInt8 GetValue(const String& _key, UInt8 _default_value)  = 0;
//    {
//        if (count(_key) > 0) {
//            return *at(_key).get<UInt8>();
//        }
//        return _default_value;
//    }

    virtual UInt16 GetValue(const String& _key, UInt16 _default_value)  = 0;
//    {
//        if (count(_key) > 0) {
//            return *at(_key).get<UInt16>();
//        }
//        return _default_value;
//    }
    virtual UInt32 GetValue(const String& _key, UInt32 _default_value)  = 0;
//    {
//        if (count(_key) > 0) {
//            return *at(_key).get<UInt32>();
//        }
//        return _default_value;
//    }
    virtual UInt64 GetValue(const String& _key, UInt64 _default_value)  = 0;
//    {
//        if (count(_key) > 0) {
//            return *at(_key).get<UInt64>();
//        }
//        return _default_value;
//    }
    virtual Bool GetValue(const String& _key, Bool _default_value)  = 0;
//    {
//        if (count(_key) > 0) {
//            return *at(_key).get<Bool>();
//        }
//        return _default_value;
//    }

    virtual Bool StoreValue(const String& _key, UInt8 _value)  = 0;
//    {
//        if (count(_key) > 0) {
//            (*this)[_key] = _value;
//        }
//        else {
//            /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
//            std::ignore = emplace(_key, _value);
//        }
//
//        return false;
//    }

    virtual Bool StoreValue(const String& _key, UInt16 _value)  = 0;
//    {
//        if (count(_key) > 0) {
//            (*this)[_key] = _value;
//        }
//        else {
//            /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
//            std::ignore = emplace(_key, _value);
//        }
//
//        return false;
//    }

    virtual Bool StoreValue(const String& _key, UInt32 _value)  = 0;
//    {
//        if (count(_key) > 0) {
//            (*this)[_key] = _value;
//        }
//        else {
//            /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
//            std::ignore = emplace(_key, _value);
//        }
//        return false;
//    }

    virtual Bool StoreValue(const String& _key, UInt64 _value)  = 0;
//    {
//        if (count(_key) > 0) {
//            (*this)[_key] = _value;
//        }
//        else {
//            /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
//            std::ignore = emplace(_key, _value);
//        }
//        return false;
//    }

    virtual Bool StoreValue(const String& _key, const String& _value)  = 0;
//    {
//        if (count(_key) > 0) {
//            (*this)[_key] = _value;
//        }
//        else {
//            std::ignore = emplace(_key, _value);
//        }
//
//        return false;
//    }

    virtual Bool StoreValue(const String& _key, Bool _value)  = 0;
//    {
//        if (count(_key) > 0) {
//            (*this)[_key] = _value;
//        }
//        else {
//            /* PRQA S 4126 EOF #RB_DEVIATION_PJ-W3_qacpp_4126 */
//            std::ignore = emplace(_key, _value);
//        }
//
//        return false;
//    }

    virtual void Remove(const String& _key)  = 0;
//    {
//        std::ignore = erase(_key);
//    }

    /// Saves the configuration to the given stream
    virtual void save(std::ostream& ostr, UInt32 indent = 2) const  = 0;
//    {
//        std::ignore = ostr;
//        std::ignore = indent;
//    }

protected:
    String dbName{""};
};

}  // namespace per
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  //PERSISTENCE_HPP
