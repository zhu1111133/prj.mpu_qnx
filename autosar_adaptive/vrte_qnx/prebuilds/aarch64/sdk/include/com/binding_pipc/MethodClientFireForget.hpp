//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH and ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_BINDING_PIPC_METHODCLIENTFIREFORGET_HPP
#define COM_BINDING_PIPC_METHODCLIENTFIREFORGET_HPP

#include "ara/com/IProxyMethodFireForget.hpp"
#include "ara/com/types.h"
#include "binding/SerializedSample.hpp"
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
    // Rationale for RULECHECKER_comment check_max_parameters below:
    // - Parameters are unrelated, so one cannot use a meaningful parameter-object.
    // - Parameters 'context' and 'methodConfig' are needed by constructor of impl-class.
    // - Parameters 'asc' and 'protector' are not meant to be changed, so removing from constructor parameter list
    //   and adding a setter is not a viable option.
    // RULECHECKER_comment(2, 1, check_max_parameters, "Parameters needed at instantiation time. See rationale.", true)
    template<typename TContext, typename TMethodCfg>
    MethodClientFireForget(const TContext& context,
                           const TMethodCfg& methodConfig,
                           UniquePtr<serializer::ArgumentSerializerCarrier<sizeof...(TArgs), TArgs...>>&& asc,
                           UniquePtr<e2e::IE2EProtector>&& protector)
        : methodClientImpl_(ProviderIdGenerator::Generate(context, methodConfig), pipc::sd::Runtime::GetInstance()),
          serializerCarrier_(std::move(asc)),
          protector_(std::move(protector))
    {
        methodClientImpl_.registerServerAvailabilityCbk(
            ServerAvailabilityCmd::template create<decltype(&MethodClientFireForget::onServerAvailabilityChange),
                                                   &MethodClientFireForget::onServerAvailabilityChange>(*this));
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
     * Shall adhere to SWS_CM_EXT_90435_1.
     * As the underlying pipc implementation supports variadic template, call is just forwarded.
     * @param args The variadic template list of input arguments
     */
    void operator()(const TArgs... args) override
    {
        if (methodClientImpl_.isGrantDenied())
        {
            Logger::GetInstance().LogError() << "Iam grant denied for this method.";
            return;
        }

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

        {
            std::lock_guard<typename PipcClient::Mutex> lock{this->methodClientImpl_.getMutex()};
            if (methodClientImpl_.isConnected())
            {
                pipc::ReturnCode ret{methodClientImpl_.sendRequest(std::move(samplePtr), pipc::utils::NoLock{})};
                if (ret != pipc::ReturnCode::kOk)
                {
                    // Do not report error, but log a message.
                    Logger::GetInstance().LogError()
                        << "MethodClientFireForget with ID: " << methodClientImpl_.getProviderId().toString()
                        << " Sending failed with pipc return code: " << pipc::ToString(ret);
                }
            }
            else if (atLeastOnceConnected_)
            {
                // Discard sample if connection was lost
                Logger::GetInstance().LogWarn()
                    << "MethodClientFireForget with ID: " << methodClientImpl_.getProviderId().toString()
                    << " Sending failed because server is not available";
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
    }

    /**
     * @brief Callback invoked when the server availability changes - offline/online.
     * the server goes offline - available==false: Invalidates all pending requests in case.
     * the server goes online - available==true: send the buffered request (if any exists)
     */
    void onServerAvailabilityChange(bool available)
    {
        if (available)
        {
            if (bufferedSamplePtr_)
            {
                pipc::ReturnCode ret = methodClientImpl_.sendRequest(std::move(bufferedSamplePtr_),
                                                                     pipc::utils::NoLock{});
                if (ret != pipc::ReturnCode::kOk)
                {
                    // Do not report error, but log a message.
                    Logger::GetInstance().LogError()
                        << "MethodClientFireForget with ID: " << methodClientImpl_.getProviderId().toString()
                        << " Sending failed with pipc return code: " << pipc::ToString(ret);
                }
            }

            atLeastOnceConnected_ = true;
        }
    }

protected:
    /** @brief The implementation used. */
    PipcClient methodClientImpl_;
    /** @brief The buffered samplePtr */
    pipc::loan::SamplePtr<std::tuple<TArgs...>> bufferedSamplePtr_{};
    /** @brief serializer for serializing requests. */
    UniquePtr<serializer::ArgumentSerializerCarrier<sizeof...(TArgs), TArgs...>> serializerCarrier_;
    /** @brief E2E protector for protecting requests. */
    UniquePtr<e2e::IE2EProtector> protector_;
    /** @brief true if the server was at least once connected. */
    bool atLeastOnceConnected_{false};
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
    using BaseClass             = ara::com::IProxyMethodFireForget<>;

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
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "wi 57333 - All data member are initialized in the initializer list.", false);
    MethodClientFireForget(const TContext& context,
                           const TMethodCfg& methodConfig,
                           UniquePtr<e2e::IE2EProtector>&& protector)
        : BaseClass(),
          methodClientImpl_(ProviderIdGenerator::Generate(context, methodConfig), pipc::sd::Runtime::GetInstance()),
          protector_(std::move(protector)),
          // coverity[cert_exp34_c_violation] The Adaptive Studio will check for valid configuration so conversion of methodConfig.name() to c_str cannot be nullptr in the code.
          // coverity[NULL_RETURNS] The Adaptive Studio will check for valid configuration so conversion of methodConfig.name() to c_str cannot be nullptr in the code.
          readableComponentId_{context, methodConfig.name()->c_str()},
          bufferedRequest_{}
    {
        methodClientImpl_.registerServerAvailabilityCbk(
            ServerAvailabilityCmd::template create<decltype(&MethodClientFireForget::onServerAvailabilityChange),
                                                   &MethodClientFireForget::onServerAvailabilityChange>(*this));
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
     * Shall adhere to SWS_CM_EXT_90435_1.
     * As the underlying pipc implementation supports variadic template, call is just forwarded.
     *
     * @param args The variadic template list of input arguments
     */
    void operator()() override
    {
        if (methodClientImpl_.isGrantDenied())
        {
            Logger::GetInstance().LogError() << readableComponentId_ << " Iam grant denied for this method.";
            return;
        }

        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the result is over the max of size_t.
        const size_t sampleSize{protector_->getE2EHeaderLength() + binding::SerializedSample::SOMEIP_HEADER_SIZE};
        FixedCapacityData request(sampleSize);

        // Apply end-to-end protection if required.
        uint32_t e2eCounter{0U};
        e2e::ProtectStatus protectStatus = protector_->protect(
            e2e::MessageType::kRequest,
            e2e::MessageResult::kOk,
            e2eCounter,
            // coverity[autosar_cpp14_m5_0_15_violation] There is no workaround available for using iterators with C-style arrays.
            request.data() + binding::SerializedSample::SOMEIP_HEADER_SIZE,
            // coverity[autosar_cpp14_a4_7_1_violation] No data loss since request size is at least equal with SOMEIP_HEADER_SIZE.
            request.size() - binding::SerializedSample::SOMEIP_HEADER_SIZE);

        // The method will be sent only if protect function worked ok or if there is no profile configuration
        if ((protectStatus != e2e::ProtectStatus::kOk) && (protectStatus != e2e::ProtectStatus::kProtectDisabled))
        {
            Logger::GetInstance().LogError()
                << this->readableComponentId_
                << " Protect function failed (protectStatus :" << static_cast<uint32_t>(protectStatus) << ")";
            return;
        }

        {
            std::lock_guard<typename PipcClient::Mutex> lock{this->methodClientImpl_.getMutex()};
            if (methodClientImpl_.isConnected())
            {
                pipc::ReturnCode ret{methodClientImpl_.sendRequest(request, pipc::utils::NoLock{})};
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
            pipc::ReturnCode ret{methodClientImpl_.sendRequest(bufferedRequest_.value(), pipc::utils::NoLock{})};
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
