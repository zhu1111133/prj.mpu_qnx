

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

/// @file         src/lib/autosar/arapersistence.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef ARAPERSISTENCE_HPP
#define ARAPERSISTENCE_HPP

#if 0

#include "persistence.hpp"
#include "logcontextcapturer.hpp"

#include "ara/ara_per_includes.h"
namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace per
{
using ara::per::KeyValueStorage;
using ara::per::SharedHandle;

class AraPersistence : public Persistence
{
public:
    using Ptr = std::shared_ptr<AraPersistence>;
    using Persistence::Persistence;

    explicit AraPersistence(const String& _name);
    ~AraPersistence() override = default;

    using Persistence::GetValue;
    using Persistence::StoreValue;
    String GetValue(const String& _key, const String& _default_value) override;
    UInt16 GetValue(const String& _key, UInt16 _default_value) override;
    UInt32 GetValue(const String& _key, UInt32 _default_value) override;
    UInt64 GetValue(const String& _key, UInt64 _default_value) override;
    Bool GetValue(const String& _key, Bool _default_value) override;

    Bool StoreValue(const String& _key, UInt32 _value) override;
    Bool StoreValue(const String& _key, UInt16 _value) override;
    Bool StoreValue(const String& _key, const String& _value) override;

    template <typename T>
    T Get(const String& _key, const T& _default_value)
    {
        auto result = _default_value;

        if (storage) {
            auto hasKeyResult = storage->KeyExists(_key);
            if (hasKeyResult.HasValue() && hasKeyResult.Value()) {
                result = storage->GetValue<T>(_key).ValueOrThrow(); /*PRQA S 3135, 0469 EOF*/
                InfoL << "AraPersistence Get:" << _key << "=" << result;
            }
            else {
                ErrorL << "key not exist: " << _key;
            }
        }
        else {
            ErrorL << "storage is null";
        }
        return result;
    }

    void Remove(const String& _key) override;

    template <typename T>
    Bool Store(const String& _key, const T& _value)
    {
        bool bRet{false};
        if (storage) {
            auto hasKeyResult = storage->KeyExists(_key);
            if (hasKeyResult.HasValue() && hasKeyResult.Value()) {
                InfoL << "AraPersistence Store:" << _key << "=" << _value;
                auto res = storage->SetValue(_key, _value);
                if (res) {
                    if (storage->SyncToStorage()) {
                        bRet = true;
                    }
                    else {
                        ErrorL << "SyncToStorage failed" << _key;
                    }
                }
                else {
                    ErrorL << "SetValue failed" << _key;
                }
            }
        }
        else {
            ErrorL << "storage is null";
        }
        return bRet;
    }

private:
    SharedHandle<KeyValueStorage> storage{nullptr};
};

}  // namespace per
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  //0

#endif  //ARAPERSISTENCE_HPP
