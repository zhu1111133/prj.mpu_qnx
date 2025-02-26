//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2019-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "gtest/gtest.h"
#include <stdlib.h>
#include <string>

// Unit Under Test
#define private public
#include "utils/ObjectStorage.hpp"
#undef private

namespace com
{
namespace testing
{
/**
 * \brief TestSample class.
 *
 */
struct alignas(sizeof(size_t) * 2U) TestSample
{
    TestSample()
    {
        valid = true;
    }

    ~TestSample()
    {
        valid = false;
    }

    volatile bool valid; ///< Variable which is false for a deconstructed and true for a constructed object
};

#define STORAGE_SIZE 5U

/// @defgroup Object_Storage_UT_Test ObjectStorage UT tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ObjectStorage_UT
///     :id: TS_UT_ObjectStorage
///     :status: accepted
///     :tests:
///     :tags: test_boundary, test_interface
///
///     **Test Scope**
///
///         Testing of ObjectStorage.
///
///     **Test Design**
///
///         Allocate and release test sample allocatee and loaned pointers for testing used storage, full storage and
///         construction and destruction of samples.
///
///         .. doxygengroup:: Object_Storage_UT_Test_Cases
///             :project: VRTE
///
/// @endverbatim
class ObjectStorage_UT : public ::testing::Test
{
public:
    using SampleType = TestSample;

    ObjectStorage_UT()
    {
        objectStorage_ = new (utils::ObjectStorage<STORAGE_SIZE, SampleType>);
    }

    ~ObjectStorage_UT()
    {
        delete objectStorage_;
    }

