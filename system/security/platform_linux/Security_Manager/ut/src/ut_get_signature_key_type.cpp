#include "gtest/gtest.h"
#include <gmock/gmock.h>
#include "get_signature_key_type_handle.hpp"
// #include "persist_handle.hpp"
// #include "sec_einc_client.hpp"
#include <chrono>
#include <thread>

#include "hb_mock.h"

using namespace testing;
extern int mock_result_value;
extern uint8_t mock_value;
class GetSigKeyTypeTest : public ::testing::Test {

 protected:
    void SetUp() override {
        std::cout << "SetUp runs before each case." << std::endl;
    }

    void TearDown() override {
        std::cout << "TearDown runs after each case." << std::endl;
    }

 public:
    std::unique_ptr<SecManager::SigKeyTypeHandle> get_sig_key_type_client =
        std::make_unique<SecManager::SigKeyTypeHandle>();
};

TEST_F(GetSigKeyTypeTest, GetSigKeyType_NoSecureFlag_RKG) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;

    com::bosch::wave3::einc::proxy::EincInterfaceProxy::mock_findService =
        &mock;
    EXPECT_CALL(mock, FindService)
        .WillRepeatedly([](ara::com::InstanceIdentifier insIden) {
            using HandleType = ara::common::AraComProxyBase::HandleType;
            std::vector<HandleType> handlers{HandleType(insIden)};
            return ara::core::Result<std::vector<HandleType>>(
                std::vector<HandleType>());
        });
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_lifecycle_read(_))
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_RKG), Return(0)));

    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_init(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_info_read(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(0));

    EXPECT_EQ(get_sig_key_type_client->GetSigKeyType(),
              SignatureKeyType::SIGNATURE_KEY_BOTH);
}

TEST_F(GetSigKeyTypeTest, GetSigKeyType_Get_secureFlag_failed) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;

    com::bosch::wave3::einc::proxy::EincInterfaceProxy::mock_findService =
        &mock;
    EXPECT_CALL(mock, FindService)
        .WillRepeatedly([](ara::com::InstanceIdentifier insIden) {
            using HandleType = ara::common::AraComProxyBase::HandleType;
            std::vector<HandleType> handlers{HandleType(insIden)};
            return ara::core::Result<std::vector<HandleType>>(
                std::vector<HandleType>());
        });
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_lifecycle_read(_))
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_RKG), Return(0)));

    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_init(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_info_read(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    mock_result_value = 10;
    EXPECT_EQ(get_sig_key_type_client->GetSigKeyType(),
              SignatureKeyType::SIGNATURE_KEY_BOTH);
    mock_result_value = 0;
}

TEST_F(GetSigKeyTypeTest, GetSigKeyType_NoSecureFlag_OHP_Key_found) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;

    com::bosch::wave3::einc::proxy::EincInterfaceProxy::mock_findService =
        &mock;
    EXPECT_CALL(mock, FindService)
        .WillRepeatedly([](ara::com::InstanceIdentifier insIden) {
            using HandleType = ara::common::AraComProxyBase::HandleType;
            std::vector<HandleType> handlers{HandleType(insIden)};
            return ara::core::Result<std::vector<HandleType>>(
                std::vector<HandleType>());
        });
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_lifecycle_read(_))
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_OHP), Return(0)));

    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_init(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_info_read(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(0));

    EXPECT_EQ(get_sig_key_type_client->GetSigKeyType(),
              SignatureKeyType::SIGNATURE_KEY_BOTH);
}

TEST_F(GetSigKeyTypeTest, GetSigKeyType_NoSecureFlag_OHP_Key_not_found) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;

    com::bosch::wave3::einc::proxy::EincInterfaceProxy::mock_findService =
        &mock;
    EXPECT_CALL(mock, FindService)
        .WillRepeatedly([](ara::com::InstanceIdentifier insIden) {
            using HandleType = ara::common::AraComProxyBase::HandleType;
            std::vector<HandleType> handlers{HandleType(insIden)};
            return ara::core::Result<std::vector<HandleType>>(
                std::vector<HandleType>());
        });
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_lifecycle_read(_))
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_OHP), Return(0)));

    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_init(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_info_read(_, _))
        .WillOnce(Return(1))
        .WillOnce(Return(1));

    EXPECT_EQ(get_sig_key_type_client->GetSigKeyType(),
              SignatureKeyType::SIGNATURE_KEY_NONE);
}

