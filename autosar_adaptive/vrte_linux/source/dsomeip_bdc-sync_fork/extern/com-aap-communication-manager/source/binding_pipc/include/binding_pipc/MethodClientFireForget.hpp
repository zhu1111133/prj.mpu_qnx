/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_BINDING_PIPC_METHODCLIENTFIREFORGET_HPP
#define COM_BINDING_PIPC_METHODCLIENTFIREFORGET_HPP

#include "ara/com/IProxyMethodFireForget.hpp"
#include "ara/com/types.h"
#include "binding_pipc/ProviderIdGenerator.hpp"
#include "config/Service.hpp"
#include "e2e/IE2EProtector.hpp"
#include "pipc/rpc/ClientFireAndForget.hpp"
#include "pipc/rpc/LoanClientFireAndForget.hpp"
#include "pipc/sd/Runtime.hpp"
#include "serializer/ArgumentSerializerCarrier.hpp"
#include "utils/FixedCapacityData.hpp"
#include "utils/Logger.hpp"

namespace com
{
namespace binding_pipc
{
/**
 * @brief Method implementation for a F&F client.
 *
 * @todo
 * Pending requests need to be handled internally when the server goes offline,
 * in case of loan-based RPC also for F&F!
 * Function currently not used, requires config ctors and proper logging.
 */
template<typename... TArgs>
class MethodClientFireForget : public ara::com::IProxyMethodFireForget<TArgs...>
{
    using PipcClient = pipc::rpc::LoanClientFireAndForget<std::tuple<TArgs...>>;

public:
    template<typename T>
    using UniquePtr             = ara::com::UniquePtr<T>;
    using ServerAvailabilityCmd = typename PipcClient::ServerAvailabilityCmd;
    using Logger                = com::utils::Logger;

    /**
     * @brief Constructor for Ipc & Some/Ip deployments.
     *
     * @param context The deployment context.
     * @param methodConfig Configuration of the method.
     */
    template<typename TContext, typename TMethodCfg>
    MethodClientFireForget(const TContext& context,
                           const TMethodCfg& methodConfig,
                           UniquePtr<serializer::ArgumentSerializerCarrier<sizeof...(TArgs), TArgs...>>&& asc,
                           UniquePtr<e2e::IE2EProtector>&& protector)
        : methodClientImpl_(ProviderIdGenerator::Generate(context, methodConfig), pipc::sd::Runtime::GetInstance()),
          bufferedSamplePtr_(),
          serializerCarrier_(std::move(asc)),
          protector_(std::move(protector))
    {
        methodClientImpl_.registerServerAvailabilityCbk(
            ServerAvailabilityCmd::template Create<MethodClientFireForget,
                                                   &MethodClientFireForget::onServerAvailabilityChange>(this));
    }

    void init() override
    {
        methodClientImpl_.doRegistration();
    }

    void deinit() override
    {
        methodClientImpl_.doUnregistration();
    }

    /**
     * @brief Overloaded function call operator
     * Shall adhere to SWS_CM_90435.
     * As the underlying pipc implementation supports variadic template, call is just forwarded.
     * @param args The variadic template list of input arguments
     */
    void operator()(const TArgs... args) override
    {
        pipc::loan::SamplePtr<std::tuple<TArgs...>> samplePtr = methodClientImpl_.allocate();
        if (!samplePtr)
        {
            Logger::GetInstance().LogError()
                << "FF method with ID: " << methodClientImpl_.getProviderId().toString()
                << "Could not allocate space for method call. Probably too many messages in flight?"
                << "Configured maximum is: " << methodClientImpl_.MaxSamples();
            return;
        }
        *samplePtr.get() = std::move(args...);

        std::lock_guard<typename PipcClient::Mutex> lock{this->methodClientImpl_.getMutex()};
        if (methodClientImpl_.isConnected())
        {
            pipc::ReturnCode ret = methodClientImpl_.sendRequest(std::move(samplePtr), pipc::utils::NoLock{});
            if (ret != pipc::ReturnCode::kOk)
            {
                // Do not report error, but log a message.
                Logger::GetInstance().LogError()
                    << "MethodClientFireForget with ID: " << methodClientImpl_.getProviderId().toString()
                    << " Sending failed with pipc return code: " << pipc::ToString(ret);
            }
        }
        else
        {
            if (bufferedSamplePtr_)
            {
                Logger::GetInstance().LogWarn()
                    << "MethodClientFireForget with ID: " << methodClientImpl_.getProviderId().toString()
                    << " Buffered request found, it will be overridden!";
            }
            bufferedSamplePtr_ = std::move(samplePtr);
        }
    }

