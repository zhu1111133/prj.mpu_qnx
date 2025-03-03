
#include "gtest/gtest.h"
#define protected public
#define private public

#include <memory>
#include "variantIncHandler.h"
#include "stub.h"
#include "ara/core/result.h"
#include "ara/core/future.hpp"
int has_value_mock = 0;

class variantIncHandler_UT :public ::testing::Test
{
protected:
    void SetUp()
    {
    }
    void TearDown()
    {
    }
public:
    void eincDataHandler(IncData data)
    {
        std::cout << "regeist handle" << std::endl;
    }
};

TEST_F(variantIncHandler_UT, init){
    variantIncHandler::getInstance();
    variantIncHandler::getInstance().registDataCallback(std::bind(&variantIncHandler_UT::eincDataHandler,
                                                        this,  std::placeholders::_1));

    has_value_mock = 10;
    variantIncHandler::getInstance().findAndSubscribeToEinc();
    has_value_mock = 0;

    proxy_mock_flag = 1;
    variantIncHandler::getInstance().m_Einc_Proxy = nullptr;
    variantIncHandler::getInstance().findAndSubscribeToEinc();
    variantIncHandler::getInstance().findAndSubscribeToEinc();
    sub_status_mock = 1;
    variantIncHandler::getInstance().m_Einc_Proxy = nullptr;
    variantIncHandler::getInstance().findAndSubscribeToEinc();
    sub_status_mock = 2;
    variantIncHandler::getInstance().m_Einc_Proxy = nullptr;
    variantIncHandler::getInstance().findAndSubscribeToEinc();
    sub_status_mock = 3;
    variantIncHandler::getInstance().m_Einc_Proxy = nullptr;
    variantIncHandler::getInstance().findAndSubscribeToEinc();
    proxy_mock_flag = 0;
    sub_status_mock = 1;
}

TEST_F(variantIncHandler_UT, receiveIncMsg){
    variantIncHandler::getInstance().receiveIncMsg();
    printf("DEBUG ......");
    has_value_mock = 10;
    variantIncHandler::getInstance().receiveIncMsg();
    variantIncHandler::getInstance().receiveIncStatus();
    has_value_mock = 0;

    sub_status_mock = 100;
    variantIncHandler::getInstance().receiveIncStatus();
    sub_status_mock = 1;
}

TEST_F(variantIncHandler_UT, processIncMsg){
    IncData data;
    data.msg_status = -2;
    variantIncHandler::getInstance().processIncMsg(data);
}

TEST_F(variantIncHandler_UT, sendIncMsg){
    variantIncHandler::getInstance().sendIncMsg(true, 0, 0, {0x01, 0x02}, "hello");
    variantIncHandler::getInstance().sendIncMsg(false, 0, 0, { 0x01, 0x02 }, "hello");
    proxy_mock_IncDataAsync = 1;
    variantIncHandler::getInstance().sendIncMsg(false, 0, 0, { 0x01, 0x02 }, "hello");
    proxy_mock_IncDataAsync = 0;
    variantIncHandler::getInstance().m_incStatus = 1;
    variantIncHandler::getInstance().sendIncMsg(true, 0, 0, { 0x01, 0x02 }, "hello");
}