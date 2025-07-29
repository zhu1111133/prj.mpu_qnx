//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023 ETAS GmbH
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "ksp/deployment/HeapRuntimeObject.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

namespace svc
{
namespace crypto
{
namespace ksp
{
namespace deployment
{
namespace test
{
using namespace ksp;
using namespace ::testing;

MATCHER_P(MatchContainerProps, expectedValue, "")
{
    return ((arg.DeploymentType == expectedValue.DeploymentType) &&
            (arg.Format == expectedValue.Format) &&
            (arg.TargetProvider == expectedValue.TargetProvider));
}
/// @brief Unit Test of class HeapRuntimeObject
///
/// @defgroup HeapRuntimeObject_Unit_Test HeapRuntimeObject Unit Tests
/// @verbatim embed:rst:leading-slashes
///   .. test_spec:: HeapRuntimeObject Unit Test
///      :id: TS_UNIT_HEAPRUNTIMEOBJECT
///      :status: accepted
///      :tests:
///      :satisfied_by: UT_TESTFILE_HEAPRUNTIMEOBJECT
///
///      **Test Scope**
///
///      | Verify the behaviour of HeapRuntimeObject. This tests all elements and methods of the
///      class.
///
///      **Test Design**
///
///      Google test with interfaces for class HeapRuntimeObject.
///
///      **Test Result Overview**
///
///      | Zero failed tests.
///
/// @endverbatim
class HeapRuntimeObject_UT : public ::testing::Test
{
public:
    HeapRuntimeObject* heapRuntimeObject;
    HeapRuntimeObject_UT()
    {
        heapRuntimeObject = new HeapRuntimeObject();
    }
    virtual ~HeapRuntimeObject_UT()
    {
        delete heapRuntimeObject;
    }

protected:
    IKeyStorageProvider::CryptoObjectContainerProps dummyMaterialInfo{
        ksp::KeyDeploymentType::FILESYSTEM,
        ksp::CryptoMaterialEncodingFormat::RAW,
        ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER};

    IKeyStorageProvider::CryptoObjectContainerProps dummyMaterialInfo1{
        ksp::KeyDeploymentType::FILESYSTEM,
        ksp::CryptoMaterialEncodingFormat::RAW,
        ara::crypto::ipc::crypto_providers::DUMMY_CP};

    IKeyStorageProvider::CryptoObjectContainerProps dummyMaterialInfo2{
        ksp::KeyDeploymentType::MEMORY,
        ksp::CryptoMaterialEncodingFormat::RAW,
        ara::crypto::ipc::crypto_providers::DUMMY_CP};

    IKeyStorageProvider::CryptoObjectContainerProps dummyMaterialInfo3{
        ksp::KeyDeploymentType::MEMORY,
        ksp::CryptoMaterialEncodingFormat::RAW,
        ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER};

    IKeyStorageProvider::CryptoObjectContainerProps dummyMaterialInfo4{
        ksp::KeyDeploymentType::MEMORY,
        ksp::CryptoMaterialEncodingFormat::CUSTOM,
        ara::crypto::ipc::crypto_providers::DEFAULT_PROVIDER};

