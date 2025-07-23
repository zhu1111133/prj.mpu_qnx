//*********************************************************************************************************************
//
//   _   _____  __________        (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
//  | | / / _ \/_  __/ __/
//  | |/ / , _/ / / / _/          The reproduction, distribution and utilization of this document as
//  well as the
//  |___/_/|_| /_/ /___/          communication of its contents to others without explicit
//  authorization is prohibited.
//                                Offenders will be held liable for the payment of damages.
//                                All rights reserved in the event of the grant of a patent, utility
//                                model or design.
//
//*********************************************************************************************************************
/// @file	   RamKeyContainer_UT.cpp
/// @brief     Unit test  for RamKeyContainer class
/// @author    VRTE security team
/// @copyright 2022
///

#include "gmock/gmock.h"
#include <gtest/gtest.h>

#define private public
#include "ksp/RamKeyContainer.hpp"
#undef private
#include "../mocks/MockIKeyManagerConfig.hpp" /* This inclusion is needed in future when remaining implementation will be done. (same for line no. 64 and 71)*/
#include "MockIMemoryManager.hpp"

namespace svc
{
namespace crypto
{
namespace test
{

using namespace keystore;
using namespace svc::crypto::keystore::test;
using namespace svc::crypto::config::test;

/// @brief Unit Test of class RamKeyContainer
///
/// @defgroup RamKeyContainer_Unit_Test RamKeyContainer Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: RamKeyContainer Unit Test
///      :id: TS_UNIT_RAMKEYCONTAINER
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_RAMKEYCONTAINER
///
///      **Test Scope**
///
///      | Verify the behaviour of RamKeyContainer. This tests all elements and methods of the
///      class.
///
///      **Test Design**
///
///      Google test with interfaces for class RamKeyContainer.
///
///      **Test Result Overview**
///
///      | Zero failed tests.
///
/// @endverbatim
class RamKeyContainer_UT : public ::testing::Test
{
public:
    std::shared_ptr<MockIMemoryManager> pMemoryManager;
    RamKeyContainer* RamKey;
    //	MockIKeyManagerConfig pKeyManagerConfig;

