/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_BINDING_READABLECOMPONENTIDENTIFIER_HPP
#define COM_BINDING_READABLECOMPONENTIDENTIFIER_HPP

#include "ara/log/logger.h"
#include "config/Service.hpp"

#include <string>

namespace com
{
namespace binding
{
/**
 * @brief Wraps a readable identifier to print decent log messages.
 *
 * TODO:
 * - In this form, the class can be reduced to a std::string and a function to generate that string.
 * - Actual optimized form would be references to the parts defined by the service.
 */
class ReadableComponentIdentifier
{
public:
    /**
     * @brief Construct a ReadableComponentIdentifier.
     *
     * @param context The deployment context.
     * @param componentString The event/method name.
     */
    ReadableComponentIdentifier(const config::DeploymentContext& context, const char* componentString)
    {
        // clang-format off
        // coverity[cert_str51_cpp_violation] The Adaptive Studio will check for valid configuration so deployment cannot be nullptr in the code.
        static_cast<void>(readableName.append(context.serviceName));
        // clang-format on
        static_cast<void>(readableName.append("|"));
        static_cast<void>(readableName.append(std::to_string(context.instanceId)));
        static_cast<void>(readableName.append("::"));
        // clang-format off
        // coverity[cert_str51_cpp_violation] The Adaptive Studio will check for valid configuration so deployment cannot be nullptr in the code.
        static_cast<void>(readableName.append(componentString));
        // clang-format on
    }

    /** @brief Get readableName */
    std::string GetReadableName() const
    {
        return this->readableName;
    }

private:
    std::string readableName{}; ///< The internal variable holding the id.
};

/**
 * @brief Operator overload to allow pretty printing of ReadableComponentIdentifier
 *
 * @param out The ara::log outstream
 * @param c The readable id to print
 * @return ara::log::LogStream&
 */
inline ara::log::LogStream& operator<<(ara::log::LogStream& out, ReadableComponentIdentifier const& c)
{
    return out << c.GetReadableName();
}

} // namespace binding
} // namespace com

#endif // COM_BINDING_READABLECOMPONENTIDENTIFIER_HPP
