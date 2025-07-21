//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2025 Robert Bosch GmbH and ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_BINDING_DDS_METHODCLIENTFIREFORGET_HPP
#define COM_BINDING_DDS_METHODCLIENTFIREFORGET_HPP

#include "ara/com/IProxyMethodFireForget.hpp"
#include "ara/com/types.h"
#include "utils/Logger.hpp"

namespace com
{
namespace binding_dds
{
/**
 * @brief Method implementation for a Dds client.
 */
template<typename... TArgs>
class MethodClientFireForget : public ara::com::IProxyMethodFireForget<TArgs...>
{

public:

    /**
     * @brief Constructor for Dds deployments.
     *
     * @param context The deployment context.
     * @param methodConfig Configuration of the method.
     */
    MethodClientFireForget()
    {

    }

    void init() override
    {
        utils::Logger::GetInstance().LogWarn() << "Dummy MethodClientFireForget is initialized. This class does not work.";
    }

    void deinit() override
    {
        utils::Logger::GetInstance().LogWarn() << "Dummy MethodClientFireForget deinitialized";
    }

    void operator()(const TArgs... args) override
    {
        (void)std::get<0>(std::tuple<TArgs...>(args...));
        (void)std::get<1>(std::tuple<TArgs...>(args...));
        utils::Logger::GetInstance().LogWarn() << "Dummy MethodClientFireForget methods are not supported for dds-deployment.";
    }
};

} // namespace binding_dds
} // namespace com

#endif // COM_BINDING_DDS_METHODCLIENTFIREFORGET_HPP
