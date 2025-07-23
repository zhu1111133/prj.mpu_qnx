//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// Copyright © 2022-2024, Robert Bosch GmbH and ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_BINDING_PIPC_METHODCLIENTSERIALIZED_HPP
#define COM_BINDING_PIPC_METHODCLIENTSERIALIZED_HPP

#include "binding_pipc/MethodArgumentSerializationHelper.hpp"
#include "binding_pipc/MethodClientSerializedBase.hpp"

#include <limits>

namespace com
{
namespace binding_pipc
{
/**
 * @brief Serialized method client implementation with non-void inputs.
 *
 * @tparam supportsTlv TLV enable check
 * @tparam TOutput Output arg type
 * @tparam TArgs Input arg types
 */
template<bool supportsTlv, typename TOutput, typename... TArgs>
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
     * @param asc           Serializer pack used for sending
     * @param protector     protector for E2E protection.
     * @param deserializer  The deserializer for output deserialization. Can be left out for void outputs.
     * @param checker     The checker to check the arriving content. Checker with profile disabled can be used for
     * void outputs.
     */
    // Rationale for RULECHECKER_comment check_max_parameters below:
    // - Parameters are unrelated, so one cannot use a meaningful parameter-object.
    // - Parameters 'context', 'methodConfig', 'deserializer', 'protector' and 'checker' are needed by constructor of
    //   base class.
    // - Parameter 'asc' is not meant to be changed, so removing from constructor parameter list and adding a setter is
    //   not a viable option.
    // RULECHECKER_comment(2, 1, check_max_parameters, "Parameters needed at instantiation time. See rationale.", true)
    template<typename TContext, typename TMethodCfg>
    MethodClientSerialized(const TContext& context,
                           const TMethodCfg& methodConfig,
                           UniquePtr<serializer::ArgumentSerializerCarrier<sizeof...(TArgs), TArgs...>>&& asc,
                           UniquePtr<e2e::IE2EProtector>&& protector,
                           UniquePtr<serializer::IDeserializer<TOutput>>&& deserializer                = nullptr,
                           UniquePtr<e2e::IE2EChecker>&& checker                                       = nullptr,
                           std::function<ara::core::ErrorCode(uint64_t, uint32_t)> resolveAppErrorCode = nullptr)
        : BaseClass(context,
                    methodConfig,
                    std::move(deserializer),
                    std::move(protector),
                    std::move(checker),
                    resolveAppErrorCode),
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
        auto promiseRes = this->createPromise();
        if (!promiseRes.HasValue())
        {
            Logger::GetInstance().LogError() << this->readableComponentId_ << "No more space to create a promise!";
            return ara::core::Future<TOutput>();
        }
        ara::core::Promise<TOutput> promise = std::move(promiseRes).Value();

        if (this->methodClientImpl_.isGrantDenied())
        {
            Logger::GetInstance().LogError() << this->readableComponentId_ << " Iam grant denied for this method.";
            // @ID{[SWS_CM_EXT_90001]}
            promise.SetError(ara::com::ComErrc::kGrantEnforcementError);
            return promise.get_future();
        }

        using SerializationHelper
            = MethodArgumentSerializationHelper<supportsTlv, sizeof...(TArgs), sizeof...(TArgs), TArgs...>;
        // calculate the serialized size of the arguments:
        uint32_t argumentSizes[sizeof...(TArgs)];

        size_t e2eHeaderLength{this->protector_->getE2EHeaderLength()};
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the result is over the max of size_t.
        size_t sampleSize = e2eHeaderLength + binding::SerializedSample::SOMEIP_HEADER_SIZE
                            + SerializationHelper::calculateSize(argumentSizes, *(serializerCarrier_.get()), args...);