    const std::uint8_t dummyBytes[10] = {0, 1, 2, 3, 4, 5, 6, 8, 9};
};

TEST_F(HeapRuntimeObject_UT, AllocateRuntimeHandle_Success)
{
    auto allocateRes = heapRuntimeObject->AllocateRuntimeHandle(dummyMaterialInfo, 10);
    ASSERT_TRUE(allocateRes.HasValue());
    ASSERT_EQ(heapRuntimeObject->GetCapacityOfRuntimeHandle().Value(), 10);

    auto propsRes = heapRuntimeObject->GetContainerInfo();
    ASSERT_THAT(propsRes.Value(), MatchContainerProps(dummyMaterialInfo));

    propsRes = heapRuntimeObject->GetDataInfo();
    ASSERT_THAT(propsRes.Value(), MatchContainerProps(dummyMaterialInfo));

    auto dataRes = heapRuntimeObject->GetDataFromRuntimeHandle();
    ASSERT_FALSE(dataRes.HasValue());
    ASSERT_EQ(dataRes.Error(), ara::crypto::CryptoErrc::kEmptyContainer);
}

TEST_F(HeapRuntimeObject_UT, AllocateRuntimeHandle_Failure)
{
    auto allocateRes = heapRuntimeObject->AllocateRuntimeHandle(dummyMaterialInfo, 0x10FFFFFFFFFF);
    ASSERT_FALSE(allocateRes.HasValue());
    ASSERT_EQ(allocateRes.Error(), ara::crypto::CryptoErrc::kInsufficientResource);
}

TEST_F(HeapRuntimeObject_UT, GetPlainTextDataFromRuntimeHandle_Success)
{
    // 1. Prepare HeapRuntimeObject
    auto allocateRes = heapRuntimeObject->AllocateRuntimeHandle(dummyMaterialInfo, 10);
    // 2. Prepare runtime data and set
    IRuntimeObject::RuntimeObjectType rtdata;
    rtdata.Data.assign(dummyBytes, dummyBytes + 10);
    rtdata.Props.ContainerProps = dummyMaterialInfo; //! content info
    auto setDataRes = heapRuntimeObject->SetDataInRuntimeHandle(rtdata);

    IRuntimeObject::RuntimeObjectType plaintTextData;
    auto ret1 = heapRuntimeObject->GetPlainTextDataFromRuntimeHandle(plaintTextData);
    ASSERT_TRUE(ret1.HasValue());
    ASSERT_THAT(plaintTextData.Props.ContainerProps, MatchContainerProps(dummyMaterialInfo));
    ASSERT_EQ(plaintTextData.Data, rtdata.Data);
}

TEST_F(HeapRuntimeObject_UT, GetExportDataFromRuntimeHandle_Success)
{
    // 1. Prepare HeapRuntimeObject
    auto allocateRes = heapRuntimeObject->AllocateRuntimeHandle(dummyMaterialInfo, 10);
    // 2. Prepare runtime data and set
    IRuntimeObject::RuntimeObjectType rtdata;
    rtdata.Data.assign(dummyBytes, dummyBytes + 10);
    rtdata.Props.ContainerProps = dummyMaterialInfo; //! content info
    auto setDataRes = heapRuntimeObject->SetDataInRuntimeHandle(rtdata);

    IRuntimeObject::RuntimeObjectType exportData;
    auto ret = heapRuntimeObject->GetExportDataFromRuntimeHandle(exportData);
    ASSERT_TRUE(ret.HasValue());
    ASSERT_THAT(exportData.Props.ContainerProps, MatchContainerProps(dummyMaterialInfo));
    ASSERT_EQ(exportData.Data, rtdata.Data);
}

TEST_F(HeapRuntimeObject_UT, GetExportDataFromRuntimeHandle_Failure_EmptyContainer)
{
    // 1. Prepare HeapRuntimeObject
    auto allocateRes = heapRuntimeObject->AllocateRuntimeHandle(dummyMaterialInfo, 10);
    IRuntimeObject::RuntimeObjectType exportData;
    // 2: Try to get data from an empty container
    auto ret = heapRuntimeObject->GetExportDataFromRuntimeHandle(exportData);
    ASSERT_FALSE(ret.HasValue());
    ASSERT_EQ(ret.Error(), ara::crypto::CryptoErrc::kEmptyContainer);
}

TEST_F(HeapRuntimeObject_UT, ClearRuntimeHandle_Success)
{
    // 1. Prepare HeapRuntimeObject
    auto allocateRes = heapRuntimeObject->AllocateRuntimeHandle(dummyMaterialInfo, 10);
    // 2. Prepare runtime data and set
    IRuntimeObject::RuntimeObjectType rtdata;
    rtdata.Data.assign(dummyBytes, dummyBytes + 10);
    rtdata.Props.ContainerProps = dummyMaterialInfo; //! content info
    auto setDataRes = heapRuntimeObject->SetDataInRuntimeHandle(rtdata);
    // 3. clear heapruntime object
    auto clearRes = heapRuntimeObject->ClearRuntimeHandle();
    ASSERT_TRUE(clearRes.HasValue());
    ASSERT_EQ(heapRuntimeObject->GetCapacityOfRuntimeHandle().Value(), 10);

    // 4. check export data result
    ksp::IKeyStorageProvider::CryptoObjectContainerProps resetInfo;
    IRuntimeObject::RuntimeObjectType exportData;
    auto ret = heapRuntimeObject->GetExportDataFromRuntimeHandle(exportData);
    ASSERT_FALSE(ret.HasValue());
    ASSERT_EQ(ret.Error(), ara::crypto::CryptoErrc::kEmptyContainer);
}
TEST_F(HeapRuntimeObject_UT, ImportToRuntimeHandle_InsufficientCapacity)
{
    auto allocateRes = heapRuntimeObject->AllocateRuntimeHandle(dummyMaterialInfo, 10);

    // import data size(100) > capacity (10)
    IRuntimeObject::RuntimeObjectType importDataInsufficientCapacity;
    importDataInsufficientCapacity.Data = std::vector<std::uint8_t>(100);
    auto importRes = heapRuntimeObject->ImportToRuntimeHandle(importDataInsufficientCapacity);
    ASSERT_FALSE(importRes.HasValue());
    ASSERT_EQ(importRes.Error(), ara::crypto::CryptoErrc::kInsufficientCapacity);
}

TEST_F(HeapRuntimeObject_UT, ImportToRuntimeHandle_IncorrectContetnProps)
{
    auto allocateRes = heapRuntimeObject->AllocateRuntimeHandle(dummyMaterialInfo, 10);

    // import data size(10) = capacity (10). Incorrect content props
    IRuntimeObject::RuntimeObjectType importDataFail;
    importDataFail.Data = std::vector<std::uint8_t>(10);
    importDataFail.Props.ContainerProps = dummyMaterialInfo1;
    auto importRes = heapRuntimeObject->ImportToRuntimeHandle(importDataFail);
    ASSERT_FALSE(importRes.HasValue());
    ASSERT_EQ(importRes.Error(), ara::crypto::CryptoErrc::kIncompatibleObject);
}

TEST_F(HeapRuntimeObject_UT, ImportToRuntimeHandle_Success)
{
    auto allocateRes = heapRuntimeObject->AllocateRuntimeHandle(dummyMaterialInfo, 10);
    ASSERT_TRUE(allocateRes.HasValue());
    ASSERT_EQ(heapRuntimeObject->GetCapacityOfRuntimeHandle().Value(), 10);

    // import data size(10) == capacity (10)
    IRuntimeObject::RuntimeObjectType importDataSuccess;
    importDataSuccess.Data = std::vector<std::uint8_t>(10, 1);
    importDataSuccess.Props.ContainerProps = dummyMaterialInfo;
    ASSERT_TRUE(heapRuntimeObject->ImportToRuntimeHandle(importDataSuccess).HasValue());

    // Chcek result
    IRuntimeObject::RuntimeObjectType exportData;
    auto ret = heapRuntimeObject->GetExportDataFromRuntimeHandle(exportData);

    ASSERT_TRUE(ret.HasValue());
    ASSERT_THAT(exportData.Props.ContainerProps, MatchContainerProps(dummyMaterialInfo));
    ASSERT_EQ(exportData.Data, importDataSuccess.Data);
    ASSERT_EQ(heapRuntimeObject->GetCapacityOfRuntimeHandle().Value(),
              importDataSuccess.Data.size());
}

TEST_F(HeapRuntimeObject_UT, SetDataInRuntimeHandle_Failure_InsufficienCapacity)
{
    // 1. Prepare HeapRuntimeObject
    auto allocateRes = heapRuntimeObject->AllocateRuntimeHandle(dummyMaterialInfo, 10);
    ASSERT_TRUE(allocateRes.HasValue());
    ASSERT_EQ(heapRuntimeObject->GetCapacityOfRuntimeHandle().Value(), 10);

    // 2. Prepare incorrect runtime data and set (capacity more than allocated size)
    IRuntimeObject::RuntimeObjectType rtdata_incorrect1;
    std::uint8_t v1[100];
    rtdata_incorrect1.Data.assign(v1, v1 + 100);
    rtdata_incorrect1.Props.ContainerProps = dummyMaterialInfo; //! content info
    auto setDataRes = heapRuntimeObject->SetDataInRuntimeHandle(rtdata_incorrect1);
    ASSERT_FALSE(setDataRes.HasValue());
    ASSERT_EQ(setDataRes.Error(), ara::crypto::CryptoErrc::kInsufficientCapacity);
}

TEST_F(HeapRuntimeObject_UT, SetDataInRuntimeHandle_Failure_IncorrectContentProps)
{
    // 1. Prepare HeapRuntimeObject
    auto allocateRes = heapRuntimeObject->AllocateRuntimeHandle(dummyMaterialInfo, 10);
    ASSERT_TRUE(allocateRes.HasValue());
    ASSERT_EQ(heapRuntimeObject->GetCapacityOfRuntimeHandle().Value(), 10);

    // 2. Prepare incorrect runtime data and set (incorrect content info)
    IRuntimeObject::RuntimeObjectType rtdata_incorrect2;
    rtdata_incorrect2.Data.assign(dummyBytes, dummyBytes + 10);
    rtdata_incorrect2.Props.ContainerProps = dummyMaterialInfo1; //! content info
    auto setDataRes = heapRuntimeObject->SetDataInRuntimeHandle(rtdata_incorrect2);
    ASSERT_FALSE(setDataRes.HasValue());
    ASSERT_EQ(setDataRes.Error(), ara::crypto::CryptoErrc::kIncompatibleObject);
}

TEST_F(HeapRuntimeObject_UT, SetDataInRuntimeHandle_Success)
{
    // 1. Prepare HeapRuntimeObject
    auto allocateRes = heapRuntimeObject->AllocateRuntimeHandle(dummyMaterialInfo, 10);
    ASSERT_TRUE(allocateRes.HasValue());
    ASSERT_EQ(heapRuntimeObject->GetCapacityOfRuntimeHandle().Value(), 10);

    // 2. Prepare runtime data and set
    IRuntimeObject::RuntimeObjectType rtdata;
    rtdata.Data.assign(dummyBytes, dummyBytes + 10);
    rtdata.Props.ContainerProps = dummyMaterialInfo; //! content info
    auto setDataRes = heapRuntimeObject->SetDataInRuntimeHandle(rtdata);
    ASSERT_TRUE(setDataRes.HasValue());

    // 3. Check result
    auto outData = heapRuntimeObject->GetDataFromRuntimeHandle().Value();
    EXPECT_THAT(outData, ElementsAreArray(dummyBytes));
    ASSERT_EQ(outData.size(), 10);

    auto propsRes = heapRuntimeObject->GetDataInfo();
    ASSERT_THAT(propsRes.Value(), MatchContainerProps(dummyMaterialInfo));
}

TEST_F(HeapRuntimeObject_UT, CopyFromRuntimeHandle_SameDeployment_Sucess)
{
    // 1. Prepare Destination HeapRuntimeObject
    std::shared_ptr<HeapRuntimeObject> heapRuntimeObjectDest =
        std::make_shared<HeapRuntimeObject>();
    auto allocateRes =
        heapRuntimeObjectDest->AllocateRuntimeHandle(dummyMaterialInfo, 10); //! container info
    ASSERT_TRUE(allocateRes.HasValue());

    // 2. Prepare Source HeapRuntimeObjectSame with same Deployment type
    std::shared_ptr<HeapRuntimeObject> heapRuntimeObjectSource1 =
        std::make_shared<HeapRuntimeObject>();
    allocateRes = heapRuntimeObjectSource1->AllocateRuntimeHandle(dummyMaterialInfo, 100);
    ASSERT_TRUE(allocateRes.HasValue());

    IKeyStorageProvider::CryptoMaterialContentPropertiesType sourceProps;
    sourceProps.ContainerProps = dummyMaterialInfo;

    IRuntimeObject::RuntimeObjectType rtdata;
    rtdata.Data.assign(dummyBytes, dummyBytes + 10);
    rtdata.Props.ContainerProps = dummyMaterialInfo; //! content info

    // 3. Set Data in Source
    auto setRes = heapRuntimeObjectSource1->SetDataInRuntimeHandle(rtdata);
    ASSERT_TRUE(setRes.HasValue());

    // 4. Copy
    auto copyRes =
        heapRuntimeObjectDest->CopyFromRuntimeHandle(heapRuntimeObjectSource1, sourceProps);
    ASSERT_TRUE(copyRes);

    // 5. Check result
    auto outData = heapRuntimeObjectDest->GetDataFromRuntimeHandle().Value();
    EXPECT_THAT(outData, ElementsAreArray(dummyBytes));
    ASSERT_EQ(outData.size(), 10);

    auto propsRes = heapRuntimeObjectDest->GetDataInfo();
    ASSERT_THAT(propsRes.Value(), MatchContainerProps(dummyMaterialInfo));
}

TEST_F(HeapRuntimeObject_UT, CopyFromRuntimeHandle_DifferentDeployment_Sucess)
{
    // Success because of format: 
    // 1. Prepare Destination HeapRuntimeObject
    std::shared_ptr<HeapRuntimeObject> heapRuntimeObjectDest =
        std::make_shared<HeapRuntimeObject>();
    auto allocateRes =
        heapRuntimeObjectDest->AllocateRuntimeHandle(dummyMaterialInfo, 10); //! container info
    ASSERT_TRUE(allocateRes.HasValue());

    // 2. Prepare Source HeapRuntimeObject with different Deployment type
    std::shared_ptr<HeapRuntimeObject> heapRuntimeObjectSource1 =
        std::make_shared<HeapRuntimeObject>();
    allocateRes = heapRuntimeObjectSource1->AllocateRuntimeHandle(dummyMaterialInfo3, 100);
    ASSERT_TRUE(allocateRes.HasValue());

    IKeyStorageProvider::CryptoMaterialContentPropertiesType sourceProps;
    sourceProps.ContainerProps = dummyMaterialInfo3;

    IRuntimeObject::RuntimeObjectType rtdata;
    rtdata.Data.assign(dummyBytes, dummyBytes + 10);
    rtdata.Props.ContainerProps = dummyMaterialInfo3; //! content info

    // 3. Set Data in Source
    auto setRes = heapRuntimeObjectSource1->SetDataInRuntimeHandle(rtdata);
    ASSERT_TRUE(setRes.HasValue());

    // 4. Copy
    auto copyRes =
        heapRuntimeObjectDest->CopyFromRuntimeHandle(heapRuntimeObjectSource1, sourceProps);
    ASSERT_TRUE(copyRes);

    // 5. Check result
    auto outData = heapRuntimeObjectDest->GetDataFromRuntimeHandle().Value();
    EXPECT_THAT(outData, ElementsAreArray(dummyBytes));
    ASSERT_EQ(outData.size(), 10);

    auto propsRes = heapRuntimeObjectDest->GetDataInfo();
    ASSERT_THAT(propsRes.Value(), MatchContainerProps(dummyMaterialInfo));
}

TEST_F(HeapRuntimeObject_UT, CopyFromRuntimeHandle_DifferentDeployment_Failure)
{
    // fail because of format CUSTOM
    // 1. Prepare Destination HeapRuntimeObject
    std::shared_ptr<HeapRuntimeObject> heapRuntimeObjectDest =
        std::make_shared<HeapRuntimeObject>();
    auto allocateRes =
        heapRuntimeObjectDest->AllocateRuntimeHandle(dummyMaterialInfo, 10); //! container info
    ASSERT_TRUE(allocateRes.HasValue());

    // 2. Prepare Source HeapRuntimeObjectSame with different Deployment type
    std::shared_ptr<HeapRuntimeObject> heapRuntimeObjectSource1 =
        std::make_shared<HeapRuntimeObject>();
    allocateRes = heapRuntimeObjectSource1->AllocateRuntimeHandle(dummyMaterialInfo4, 100);
    ASSERT_TRUE(allocateRes.HasValue());

    IKeyStorageProvider::CryptoMaterialContentPropertiesType sourceProps;
    sourceProps.ContainerProps = dummyMaterialInfo4;

    IRuntimeObject::RuntimeObjectType rtdata;
    rtdata.Data.assign(dummyBytes, dummyBytes + 10);
    rtdata.Props.ContainerProps = dummyMaterialInfo4; //! content info

    // 3. Set Data in Source
    auto setRes = heapRuntimeObjectSource1->SetDataInRuntimeHandle(rtdata);
    ASSERT_TRUE(setRes.HasValue());

    // 4. Copy
    auto copyRes =
        heapRuntimeObjectDest->CopyFromRuntimeHandle(heapRuntimeObjectSource1, sourceProps);
    ASSERT_FALSE(copyRes.HasValue());
}

TEST_F(HeapRuntimeObject_UT, CopyFromRuntimeHandle_DiffProvider_Failure)
{
    // 1. Prepare Destination HeapRuntimeObject
    std::shared_ptr<HeapRuntimeObject> heapRuntimeObjectDest =
        std::make_shared<HeapRuntimeObject>();
    auto allocateRes =
        heapRuntimeObjectDest->AllocateRuntimeHandle(dummyMaterialInfo, 10); //! container info
    ASSERT_TRUE(allocateRes.HasValue());

    // 2. Prepare another Source HeapRuntimeObjectSame with same Deployment type, different provider
    std::shared_ptr<HeapRuntimeObject> heapRuntimeObjectSource2 =
        std::make_shared<HeapRuntimeObject>();
    auto allocateRes1 = heapRuntimeObjectSource2->AllocateRuntimeHandle(dummyMaterialInfo1, 100);
    ASSERT_TRUE(allocateRes1.HasValue());

    IKeyStorageProvider::CryptoMaterialContentPropertiesType sourceProps;
    sourceProps.ContainerProps = dummyMaterialInfo;

    IRuntimeObject::RuntimeObjectType rtdata1;
    rtdata1.Data.assign(dummyBytes, dummyBytes + 10);
    rtdata1.Props.ContainerProps = dummyMaterialInfo1; //! content info

    // 3. Set Data in Source
    auto setRes1 = heapRuntimeObjectSource2->SetDataInRuntimeHandle(rtdata1);
    ASSERT_TRUE(setRes1.HasValue());

    // 4. Copy
    auto copyRes1 =
        heapRuntimeObjectDest->CopyFromRuntimeHandle(heapRuntimeObjectSource2, sourceProps);
    ASSERT_FALSE(copyRes1);
    ASSERT_EQ(copyRes1.Error(), ara::crypto::CryptoErrc::kIncompatibleObject);
}

TEST_F(HeapRuntimeObject_UT, CopyFromRuntimeHandle_SourceAndDest_CapacityMoreThanSource_Failure)
{
    // 1. Prepare Destination HeapRuntimeObject
    std::shared_ptr<HeapRuntimeObject> heapRuntimeObjectDest =
        std::make_shared<HeapRuntimeObject>();
    auto allocateRes =
        heapRuntimeObjectDest->AllocateRuntimeHandle(dummyMaterialInfo, 10); //! container info
    ASSERT_TRUE(allocateRes.HasValue());

    // 2. Prepare another Source HeapRuntimeObjectSame with capacity > source
    std::shared_ptr<HeapRuntimeObject> heapRuntimeObjectSource3 =
        std::make_shared<HeapRuntimeObject>();
    auto allocateRes2 = heapRuntimeObjectSource3->AllocateRuntimeHandle(dummyMaterialInfo, 100);
    ASSERT_TRUE(allocateRes2.HasValue());

    IKeyStorageProvider::CryptoMaterialContentPropertiesType sourceProps;
    sourceProps.ContainerProps = dummyMaterialInfo;

    IRuntimeObject::RuntimeObjectType rtdata2;
    std::uint8_t v2[100];
    rtdata2.Data.assign(v2, v2 + 100);
    rtdata2.Props.ContainerProps = dummyMaterialInfo; //! content info

    // 3. Set Data in Source
    auto setRes2 = heapRuntimeObjectSource3->SetDataInRuntimeHandle(rtdata2);
    ASSERT_TRUE(setRes2.HasValue());

    // 4. Copy
    auto copyRes2 =
        heapRuntimeObjectDest->CopyFromRuntimeHandle(heapRuntimeObjectSource3, sourceProps);
    ASSERT_FALSE(copyRes2);
    ASSERT_EQ(copyRes2.Error(), ara::crypto::CryptoErrc::kInsufficientCapacity);
}

TEST_F(HeapRuntimeObject_UT, CopyFromRuntimeHandle_SourceAndDest_DiffDeployment)
{
    // 1. Prepare Destination HeapRuntimeObject
    std::shared_ptr<HeapRuntimeObject> heapRuntimeObjectDest =
        std::make_shared<HeapRuntimeObject>();
    auto allocateRes =
        heapRuntimeObjectDest->AllocateRuntimeHandle(dummyMaterialInfo, 10); //! container info
    ASSERT_TRUE(allocateRes.HasValue());

    // 2. Prepare Source HeapRuntimeObjectSame with different Deployment type
    std::shared_ptr<HeapRuntimeObject> heapRuntimeObjectSource1 =
        std::make_shared<HeapRuntimeObject>();
    allocateRes = heapRuntimeObjectSource1->AllocateRuntimeHandle(dummyMaterialInfo2, 100);
    ASSERT_TRUE(allocateRes.HasValue());

    IKeyStorageProvider::CryptoMaterialContentPropertiesType sourceProps;
    sourceProps.ContainerProps = dummyMaterialInfo2;

    IRuntimeObject::RuntimeObjectType rtdata;
    rtdata.Data.assign(dummyBytes, dummyBytes + 10);
    rtdata.Props.ContainerProps = dummyMaterialInfo2; //! content info

    // 3. Set Data in Source
    auto setRes = heapRuntimeObjectSource1->SetDataInRuntimeHandle(rtdata);
    ASSERT_TRUE(allocateRes.HasValue());

    // 4. Copy
    auto copyRes =
        heapRuntimeObjectDest->CopyFromRuntimeHandle(heapRuntimeObjectSource1, sourceProps);
    ASSERT_FALSE(copyRes);
    ASSERT_EQ(copyRes.Error(), ara::crypto::CryptoErrc::kIncompatibleObject);

    // 5. Set different Source props
    sourceProps.ContainerProps = dummyMaterialInfo1;

    // 6. Copy
    copyRes = heapRuntimeObjectDest->CopyFromRuntimeHandle(heapRuntimeObjectSource1, sourceProps);
    ASSERT_FALSE(copyRes);
    ASSERT_EQ(copyRes.Error(), ara::crypto::CryptoErrc::kIncompatibleObject);
}
TEST_F(HeapRuntimeObject_UT, DuplicateRuntimeHandle_ContentSize_Zero)
{
    // 1. Prepare HeapRuntimeObject
    std::shared_ptr<HeapRuntimeObject> heapRuntimeObject = std::make_shared<HeapRuntimeObject>();
    auto allocateRes =
        heapRuntimeObject->AllocateRuntimeHandle(dummyMaterialInfo, 10); //! container info
    ASSERT_TRUE(allocateRes.HasValue());

    // 2. Duplicate heapRuntimeObject
    auto duplicateHeap = heapRuntimeObject->DuplicateRuntimeHandle();
    ASSERT_FALSE(duplicateHeap.HasValue());
    ASSERT_EQ(duplicateHeap.Error(), ara::crypto::CryptoErrc::kEmptyContainer);
}

TEST_F(HeapRuntimeObject_UT, DuplicateRuntimeHandle_Success)
{
    // 1. Prepare HeapRuntimeObject
    std::shared_ptr<HeapRuntimeObject> heapRuntimeObject = std::make_shared<HeapRuntimeObject>();
    auto allocateRes =
        heapRuntimeObject->AllocateRuntimeHandle(dummyMaterialInfo, 10); //! container info
    ASSERT_TRUE(allocateRes.HasValue());

    // 2. Set some data
    IRuntimeObject::RuntimeObjectType rtdata;
    rtdata.Data.assign(dummyBytes, dummyBytes + 10);
    rtdata.Props.ContainerProps = dummyMaterialInfo; //! content info
    auto setRes = heapRuntimeObject->SetDataInRuntimeHandle(rtdata);
    ASSERT_TRUE(setRes.HasValue());

    // 3. Duplicate heapRuntimeObject
    auto duplicateHeap = heapRuntimeObject->DuplicateRuntimeHandle();
    ASSERT_TRUE(duplicateHeap.HasValue());

    auto outData = duplicateHeap.Value()->GetDataFromRuntimeHandle().Value();
    EXPECT_THAT(outData, ElementsAreArray(dummyBytes));
    ASSERT_EQ(outData.size(), 10);
}
} // namespace test
} // namespace deployment
} // namespace ksp
} // namespace crypto
} // namespace svc
