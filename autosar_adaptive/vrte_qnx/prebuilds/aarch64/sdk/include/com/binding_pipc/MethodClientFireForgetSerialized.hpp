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

#ifndef COM_BINDING_PIPC_METHODCLIENTFIREFORGETSERIALIZED_HPP
#define COM_BINDING_PIPC_METHODCLIENTFIREFORGETSERIALIZED_HPP

#include "MethodArgumentSerializationHelper.hpp"
#include "ProviderIdGenerator.hpp"
#include "ara/com/IProxyMethodFireForget.hpp"
#include "binding/ReadableComponentIdentifier.hpp"
#include "binding/SerializedSample.hpp"
#include "e2e/IE2EProtector.hpp"
#include "pipc/loan/ClientConfiguration.hpp"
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
 * @tparam supportsTlv TLV enable check
 * @tparam TArgs Variadic template argument for the input args.
 *
 * @todo
 * Pending requests need to be handled internally when the server goes offline,
 * in case of loan-based RPC also for F&F!
 */
template<bool supportsTlv, typename... TArgs>
class MethodClientFireForgetSerialized : public ara::com::IProxyMethodFireForget<TArgs...>
{
    static_assert(sizeof...(TArgs) > 0UL, "FF Method with no input arguments cannot be a serialized FF Method.");
    using PipcClient       = pipc::rpc::LoanClientFireAndForgetUntyped<>;
    using PipcClientConfig = pipc::loan::ClientConfiguration;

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
    // Rationale for RULECHECKER_comment check_max_parameters below:
    // - Parameters are unrelated, so one cannot use a meaningful parameter-object.
    // - Parameters 'context' and 'methodConfig' are needed by constructor of impl-class.
    // - Parameters 'asc' and 'f_protector' are not meant to be changed, so removing from constructor parameter list
    //   and adding a setter is not a viable option.
    template<typename TContext, typename TMethodCfg>
    // RULECHECKER_comment(2, 4, check_max_parameters, "Parameters needed at instantiation time. See rationale.", true)
    // RULECHECKER_comment(1, 4, check_incomplete_data_member_construction, "wi 57333 - All data member are initialized in the initializer list.", false);
    MethodClientFireForgetSerialized(const TContext& context,
                                     const TMethodCfg& methodConfig,
                                     UniquePtr<serializer::ArgumentSerializerCarrier<sizeof...(TArgs), TArgs...>>&& asc,
                                     UniquePtr<IE2EProtector>&& f_protector)
        : ara::com::IProxyMethodFireForget<TArgs...>(),
          maxRequestSize_(methodConfig.requestMaxSerializationSize() + binding::SerializedSample::GetTotalReserved()),
          methodClientImpl_(ProviderIdGenerator::Generate(context, methodConfig),
                            pipc::sd::Runtime::GetInstance(),
                            PipcClientConfig{maxRequestSize_, methodConfig.maxSlots()}),
          serializerCarrier_(std::move(asc)),
          protector_(std::move(f_protector)),
          // coverity[cert_exp34_c_violation] The Adaptive Studio will check for valid configuration so conversion of methodConfig.name() to c_str cannot be nullptr in the code.
          // coverity[NULL_RETURNS] The Adaptive Studio will check for valid configuration so conversion of methodConfig.name() to c_str cannot be nullptr in the code.
          readableComponentId_{context, methodConfig.name()->c_str()},
          bufferedSamplePtr_{},
          atLeastOnceConnected_{false}
    {
        methodClientImpl_.registerServerAvailabilityCbk(
            PipcClient::ServerAvailabilityCmd::create<
                decltype(&MethodClientFireForgetSerialized::onServerAvailabilityChange),
                &MethodClientFireForgetSerialized::onServerAvailabilityChange>(*this));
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
        if (methodClientImpl_.isGrantDenied())
        {
            Logger::GetInstance().LogError() << readableComponentId_ << " Iam grant denied for this method.";
            return;
        }

        using SerializationHelper
            = MethodArgumentSerializationHelper<supportsTlv, sizeof...(TArgs), sizeof...(TArgs), TArgs...>;
        // calculate the serialized size of the arguments:
        uint32_t argumentSizes[sizeof...(TArgs)];

        size_t e2eHeaderLength{protector_->getE2EHeaderLength()};
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the result is over the max of size_t.
        size_t sampleSize = e2eHeaderLength + binding::SerializedSample::SOMEIP_HEADER_SIZE
                            + SerializationHelper::calculateSize(argumentSizes, *(serializerCarrier_.get()), args...);

        // rational for the rulechecker below: maxRequestSize_ expands to methodConfig.requestMaxSerializationSize() +
        // binding::SerializedSample::GetHeaderSize() thus the only remaining comparison to be done is if sampleSize >
        // methodConfig.requestMaxSerializationSize(). even if the lvalue is capped (not currently possible in a real
        // scenario due to the configuration), the comparison is not affected (it still stands true since it is greater)
        // than the rvalue member.

        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
        if (sampleSize > maxRequestSize_)
        {
            Logger::GetInstance().LogError()
                << this->readableComponentId_
                << " Serialized client data doesn't fit into allocated slots: " << sampleSize << " vs. "
                << (maxRequestSize_ - binding::SerializedSample::GetHeaderSize())
                << "Consider changing the size configuration for this method.";
            return;
        }

        auto samplePtr{methodClientImpl_.allocate()};
        if (!samplePtr)
        {
            Logger::GetInstance().LogError()
                << this->readableComponentId_
                << " Could not allocate space for method call. Configured maximum parallel messages are: "
                << methodClientImpl_.MaxSamples();
            return;
        }

        // The full packet will look like this (each part multiple bytes):
        // ARA : [ SOME/IP Msg Header Part 2 | E2E HEADER | SERIALIZED_PAYLOAD ]
        // PIPC: [ SAMPLE_SIZE  |                  SAMPLE                      ]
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
            return;
        }

