/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// PIPC mockins
#include "fakes/pipc/loan/SamplePtr.hpp"
//
#include "mockins/pipc/rpc/LoanServerBase.hpp"
#include "mockins/pipc/sd/Runtime.hpp"

// ara log mockins
#include "fakes/com/someip/logger/someip_log.hpp"
#include "stubs/ara/log/logger.h"

// COM mockins
#include "mockins/com/someip/Runtime.hpp"

// Unit Under Test
#define private public
#define protected public
#include "MethodServerDelegate.hpp"
#undef private
#undef protected

// Other includes
#include "mocks/ara/com/someip/Mock_message.hpp"
#include "pipc/utils/Optional.hpp"

#include "gtest/gtest.h"

namespace com
{
namespace someip
{
namespace testing
{
using namespace ara::com::someip;
using namespace com::someip;
using namespace ::testing;

class MethodServerDelegate_UT : public ::testing::Test
{
public:
    using RpcRequest  = pipc::rpc::RequestMsg<pipc::loan::LoanId>;
    using DataPtrs    = std::pair<binding::SerializedSample*, binding::SerializedSample*>;
    using Placeholder = pipc::utils::Placeholder;
    using Storage     = std::aligned_storage<64U>::type;

    MethodServerDelegate_UT()
    {
        EXPECT_CALL(someIpRuntime, registerMessageHandler);
        testDelegateOptional.emplace(baseProviderId, serializationSize, methodId, someIpRuntime);
    }

    ~MethodServerDelegate_UT()
    {
        EXPECT_CALL(someIpRuntime, unregisterMessageHandler);
        testDelegateOptional->deinit();
    }

    /** @brief Mocked(-in) some/ip runtime. */
    Mock_Runtime someIpRuntime;

    /** @brief Unit Under Test. */
    pipc::utils::Optional<MethodServerDelegate> testDelegateOptional;
    MethodServerDelegate& testDelegate = *testDelegateOptional;

