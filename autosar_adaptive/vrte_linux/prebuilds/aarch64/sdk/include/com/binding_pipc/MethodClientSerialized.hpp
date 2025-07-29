/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_BINDING_PIPC_METHODCLIENTSERIALIZED_HPP
#define COM_BINDING_PIPC_METHODCLIENTSERIALIZED_HPP

#include "binding_pipc/MethodArgumentSerializationHelper.hpp"
#include "binding_pipc/MethodClientSerializedBase.hpp"

namespace com
{
namespace binding_pipc
{
/**
 * @brief Serialized method client implementation with non-void inputs.
 *
 * @tparam TOutput Output arg type
 * @tparam TArgs Input arg types
 */
template<typename TOutput, typename... TArgs>
class MethodClientSerialized : public MethodClientSerializedBase<TOutput, TArgs...>
{
public:
    using BaseClass = MethodClientSerializedBase<TOutput, TArgs...>;
    template<typename T>
    using UniquePtr   = ara::com::UniquePtr<T>;
    using Logger      = com::utils::Logger;
    using RequestInfo = typename BaseClass::RequestInfo;

    /**
     * @brief Constructor.
     *
     * @param context       Service information (Deployment Context).
     * @param methodConfig  Configuration parameter pack.
     * @param asc           Serialier pack used for sending
     * @param protector     protector for E2E protection.
     * @param deserializer  The deserializer for output deserialization. Can be left out for void outputs.
     * @param checker     The checker to check the arriving content. Checker with profile disabled can be used for
     * void outputs.
     */
    template<typename TContext, typename TMethodCfg>
    MethodClientSerialized(const TContext& context,
                           const TMethodCfg& methodConfig,
                           UniquePtr<serializer::ArgumentSerializerCarrier<sizeof...(TArgs), TArgs...>>&& asc,
                           UniquePtr<e2e::IE2EProtector>&& protector,
                           UniquePtr<serializer::IDeserializer<TOutput>>&& od = nullptr,
                           UniquePtr<e2e::IE2EChecker>&& checker              = nullptr)

        : BaseClass(context, methodConfig, std::move(od), std::move(protector), std::move(checker)),
          serializerCarrier_(std::move(asc))
    {
    }

    /**
     * @brief Implementation of the actual method call for serialized data.
     *
     * @param args The input arguments as specified by the user.
     * @return ara::core::Future<TOutput> A future to handle incoming responses.
     */
    ara::core::Future<TOutput> operator()(const TArgs... args) override
    {
        using SerializationHelper = MethodArgumentSerializationHelper<sizeof...(TArgs), sizeof...(TArgs), TArgs...>;
        // calculate the serialized size of the arguments:
        uint32_t argumentSizes[sizeof...(TArgs)];

        size_t e2eHeaderLength = this->protector_->getE2EHeaderLength();
        size_t sampleSize      = e2eHeaderLength
                            + SerializationHelper::calculateSize(argumentSizes, serializerCarrier_.get(), args...);

        if (EXPECT_UNLIKELY(sampleSize + binding::SerializedSample::GetHeaderSize() > this->maxRequestSize_))
        {
            Logger::GetInstance().LogError()
                << this->readableComponentId_
                << " Serialized client data doesn't fit into allocated slots: " << sampleSize << " vs. "
                << (this->maxRequestSize_ - binding::SerializedSample::GetHeaderSize())
                << " Consider changing the size configuration for this method.";
            ara::core::Promise<TOutput> promise;
            // @ID{[SWS_CM_10440]}
            promise.SetError(ara::com::ComErrc::kNetworkBindingFailure);
            return promise.get_future();
        }

        auto samplePtr = this->methodClientImpl_.allocate();
        if (EXPECT_UNLIKELY(!samplePtr))
        {
            Logger::GetInstance().LogError()
                << this->readableComponentId_
                << " Could not allocate slot for method call.  Configured maximum parallel messages are: "
                << this->methodClientImpl_.MaxSamples();
            ara::core::Promise<TOutput> promise;
            // @ID{[SWS_CM_10440]}
            promise.SetError(ara::com::ComErrc::kNetworkBindingFailure);
            return promise.get_future();
        }

        auto& sample = *reinterpret_cast<binding::SerializedSample*>(samplePtr.get());
        // HINT: Size was already checked before
        static_cast<void>(sample.resize(sampleSize));
        bool serializationOk = SerializationHelper::serializeArguments(sample.data() + e2eHeaderLength,
                                                                       0,
                                                                       argumentSizes,
                                                                       serializerCarrier_.get(),
                                                                       args...);
        if (!serializationOk)
        {
            Logger::GetInstance().LogError()
                << this->readableComponentId_ << " Serialization of call arguments failed.";
            ara::core::Promise<TOutput> promise;
            // @ID{[SWS_CM_10440]}
            promise.SetError(ara::com::ComErrc::kNetworkBindingFailure);
            return promise.get_future();
        }

        // The full packet will look like this (each part multiple bytes):
        // ARA :                [ E2E HEADER | SERIALIZED_PAYLOAD ]
        // PIPC: [ SAMPLE_SIZE  |         SAMPLE                  ]

        return this->sendRequest(sample, std::move(samplePtr));
    }

protected:
    UniquePtr<serializer::ArgumentSerializerCarrier<sizeof...(TArgs), TArgs...>> serializerCarrier_;
};

/**
 * @brief Specialization of serialized method client implementation for void inputs.
 *
 * @tparam TOutput  output arg type
 */
template<typename TOutput>
class MethodClientSerialized<TOutput> : public MethodClientSerializedBase<TOutput>
{
    static_assert(!std::is_void<TOutput>::value,
                  "Serialized Methods with void in and void out is not allowed. Please use methodClient instead.");

public:
    using BaseClass = MethodClientSerializedBase<TOutput>;
    template<typename T>
    using UniquePtr   = ara::com::UniquePtr<T>;
    using Logger      = com::utils::Logger;
    using RequestInfo = typename BaseClass::RequestInfo;

