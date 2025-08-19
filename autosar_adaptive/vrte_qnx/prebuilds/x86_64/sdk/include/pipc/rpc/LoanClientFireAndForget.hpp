//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2022-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_RPC_LOAN_CLIENTFIREANDFORGET_HPP
#define PIPC_RPC_LOAN_CLIENTFIREANDFORGET_HPP

#include "LoanClientFireAndForgetUntyped.hpp"

namespace pipc
{
namespace rpc
{
/**
 * @brief Implementation for SHM RPC Fire And Forget clients.
 *
 * This class provides end-user functionality for all SHM RPC F&F clients.
 * The API is typed for request types similar to the self-contained RPC Client.
 *
 * @tparam TRequest The data type of the request.
 * @tparam MaxLoans Corresponds to the maximum no. of concurrent pending requests.
 */
template<typename TRequest, size_t MaxLoans = PIPC_MAX_CONCURRENT_CLIENT_REQUESTS>
class LoanClientFireAndForget : public LoanClientFireAndForgetUntyped<MaxLoans>
{
    static_assert(!std::is_void<TRequest>::value, "A Loan F&F Client cannot have a void request.");

private:
    using BaseClass        = LoanClientFireAndForgetUntyped<MaxLoans>;
    using SamplePtrRequest = loan::SamplePtr<TRequest>;

public:
    using Mutex = typename BaseClass::Mutex;

    /**
     * @brief Construct the LoanClientFireAndForget and register it at the runtime.
     *
     * @param providerId The ProviderId of the server.
     * @param runtime The runtime to be used.
     */
    LoanClientFireAndForget(const session::ProviderId& providerId,
                            rte::IRuntime& runtime = rte::StandaloneRuntime::GetInstance())
        : BaseClass(providerId, runtime, sizeof(TRequest))
    {
    }

    /**
     * @brief Construct the LoanClientFireAndForget with a custom sample configuration and register it at the runtime.
     *
     * @param providerId The ProviderId of the server.
     * @param clientConfiguration Struct containing the size of one RPC sample (only the request) and the number of
     * sample slots.
     * @param runtime The runtime to be used.
     */
    LoanClientFireAndForget(const session::ProviderId& providerId,
                            loan::ClientConfiguration clientConfiguration,
                            rte::IRuntime& runtime = rte::StandaloneRuntime::GetInstance())
        : BaseClass(providerId, runtime, clientConfiguration)
    {
    }

    /** @brief Allocate a RPC request sample. */
    constexpr SamplePtrRequest allocate()
    {
        return BaseClass::template allocate<TRequest>();
    }

    /**
     * @brief Send a request to be processed by the server.
     *
     * @param request The data of the request.
     * @return
     *  - kOk : Sending was successful
     *  - kNetworkError : There was an error sending to the socket
     *  - kNotConnected : Connection to the server is not established
     */
    ReturnCode sendRequest(const TRequest& request)
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<Mutex> lock{this->mutex_};
        // clang-format on
        return sendRequest(request, utils::NoLock{});
    }

    /**
     * @brief Send a request to be processed by the server.
     *
     * Variant without locking the mutex.
     *
     * @param request The data of the request.
     * @return
     *  - kOk : Sending was successful
     *  - kNetworkError : There was an error sending to the socket
     *  - kNotConnected : Connection to the server is not established
     */
    ReturnCode sendRequest(const TRequest& request, utils::NoLock)
    {
        auto samplePtr = allocate();
        if (EXPECT_UNLIKELY(!samplePtr))
        {
            return ReturnCode::kMaxSamplesReached;
        }
        *samplePtr = request;
        return BaseClass::sendRequest(static_cast<loan::SamplePtr<utils::Placeholder>&>(samplePtr), utils::NoLock{});
    }

    /**
     * @brief Send a request to be processed by the server.
     *
     * Variant for sending a pre-allocated sample.
     *
     * @param request The data of the request.
     * @return
     *  - kOk : Sending was successful
     *  - kNetworkError : There was an error sending to the socket
     *  - kNotConnected : Connection to the server is not established
     */
    ReturnCode sendRequest(SamplePtrRequest&& request)
    {
        // clang-format off
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] Do not need to use the variables defined by lock_guard.
        std::lock_guard<Mutex> lock{this->mutex_};
        // clang-format on
        return sendRequest(std::move(request), utils::NoLock{});
    }

    /**
     * @brief Send a request to be processed by the server.
     *
     * Variant for sending a pre-allocated sample without locking the mutex.
     *
     * @param request The data of the request.
     * @return
     *  - kOk : Sending was successful
     *  - kNetworkError : There was an error sending to the socket
     *  - kNotConnected : Connection to the server is not established
     */
    ReturnCode sendRequest(SamplePtrRequest&& request, utils::NoLock)
    {
        auto& samplePtr = static_cast<typename BaseClass::SamplePtr&>(request);
        return BaseClass::sendRequest(samplePtr, utils::NoLock{});
    }
};

} // namespace rpc
} // namespace pipc

#endif // PIPC_RPC_LOAN_CLIENTFIREANDFORGET_HPP