TEST_F(GetSigKeyTypeTest, GetSigKeyType_NoSecureFlag_OHP_Bosch_Key_not_found) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;

    com::bosch::wave3::einc::proxy::EincInterfaceProxy::mock_findService =
        &mock;
    EXPECT_CALL(mock, FindService)
        .WillRepeatedly([](ara::com::InstanceIdentifier insIden) {
            using HandleType = ara::common::AraComProxyBase::HandleType;
            std::vector<HandleType> handlers{HandleType(insIden)};
            return ara::core::Result<std::vector<HandleType>>(
                std::vector<HandleType>());
        });
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_lifecycle_read(_))
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_OHP), Return(0)));

    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_init(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_info_read(_, _))
        .WillOnce(Return(1))
        .WillOnce(Return(0));

    EXPECT_EQ(get_sig_key_type_client->GetSigKeyType(),
              SignatureKeyType::SIGNATURE_KEY_CUSTOMER_OFFICIAL);
}

TEST_F(GetSigKeyTypeTest, GetSigKeyType_NoSecureFlag_OHP_OEM_Key_not_found) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;

    com::bosch::wave3::einc::proxy::EincInterfaceProxy::mock_findService =
        &mock;
    EXPECT_CALL(mock, FindService)
        .WillRepeatedly([](ara::com::InstanceIdentifier insIden) {
            using HandleType = ara::common::AraComProxyBase::HandleType;
            std::vector<HandleType> handlers{HandleType(insIden)};
            return ara::core::Result<std::vector<HandleType>>(
                std::vector<HandleType>());
        });
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_lifecycle_read(_))
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_OHP), Return(0)));

    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_init(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_info_read(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(1));

    EXPECT_EQ(get_sig_key_type_client->GetSigKeyType(),
              SignatureKeyType::SIGNATURE_KEY_BOSCH_OFFICIAL);
}

TEST_F(GetSigKeyTypeTest, GetSigKeyType_NoSecureFlag_IFD_key_found) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;

    com::bosch::wave3::einc::proxy::EincInterfaceProxy::mock_findService =
        &mock;
    EXPECT_CALL(mock, FindService)
        .WillRepeatedly([](ara::com::InstanceIdentifier insIden) {
            using HandleType = ara::common::AraComProxyBase::HandleType;
            std::vector<HandleType> handlers{HandleType(insIden)};
            return ara::core::Result<std::vector<HandleType>>(
                std::vector<HandleType>());
        });
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_lifecycle_read(_))
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_IFD), Return(0)));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_autosense_read(_, _))
        .WillOnce(Return(0));
    //.WillOnce(DoAll(SetArgPointee<1>(BANK_OF_RETURN_INDEX), Return(0)));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_init(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_info_read(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(0));

    EXPECT_EQ(get_sig_key_type_client->GetSigKeyType(),
              SignatureKeyType::SIGNATURE_KEY_CUSTOMER_OFFICIAL);
}

TEST_F(GetSigKeyTypeTest, GetSigKeyType_NoSecureFlag_IFD_key_not_found) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;

    com::bosch::wave3::einc::proxy::EincInterfaceProxy::mock_findService =
        &mock;
    EXPECT_CALL(mock, FindService)
        .WillRepeatedly([](ara::com::InstanceIdentifier insIden) {
            using HandleType = ara::common::AraComProxyBase::HandleType;
            std::vector<HandleType> handlers{HandleType(insIden)};
            return ara::core::Result<std::vector<HandleType>>(
                std::vector<HandleType>());
        });
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_lifecycle_read(_))
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_IFD), Return(0)));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_autosense_read(_, _))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_init(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_info_read(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(1));

    EXPECT_EQ(get_sig_key_type_client->GetSigKeyType(),
              SignatureKeyType::SIGNATURE_KEY_NONE);
}

TEST_F(GetSigKeyTypeTest, GetSigKeyType_NoSecureFlag_Return_key_found) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;

    com::bosch::wave3::einc::proxy::EincInterfaceProxy::mock_findService =
        &mock;
    EXPECT_CALL(mock, FindService)
        .WillRepeatedly([](ara::com::InstanceIdentifier insIden) {
            using HandleType = ara::common::AraComProxyBase::HandleType;
            std::vector<HandleType> handlers{HandleType(insIden)};
            return ara::core::Result<std::vector<HandleType>>(
                std::vector<HandleType>());
        });
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_lifecycle_read(_))
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_IFD), Return(0)));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_autosense_read(_, _))
        .WillOnce(DoAll(SetArgPointee<1>(BANK_OF_RETURN_INDEX), Return(0)));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_init(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_info_read(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(0));

    EXPECT_EQ(get_sig_key_type_client->GetSigKeyType(),
              SignatureKeyType::SIGNATURE_KEY_CUSTOMER_OFFICIAL);
}