    utils::ObjectStorage<STORAGE_SIZE, SampleType>* objectStorage_;
};

/// @addtogroup Object_Storage_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Get sample allocatee pointer until full**
///
/// **Test Steps**
///  1. Fill the storage by allocating new freeObjects with getSampleAllocateePtr until storage is full
///
/// **Expected Result**
///  1. Return the current number of used storage.
///  2. getSampleAllocateePtr() return nullptr if full
///
/// @endverbatim
TEST_F(ObjectStorage_UT, AllocateeUntilFull)
{
    // Check that everything is empty
    ASSERT_EQ(0U, objectStorage_->getUsed());

    auto sample0 = objectStorage_->getSampleAllocateePtr();
    ASSERT_TRUE(sample0);
    ASSERT_EQ(1U, objectStorage_->getUsed());
    auto sample1 = objectStorage_->getSampleAllocateePtr();
    ASSERT_TRUE(sample1);
    ASSERT_EQ(2U, objectStorage_->getUsed());
    auto sample2 = objectStorage_->getSampleAllocateePtr();
    ASSERT_TRUE(sample2);
    ASSERT_EQ(3U, objectStorage_->getUsed());
    auto sample3 = objectStorage_->getSampleAllocateePtr();
    ASSERT_TRUE(sample3);
    ASSERT_EQ(4U, objectStorage_->getUsed());
    auto sample4 = objectStorage_->getSampleAllocateePtr();
    ASSERT_TRUE(sample4);
    ASSERT_EQ(5U, objectStorage_->getUsed());

    // Storage should be full now
    auto sample5 = objectStorage_->getSampleAllocateePtr();
    ASSERT_FALSE(sample5);
}

/// @addtogroup Object_Storage_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Get loaned pointer until full**
///
/// **Test Steps**
///  1. Fill the storage by allocating new freeObjects with getLoanedPtr until storage is full
///
/// **Expected Result**
///  1. Return the current number of used storage.
///  2. getLoanedPtr() return nullptr if full
///
/// @endverbatim
TEST_F(ObjectStorage_UT, LoanedUntilFull)
{
    // Check that everything is empty
    ASSERT_EQ(0U, objectStorage_->getUsed());

    auto sample0 = objectStorage_->getLoanedPtr();
    ASSERT_TRUE(sample0);
    ASSERT_EQ(1U, objectStorage_->getUsed());
    auto sample1 = objectStorage_->getLoanedPtr();
    ASSERT_TRUE(sample1);
    ASSERT_EQ(2U, objectStorage_->getUsed());
    auto sample2 = objectStorage_->getLoanedPtr();
    ASSERT_TRUE(sample2);
    ASSERT_EQ(3U, objectStorage_->getUsed());
    auto sample3 = objectStorage_->getLoanedPtr();
    ASSERT_TRUE(sample3);
    ASSERT_EQ(4U, objectStorage_->getUsed());
    auto sample4 = objectStorage_->getLoanedPtr();
    ASSERT_TRUE(sample4);
    ASSERT_EQ(5U, objectStorage_->getUsed());

    // Storage should be full now
    auto sample5 = objectStorage_->getLoanedPtr();
    ASSERT_FALSE(sample5);
}

/// @addtogroup Object_Storage_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Get loaned pointer until full**
///
/// **Test Steps**
///  1. Fill the storage by allocating new freeObjects with getSampleAllocateePtr until storage is full
///
/// **Expected Result**
///  1. Return the current number of used storage.
///  2. getLoanedPtr() return nullptr if full
///
/// @endverbatim
TEST_F(ObjectStorage_UT, MixedUntilFull)
{
    // Check that everything is empty
    ASSERT_EQ(0U, objectStorage_->getUsed());

    auto sample0 = objectStorage_->getSampleAllocateePtr();
    ASSERT_TRUE(sample0);
    ASSERT_EQ(1U, objectStorage_->getUsed());
    auto sample1 = objectStorage_->getLoanedPtr();
    ASSERT_TRUE(sample1);
    ASSERT_EQ(2U, objectStorage_->getUsed());
    auto sample2 = objectStorage_->getSampleAllocateePtr();
    ASSERT_TRUE(sample2);
    ASSERT_EQ(3U, objectStorage_->getUsed());
    auto sample3 = objectStorage_->getLoanedPtr();
    ASSERT_TRUE(sample3);
    ASSERT_EQ(4U, objectStorage_->getUsed());
    auto sample4 = objectStorage_->getSampleAllocateePtr();
    ASSERT_TRUE(sample4);
    ASSERT_EQ(5U, objectStorage_->getUsed());

    // Storage should be full now
    auto sample5 = objectStorage_->getLoanedPtr();
    ASSERT_FALSE(sample5);
}

/// @addtogroup Object_Storage_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check correct calling of sample constructor and destructor with sample allocatee pointer**
///
/// **Test Steps**
///  1. Allocate sample with getSampleAllocateePtr
///  2. Go out of scope of allocated sample
///
/// **Expected Result**
///  1. Flag 'valid' of the object is set correctly after construction and after destruction.
///
/// @endverbatim
TEST_F(ObjectStorage_UT, SampleAllocateeCtorDtor)
{
    // Container should be empty
    ASSERT_EQ(0U, objectStorage_->getUsed());

    {
        auto sample = objectStorage_->getSampleAllocateePtr();
        ASSERT_TRUE(sample);
        ASSERT_EQ(sample.get(), reinterpret_cast<SampleType*>(&objectStorage_->storage_[0]));
        ASSERT_TRUE(reinterpret_cast<SampleType*>(&objectStorage_->storage_[0])->valid);
        ASSERT_EQ(1U, objectStorage_->getUsed());
    }
    // Sample is out of scope and the object should be reset
    ASSERT_FALSE(reinterpret_cast<SampleType*>(&objectStorage_->storage_[0])->valid);
    ASSERT_EQ(0U, objectStorage_->getUsed());
}

/// @addtogroup Object_Storage_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check correct calling of sample constructor and destructor with loaned pointer**
///
/// **Test Steps**
///  1. Allocate sample with getLoanedPtr
///  2. Go out of scope of allocated sample
///
/// **Expected Result**
///  1. Flag 'valid' of the object is set correctly after construction and after destruction.
///
/// @endverbatim
TEST_F(ObjectStorage_UT, LoanedCtorDtor)
{
    // Container should be empty
    ASSERT_EQ(0U, objectStorage_->getUsed());

    {
        auto sample = objectStorage_->getLoanedPtr();
        ASSERT_TRUE(sample);
        ASSERT_EQ(sample.get(), reinterpret_cast<SampleType*>(&objectStorage_->storage_[0]));
        ASSERT_TRUE(reinterpret_cast<SampleType*>(&objectStorage_->storage_[0])->valid);
        ASSERT_EQ(1U, objectStorage_->getUsed());
    }
    // Sample is out of scope and the object should be reset
    ASSERT_FALSE(reinterpret_cast<SampleType*>(&objectStorage_->storage_[0])->valid);
    ASSERT_EQ(0U, objectStorage_->getUsed());
}

/// @addtogroup Object_Storage_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check correct calling of sample constructor and destructor with mixed sample allocatee and loaned
/// pointers**
///
/// **Test Steps**
///  1. Allocate sample with getSampleAllocateePtr
///  2. Allocate sample with getLoanedPtr
///  3. Go out of scope of allocated samples
///
/// **Expected Result**
///  1. Flag 'valid' of the object is set correctly after construction and after destruction.
///
/// @endverbatim
TEST_F(ObjectStorage_UT, MixedCtorDtor)
{
    // Container should be empty
    ASSERT_EQ(0U, objectStorage_->getUsed());

    {
        auto sample = objectStorage_->getSampleAllocateePtr();
        ASSERT_TRUE(sample);
        ASSERT_EQ(sample.get(), reinterpret_cast<SampleType*>(&objectStorage_->storage_[0]));
        ASSERT_TRUE(reinterpret_cast<SampleType*>(&objectStorage_->storage_[0])->valid);
        ASSERT_EQ(1U, objectStorage_->getUsed());

        auto sample1 = objectStorage_->getLoanedPtr();
        ASSERT_TRUE(sample1);
        ASSERT_EQ(sample1.get(), reinterpret_cast<SampleType*>(&objectStorage_->storage_[1]));
        ASSERT_TRUE(reinterpret_cast<SampleType*>(&objectStorage_->storage_[1])->valid);
        ASSERT_EQ(2U, objectStorage_->getUsed());
    }

    // Samples are out of scope and the objects should be reset
    ASSERT_FALSE(reinterpret_cast<SampleType*>(&objectStorage_->storage_[0])->valid);
    ASSERT_FALSE(reinterpret_cast<SampleType*>(&objectStorage_->storage_[1])->valid);
    ASSERT_EQ(0U, objectStorage_->getUsed());
}

/// @addtogroup Object_Storage_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: ResetLoanedObject with nullptr**
///
/// **Test Steps**
///  1. Call ResetLoanedObject() with nullptr.
///
/// **Expected Result**
///  1. Test pass without error.
///
/// @endverbatim
TEST_F(ObjectStorage_UT, ResetLoanedObjectWithNullptr)
{
    utils::ObjectStorage<STORAGE_SIZE, SampleType>* obj = nullptr;
    objectStorage_->ResetLoanedObject(obj, static_cast<pipc::loan::LoanId>(0));
}

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

} // namespace testing
} // namespace com
