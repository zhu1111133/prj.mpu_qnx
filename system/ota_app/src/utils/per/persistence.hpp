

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
    explicit Persistence(const String& name)
        :dbName{name}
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
    virtual String GetValue(const String& key, const String& default_value) = 0;
//    {
//        if (count(_key) > 0) {
//
//            return *at(_key).get<String>();
//
//        }
//        return _default_value;
//    }
    virtual UInt8 GetValue(const String& key, UInt8 default_value)  = 0;
//    {
//        if (count(_key) > 0) {
//            return *at(_key).get<UInt8>();
//        }
//        return _default_value;
//    }

    virtual UInt16 GetValue(const String& key, UInt16 default_value)  = 0;
//    {
//        if (count(_key) > 0) {
//            return *at(_key).get<UInt16>();
//        }
//        return _default_value;
//    }
    virtual UInt32 GetValue(const String& key, UInt32 default_value)  = 0;
//    {
//        if (count(_key) > 0) {
//            return *at(_key).get<UInt32>();
//        }
//        return _default_value;
//    }
    virtual UInt64 GetValue(const String& key, UInt64 default_value)  = 0;
//    {
//        if (count(_key) > 0) {
//            return *at(_key).get<UInt64>();
//        }
//        return _default_value;
//    }
    virtual Bool GetValue(const String& key, Bool default_value)  = 0;
//    {
//        if (count(_key) > 0) {
//            return *at(_key).get<Bool>();
//        }
//        return _default_value;
//    }

    virtual Bool StoreValue(const String& key, UInt8 value)  = 0;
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

    virtual Bool StoreValue(const String& key, UInt16 value)  = 0;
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

    virtual Bool StoreValue(const String& key, UInt32 value)  = 0;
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

    virtual Bool StoreValue(const String& key, UInt64 value)  = 0;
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

    virtual Bool StoreValue(const String& key, const String& value)  = 0;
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

    virtual Bool StoreValue(const String& key, Bool value)  = 0;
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

    virtual void Remove(const String& key)  = 0;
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
