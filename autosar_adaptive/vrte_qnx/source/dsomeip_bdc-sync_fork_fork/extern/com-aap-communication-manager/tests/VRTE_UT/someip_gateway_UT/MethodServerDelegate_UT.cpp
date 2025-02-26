//========================================================================================================
// C O P Y R I G H T
//--------------------------------------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// This file is property of Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//========================================================================================================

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

/// @defgroup MethodServerDelegate_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: MethodServerDelegate_UT
///     :id: TS_UT_MethodServerDelegate
///     :status: accepted
///     :tests: SWS_CM_EXT_10430, SC_COM_SIPGW_GATEWAY
///     :tags: test_req_based, test_interface
///
///     **Test Scope**
///
///         Testing of MethodServerDelegate.
///
///     **Test Design**
///
///         Construct a new MethodServerDelegate instance and call the various member functions.
///
///     .. doxygengroup:: MethodServerDelegate_UT_Test_Cases
///         :project: VRTE
///
/// @endverbatim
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
        testDelegateOptional.emplace(baseProviderId, respSerSize, respSerSize, maxSlots, methodId, someIpRuntime);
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
    ServiceId serviceId   = 1;
    InstanceId instanceId = 2;
    MethodId methodId     = 3;
    MajorVersion majorVer = 1;
    MinorVersion minorVer = 0;
    size_t reqSerSize     = 128;
    size_t respSerSize    = 128;
    size_t maxSlots       = 20;
    RequestId requestId   = 123;
    binding_pipc::SomeIpProviderId baseProviderId{serviceId, instanceId, methodId, majorVer};
};

/// @addtogroup MethodServerDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call onSomeIpReply through lambda using registerMessageHandler in the init function.**
///
/// **Test Steps**
///  1. Prepare to call the handler(onSomeIpReply) in mock registerMessageHandler
///  2. Call init and call registerMessageHandler from within init.
///
/// **Expected Result**
///  1. Expect registerMessageHandler to be called and the handler(onSomeIpReply) to be executed.
///
/// @endverbatim
TEST_F(MethodServerDelegate_UT, init)
{
    EXPECT_CALL(someIpRuntime, registerMessageHandler)
        .WillOnce([](ServiceId, MajorVersion, InstanceId, MethodId, auto messagehandler) -> void {
            NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;
            RequestId requestId         = 123;
            EXPECT_CALL(*msg, get_request_id).WillOnce(Return(requestId));
            messagehandler(std::shared_ptr<message>(msg));
        });
    testDelegate.init();
}

/// @addtogroup MethodServerDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test start and stop rpc server.**
///
/// **Test Steps**
///  1. Start offering(error)
///  2. Start offering
///  3. Stop offering
///
/// **Expected Result**
///  1. Step 1: expect ``pipcRpcServer_.startOffer`` to be called
///  2. Step 2: expect ``pipcRpcServer_.startOffer`` to be called
///  3. Step 3: expect ``pipcRpcServer_.stopOffer`` to be called
///
/// @endverbatim
TEST_F(MethodServerDelegate_UT, StartStopOffer)
{
    EXPECT_CALL(testDelegate.pipcRpcServer_, startOffer).WillOnce(Return(pipc::ReturnCode::kAppError));
    testDelegate.startOffer();

    EXPECT_CALL(testDelegate.pipcRpcServer_, startOffer);
    testDelegate.startOffer();

    EXPECT_CALL(testDelegate.pipcRpcServer_, stopOffer);
    testDelegate.stopOffer();
}

/// @addtogroup MethodServerDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to onPipcRequest, getNextPendingRequest returns error.**
///
/// **Test Steps**
///  1. Mock ``pipcRpcServer_.getNextPendingRequest`` to return an error
///  2. Call onPipcRequest
///
/// **Expected Result**
///  1. Expect ``requestIdMap_`` to be empty
///
/// @endverbatim
TEST_F(MethodServerDelegate_UT, onPipcRequest_getNextPendindRequest_hasError)
{
    EXPECT_CALL(testDelegate.pipcRpcServer_, getNextPendingRequest(_, _, pipc::utils::NoLock{}))
        .WillOnce(Return(pipc::ReturnCode::kGeneralError));
    testDelegate.onPipcRequest();
    ASSERT_TRUE(testDelegate.requestIdMap_.empty());
}

