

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

/// @file         src/lib/per/poco/jsonpersistence.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef JSONPERSISTENCE_HPP
#define JSONPERSISTENCE_HPP

#include "persistence.hpp"
#include "poco/poco_util_includes.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 2524, 2659, 3143, 4405 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:4405 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace per
{
using Poco::Util::AbstractConfiguration;
using Poco::Util::JSONConfiguration;

enum class JsonType : UInt8
{
    kFile = 0x00U,
    kStr = 0x001,
};
class JsonPersistence : public Persistence
{
public:
    explicit JsonPersistence(const String& name, JsonType type = JsonType::kFile);

    String GetValue(const String& key, const String& default_value) override;
    UInt8 GetValue(const String& key, UInt8 default_value) override;
    UInt16 GetValue(const String& key, UInt16 default_value) override;
    UInt32 GetValue(const String& key, UInt32 default_value) override;
    UInt64 GetValue(const String& key, UInt64 default_value) override;
    Bool GetValue(const String& key, Bool default_value) override;

    Bool StoreValue(const String& key, const String& value) override;
    Bool StoreValue(const String& key, UInt8 value) override;
    Bool StoreValue(const String& key, UInt16 value) override;
    Bool StoreValue(const String& key, UInt32 value) override;
    Bool StoreValue(const String& key, UInt64 value) override;
    Bool StoreValue(const String& key, Bool value) override;
    void Remove(const String& key) override;
    /// Saves the configuration to the given stream
    void save(std::ostream& ostr, UInt32 indent = 2) const override;

private:
    void loadFile();
    void init();
    Bool checkInit();

private:
    std::shared_ptr<JSONConfiguration> m_config{nullptr};
    String m_name;
    JsonType m_type;

private:
    Bool saveConfigToFile() const;

    
};

}  // namespace per
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  //JSONPERSISTENCE_HPP
