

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

/// @file         src/lib/autosar/arapersistence.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

//#include "arapersistence.hpp"


///*PRQA S 0469 EOF*/
//namespace bosch
//{
//namespace bsw
//{
//namespace swupdate
//{
//namespace per
//{
//AraPersistence::AraPersistence(const String& _name)
//    : Persistence(_name)
//{
//    ara::core::InstanceSpecifier instSpec(dbName);
//    InfoL << "Open DB name:" << dbName;

//    auto rt = ara::per::OpenKeyValueStorage(instSpec);
//    if (rt.HasValue() == false) {
//        ErrorL << "Failed to create key-value-storage due to: " << rt.Error().Message().data();
//        // recovery data
//        auto recoverResult = ara::per::RecoverKeyValueStorage(instSpec);
//        if (recoverResult.HasValue() == false) {
//            //  If Persistency is not able to recover using the redundancy, it shall report kValidationFailed
//            ErrorL << "Failed to recovery key-value-storage due to: " << recoverResult.Error().Message().data();

//            auto resetResult = ara::per::ResetKeyValueStorage(instSpec);
//            if (resetResult.HasValue() == false) {
//                ErrorL << "Failed to reset key-value-storage due to: " << resetResult.Error().Message().data();
//            }
//        }
//    }
//    else {
//        storage = rt.Value();
//        InfoL << "Open Success";
//    }
//}

//void AraPersistence::Remove(const String& _key)
//{
//    if (storage) {
//        storage->RemoveKey(_key).ValueOrThrow();
//        std::ignore = storage->SyncToStorage();
//    }
//}
//String AraPersistence::GetValue(const String& _key, const String& _default_value)
//{
//    DebugL << "GetValue String : " << _key;
//    // String default_value{_default_value};
//    return Get(_key, _default_value);
//}
//UInt16 AraPersistence::GetValue(const String& _key, UInt16 _default_value)
//{
//    DebugL << "GetValue UInt16: " << _key;
//    return Get(_key, _default_value);
//}
//UInt32 AraPersistence::GetValue(const String& _key, UInt32 _default_value)
//{
//    DebugL << "GetValue UInt32: " << _key;
//    return Get(_key, _default_value);
//}
//UInt64 AraPersistence::GetValue(const String& _key, UInt64 _default_value)
//{
//    DebugL << "GetValue UInt64: " << _key;
//    return Get(_key, _default_value);
//}
//Bool AraPersistence::GetValue(const String& _key, Bool _default_value)
//{
//    DebugL << "GetValue Bool: " << _key;
//    return Get(_key, _default_value);
//}

//Bool AraPersistence::StoreValue(const String& _key, UInt16 _value)
//{
//    DebugL << "StoreValue UInt16: " << _key;
//    return Store(_key, _value);
//}

//Bool AraPersistence::StoreValue(const String& _key, UInt32 _value)
//{
//    DebugL << "StoreValue UInt32: " << _key;
//    return Store(_key, _value);
//}
//Bool AraPersistence::StoreValue(const String& _key, const String& _value)
//{
//    DebugL << "StoreValue String: " << _key;
//    return Store(_key, _value);
//}

//}  // namespace per
//}  // namespace swupdate
//}  // namespace bsw
//}  // namespace bosch