/// @addtogroup MethodServerDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to onPipcRequest, sendMethodRequest returns error.**
///
/// **Test Steps**
///  1. Mock ``pipcRpcServer_.getNextPendingRequest`` to return Ok
///  2. Mock runtime sendMethodRequest to return an error (kSampleAllocationFailure)
///  3. Call onPipcRequest
///
/// **Expected Result**
///  1. Expect ``requestIdMap_`` to be empty
///
/// @endverbatim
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

/// @addtogroup MethodServerDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to onPipcRequest, good case.**
///
/// **Test Steps**
///  1. Mock ``pipcRpcServer_.getNextPendingRequest`` to return Ok
///  2. Mock runtime sendMethodRequest to succeed
///  3. Call onPipcRequest
///
/// **Expected Result**
///  1. Expect that ``requestIdMap_`` is not empty
///
/// @endverbatim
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

/// @addtogroup MethodServerDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to onPipcRequest, request id already exists.**
///
/// **Test Steps**
///  1. Mock ``pipcRpcServer_.getNextPendingRequest`` to return Ok
///  2. Mock runtime sendMethodRequest to succeed twice with the same requestId
///  3. Call onPipcRequest
///  4. Call onPipcRequest a second time
///
/// **Expected Result**
///  1. Step 3: expect ``requestIdMap_`` to contain 1 element
///  2. Step 4: expect ``requestIdMap_`` to contain 1 element (i.e. no new element added)
///
/// @endverbatim
TEST_F(MethodServerDelegate_UT, onPipcRequest_requestIdAlreadyExists)
{
    EXPECT_CALL(testDelegate.pipcRpcServer_, getNextPendingRequest(_, _, pipc::utils::NoLock{}))
        .Times(2)
        .WillRepeatedly([this](const auto&, std::pair<Placeholder*, Placeholder*>& dataPtrs, auto) {
            dataPtrs.first  = reinterpret_cast<Placeholder*>(&data.first);
            dataPtrs.second = reinterpret_cast<Placeholder*>(&data.second);
            return pipc::ReturnCode::kOk;
        });
    EXPECT_CALL(someIpRuntime, sendMethodRequest(serviceId, majorVer, instanceId, methodId, false, _))
        .Times(2)
        .WillRepeatedly(Return(ara::core::Result<RequestId>::FromValue(requestId)));

    // first call successful
    testDelegate.onPipcRequest();
    ASSERT_EQ(testDelegate.requestIdMap_.size(), 1);

    // second call fails: no new element inserted in requestIdMap_
    testDelegate.onPipcRequest();
    ASSERT_EQ(testDelegate.requestIdMap_.size(), 1);
}

/// @addtogroup MethodServerDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to onSomeipReply, method response don't have an rpc request mapped.**
///
/// **Test Steps**
///  1. Call onSomeIpReply
///
/// **Expected Result**
///  1. Expect ``pipcRpcServer_.reply`` is not called
///
/// @endverbatim
TEST_F(MethodServerDelegate_UT, onSomeipReply_noRpcRequestMapped)
{
    EXPECT_CALL(testDelegate.pipcRpcServer_, reply(_, true, false, pipc::utils::NoLock{})).Times(0);
    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;
    testDelegate.onSomeIpReply(std::shared_ptr<message>(msg));
}

/// @addtogroup MethodServerDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to onSomeipReply, method reply with error.**
///
/// **Test Steps**
///  1. Add an entry in the request map
///  2. Mock a new message with id requestId and return code E_NOT_OK
///  3. Call onSomeIpReply on the message
///
/// **Expected Result**
///  1. Expect ``pipcRpcServer_.reply`` to be called once with requestId and parameter valid being false
///  2. Expect ``requestIdMap_`` to be empty
///
/// @endverbatim
TEST_F(MethodServerDelegate_UT, onSomeipReply_replyWithError)
{
    // add an entry in the request map
    RpcRequest request{};
    DataPtrs dataPtrs;
    testDelegate.requestIdMap_.insert(std::make_pair(requestId, std::make_pair(request, std::move(dataPtrs))));
    EXPECT_CALL(testDelegate.pipcRpcServer_, reply(request, false, false, pipc::utils::NoLock{})).Times(1);

    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;
    EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>(16)));
    EXPECT_CALL(*msg, get_request_id).WillOnce(Return(requestId));
    EXPECT_CALL(*msg, get_return_code).WillOnce(Return(ara::com::someip::e_return_code::E_NOT_OK));
    EXPECT_CALL(*msg, get_message_type).WillOnce(Return(ara::com::someip::e_message_type::RESPONSE));

    testDelegate.onSomeIpReply(std::shared_ptr<message>(msg));
    ASSERT_TRUE(testDelegate.requestIdMap_.empty());
}