        if (EXPECT_UNLIKELY(
                (std::numeric_limits<std::size_t>::max() - sampleSize < binding::SerializedSample::GetHeaderSize())
                || (sampleSize + binding::SerializedSample::GetHeaderSize() > this->maxRequestSize_)))
        {
            Logger::GetInstance().LogError()
                << this->readableComponentId_
                << " Serialized client data doesn't fit into allocated slots: " << sampleSize << " vs. "
                << (this->maxRequestSize_ - binding::SerializedSample::GetHeaderSize())
                << " Consider changing the size configuration for this method.";
            // @ID{[SWS_CM_EXT_10440]}
            promise.SetError(ara::com::ComErrc::kNetworkBindingFailure);
            return promise.get_future();
        }

        auto samplePtr{this->methodClientImpl_.allocate()};
        if (EXPECT_UNLIKELY(!samplePtr))
        {
            Logger::GetInstance().LogError()
                << this->readableComponentId_
                << " Could not allocate slot for method call.  Configured maximum parallel messages are: "
                << this->methodClientImpl_.MaxSamples();
            // @ID{[SWS_CM_EXT_10440]}
            promise.SetError(ara::com::ComErrc::kNetworkBindingFailure);
            return promise.get_future();
        }
        /*
        Rationale for RULECHECKER_comment check_reinterpret_cast below:
        The call 'methodClientImpl_.allocate()' returns a 'loan::SamplePtr<Placeholder>' object, which is represented
        internally by a 'unique_ptr<Placeholder,...>'. In the 'allocate' method, a 'page-aligned' memory is created via
        a 'SamplePool' object and its member 'sampleStorage_' via an 'mmap'-call. The local 'samplePtr' variable holds,
        so to speak, a generic pointer to any sample type. For this reason, the following reinterpret-cast is well defined.
        */
        // RULECHECKER_comment(1, 1, check_reinterpret_cast, "A generic sample pointer is interpreted as a more specific SerializedSample pointer. See rationale.", true)
        auto& sample = *reinterpret_cast<binding::SerializedSample*>(samplePtr.get());
        // HINT: Size was already checked before
        static_cast<void>(sample.resize(sampleSize));
        bool serializationOk = SerializationHelper::serializeArguments(sample.payload(e2eHeaderLength),
                                                                       0U,
                                                                       argumentSizes,
                                                                       *(serializerCarrier_.get()),
                                                                       args...);
        if (!serializationOk)
        {
            Logger::GetInstance().LogError()
                << this->readableComponentId_ << " Serialization of call arguments failed.";
            // @ID{[SWS_CM_EXT_10440]}
            promise.SetError(ara::com::ComErrc::kNetworkBindingFailure);
            return promise.get_future();
        }

        // The full packet will look like this (each part multiple bytes):
        // ARA : [ SOME/IP Msg Header Part 2 | E2E HEADER | SERIALIZED_PAYLOAD ]
        // PIPC: [ SAMPLE_SIZE  |                    SAMPLE                    ]

        return this->sendRequest(sample, std::move(samplePtr), std::move(promise));
    }

protected:
    UniquePtr<serializer::ArgumentSerializerCarrier<sizeof...(TArgs), TArgs...>> serializerCarrier_;
};

/**
 * @brief Specialization of serialized method client implementation for void inputs.
 *
 * @tparam TOutput  output arg type
 */
template<bool supportsTlv, typename TOutput>
class MethodClientSerialized<supportsTlv, TOutput> : public MethodClientSerializedBase<TOutput>
{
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
    // Rationale for RULECHECKER_comment check_max_parameters below:
    // - Parameters are unrelated, so one cannot use a meaningful parameter-object.
    // - Parameters 'context', 'methodConfig', 'deserializer', 'protector' and 'checker' are needed by constructor of
    //   base class.
    // RULECHECKER_comment(2, 1, check_max_parameters, "Parameters needed at instantiation time. See rationale.", true)
    template<typename TContext, typename TMethodCfg>
    MethodClientSerialized(const TContext& context,
                           const TMethodCfg& methodConfig,
                           UniquePtr<e2e::IE2EProtector>&& protector                                   = nullptr,
                           UniquePtr<serializer::IDeserializer<TOutput>>&& deserializer                = nullptr,
                           UniquePtr<e2e::IE2EChecker>&& checker                                       = nullptr,
                           std::function<ara::core::ErrorCode(uint64_t, uint32_t)> resolveAppErrorCode = nullptr)
        : BaseClass(context,
                    methodConfig,
                    std::move(deserializer),
                    std::move(protector),
                    std::move(checker),
                    resolveAppErrorCode)
    {
    }