    /**
     * @brief Callback invoked when the server availability changes - offline/online.
     * the server goes offline - available==false: Invalidates all pending requests in case.
     * the server goes online - available==true: send the buffered request (if any exists)
     */
    void onServerAvailabilityChange(bool available)
    {
        if (available && bufferedSamplePtr_)
        {
            pipc::ReturnCode ret = methodClientImpl_.sendRequest(std::move(bufferedSamplePtr_), pipc::utils::NoLock{});
            if (ret != pipc::ReturnCode::kOk)
            {
                // Do not report error, but log a message.
                Logger::GetInstance().LogError()
                    << "MethodClientFireForget with ID: " << methodClientImpl_.getProviderId().toString()
                    << " Sending failed with pipc return code: " << pipc::ToString(ret);
            }
        }
    }

protected:
    /** @brief The implementation used. */
    PipcClient methodClientImpl_;
    /** @brief The buffered samplePtr */
    pipc::loan::SamplePtr<std::tuple<TArgs...>> bufferedSamplePtr_;
    /** @brief serializer for serializing requests. */
    UniquePtr<serializer::ArgumentSerializerCarrier<sizeof...(TArgs), TArgs...>> serializerCarrier_;
    /** @brief E2E protector for protecting requests. */
    UniquePtr<e2e::IE2EProtector> protector_;
};

/**
 * @brief Method implementation for a F&F client (void input specialization).
 */
template<>
class MethodClientFireForget<void> : public ara::com::IProxyMethodFireForget<>
{
    using FixedCapacityData     = utils::FixedCapacityData<MAX_E2E_PAYLOAD_SIZE>;
    using PipcClient            = pipc::rpc::ClientFireAndForget<FixedCapacityData>;
    using ServerAvailabilityCmd = PipcClient::ServerAvailabilityCmd;
    using Logger                = com::utils::Logger;

public:
    template<typename T>
    using UniquePtr = ara::com::UniquePtr<T>;

    /**
     * @brief Constructor for Ipc & Some/Ip deployments.
     *
     * @param context
     * @param methodConfig
     */
    template<typename TContext, typename TMethodCfg>
    MethodClientFireForget(const TContext& context,
                           const TMethodCfg& methodConfig,
                           UniquePtr<e2e::IE2EProtector>&& protector)
        : methodClientImpl_(ProviderIdGenerator::Generate(context, methodConfig), pipc::sd::Runtime::GetInstance()),
          protector_(std::move(protector)),
          readableComponentId_{context, methodConfig.methodName},
          bufferedRequest_()
    {
        methodClientImpl_.registerServerAvailabilityCbk(
            ServerAvailabilityCmd::template Create<MethodClientFireForget,
                                                   &MethodClientFireForget::onServerAvailabilityChange>(this));
    }

    void init() override
    {
        methodClientImpl_.doRegistration();
    }

    void deinit() override
    {
        methodClientImpl_.doUnregistration();
    }

    /**
     * @brief Overloaded function call operator
     *
     * Shall adhere to SWS_CM_90435.
     * As the underlying pipc implementation supports variadic template, call is just forwarded.
     *
     * @param args The variadic template list of input arguments
     */
    void operator()() override
    {
        size_t sampleSize = protector_->getE2EHeaderLength();
        FixedCapacityData request(sampleSize);

        // Apply end-to-end protection if required.
        uint32_t e2eCounter{0U};
        e2e::ProtectStatus protectStatus = protector_->protect(e2e::MessageType::kRequest,
                                                               e2e::MessageResult::kOk,
                                                               e2eCounter,
                                                               request.data(),
                                                               request.size());

        // The method will be sent only if protect function worked ok or if there is no profile configuration
        if (protectStatus != e2e::ProtectStatus::kOk && protectStatus != e2e::ProtectStatus::kProtectDisabled)
        {
            Logger::GetInstance().LogError()
                << this->readableComponentId_
                << " Protect function failed (protectStatus :" << static_cast<uint32_t>(protectStatus) << ")";
            return;
        }

        std::lock_guard<typename PipcClient::Mutex> lock{this->methodClientImpl_.getMutex()};
        if (methodClientImpl_.isConnected())
        {
            pipc::ReturnCode ret = methodClientImpl_.sendRequest(request, pipc::utils::NoLock{});
            if (ret != pipc::ReturnCode::kOk)
            {
                // Do not report error, but log a message.
                Logger::GetInstance().LogError()
                    << this->readableComponentId_
                    << " Sending failed with pipc return code: " << pipc::ToString(ret);
            }
        }
        else
        {
            if (bufferedRequest_)
            {
                Logger::GetInstance().LogWarn()
                    << this->readableComponentId_ << " Buffered request found, it will be overridden!";
            }
            bufferedRequest_.emplace(request);
        }
    }

    /**
     * @brief Callback invoked when the server availability changes - offline/online.
     * the server goes offline - available==false: Invalidates all pending requests in case.
     * the server goes online - available==true: send the buffered request (if any exists)
     */
    void onServerAvailabilityChange(bool available)
    {
        if (available && bufferedRequest_)
        {
            pipc::ReturnCode ret = methodClientImpl_.sendRequest(bufferedRequest_.value(), pipc::utils::NoLock{});
            if (ret != pipc::ReturnCode::kOk)
            {
                // Do not report error, but log a message.
                Logger::GetInstance().LogError()
                    << this->readableComponentId_
                    << " Sending buffered request failed with pipc return code: " << pipc::ToString(ret);
            }
            bufferedRequest_.reset();
        }
    }

protected:
    /** @brief The implementation used. */
    PipcClient methodClientImpl_;
    /** @brief E2E protector for protecting requests. */
    UniquePtr<e2e::IE2EProtector> protector_;
    /** @brief Identifier for human-readable printouts. */
    binding::ReadableComponentIdentifier readableComponentId_;
    /** @brief The buffered request */
    pipc::utils::Optional<FixedCapacityData> bufferedRequest_;
};

} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_METHODCLIENTFIREFORGET_HPP