/// @addtogroup MethodServerDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to onSomeipReply, reply size bigger than allowed.**
///
/// **Test Steps**
///  1. Add an entry in the request map
///  2. Mock a new message with id requestId and payload size 512
///  3. Call onSomeIpReply on the message
///
/// **Expected Result**
///  1. Expect ``pipcRpcServer_.reply`` to be called once with requestId and parameter valid being false
///  2. Expect ``requestIdMap_`` to be empty
///
/// @endverbatim
TEST_F(MethodServerDelegate_UT, onSomeipReply_sizeBiggerThanExpected)
{
    // add an entry in the request map
    RpcRequest request{};
    DataPtrs dataPtrs;
    testDelegate.requestIdMap_.insert(std::make_pair(requestId, std::make_pair(request, std::move(dataPtrs))));
    EXPECT_CALL(testDelegate.pipcRpcServer_, reply(request, false, false, pipc::utils::NoLock{})).Times(1);

    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;
    EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>(16 + 512)));
    EXPECT_CALL(*msg, get_request_id).WillOnce(Return(requestId));

    testDelegate.onSomeIpReply(std::shared_ptr<message>(msg));
    ASSERT_TRUE(testDelegate.requestIdMap_.empty());
}

/// @addtogroup MethodServerDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to onSomeipReply, reply size 0.**
///
/// **Test Steps**
///  1. Add an entry in the request map
///  2. Mock a new message 0 size
///  3. Call onSomeIpReply on the message
///
/// **Expected Result**
///  1. Expect ``pipcRpcServer_.reply`` to be called once with requestId and parameter valid being false
///  2. Expect ``requestIdMap_`` to be empty
///
/// @endverbatim
TEST_F(MethodServerDelegate_UT, onSomeipReply_0_size)
{
    // add an entry in the request map
    RpcRequest request{};
    DataPtrs dataPtrs;
    testDelegate.requestIdMap_.insert(std::make_pair(requestId, std::make_pair(request, std::move(dataPtrs))));
    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;
    EXPECT_CALL(*msg, get_request_id).WillOnce(Return(requestId));
    EXPECT_CALL(testDelegate.pipcRpcServer_, reply(_, true, false, pipc::utils::NoLock{})).Times(0);

    testDelegate.onSomeIpReply(std::shared_ptr<message>(msg));
}

/// @addtogroup MethodServerDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to onSomeipReply, good case.**
///
/// **Test Steps**
///  1. Add an entry in the request map
///  2. Mock a valid new message with id requestId
///  3. Call onSomeIpReply on the message
///
/// **Expected Result**
///  1. Expect ``pipcRpcServer_.reply`` to be called once with requestId and parameter valid being true
///  2. Expect ``requestIdMap_`` to be empty
///
/// @endverbatim
TEST_F(MethodServerDelegate_UT, onSomeipReply_Ok)
{
    // add an entry in the request map
    uint8_t allocateBuffer_[128];
    binding::SerializedSample* serializedSample_ = new (allocateBuffer_) binding::SerializedSample();
    DataPtrs dataPtrs{serializedSample_, serializedSample_};
    RpcRequest request{};
    testDelegate.requestIdMap_.insert(std::make_pair(requestId, std::make_pair(request, std::move(dataPtrs))));

    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;
    EXPECT_CALL(*msg, get_message_type).WillOnce(Return(MessageType::RESPONSE));
    EXPECT_CALL(*msg, get_return_code).WillOnce(Return(ReturnCode::E_OK));
    EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>(16 + 64)));
    EXPECT_CALL(*msg, get_request_id).WillOnce(Return(requestId));
    EXPECT_CALL(testDelegate.pipcRpcServer_, reply(request, true, false, pipc::utils::NoLock{})).Times(1);

    testDelegate.onSomeIpReply(std::shared_ptr<message>(msg));
    ASSERT_TRUE(testDelegate.requestIdMap_.empty());
}

