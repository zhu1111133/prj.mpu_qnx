//===============================================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------------------------
// @copyright (c) 2025 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//===============================================================================================

#ifndef COM_BINDING_DDS_METHODSERVER_HPP
#define COM_BINDING_DDS_METHODSERVER_HPP

#include "ara/com/ISkeletonMethod.hpp"
#include "utils/Logger.hpp"

namespace com
{
namespace binding_dds
{
/**
 * @brief Class for implementing non-serialized method servers on top of dds.
 *
 * @tparam TMethodQueue The type of the method queue.
 * @tparam TOutput The output data type of the method.
 * @tparam TArgs The input arguments of the method.
 */
template<typename TOutput, typename... TArgs>
class MethodServer :public ara::com::ISkeletonMethod<TOutput, TArgs...>
{
public:

    /** @brief Constructor for Implicit and IPC deployment. */
    MethodServer()
    {

    }

    void init() override
    {
        utils::Logger::GetInstance().LogWarn() << "Dummy MethodServer is initialized. This class does not work.";
    }

    void deinit() override
    {
        utils::Logger::GetInstance().LogWarn() << "Dummy MethodServer deinitialized";
    }

    ara::core::Result<void> Offer() override
    {
        utils::Logger::GetInstance().LogWarn() << "Dummy MethodServer Offer";
        return ara::core::Result<void>::FromError(ara::com::ComErrc::kServiceNotAvailable);
    }

    void StopOffer() override
    {
        utils::Logger::GetInstance().LogWarn() << "Dummy MethodServer StopOffer";
    }

    /**
     * @brief Register a processing function.
     *
     * @param method The method to be called for processing.
     */

    void RegisterProcessingFunction(typename ara::com::ISkeletonMethod<TOutput, TArgs...>::Method&& method) override
    {
        (void)method;
        utils::Logger::GetInstance().LogWarn() << "Dummy MethodServer RegisterProcessingFunction";
    }

};

} // namespace binding_dds
} // namespace com

#endif // COM_BINDING_DDS_METHODSERVER_HPP