TEST_F(GetSigKeyTypeTest, GetSigKeyType_NoSecureFlag_Return_key_not_found) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;

    com::bosch::wave3::einc::proxy::EincInterfaceProxy::mock_findService =
        &mock;
    EXPECT_CALL(mock, FindService)
        .WillRepeatedly([](ara::com::InstanceIdentifier insIden) {
            using HandleType = ara::common::AraComProxyBase::HandleType;
            std::vector<HandleType> handlers{HandleType(insIden)};
            return ara::core::Result<std::vector<HandleType>>(
                std::vector<HandleType>());
        });
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_lifecycle_read(_))
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_IFD), Return(0)));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_autosense_read(_, _))
        .WillOnce(DoAll(SetArgPointee<1>(BANK_OF_RETURN_INDEX), Return(0)));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_init(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_info_read(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(1));

    EXPECT_EQ(get_sig_key_type_client->GetSigKeyType(),
              SignatureKeyType::SIGNATURE_KEY_NONE);
}

TEST_F(GetSigKeyTypeTest, GetSigKeyType_SecureFlagSet_HKP) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;

    com::bosch::wave3::einc::proxy::EincInterfaceProxy::mock_findService =
        &mock;
    EXPECT_CALL(mock, FindService)
        .WillRepeatedly([](ara::com::InstanceIdentifier insIden) {
            using HandleType = ara::common::AraComProxyBase::HandleType;
            std::vector<HandleType> handlers{HandleType(insIden)};
            return ara::core::Result<std::vector<HandleType>>(
                std::vector<HandleType>());
        });
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_lifecycle_read(_))
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_HIP), Return(0)));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_init(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_info_read(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    mock_value = 1;
    EXPECT_EQ(get_sig_key_type_client->GetSigKeyType(),
              SignatureKeyType::SIGNATURE_KEY_CUSTOMER_OFFICIAL);
    mock_value = 0;
}

TEST_F(GetSigKeyTypeTest, GetSigKeyType_SecureFlagSet_IFD) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;

    com::bosch::wave3::einc::proxy::EincInterfaceProxy::mock_findService =
        &mock;
    EXPECT_CALL(mock, FindService)
        .WillRepeatedly([](ara::com::InstanceIdentifier insIden) {
            using HandleType = ara::common::AraComProxyBase::HandleType;
            std::vector<HandleType> handlers{HandleType(insIden)};
            return ara::core::Result<std::vector<HandleType>>(
                std::vector<HandleType>());
        });
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_lifecycle_read(_))
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_IFD), Return(0)));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_autosense_read(_, _))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_init(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_info_read(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    mock_value = 1;
    EXPECT_EQ(get_sig_key_type_client->GetSigKeyType(),
              SignatureKeyType::SIGNATURE_KEY_CUSTOMER_OFFICIAL);
    mock_value = 0;
}

TEST_F(GetSigKeyTypeTest, GetSigKeyType_SecureFlagSet_key_notfound_IFD) {
    using Mock_FindService = com::bosch::wave3::einc::proxy::Mock_FindService;
    Mock_FindService mock;

    com::bosch::wave3::einc::proxy::EincInterfaceProxy::mock_findService =
        &mock;
    EXPECT_CALL(mock, FindService)
        .WillRepeatedly([](ara::com::InstanceIdentifier insIden) {
            using HandleType = ara::common::AraComProxyBase::HandleType;
            std::vector<HandleType> handlers{HandleType(insIden)};
            return ara::core::Result<std::vector<HandleType>>(
                std::vector<HandleType>());
        });
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_lifecycle_read(_))
        .WillOnce(DoAll(SetArgPointee<0>(LIFECYCLE_IFD), Return(0)));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_autosense_read(_, _))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_init(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(0));
    EXPECT_CALL(*(HorizonMock::getInstance()), hb_st_key_info_read(_, _))
        .WillOnce(Return(0))
        .WillOnce(Return(1));
    mock_value = 1;
    EXPECT_EQ(get_sig_key_type_client->GetSigKeyType(),
              SignatureKeyType::SIGNATURE_KEY_NONE);
    mock_value = 0;
}