/// @addtogroup MethodServerDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to onSomeipReply, app error case.**
///
/// **Test Steps**
///  1. Add an entry in the request map
///  2. Mock a valid new message with id requestId
///  3. Mock message will return MessageType::ERROR and ReturnCode::E_NOT_OK
///  4. Call onSomeIpReply on the message
///
/// **Expected Result**
///  1. Expect ``pipcRpcServer_.reply`` to be called once with requestId, parameter valid being true and app error true
///  2. Expect ``requestIdMap_`` to be empty
///
/// @endverbatim
TEST_F(MethodServerDelegate_UT, onSomeipReply_AppError)
{
    // add an entry in the request map
    uint8_t allocateBuffer_[128];
    binding::SerializedSample* serializedSample_ = new (allocateBuffer_) binding::SerializedSample();
    DataPtrs dataPtrs{serializedSample_, serializedSample_};
    RpcRequest request{};
    testDelegate.requestIdMap_.insert(std::make_pair(requestId, std::make_pair(request, std::move(dataPtrs))));

    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;
    EXPECT_CALL(*msg, get_message_type).WillOnce(Return(MessageType::ERROR));
    EXPECT_CALL(*msg, get_return_code).WillOnce(Return(ReturnCode::E_NOT_OK));
    EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>(16 + 64)));
    EXPECT_CALL(*msg, get_request_id).WillOnce(Return(requestId));
    EXPECT_CALL(testDelegate.pipcRpcServer_, reply(request, true, true, pipc::utils::NoLock{})).Times(1);

    testDelegate.onSomeIpReply(std::shared_ptr<message>(msg));
    ASSERT_TRUE(testDelegate.requestIdMap_.empty());
}

/// @addtogroup MethodServerDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to onSomeipReply, app error but with over payload size case.**
///
/// **Test Steps**
///  1. Add an entry in the request map
///  2. Mock a valid new message with id requestId
///  3. Mock message will return MessageType::RESPONSE and ReturnCode E_OK
///  4. Mock message will return an over payload size
///  5. Call onSomeIpReply on the message
///
/// **Expected Result**
///  1. Expect ``pipcRpcServer_.reply`` to be called once with requestId and parameter valid being false
///  2. Expect ``requestIdMap_`` to be empty
///
/// @endverbatim
TEST_F(MethodServerDelegate_UT, onSomeipReply_AppErrorWithOverPayloadSize)
{
    // add an entry in the request map
    uint8_t allocateBuffer_[136];
    binding::SerializedSample* serializedSample_ = new (allocateBuffer_) binding::SerializedSample();
    DataPtrs dataPtrs{serializedSample_, serializedSample_};
    RpcRequest request{};
    testDelegate.requestIdMap_.insert(std::make_pair(requestId, std::make_pair(request, std::move(dataPtrs))));

    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;
    EXPECT_CALL(*msg, get_message_type).WillOnce(Return(MessageType::RESPONSE));
    EXPECT_CALL(*msg, get_return_code).WillOnce(Return(ReturnCode::E_OK));
    EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>(16 + 129)));
    EXPECT_CALL(*msg, get_request_id).WillOnce(Return(requestId));
    EXPECT_CALL(testDelegate.pipcRpcServer_, reply(request, false, false, pipc::utils::NoLock{})).Times(1);

    testDelegate.onSomeIpReply(std::shared_ptr<message>(msg));
    ASSERT_TRUE(testDelegate.requestIdMap_.empty());
}

/// @addtogroup MethodServerDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to onSomeipReply, app error old style case.**
///
/// **Test Steps**
///  1. Add an entry in the request map
///  2. Mock a valid new message with id requestId
///  3. Mock message will return MessageType::RESPONSE and ReturnCode 0x21 (any number > 0x1F)
///  4. Call onSomeIpReply on the message
///
/// **Expected Result**
///  1. Expect ``pipcRpcServer_.reply`` to be called once with requestId, parameter valid being true and app error true
///  2. Expect ``requestIdMap_`` to be empty
///
/// @endverbatim
TEST_F(MethodServerDelegate_UT, onSomeipReply_AppErrorOldStyle)
{
    // add an entry in the request map
    uint8_t allocateBuffer_[128];
    binding::SerializedSample* serializedSample_ = new (allocateBuffer_) binding::SerializedSample();
    DataPtrs dataPtrs{serializedSample_, serializedSample_};
    RpcRequest request{};
    testDelegate.requestIdMap_.insert(std::make_pair(requestId, std::make_pair(request, std::move(dataPtrs))));

    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;
    EXPECT_CALL(*msg, get_message_type).WillOnce(Return(MessageType::RESPONSE));
    EXPECT_CALL(*msg, get_return_code).WillOnce(Return(static_cast<ReturnCode>(0x21)));
    EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>(16 + 64)));
    EXPECT_CALL(*msg, get_request_id).WillOnce(Return(requestId));
    EXPECT_CALL(testDelegate.pipcRpcServer_, reply(request, true, true, pipc::utils::NoLock{})).Times(1);

    testDelegate.onSomeIpReply(std::shared_ptr<message>(msg));
    ASSERT_TRUE(testDelegate.requestIdMap_.empty());
}