    /** @brief Some storage for method args & output. */
    std::pair<Storage, Storage> data;
    /** @brief Some example configs. */
    ServiceId serviceId      = 1;
    InstanceId instanceId    = 2;
    MethodId methodId        = 3;
    MajorVersion majorVer    = 1;
    MinorVersion minorVer    = 0;
    size_t serializationSize = 128;
    RequestId requestId      = 123;
    binding_pipc::SomeIpProviderId baseProviderId{serviceId, instanceId, methodId, majorVer};
};

/** @test Test constructor. */
TEST_F(MethodServerDelegate_UT, Constructor)
{
    // Constructor is tested by Fixture setup.
}

/** @test Test start and stop rpc server. */
TEST_F(MethodServerDelegate_UT, StartStopOffer)
{
    EXPECT_CALL(testDelegate.pipcRpcServer_, startOffer);
    testDelegate.startOffer();

    EXPECT_CALL(testDelegate.pipcRpcServer_, stopOffer);
    testDelegate.stopOffer();
}

/** @test Call to onPipcRequest, getNextPendindRequest returns error  */
TEST_F(MethodServerDelegate_UT, onPipcRequest_getNextPendindRequest_hasError)
{
    EXPECT_CALL(testDelegate.pipcRpcServer_, getNextPendingRequest(_, _, pipc::utils::NoLock{}))
        .WillOnce(Return(pipc::ReturnCode::kGeneralError));
    testDelegate.onPipcRequest();
    ASSERT_TRUE(testDelegate.requestIdMap_.empty());
}

/** @test Call to onPipcRequest, sendMethodRequest returns error  */
TEST_F(MethodServerDelegate_UT, onPipcRequest_sendMethodRequest_error)
{
    EXPECT_CALL(testDelegate.pipcRpcServer_, getNextPendingRequest(_, _, pipc::utils::NoLock{}))
        .WillOnce([this](const auto&, std::pair<Placeholder*, Placeholder*>& dataPtrs, auto) {
            dataPtrs.first  = reinterpret_cast<Placeholder*>(&data.first);
            dataPtrs.second = reinterpret_cast<Placeholder*>(&data.second);
            return pipc::ReturnCode::kOk;
        });
    EXPECT_CALL(someIpRuntime, sendMethodRequest(serviceId, majorVer, instanceId, methodId, false, _))
        .WillOnce(Return(ara::core::Result<RequestId>::FromError(ComErrc::kSampleAllocationFailure)));
    testDelegate.onPipcRequest();
    ASSERT_TRUE(testDelegate.requestIdMap_.empty());
}

/** @test Call to onPipcRequest, good case  */
TEST_F(MethodServerDelegate_UT, onPipcRequest_Ok)
{
    EXPECT_CALL(testDelegate.pipcRpcServer_, getNextPendingRequest(_, _, pipc::utils::NoLock{}))
        .WillOnce([this](const auto&, std::pair<Placeholder*, Placeholder*>& dataPtrs, auto) {
            dataPtrs.first  = reinterpret_cast<Placeholder*>(&data.first);
            dataPtrs.second = reinterpret_cast<Placeholder*>(&data.second);
            return pipc::ReturnCode::kOk;
        });
    EXPECT_CALL(someIpRuntime, sendMethodRequest(serviceId, majorVer, instanceId, methodId, false, _))
        .WillOnce(Return(ara::core::Result<RequestId>::FromValue(requestId)));
    testDelegate.onPipcRequest();
    ASSERT_FALSE(testDelegate.requestIdMap_.empty());
}

/** @test Call to onSomeipReply, rpc server is not started  */
TEST_F(MethodServerDelegate_UT, onSomeipReply_rpcServerOff)
{
    EXPECT_CALL(testDelegate.pipcRpcServer_, stopOffer);
    testDelegate.stopOffer();
    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;
    testDelegate.onSomeIpReply(std::shared_ptr<message>(msg));
}

/** @test Call to onSomeipReply, method response don't have an rpc request mapped  */
TEST_F(MethodServerDelegate_UT, onSomeipReply_noRpcRequestMapped)
{
    EXPECT_CALL(testDelegate.pipcRpcServer_, reply(_, true, pipc::utils::NoLock{})).Times(0);
    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;
    testDelegate.onSomeIpReply(std::shared_ptr<message>(msg));
}

/** @test Call to onSomeipReply, method reply with error  */
TEST_F(MethodServerDelegate_UT, onSomeipReply_replyWithError)
{
    // add an entry in the request map
    RpcRequest request{};
    DataPtrs dataPtrs;
    testDelegate.requestIdMap_.insert(std::make_pair(requestId, std::make_pair(request, std::move(dataPtrs))));
    EXPECT_CALL(testDelegate.pipcRpcServer_, reply(request, false, pipc::utils::NoLock{})).Times(1);

    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;
    EXPECT_CALL(*msg, get_request_id).WillOnce(Return(requestId));
    EXPECT_CALL(*msg, get_return_code).WillOnce(Return(ara::com::someip::e_return_code::E_NOT_OK));

    testDelegate.onSomeIpReply(std::shared_ptr<message>(msg));
    ASSERT_TRUE(testDelegate.requestIdMap_.empty());
}

/** @test Call to onSomeipReply, reply size bigger than allowed  */
TEST_F(MethodServerDelegate_UT, onSomeipReply_sizeBiggerThanExpected)
{
    // add an entry in the request map
    RpcRequest request{};
    DataPtrs dataPtrs;
    testDelegate.requestIdMap_.insert(std::make_pair(requestId, std::make_pair(request, std::move(dataPtrs))));
    EXPECT_CALL(testDelegate.pipcRpcServer_, reply(request, false, pipc::utils::NoLock{})).Times(1);

    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;
    EXPECT_CALL(*msg, get_payload).WillOnce(Return(ara::core::Vector<uint8_t>(512)));
    EXPECT_CALL(*msg, get_request_id).WillOnce(Return(requestId));

    testDelegate.onSomeIpReply(std::shared_ptr<message>(msg));
    ASSERT_TRUE(testDelegate.requestIdMap_.empty());
}

/** @test Call to onSomeipReply, good case. */
TEST_F(MethodServerDelegate_UT, onSomeipReply_Ok)
{
    // add an entry in the request map
    uint8_t allocateBuffer_[128];
    binding::SerializedSample* serializedSample_ = new (allocateBuffer_) binding::SerializedSample();
    DataPtrs dataPtrs{serializedSample_, serializedSample_};
    RpcRequest request{};
    testDelegate.requestIdMap_.insert(std::make_pair(requestId, std::make_pair(request, std::move(dataPtrs))));

    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;
    EXPECT_CALL(*msg, get_payload).WillOnce(Return(ara::core::Vector<uint8_t>(64)));
    EXPECT_CALL(*msg, get_request_id).WillOnce(Return(requestId));
    EXPECT_CALL(testDelegate.pipcRpcServer_, reply(request, true, pipc::utils::NoLock{})).Times(1);

    testDelegate.onSomeIpReply(std::shared_ptr<message>(msg));
    ASSERT_TRUE(testDelegate.requestIdMap_.empty());
}

} // namespace testing
} // namespace someip
} // namespace com
