#include <sys/time.h>
#include "gtest/gtest.h"
#define protected public
#define private public
#include "EincClientImpl.hpp"
using namespace com::bosch::timesync;
class EincClientImplUT : public ::testing::Test
{
protected:
    void SetUp()
    {

    }
    void TearDown()
    {

    }

};


TEST_F(EincClientImplUT, destruct_test)
{
    std::shared_ptr<com::bosch::timesync::EincClientImpl> eincClientImpl = std::make_shared<com::bosch::timesync::EincClientImpl>();
    eincClientImpl->stop();
    ara::com::InstanceIdentifier insId("113");
    auto serviceHandlesResult = com::bosch::wave3::einc::proxy::EincInterfaceProxy::FindService(insId);
    auto serviceHandles = serviceHandlesResult.Value();
    eincClientImpl->m_Einc_Proxy = std::make_unique<com::bosch::wave3::einc::proxy::EincInterfaceProxy>(serviceHandles[0]);
    eincClientImpl->initEincService();
    eincClientImpl->stop();
}

TEST_F(EincClientImplUT, sendReqToEinc_test)
{
    std::shared_ptr<com::bosch::timesync::EincClientImpl> eincClientImpl = std::make_shared<com::bosch::timesync::EincClientImpl>();
    proxy_mock_flag = 2;
    eincClientImpl->initEincService();
    proxy_mock_flag = 0;

    uint8_t des = DESTINATION_TO_MASTERMCU;
    uint8_t msgId = 0x01;
    eincClientImpl->sendReqToEinc(des,msgId);
}

TEST_F(EincClientImplUT, initEincService_test)
{
    std::shared_ptr<com::bosch::timesync::EincClientImpl> eincClientImpl = std::make_shared<com::bosch::timesync::EincClientImpl>();
    eincClientImpl->initEincService();
    proxy_mock_flag = 2;
    eincClientImpl->initEincService();
    proxy_mock_flag = 1;
    proxy_mock_EincClient_flag = 1;
    eincClientImpl->initEincService();
    proxy_mock_flag = 0;
}

TEST_F(EincClientImplUT, callEincToMcu_test)
{
    std::shared_ptr<com::bosch::timesync::EincClientImpl> eincClientImpl = std::make_shared<com::bosch::timesync::EincClientImpl>();
    std::vector<uint8_t> vecData = {1};
    uint8_t des = DESTINATION_TO_MASTERMCU;
    uint8_t msgId = 0x01;
    proxy_mock_flag = 1;
    proxy_mock_EincClient_flag = 0;
    eincClientImpl->callEincToMcu(des, msgId, vecData);
    eincClientImpl->sendReqToEinc(des, msgId);
    proxy_mock_flag = 0;
}

TEST_F(EincClientImplUT, receiveIncMsg_test)
{
    std::shared_ptr<com::bosch::timesync::EincClientImpl> eincClientImpl = std::make_shared<com::bosch::timesync::EincClientImpl>();
    proxy_mock_EincClient_flag = 1;
    eincClientImpl->receiveIncMsg();
    proxy_mock_EincClient_flag = 0;
    eincClientImpl->receiveIncMsg();
}
void test_cb(const std::vector<uint8_t>& t_vec)
{
    int i = 0;
    for(i = 0;i< t_vec.size();i++)
    {
        printf("%u\t",t_vec[i]);
    }
    printf("\n");
}
TEST_F(EincClientImplUT, processIncMsg_test)
{
    std::shared_ptr<com::bosch::timesync::EincClientImpl> eincClientImpl = std::make_shared<com::bosch::timesync::EincClientImpl>();
    IncData data;
    int i = 0;
    vector_uint8_t msg_data = {0, 1, 2};
    //std::function<void(const std::vector<uint8_t>&)> cb;
    eincClientImpl->setOnHandleDataCb(test_cb);
    data.msg_data = msg_data;
    data.msg_status = -2;
    eincClientImpl->processIncMsg(data);
    data.msg_status = 0;
    eincClientImpl->processIncMsg(data);

    mock_timekday = 1;
    data.msg_data.clear();
    for(i = 0;i < 10;i++)
    {
        data.msg_data.push_back(i+1);
    }
    eincClientImpl->processIncMsg(data);
    mock_timekday = 0;
}
#if 0
TEST_F(EincClientImplUT, setOnHandleDataCb_test)
{
    std::shared_ptr<com::bosch::timesync::EincClientImpl> eincClientImpl = std::make_shared<com::bosch::timesync::EincClientImpl>();
    std::function<void(const std::vector<uint8_t>&)> cb;
    eincClientImpl->setOnHandleDataCb(cb);
}
#endif