    /**
     * @brief Implementation of the actual method call with void input.
     *
     * @return ara::core::Future<TOutput> A future to handle incoming responses.
     */
    ara::core::Future<TOutput> operator()() override
    {
        auto promiseRes = this->createPromise();
        if (!promiseRes.HasValue())
        {
            Logger::GetInstance().LogError() << this->readableComponentId_ << "No more space to create a promise!";
            return ara::core::Future<TOutput>();
        }
        ara::core::Promise<TOutput> promise = std::move(promiseRes).Value();

        if (this->methodClientImpl_.isGrantDenied())
        {
            Logger::GetInstance().LogError() << this->readableComponentId_ << " Iam grant denied for this method.";
            // @ID{[SWS_CM_EXT_90001]}
            promise.SetError(ara::com::ComErrc::kGrantEnforcementError);
            return promise.get_future();
        }

        size_t e2eHeaderLength{this->protector_->getE2EHeaderLength()};
        const std::size_t sampleSize{e2eHeaderLength + binding::SerializedSample::SOMEIP_HEADER_SIZE};
        if (EXPECT_UNLIKELY(
                (std::numeric_limits<std::size_t>::max() - sampleSize < binding::SerializedSample::GetHeaderSize())
                || (sampleSize + binding::SerializedSample::GetHeaderSize() > this->maxRequestSize_)))
        {
            Logger::GetInstance().LogError()
                << this->readableComponentId_
                << " Serialized client data doesn't fit into allocated slots: " << sampleSize << " vs. "
                << (this->maxRequestSize_ - binding::SerializedSample::GetHeaderSize())
                << " Consider changing the size configuration for this method.";
            // @ID{[SWS_CM_EXT_10440]}
            promise.SetError(ara::com::ComErrc::kNetworkBindingFailure);
            return promise.get_future();
        }

        auto samplePtr{this->methodClientImpl_.allocate()};
        if (EXPECT_UNLIKELY(!samplePtr))
        {
            Logger::GetInstance().LogError()
                << this->readableComponentId_
                << " Could not allocate a slot for method call. Configured maximum parallel messages are: "
                << this->methodClientImpl_.MaxSamples();
            // @ID{[SWS_CM_EXT_10440]}
            promise.SetError(ara::com::ComErrc::kNetworkBindingFailure);
            return promise.get_future();
        }
        /*
        Rationale for RULECHECKER_comment check_reinterpret_cast below:
        The call 'methodClientImpl_.allocate()' returns a 'loan::SamplePtr<Placeholder>' object, which is represented
        internally by a 'unique_ptr<Placeholder,...>'. In the 'allocate' method, a 'page-aligned' memory is created via
        a 'SamplePool' object and its member 'sampleStorage_' via an 'mmap'-call. The local 'samplePtr' variable holds,
        so to speak, a generic pointer to any sample type. For this reason, the following reinterpret-cast is well defined.
        */
        // RULECHECKER_comment(1, 1, check_reinterpret_cast, "A generic sample pointer is interpreted as a more specific SerializedSample pointer. See rationale.", true)
        auto& sample = *reinterpret_cast<binding::SerializedSample*>(samplePtr.get());
        static_cast<void>(sample.resize(sampleSize));

        // The full packet will look like this (each part multiple bytes):
        // ARA : [ SOME/IP Msg Header Part 2 | E2E HEADER ]
        // PIPC: [ SAMPLE_SIZE  |         SAMPLE          ]

        return this->sendRequest(sample, std::move(samplePtr), std::move(promise));
    }
};

} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_METHODCLIENTSERIALIZED_HPP
