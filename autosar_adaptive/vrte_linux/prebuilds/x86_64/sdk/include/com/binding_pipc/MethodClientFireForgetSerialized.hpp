/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_BINDING_PIPC_METHODCLIENTFIREFORGETSERIALIZED_HPP
#define COM_BINDING_PIPC_METHODCLIENTFIREFORGETSERIALIZED_HPP

#include "MethodArgumentSerializationHelper.hpp"
#include "ProviderIdGenerator.hpp"
#include "ara/com/IProxyMethodFireForget.hpp"
#include "binding/ReadableComponentIdentifier.hpp"
#include "binding/SerializedSample.hpp"
#include "e2e/IE2EProtector.hpp"
#include "pipc/rpc/LoanClientFireAndForgetUntyped.hpp"
#include "pipc/sd/Runtime.hpp"
#include "serializer/ArgumentSerializerCarrier.hpp"
#include "serializer/IDeserializer.hpp"
#include "utils/Logger.hpp"

namespace com
{
namespace binding_pipc
{
/**
 * @brief Method client variant for serialized FF methods
 *
 * This class shall not be used with void input, but MethodClientFireForget instead.
 *
 * @tparam TArgs Variadic template argument for the input args.
 *
 * @todo
 * Pending requests need to be handled internally when the server goes offline,
 * in case of loan-based RPC also for F&F!
 */
template<typename... TArgs>
class MethodClientFireForgetSerialized : public ara::com::IProxyMethodFireForget<TArgs...>
{
    static_assert(sizeof...(TArgs) > 0UL, "FF Method with no input arguments cannot be a serialized FF Method.");
    using PipcClient = pipc::rpc::LoanClientFireAndForgetUntyped<>;

public:
    /** \brief Declarations for readability and forwarding to derived classes */
    template<typename T>
    using UniquePtr     = ara::com::UniquePtr<T>;
    using ComErrc       = ara::com::ComErrc;
    using IE2EProtector = ::com::e2e::IE2EProtector;
    using Logger        = com::utils::Logger;

    /**
     * @brief Constructor for IPC & Some/Ip deployment.
     *
     * @param baseId        Service information in the form of a pipc provider ID.
     * @param methodConfig  Configuration parameter pack
     * @param asc           Serializer pack used for sending
     * @param f_protector   protector for E2E protection.
     */
    template<typename TContext, typename TMethodCfg>
    MethodClientFireForgetSerialized(const TContext& context,
                                     const TMethodCfg& methodConfig,
                                     UniquePtr<serializer::ArgumentSerializerCarrier<sizeof...(TArgs), TArgs...>>&& asc,
                                     UniquePtr<IE2EProtector>&& f_protector)
        : maxRequestSize_(methodConfig.requestMaxSerializationSize + binding::SerializedSample::GetHeaderSize()),
          methodClientImpl_(ProviderIdGenerator::Generate(context, methodConfig),
                            pipc::sd::Runtime::GetInstance(),
                            maxRequestSize_),
          serializerCarrier_(std::move(asc)),
          protector_(std::move(f_protector)),
          readableComponentId_{context, methodConfig.methodName},
          bufferedSamplePtr_()
    {
        methodClientImpl_.registerServerAvailabilityCbk(
            PipcClient::ServerAvailabilityCmd::Create<MethodClientFireForgetSerialized,
                                                      &MethodClientFireForgetSerialized::onServerAvailabilityChange>(
                this));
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
     * @brief Implementation of the actual method call for serialized data.
     *
     * @param args The input arguments as specified by the user.
     */
    void operator()(const TArgs... args) override
    {
        using SerializationHelper = MethodArgumentSerializationHelper<sizeof...(TArgs), sizeof...(TArgs), TArgs...>;
        // calculate the serialized size of the arguments:
        uint32_t argumentSizes[sizeof...(TArgs)];

        size_t e2eHeaderLength = protector_->getE2EHeaderLength();
        size_t sampleSize      = e2eHeaderLength
                            + SerializationHelper::calculateSize(argumentSizes, serializerCarrier_.get(), args...);

        if (sampleSize + binding::SerializedSample::GetHeaderSize() > maxRequestSize_)
        {
            Logger::GetInstance().LogError()
                << this->readableComponentId_
                << " Serialized client data doesn't fit into allocated slots: " << sampleSize << " vs. "
                << (maxRequestSize_ - binding::SerializedSample::GetHeaderSize())
                << "Consider changing the size configuration for this method.";
            return;
        }

        auto samplePtr = methodClientImpl_.allocate();
        if (!samplePtr)
        {
            Logger::GetInstance().LogError()
                << this->readableComponentId_
                << " Could not allocate space for method call. Configured maximum parallel messages are: "
                << methodClientImpl_.MaxSamples();
            return;
        }

        // The full packet will look like this (each part multiple bytes):
        // ARA :                [ E2E HEADER | SERIALIZED_PAYLOAD ]
        // PIPC: [ SAMPLE_SIZE  |         SAMPLE                  ]
        auto& sample = *reinterpret_cast<binding::SerializedSample*>(samplePtr.get());
        // HINT: Size was already checked before
        static_cast<void>(sample.resize(sampleSize));
        bool serializationOk = SerializationHelper::serializeArguments(sample.data() + e2eHeaderLength,
                                                                       0U,
                                                                       argumentSizes,
                                                                       serializerCarrier_.get(),
                                                                       args...);

        if (!serializationOk)
        {
            Logger::GetInstance().LogError()
                << this->readableComponentId_ << " Serialization of call arguments failed.";
            return;
        }

        // Apply end-to-end protection if required.
        uint32_t e2eCounter{0U};
        e2e::ProtectStatus protectStatus = protector_->protect(e2e::MessageType::kRequest,
                                                               e2e::MessageResult::kOk,
                                                               e2eCounter,
                                                               sample.data(),
                                                               sample.size());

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
            pipc::ReturnCode result = methodClientImpl_.sendRequest(std::move(samplePtr), pipc::utils::NoLock{});

            if (result != pipc::ReturnCode::kOk)
            {
                Logger::GetInstance().LogError()
                    << this->readableComponentId_
                    << " Sending message failed with pipc error code: " << pipc::ToString(result);
            }
        }
        else
        {
            if (bufferedSamplePtr_)
            {
                Logger::GetInstance().LogWarn()
                    << this->readableComponentId_ << " Buffered request found, it will be overridden!";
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
            pipc::ReturnCode result = methodClientImpl_.sendRequest(std::move(bufferedSamplePtr_),
                                                                    pipc::utils::NoLock{});

            if (result != pipc::ReturnCode::kOk)
            {
                Logger::GetInstance().LogError()
                    << this->readableComponentId_
                    << " Sending buffered message failed with pipc error code: " << pipc::ToString(result);
            }
        }
    }

protected:
    /** @brief Stored maximum size of the request. */
    size_t maxRequestSize_;
    /** @brief PIPC RPC client. */
    PipcClient methodClientImpl_;
    /** @brief Argument serializer pack. */
    UniquePtr<serializer::ArgumentSerializerCarrier<sizeof...(TArgs), TArgs...>> serializerCarrier_;
    /** @brief Argument E2E protector. */
    UniquePtr<IE2EProtector> protector_;
    /** @brief Identifier for human-readable printouts. */
    binding::ReadableComponentIdentifier readableComponentId_;
    /** @brief The buffered samplePtr */
    pipc::loan::SamplePtr<pipc::utils::Placeholder> bufferedSamplePtr_;
};
} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_METHODCLIENTFIREFORGETSERIALIZED_HPP