/// @addtogroup MethodServerDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to onSomeipReply, app error but with no payload case.**
///
/// **Test Steps**
///  1. Add an entry in the request map
///  2. Mock a valid new message with id requestId
///  3. Mock message will return MessageType::RESPONSE and ReturnCode 0x21 (any number > 0x1F)
///  4. Mock message will return an empty payload
///  5. Call onSomeIpReply on the message
///
/// **Expected Result**
///  1. Expect ``pipcRpcServer_.reply`` to be called once with requestId and parameter valid being false
///  2. Expect ``requestIdMap_`` to be empty
///
/// @endverbatim
/// tests: SWS_CM_EXT_10430_2
TEST_F(MethodServerDelegate_UT, onSomeipReply_AppErrorWithNoPayload)
{
    // add an entry in the request map
    uint8_t allocateBuffer_[128];
    binding::SerializedSample* serializedSample_ = new (allocateBuffer_) binding::SerializedSample();
    DataPtrs dataPtrs{serializedSample_, serializedSample_};
    RpcRequest request{};
    testDelegate.requestIdMap_.insert(std::make_pair(requestId, std::make_pair(request, std::move(dataPtrs))));

    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;
    EXPECT_CALL(*msg, get_message_type).WillOnce(Return(MessageType::RESPONSE));
    EXPECT_CALL(*msg, get_return_code).WillOnce(Return(static_cast<ReturnCode>(0x21)));
    EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>(16 + 0)));
    EXPECT_CALL(*msg, get_request_id).WillOnce(Return(requestId));
    EXPECT_CALL(testDelegate.pipcRpcServer_, reply(request, false, false, pipc::utils::NoLock{})).Times(1);

    testDelegate.onSomeIpReply(std::shared_ptr<message>(msg));
    ASSERT_TRUE(testDelegate.requestIdMap_.empty());
}

/// @addtogroup MethodServerDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to onSomeipReply, reply but invalid retcode case.**
///
/// **Test Steps**
///  1. Add an entry in the request map
///  2. Mock a valid new message with id requestId
///  3. Mock message will return MessageType::RESPONSE and ReturnCode 0x1F
///  4. Call onSomeIpReply on the message
///
/// **Expected Result**
///  1. Expect ``pipcRpcServer_.reply`` to be called once with requestId and parameter valid being false
///  2. Expect ``requestIdMap_`` to be empty
///
/// @endverbatim
TEST_F(MethodServerDelegate_UT, onSomeipReply_InvalidRetCode)
{
    // add an entry in the request map
    uint8_t allocateBuffer_[128];
    binding::SerializedSample* serializedSample_ = new (allocateBuffer_) binding::SerializedSample();
    DataPtrs dataPtrs{serializedSample_, serializedSample_};
    RpcRequest request{};
    testDelegate.requestIdMap_.insert(std::make_pair(requestId, std::make_pair(request, std::move(dataPtrs))));

    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;
    EXPECT_CALL(*msg, get_message_type).WillOnce(Return(MessageType::RESPONSE));
    EXPECT_CALL(*msg, get_return_code).WillOnce(Return(static_cast<ReturnCode>(0x1F)));
    EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>(16 + 64)));
    EXPECT_CALL(*msg, get_request_id).WillOnce(Return(requestId));
    EXPECT_CALL(testDelegate.pipcRpcServer_, reply(request, false, false, pipc::utils::NoLock{})).Times(1);

    testDelegate.onSomeIpReply(std::shared_ptr<message>(msg));
    ASSERT_TRUE(testDelegate.requestIdMap_.empty());
}

} // namespace testing
} // namespace someip
} // namespace com
