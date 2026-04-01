#ifndef UCMM_COMMON_OTAPERSISTENCE_STUB_HPP
#define UCMM_COMMON_OTAPERSISTENCE_STUB_HPP

#include "typesdefine.hpp"
#include "persistence.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{
using bosch::bsw::swupdate::per::Persistence;

class OtaPersistence
{
public:
    static UInt16 getLogLevel(const Persistence::Ptr& per, UInt16 defaultValue)
    {
        return per->GetValue(String{"LogLevelField"}, defaultValue);
    }

    static String getUpgradedUcms(const Persistence::Ptr& per, const String& defaultValue)
    {
        return per->GetValue(String{"UpgradedUcms"}, defaultValue);
    }

    static void setUpgradedUcms(const Persistence::Ptr& per, const String& value)
    {
        std::ignore = per->StoreValue(String{"UpgradedUcms"}, value);
    }

    static void setTransferState(const Persistence::Ptr& per, const String& value)
    {
        std::ignore = per->StoreValue(String{"TransferState"}, value);
    }

    enum class CancelType : UInt16
    {
        kCancelAsRevert = 0x01,
        kCancelAsRollback = 0x02,
        kInvalid = 0xFF,
    };

    static CancelType getCancelType(const Persistence::Ptr& per, CancelType defaultValue)
    {
        const auto value = per->GetValue(String{"CancelType"}, static_cast<UInt16>(defaultValue));
        return static_cast<CancelType>(value);
    }

    static void setCancelType(const Persistence::Ptr& per, const CancelType& value)
    {
        std::ignore = per->StoreValue(String{"CancelType"}, static_cast<UInt16>(value));
    }
};

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
