//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2025 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_BINDING_DDS_METHODSERVERFIREANDFORGET_HPP
#define COM_BINDING_DDS_METHODSERVERFIREANDFORGET_HPP

#include "ara/com/ISkeletonMethod.hpp"
#include "com/Types.hpp"

namespace com
{
namespace binding_dds
{

template<typename TMethodQueue, typename... TArgs>
class MethodServerFireForget : public ara::com::ISkeletonMethodFireForget<TArgs...>
{
public:
    // Constructor for all deployments.
    MethodServerFireForget()
    {

    }

    void init() override
    {
        utils::Logger::GetInstance().LogWarn() << "Dummy MethodServerFireForget is initialized. This class does not work.";
    }

    void deinit() override
    {
        utils::Logger::GetInstance().LogWarn() << "Dummy MethodServerFireForget deinitialized";
    }

    ara::core::Result<void> Offer() override
    {
        utils::Logger::GetInstance().LogWarn() << "Dummy MethodServerFireForget Offer";
        return ara::core::Result<void>::FromError(ara::com::ComErrc::kServiceNotAvailable);
    }

    void StopOffer() override
    {
        utils::Logger::GetInstance().LogWarn() << "Dummy MethodServerFireForget StopOffer";
    }

    void RegisterProcessingFunction(std::function<void(const TArgs...)>&& method) override
    {
        (void)method;
        utils::Logger::GetInstance().LogWarn() << "Dummy MethodServerFireForget RegisterProcessingFunction";
    }

};

} // namespace binding_dds
} // namespace com

#endif // COM_BINDING_DDS_METHODSERVERFIREANDFORGET_HPP