    /**
     * @brief Constructor.
     *
     * @param context       Service information (Deployment Context).
     * @param methodConfig  Configuration parameter pack.
     * @param deserializer  The deserializer for output deserialization. Can be left out for void outputs.
     * @param checker     The checker to check the arriving content. Checker with profile disabled can be used for
     * void outputs.
     */
    template<typename TContext, typename TMethodCfg>
    MethodClientSerialized(const TContext& context,
                           const TMethodCfg& methodConfig,
                           UniquePtr<e2e::IE2EProtector>&& protector          = nullptr,
                           UniquePtr<serializer::IDeserializer<TOutput>>&& od = nullptr,
                           UniquePtr<e2e::IE2EChecker>&& checker              = nullptr)
        : BaseClass(context, methodConfig, std::move(od), std::move(protector), std::move(checker))
    {
    }

    /**
     * @brief Implementation of the actual method call with void input.
     *
     * @return ara::core::Future<TOutput> A future to handle incoming responses.
     */
    ara::core::Future<TOutput> operator()() override
    {
        const std::size_t sampleSize = this->protector_->getE2EHeaderLength();
        if (EXPECT_UNLIKELY(sampleSize + binding::SerializedSample::GetHeaderSize() > this->maxRequestSize_))
        {
            Logger::GetInstance().LogError()
                << this->readableComponentId_
                << " Serialized client data doesn't fit into allocated slots: " << sampleSize << " vs. "
                << (this->maxRequestSize_ - binding::SerializedSample::GetHeaderSize())
                << " Consider changing the size configuration for this method.";
            ara::core::Promise<TOutput> promise;
            // @ID{[SWS_CM_10440]}
            promise.SetError(ara::com::ComErrc::kNetworkBindingFailure);
            return promise.get_future();
        }

        auto samplePtr = this->methodClientImpl_.allocate();
        if (EXPECT_UNLIKELY(!samplePtr))
        {
            Logger::GetInstance().LogError()
                << this->readableComponentId_
                << " Could not allocate a slot for method call. Configured maximum parallel messages are: "
                << this->methodClientImpl_.MaxSamples();
            ara::core::Promise<TOutput> promise;
            // @ID{[SWS_CM_10440]}
            promise.SetError(ara::com::ComErrc::kNetworkBindingFailure);
            return promise.get_future();
        }

        auto& sample = *reinterpret_cast<binding::SerializedSample*>(samplePtr.get());
        static_cast<void>(sample.resize(sampleSize));

        // The full packet will look like this (each part multiple bytes):
        // ARA :                [ E2E HEADER ]
        // PIPC: [ SAMPLE_SIZE  |   SAMPLE   ]

        return this->sendRequest(sample, std::move(samplePtr));
    }
};

} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_METHODCLIENTSERIALIZED_HPP