    RamKeyContainer_UT()
    {
        pMemoryManager = std::make_shared<MockIMemoryManager>();
        RamKey = new RamKeyContainer(pMemoryManager);
        RamKey->m_pMemoryManager = pMemoryManager;
        //		RamKey->m_keyMConfig(pKeyManagerConfig);
    }
    virtual ~RamKeyContainer_UT()
    {
        delete RamKey;
    }
};

TEST_F(RamKeyContainer_UT, Init)
{
    ASSERT_FALSE(RamKey->init());
}

TEST_F(RamKeyContainer_UT, Insert_AllocateFailed)
{
    CryptoMaterialContentProps contentProps;
    std::uint8_t* keyData = new std::uint8_t();
    size_t keyDataSize = 3073;
    bool isReadOnly = false;

    auto retVal = RamKey->Insert(contentProps, keyData, keyDataSize, isReadOnly);
    delete keyData;

    ASSERT_FALSE(retVal.HasValue());
}

TEST_F(RamKeyContainer_UT, AllocateElement_Failed_Overflow_ResouceHandle)
{
    size_t len = 30;
    RamKey->m_runningResourceIdCounter = 0x8000'0000;

    auto retVal = RamKey->AllocateElement(len);

    ASSERT_FALSE(retVal.HasValue());
}

TEST_F(RamKeyContainer_UT, AllocateElement_Failed_Allocating_Memory_Error)
{
    size_t len = 30;
    RamKey->m_runningResourceIdCounter = 2;

    EXPECT_CALL(*pMemoryManager, allocateMemory).WillOnce(Return(nullptr));

    auto retVal = RamKey->AllocateElement(len);

    ASSERT_FALSE(retVal.HasValue());
}

TEST_F(RamKeyContainer_UT, AllocateElement_SUCCESS)
{
    size_t len = 30;
    RamKey->m_runningResourceIdCounter = 2;

    std::uint8_t* var = new std::uint8_t[len];

    EXPECT_CALL(*pMemoryManager, allocateMemory).WillOnce(Return(var));
    auto retVal = RamKey->AllocateElement(len);

    ASSERT_TRUE(retVal.HasValue());
    delete[] var;
}

TEST_F(RamKeyContainer_UT, Insert_ReadOnly_True)
{
    CryptoMaterialContentProps contentProps = {};
    size_t len = 30;
    RamKey->m_runningResourceIdCounter = 2;
    std::uint8_t* var = new std::uint8_t[len];
    bool isReadOnly = true;

    EXPECT_CALL(*pMemoryManager, allocateMemory).Times(2).WillRepeatedly(Return(var));
    auto retVal = RamKey->AllocateElement(len);
    auto iter = RamKey->m_ResourceTable.find(3);
    auto& resource = iter->second;
    resource.data = nullptr;
    resource.size = 10;

    auto retValue = RamKey->Insert(contentProps, var, len, isReadOnly);

    ASSERT_TRUE(retValue.HasValue());
    delete[] var;
}

TEST_F(RamKeyContainer_UT, Insert_setValue_Failure)
{
    CryptoMaterialContentProps contentProps = {};
    size_t len = 30;
    RamKey->m_runningResourceIdCounter = 2;
    std::uint8_t* var = new std::uint8_t[len];
    bool isReadOnly = true;

    EXPECT_CALL(*pMemoryManager, allocateMemory).Times(2).WillRepeatedly(Return(var));
    auto retVal = RamKey->AllocateElement(len);
    auto iter = RamKey->m_ResourceTable.find(retVal.Value());
    auto& resource = iter->second;
    uint8_t data[10];
    resource.data = data;
    resource.size = sizeof(data);

    auto retValue = RamKey->Insert(contentProps, var, len, isReadOnly);

    ASSERT_TRUE(retValue.HasValue());
    delete[] var;
}

TEST_F(RamKeyContainer_UT, DuplicateElement)
{
    ResourceId resourceId = 100;
    bool isReadOnly = false;

    auto retVal = RamKey->DuplicateElement(resourceId, isReadOnly);

    ASSERT_FALSE(retVal.HasValue());
}

TEST_F(RamKeyContainer_UT, DuplicateElement_TRUE)
{
    size_t len = 30;
    RamKey->m_runningResourceIdCounter = 2;
    std::uint8_t* var = new std::uint8_t[len];
    bool isReadOnly = false;

    EXPECT_CALL(*pMemoryManager, allocateMemory).Times(2).WillRepeatedly(Return(var));
    auto retVal = RamKey->AllocateElement(len);

    ASSERT_TRUE(retVal.HasValue());

    auto retValue = RamKey->DuplicateElement(retVal.Value(), isReadOnly);

    ASSERT_TRUE(retValue.HasValue());
    delete[] var;
}

TEST_F(RamKeyContainer_UT, GetData_Resouceid_Failure)
{
    ResourceId resourceId = 100;

    auto retVal = RamKey->GetData(resourceId);

    ASSERT_FALSE(retVal.HasValue());
}

TEST_F(RamKeyContainer_UT, GetData_ResourceBusy)
{
    size_t len = 30;
    RamKey->m_runningResourceIdCounter = 2;
    std::uint8_t* var = new std::uint8_t[len];

    EXPECT_CALL(*pMemoryManager, allocateMemory).WillOnce(Return(var));
    auto retVal = RamKey->AllocateElement(len);

    ASSERT_TRUE(retVal.HasValue());

    auto retValue = RamKey->GetData(retVal.Value());

    ASSERT_FALSE(retValue.HasValue());
    delete[] var;
}

TEST_F(RamKeyContainer_UT, GetData_SUCCESS)
{
    size_t len = 30;
    RamKey->m_runningResourceIdCounter = 2;
    std::uint8_t* var = new std::uint8_t[len];

    EXPECT_CALL(*pMemoryManager, allocateMemory).WillOnce(Return(var));
    auto retVal = RamKey->AllocateElement(len);

    ASSERT_TRUE(retVal.HasValue());
    RamKey->MarkElementReadOnly(retVal.Value());

    auto retValue = RamKey->GetData(retVal.Value());

    ASSERT_TRUE(retValue.HasValue());
    delete[] var;
}

TEST_F(RamKeyContainer_UT, FindPublicKey_Resouceid_Failure)
{
    ResourceId resourceId = 100;

    auto retVal = RamKey->FindPublicKey(resourceId);

    ASSERT_FALSE(retVal.HasValue());
}

TEST_F(RamKeyContainer_UT, FindPublicKey_withError_Privatekey)
{
    size_t len = 30;
    RamKey->m_runningResourceIdCounter = 2;
    std::uint8_t* var = new std::uint8_t[len];

    EXPECT_CALL(*pMemoryManager, allocateMemory).WillOnce(Return(var));
    auto retVal = RamKey->AllocateElement(len);

    ASSERT_TRUE(retVal.HasValue());
    auto iter = RamKey->m_ResourceTable.find(retVal.Value());
    auto& resource = iter->second;
    resource.contentProps.mObjectType = ara::crypto::CryptoObjectType::kSymmetricKey;

    auto retValue = RamKey->FindPublicKey(retVal.Value());

    ASSERT_FALSE(retValue.HasValue());
    delete[] var;
}

TEST_F(RamKeyContainer_UT, FindPublicKey_PrivateResouceID)
{
    size_t len = 30;
    size_t len2 = 30;
    RamKey->m_runningResourceIdCounter = 2;
    std::uint8_t* var = new std::uint8_t[len];

    EXPECT_CALL(*pMemoryManager, allocateMemory).Times(2).WillRepeatedly(Return(var));
    auto retVal = RamKey->AllocateElement(len);
    auto retVal2 = RamKey->AllocateElement(len2);

    ASSERT_TRUE(retVal.HasValue());
    auto iter = RamKey->m_ResourceTable.find(retVal2.Value());
    auto& resource = iter->second;
    resource.contentProps.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;

    auto retValue = RamKey->FindPublicKey(retVal2.Value());

    ASSERT_FALSE(retValue.HasValue());
    delete[] var;
}

TEST_F(RamKeyContainer_UT, FindPublicKey_SUCCESS)
{
    size_t len = 30;
    size_t len2 = 30;
    RamKey->m_runningResourceIdCounter = 2;
    std::uint8_t* var = new std::uint8_t[len];

    EXPECT_CALL(*pMemoryManager, allocateMemory).Times(2).WillRepeatedly(Return(var));
    auto retVal = RamKey->AllocateElement(len);
    auto retVal2 = RamKey->AllocateElement(len2);

    ASSERT_TRUE(retVal.HasValue());
    auto iter = RamKey->m_ResourceTable.find(retVal.Value());
    auto& resource = iter->second;
    resource.contentProps.mObjectType = ara::crypto::CryptoObjectType::kPrivateKey;

    auto iter2 = RamKey->m_ResourceTable.find(retVal2.Value());
    auto& resource2 = iter2->second;
    resource2.contentProps.mObjectType = ara::crypto::CryptoObjectType::kPublicKey;

    auto retValue = RamKey->FindPublicKey(retVal.Value());

    ASSERT_TRUE(retValue.HasValue());
    delete[] var;
}

TEST_F(RamKeyContainer_UT, getNextFreeHandle_Failure)
{
    RamKey->m_runningResourceIdCounter = 0x8000'0000;

    /*auto retVal = */ RamKey->getNextFreeHandle();
}

TEST_F(RamKeyContainer_UT, SetValue_Resouceid_Failure)
{
    ResourceId resourceId = 100;
    std::uint8_t* v = new std::uint8_t();
    size_t len = 30;

    auto retVal = RamKey->SetValue(resourceId, v, len);

    ASSERT_FALSE(retVal.HasValue());
    delete v;
}

TEST_F(RamKeyContainer_UT, SetValue_SUCCESS)
{
    size_t len = 30;
    RamKey->m_runningResourceIdCounter = 2;
    std::uint8_t* var = new std::uint8_t[len];

    EXPECT_CALL(*pMemoryManager, allocateMemory).WillOnce(Return(var));
    auto retVal = RamKey->AllocateElement(len);

    ASSERT_TRUE(retVal.HasValue());

    auto retValue = RamKey->SetValue(retVal.Value(), var, len);

    ASSERT_TRUE(retValue.HasValue());
    delete[] var;
}

TEST_F(RamKeyContainer_UT, SetValue_NO_AllocatedMemory)
{
    size_t len = 30;
    RamKey->m_runningResourceIdCounter = 2;
    std::uint8_t* var = new std::uint8_t[len];

    EXPECT_CALL(*pMemoryManager, allocateMemory).WillOnce(Return(var));
    auto retVal = RamKey->AllocateElement(len);

    ASSERT_TRUE(retVal.HasValue());
    auto iter = RamKey->m_ResourceTable.find(retVal.Value());
    auto& resource = iter->second;
    resource.data = nullptr;
    resource.size = 0;

    auto retValue = RamKey->SetValue(retVal.Value(), var, len);

    ASSERT_FALSE(retValue.HasValue());
    delete[] var;
}

TEST_F(RamKeyContainer_UT, SetValue_Insufficient_AllocatedMemory)
{
    size_t len = 30;
    RamKey->m_runningResourceIdCounter = 2;
    std::uint8_t* var = new std::uint8_t[len];

    EXPECT_CALL(*pMemoryManager, allocateMemory).WillOnce(Return(var));
    auto retVal = RamKey->AllocateElement(len);

    ASSERT_TRUE(retVal.HasValue());
    auto iter = RamKey->m_ResourceTable.find(retVal.Value());
    auto& resource = iter->second;
    resource.data = nullptr;
    resource.size = 20;

    auto retValue = RamKey->SetValue(retVal.Value(), var, len);

    ASSERT_FALSE(retValue.HasValue());
    delete[] var;
}

TEST_F(RamKeyContainer_UT, PopulateFromKeySlot_Resouceid_Failure)
{
    KeySlotIdType keySlotI = 10;
    IKeyStorageProvider::CryptoMaterialContentPropertiesType propsToBeSet = {};
    ResourceId resourceId = 100;

    auto retVal = RamKey->PopulateFromKeySlot(resourceId, keySlotI, propsToBeSet);

    ASSERT_FALSE(retVal.HasValue());
}

TEST_F(RamKeyContainer_UT, PopulateFromKeySlot_getKeyMaterialFailed)
{
    size_t len = 30;
    RamKey->m_runningResourceIdCounter = 2;
    std::uint8_t* var = new std::uint8_t[len];
    KeySlotIdType keySlotI = 10;
    IKeyStorageProvider::CryptoMaterialContentPropertiesType propsToBeSet = {};

    EXPECT_CALL(*pMemoryManager, allocateMemory).WillOnce(Return(var));
    EXPECT_CALL(*pMemoryManager, freeMemory).WillOnce(Return());
    auto retVal = RamKey->AllocateElement(len);

    ASSERT_TRUE(retVal.HasValue());
    auto iter = RamKey->m_ResourceTable.find(retVal.Value());
    auto& resource = iter->second;
    uint8_t data[10];
    resource.data = data;
    resource.size = sizeof(data);

    auto retValue = RamKey->PopulateFromKeySlot(retVal.Value(), keySlotI, propsToBeSet);

    ASSERT_FALSE(retValue.HasValue());

    delete[] var;
}

TEST_F(RamKeyContainer_UT, PopulateFromKeySlot_SUCCESS)
{
    size_t len = 30;
    RamKey->m_runningResourceIdCounter = 2;
    std::uint8_t* var = new std::uint8_t[len];
    KeySlotIdType keySlotI = 10;
    IKeyStorageProvider::CryptoMaterialContentPropertiesType propsToBeSet = {};

    EXPECT_CALL(*pMemoryManager, allocateMemory).WillOnce(Return(var));
    auto retVal = RamKey->AllocateElement(len);

    ASSERT_TRUE(retVal.HasValue());
    auto iter = RamKey->m_ResourceTable.find(retVal.Value());
    auto& resource = iter->second;
    uint8_t data[10];
    resource.data = data;
    resource.size = sizeof(data);

    auto retValue = RamKey->PopulateFromKeySlot(retVal.Value(), keySlotI, propsToBeSet);

    ASSERT_TRUE(retValue.HasValue());
    delete[] var;
}

TEST_F(RamKeyContainer_UT, PopulateFromKeySlot_No_AllocatedMemory)
{
    size_t len = 30;
    RamKey->m_runningResourceIdCounter = 2;
    std::uint8_t* var = new std::uint8_t[len];
    KeySlotIdType keySlotI = 10;
    IKeyStorageProvider::CryptoMaterialContentPropertiesType propsToBeSet = {};

    EXPECT_CALL(*pMemoryManager, allocateMemory).WillOnce(Return(var));
    auto retVal = RamKey->AllocateElement(len);

    ASSERT_TRUE(retVal.HasValue());
    auto iter = RamKey->m_ResourceTable.find(retVal.Value());
    auto& resource = iter->second;
    resource.data = nullptr;
    resource.size = 0;

    auto retValue = RamKey->PopulateFromKeySlot(retVal.Value(), keySlotI, propsToBeSet);

    ASSERT_FALSE(retValue.HasValue());
    delete[] var;
}

TEST_F(RamKeyContainer_UT, SetContentProps_Resouceid_Failure)
{
    ResourceId resourceId = 100;
    CryptoMaterialContentProps props;

    RamKey->SetContentProps(resourceId, props);
}

TEST_F(RamKeyContainer_UT, SetContentProps_SUCCESS)
{
    size_t len = 30;
    CryptoMaterialContentProps props;
    RamKey->m_runningResourceIdCounter = 2;
    std::uint8_t* var = new std::uint8_t[len];

    EXPECT_CALL(*pMemoryManager, allocateMemory).WillOnce(Return(var));
    auto retVal = RamKey->AllocateElement(len);

    ASSERT_TRUE(retVal.HasValue());

    RamKey->SetContentProps(retVal.Value(), props);

    delete[] var;
}

TEST_F(RamKeyContainer_UT, SetContentProps_readOnly_TRUE)
{
    size_t len = 30;
    CryptoMaterialContentProps props;
    RamKey->m_runningResourceIdCounter = 2;
    std::uint8_t* var = new std::uint8_t[len];

    EXPECT_CALL(*pMemoryManager, allocateMemory).WillOnce(Return(var));
    auto retVal = RamKey->AllocateElement(len);

    ASSERT_TRUE(retVal.HasValue());

    RamKey->MarkElementReadOnly(retVal.Value());

    RamKey->SetContentProps(retVal.Value(), props);

    delete[] var;
}

TEST_F(RamKeyContainer_UT, CopyElement_Resouceid_Failure)
{
    ResourceId resourceId = 10;
    ResourceId resourceId_1 = 11;

    auto retVal = RamKey->CopyElement(resourceId, resourceId_1);

    ASSERT_FALSE(retVal.HasValue());
}

TEST_F(RamKeyContainer_UT, CopyElement_SUCCESS)
{
    size_t len = 30;
    ResourceId resourceId_1 = 11;
    RamKey->m_runningResourceIdCounter = 2;
    std::uint8_t* var = new std::uint8_t[len];

    EXPECT_CALL(*pMemoryManager, allocateMemory).WillOnce(Return(var));
    auto retVal = RamKey->AllocateElement(len);

    ASSERT_TRUE(retVal.HasValue());

    auto retValue = RamKey->CopyElement(retVal.Value(), resourceId_1);

    ASSERT_FALSE(retValue.HasValue());
    delete[] var;
}

TEST_F(RamKeyContainer_UT, Clear_Resouceid_Failure)
{
    ResourceId resourceId = 100;

    RamKey->Clear(resourceId);
}

TEST_F(RamKeyContainer_UT, Clear_SUCCESS)
{
    size_t len = 30;
    RamKey->m_runningResourceIdCounter = 2;
    std::uint8_t* var = new std::uint8_t[len];

    EXPECT_CALL(*pMemoryManager, allocateMemory).WillOnce(Return(var));
    auto retVal = RamKey->AllocateElement(len);

    ASSERT_TRUE(retVal.HasValue());

    RamKey->Clear(retVal.Value());
    delete[] var;
}

TEST_F(RamKeyContainer_UT, Clear_readOnly_TRUE)
{
    size_t len = 30;
    RamKey->m_runningResourceIdCounter = 2;
    std::uint8_t* var = new std::uint8_t[len];

    EXPECT_CALL(*pMemoryManager, allocateMemory).WillOnce(Return(var));
    auto retVal = RamKey->AllocateElement(len);

    ASSERT_TRUE(retVal.HasValue());

    RamKey->MarkElementReadOnly(retVal.Value());

    RamKey->Clear(retVal.Value());
    delete[] var;
}

TEST_F(RamKeyContainer_UT, MarkElementReadOnly_Resouceid_Failure)
{
    ResourceId resourceId = 102;

    RamKey->MarkElementReadOnly(resourceId);
}

TEST_F(RamKeyContainer_UT, MarkElementReadOnly_SEUCCESS)
{
    size_t len = 30;
    RamKey->m_runningResourceIdCounter = 2;
    std::uint8_t* var = new std::uint8_t[len];

    EXPECT_CALL(*pMemoryManager, allocateMemory).WillOnce(Return(var));
    auto retVal = RamKey->AllocateElement(len);

    ASSERT_TRUE(retVal.HasValue());

    RamKey->MarkElementReadOnly(retVal.Value());
    delete[] var;
}

TEST_F(RamKeyContainer_UT, IsElementReadOnly_Resouceid_Failure)
{
    ResourceId resourceId = 103;

    auto retVal = RamKey->IsElementReadOnly(resourceId);

    ASSERT_FALSE(retVal.HasValue());
}

TEST_F(RamKeyContainer_UT, IsElementReadOnly_SUCCESS)
{
    size_t len = 30;
    RamKey->m_runningResourceIdCounter = 2;
    std::uint8_t* var = new std::uint8_t[len];

    EXPECT_CALL(*pMemoryManager, allocateMemory).WillOnce(Return(var));
    auto retVal = RamKey->AllocateElement(len);

    ASSERT_TRUE(retVal.HasValue());

    auto retValue = RamKey->IsElementReadOnly(retVal.Value());

    ASSERT_TRUE(retValue.HasValue());
    delete[] var;
}

TEST_F(RamKeyContainer_UT, IncrementRefCount_Resouceid_Failure)
{
    ResourceId resourceId = 104;

    RamKey->IncrementRefCount(resourceId);
}

TEST_F(RamKeyContainer_UT, IncrementRefCount_SUCCESS)
{
    size_t len = 30;
    RamKey->m_runningResourceIdCounter = 2;
    std::uint8_t* var = new std::uint8_t[len];

    EXPECT_CALL(*pMemoryManager, allocateMemory).WillOnce(Return(var));
    auto retVal = RamKey->AllocateElement(len);

    ASSERT_TRUE(retVal.HasValue());

    RamKey->IncrementRefCount(retVal.Value());
    delete[] var;
}

TEST_F(RamKeyContainer_UT, DecrementRefCount_Resouceid_Failure)
{
    ResourceId resourceId = 105;

    RamKey->DecrementRefCount(resourceId);
}

TEST_F(RamKeyContainer_UT, DecrementRefCount_SUCCESS)
{
    size_t len = 30;
    RamKey->m_runningResourceIdCounter = 2;
    std::uint8_t* var = new std::uint8_t[len];

    EXPECT_CALL(*pMemoryManager, allocateMemory).WillOnce(Return(var));
    EXPECT_CALL(*pMemoryManager, freeMemory).WillOnce(Return());
    auto retVal = RamKey->AllocateElement(len);

    ASSERT_TRUE(retVal.HasValue());

    RamKey->DecrementRefCount(retVal.Value());
    delete[] var;
}

TEST_F(RamKeyContainer_UT, DecrementRefCount_Invalid_Reference)
{
    size_t len = 30;
    RamKey->m_runningResourceIdCounter = 2;
    std::uint8_t* var = new std::uint8_t[len];

    EXPECT_CALL(*pMemoryManager, allocateMemory).WillOnce(Return(var));
    auto retVal = RamKey->AllocateElement(len);
    auto iter = RamKey->m_ResourceTable.find(retVal.Value());
    auto& resource = iter->second;
    resource.refCount = 0;

    ASSERT_TRUE(retVal.HasValue());

    RamKey->DecrementRefCount(retVal.Value());
    delete[] var;
}

TEST_F(RamKeyContainer_UT, GetPayloadCapacity_Resouceid_Failure)
{
    ResourceId resourceId = 106;

    auto retVal = RamKey->GetPayloadCapacity(resourceId);

    ASSERT_FALSE(retVal.HasValue());
}

TEST_F(RamKeyContainer_UT, GetPayloadCapacity_SUCCESS)
{
    size_t len = 30;
    RamKey->m_runningResourceIdCounter = 2;
    std::uint8_t* var = new std::uint8_t[len];

    EXPECT_CALL(*pMemoryManager, allocateMemory).WillOnce(Return(var));
    auto retVal = RamKey->AllocateElement(len);

    ASSERT_TRUE(retVal.HasValue());

    auto retValue = RamKey->GetPayloadCapacity(retVal.Value());

    ASSERT_TRUE(retValue.HasValue());
    delete[] var;
}

TEST_F(RamKeyContainer_UT, GetPayloadCapacity_ResourceReserved)
{
    size_t len = 30;
    RamKey->m_runningResourceIdCounter = 2;
    std::uint8_t* var = new std::uint8_t[len];

    EXPECT_CALL(*pMemoryManager, allocateMemory).WillOnce(Return(var));
    auto retVal = RamKey->AllocateElement(len);

    ASSERT_TRUE(retVal.HasValue());
    auto iter = RamKey->m_ResourceTable.find(retVal.Value());
    auto& resource = iter->second;
    resource.data = nullptr;

    auto retValue = RamKey->GetPayloadCapacity(retVal.Value());

    ASSERT_FALSE(retValue.HasValue());
    delete[] var;
}

TEST_F(RamKeyContainer_UT, IsElementEmpty_Resouceid_Failure)
{
    ResourceId resourceId = 107;

    auto retVal = RamKey->IsElementEmpty(resourceId);

    ASSERT_FALSE(retVal.HasValue());
}

TEST_F(RamKeyContainer_UT, IsElementEmpty_SUCCESS)
{
    size_t len = 30;
    RamKey->m_runningResourceIdCounter = 2;
    std::uint8_t* var = new std::uint8_t[len];

    EXPECT_CALL(*pMemoryManager, allocateMemory).WillOnce(Return(var));
    auto retVal = RamKey->AllocateElement(len);

    ASSERT_TRUE(retVal.HasValue());

    auto retValue = RamKey->IsElementEmpty(retVal.Value());

    ASSERT_TRUE(retValue.HasValue());
    delete[] var;
}

TEST_F(RamKeyContainer_UT, IsElementEmpty_EmptyKeyMaterial)
{
    size_t len = 30;
    RamKey->m_runningResourceIdCounter = 2;
    std::uint8_t* var = new std::uint8_t[len];

    EXPECT_CALL(*pMemoryManager, allocateMemory).WillOnce(Return(var));
    auto retVal = RamKey->AllocateElement(len);

    ASSERT_TRUE(retVal.HasValue());
    auto iter = RamKey->m_ResourceTable.find(retVal.Value());
    auto& resource = iter->second;
    resource.data = nullptr;
    resource.size = 0;

    auto retValue = RamKey->IsElementEmpty(retVal.Value());

    ASSERT_TRUE(retValue.HasValue());
    delete[] var;
}

TEST_F(RamKeyContainer_UT, IsElementEmpty_NonEmpty_KeyMaterial)
{
    size_t len = 30;
    RamKey->m_runningResourceIdCounter = 2;
    std::uint8_t* var = new std::uint8_t[len];

    EXPECT_CALL(*pMemoryManager, allocateMemory).WillOnce(Return(var));
    auto retVal = RamKey->AllocateElement(len);

    ASSERT_TRUE(retVal.HasValue());
    auto iter = RamKey->m_ResourceTable.find(retVal.Value());
    auto& resource = iter->second;
    uint8_t data[12];
    resource.data = data;
    resource.size = sizeof(data);
    resource.contentProps.mObjectSize = 10;

    auto retValue = RamKey->IsElementEmpty(retVal.Value());

    ASSERT_FALSE(retValue.Value());
    delete[] var;
}

TEST_F(RamKeyContainer_UT, GetContentProps_Resouceid_Failure)
{
    ResourceId resourceId = 108;

    auto retVal = RamKey->GetContentProps(resourceId);

    ASSERT_FALSE(retVal.HasValue());
}

TEST_F(RamKeyContainer_UT, GetContentProps_SUCCESS)
{
    size_t len = 30;
    RamKey->m_runningResourceIdCounter = 2;
    std::uint8_t* var = new std::uint8_t[len];

    EXPECT_CALL(*pMemoryManager, allocateMemory).WillOnce(Return(var));
    auto retVal = RamKey->AllocateElement(len);

    ASSERT_TRUE(retVal.HasValue());

    auto retValue = RamKey->GetContentProps(retVal.Value());

    ASSERT_TRUE(retValue.HasValue());
    delete[] var;
}

} // namespace test
} // namespace crypto
} // namespace svc
