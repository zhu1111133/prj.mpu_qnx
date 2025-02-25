#ifndef _EINC_INTERFACE_PROXY_H_
#define _EINC_INTERFACE_PROXY_H_

#include "gmock/gmock.h"

#include <vector>
#include <cstdint>

#include "ara/core/future.h"
#include <ara/com/types.h>
#include <ara/common/mock_aracomproxybase.h>

using string = std::string;
using vector_uint8_t = std::vector<uint8_t>;
using IncData = struct IncData {
    uint8_t origin;
    string channel;
    int32_t msg_status;
    uint8_t msg_id;
    vector_uint8_t msg_data;
};

using IncStatus = struct IncStatus { int32_t inc_status; };

namespace com {

namespace bosch {

namespace wave3 {

namespace einc {

using OutputMethodSendIncDataSync = struct OutputMethodSendIncDataSync {
    int32_t res;
};

namespace proxy {

class MockEincInterfaceProxy {
 public:
    MockEincInterfaceProxy() = default;
    ~MockEincInterfaceProxy() = default;

    MOCK_METHOD(ara::core::Future<void>, MethodSendIncDataAsync,
                (uint8_t, string, uint8_t, vector_uint8_t));
    MOCK_METHOD(ara::core::Future<OutputMethodSendIncDataSync>,
                MethodSendIncDataSync,
                (uint8_t, string, uint8_t, vector_uint8_t));

    MOCK_METHOD1_T(
        GetNewSamples,
        ara::core::Result<std::size_t>(
            std::function<void(ara::com::SamplePtr<const IncData>)>));
    static MockEincInterfaceProxy *getInstance() {
        static MockEincInterfaceProxy einc_mock_obj;
        return &einc_mock_obj;
    }
};

template <typename SampleType_T> class Mock_IncEvent {
 public:
    MOCK_METHOD1_T(Subscribe, uint8_t(std::size_t));
    // MOCK_METHOD1_T(
    //     GetNewSamples,
    //     ara::core::Result<std::size_t>(
    //         std::function<void(ara::com::SamplePtr<SampleType_T const>)>));

    ara::core::Result<std::size_t> GetNewSamples(
        std::function<void(ara::com::SamplePtr<SampleType_T const>)> fc) {
        return MockEincInterfaceProxy::getInstance()->GetNewSamples(fc);
    };
    // MOCK_METHOD1_T(SetReceiveHandler, void(std::function<void(void)>));
    ara::core::Result<void> SetReceiveHandler(
        ara::com::EventReceiveHandler handler) {
        return ara::core::Result<void>();
    };
    MOCK_METHOD0_T(Unsubscribe, void());
    MOCK_METHOD0_T(UnsetReceiveHandler, uint8_t());
    MOCK_METHOD0_T(UnsetSubscriptionStateChangeHandler, uint8_t());
    MOCK_METHOD0_T(GetSubscriptionState, ara::com::SubscriptionState());
    MOCK_METHOD0_T(Update, bool());
};

class Mock_FindService {
 public:
    using HandleType = ara::common::AraComProxyBase::HandleType;
    MOCK_METHOD(ara::core::Result<std::vector<HandleType>>, FindService,
                (ara::com::InstanceIdentifier insIden));
};

class EincInterfaceProxy : public ara::common::AraComProxyBase {
 public:
    EincInterfaceProxy() = default;
    explicit EincInterfaceProxy(HandleType type) { std::ignore = type; };
    static Mock_FindService *mock_findService;
    static ara::core::Result<std::vector<HandleType>> FindService(
        ara::com::InstanceIdentifier insIden) {
        return mock_findService->FindService(insIden);
    };

    ara::core::Future<void> MethodSendIncDataAsync(uint8_t parm_a,
                                                   string parm_b,
                                                   uint8_t parm_c,
                                                   vector_uint8_t parm_d) {
        return MockEincInterfaceProxy::getInstance()->MethodSendIncDataAsync(
            parm_a, parm_b, parm_c, parm_d);
    };

    ara::core::Future<OutputMethodSendIncDataSync> MethodSendIncDataSync(
        uint8_t parm_a, string parm_b, uint8_t parm_c, vector_uint8_t parm_d) {
        return MockEincInterfaceProxy::getInstance()->MethodSendIncDataSync(
            parm_a, parm_b, parm_c, parm_d);
    };

    ::testing::NiceMock<Mock_IncEvent<IncData>> EventIncData;
    ::testing::NiceMock<Mock_IncEvent<IncStatus>> EventIncStatus;
};

} // namespace proxy

} // namespace einc

} // namespace wave3

} // namespace bosch

} // namespace com

#endif // _EINC_INTERFACE_PROXY_H_