        // Apply end-to-end protection if required.
        uint32_t e2eCounter{0U};
        e2e::ProtectStatus protectStatus = protector_->protect(e2e::MessageType::kRequest,
                                                               e2e::MessageResult::kOk,
                                                               e2eCounter,
                                                               sample.payload(),
                                                               sample.payloadSize());

        // The method will be sent only if protect function worked ok or if there is no profile configuration
        if ((protectStatus != e2e::ProtectStatus::kOk) && (protectStatus != e2e::ProtectStatus::kProtectDisabled))
        {
            Logger::GetInstance().LogError()
                << this->readableComponentId_
                << " Protect function failed (protectStatus :" << static_cast<uint32_t>(protectStatus) << ")";
            return;
        }

        {
            // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
            std::lock_guard<typename PipcClient::Mutex> lock{this->methodClientImpl_.getMutex()};
            if (methodClientImpl_.isConnected())
            {
                pipc::ReturnCode result{methodClientImpl_.sendRequest(std::move(samplePtr), pipc::utils::NoLock{})};

                if (result != pipc::ReturnCode::kOk)
                {
                    Logger::GetInstance().LogError()
                        << this->readableComponentId_
                        << " Sending message failed with pipc error code: " << pipc::ToString(result);
                }
            }
            else if (atLeastOnceConnected_)
            {
                // Discard sample if connection was lost
                Logger::GetInstance().LogWarn()
                    << this->readableComponentId_ << " Sending message failed because server is not available";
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
                pipc::ReturnCode result = methodClientImpl_.sendRequest(std::move(bufferedSamplePtr_),
                                                                        pipc::utils::NoLock{});

                if (result != pipc::ReturnCode::kOk)
                {
                    Logger::GetInstance().LogError()
                        << this->readableComponentId_
                        << " Sending buffered message failed with pipc error code: " << pipc::ToString(result);
                }
            }

            atLeastOnceConnected_ = true;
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
    /** @brief true if the server was at least once connected. */
    bool atLeastOnceConnected_;
};
} // namespace binding_pipc
} // namespace com

#endif // COM_BINDING_PIPC_METHODCLIENTFIREFORGETSERIALIZED_HPP
